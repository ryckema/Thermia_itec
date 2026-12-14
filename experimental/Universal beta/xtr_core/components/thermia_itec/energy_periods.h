#pragma once
#include "universal_energy.h"
#include <cstring>
#include <algorithm>
#include <limits>

namespace thermia_clean::energy_periods {
// No bus, model admission or control references. All lanes are observation-only.
// Independent meter, four externally paired modes, XTR estimated electric and
// four assumed-flow thermal modes, then independent measured electric cost.
inline constexpr unsigned lanes=11, periods=3, cost_lane=10;
inline constexpr uint32_t checkpoint_ms=900000u;
struct Sample { double electric=0,thermal=0; uint64_t coverage=0; bool valid=false; };
struct Amount { double electric=0,thermal=0; uint64_t coverage=0; };
using Samples=std::array<Sample,lanes>;
using Totals=std::array<std::array<Amount,lanes>,periods>;
using Record=std::array<uint64_t,3+periods*lanes*3>;
inline constexpr uint64_t magic=0x5448454E30383001ULL; // versioned layout
static_assert(sizeof(double)==8 && sizeof(Record)==816,"Energy checkpoint layout");
inline uint64_t bits(double x){uint64_t b;std::memcpy(&b,&x,8);return b;}
inline double real(uint64_t b){double x;std::memcpy(&x,&b,8);return x;}
template<class R> inline uint64_t checksum(const R& r){uint64_t h=14695981039346656037ULL;for(unsigned i=0;i<r.size()-1;++i){uint64_t v=r[i];for(unsigned j=0;j<8;++j){h^=v&255u;h*=1099511628211ULL;v>>=8;}}return h;}
inline bool date_valid(uint32_t d){unsigned y=d/10000,m=d/100%100,day=d%100;constexpr unsigned days[]={31,28,31,30,31,30,31,31,30,31,30,31};return y>=2000&&y<=2099&&m>=1&&m<=12&&day>=1&&day<=days[m-1]+unsigned(m==2&&y%4==0);}
inline bool amount_valid(const Amount& a,unsigned lane){return std::isfinite(a.electric)&&std::isfinite(a.thermal)&&std::abs(a.electric)<=1e9&&a.thermal>=0&&a.thermal<=1e9&&(lane==cost_lane||a.electric>=0)&&a.coverage<=366ULL*86400000ULL&& (a.coverage||(!a.electric&&!a.thermal));}
inline Sample pair_sample(const energy_review::Pair& p){return {p.measured,p.estimated,p.coverage_ms,true};}
inline Samples samples(const universal::UniversalEnergy& e){Samples s{};s[0]=pair_sample(e.electrical_total);s[0].thermal=0;for(unsigned m=1;m<=4;++m)s[m]=pair_sample(e.paired.lane(m));return s;}
template<class State> inline Samples with_xtr(Samples s,const State& x){
 s[5]={x.e856_total[0],0,x.e856_cov[0],true};
 for(unsigned i=0;i<4;++i)s[6+i]={0,x.e851_total[i],x.e851_coverage[i],true};
 return s;
}
// Shared observation delta; same acceptance rules as the existing period ledger.
inline bool delta(const Sample& a,const Sample& b,uint32_t dt,Amount& out){
 if(!dt||dt>7500u||!a.valid||!b.valid||b.coverage<=a.coverage||b.coverage-a.coverage>7500u||b.coverage-a.coverage>dt+250u)return false;
 const auto cov=b.coverage-a.coverage;const double e=b.electric-a.electric,q=b.thermal-a.thermal;
 if(!std::isfinite(e)||!std::isfinite(q)||e<0||q<0||e>double(cov)/3600.0||q>double(cov)/3600.0)return false;
 out={e,q,cov};return true;
}
struct Tariff {uint32_t revision=0,remaining=0;float value=0;bool valid=false;};
struct Ledger {
 Totals total{};Samples previous{};
 uint32_t day=0,previous_day=0,previous_ms=0,last_checkpoint=0;
 int64_t previous_utc=0;
 Tariff previous_tariff{};
 bool initialized=false,clock_ready=false,endpoint=false,dirty=false,restored=false,invalid_record=false;
 uint32_t tariff_revision=0;
 void accept_price(universal::UniversalEnergy& e,uint32_t now,float v,float lo,float hi,bool valid,int seconds){
  bool continuity=e.price.fresh(now)&&e.price.value==v;
  e.price.accept(now,v,lo,hi,valid,seconds);
  if(!continuity||!e.price.valid)++tariff_revision;
 }
 Tariff tariff(const universal::UniversalEnergy& e,uint32_t now) const {return {tariff_revision,e.price.fresh(now)?e.price.duration-uint32_t(now-e.price.stamp):0u,e.price.value,e.price.fresh(now)};}
 void encode_into(Record& r)const{r[0]=magic;r[1]=day;unsigned i=2;for(auto& p:total)for(auto& a:p){r[i++]=bits(a.electric);r[i++]=bits(a.thermal);r[i++]=a.coverage;}r.back()=checksum(r);}
 bool load(const Record& r){
  if(r[0]!=magic||r[1]>UINT32_MAX||!date_valid(uint32_t(r[1]))||r.back()!=checksum(r))return false;
  unsigned i=2;for(unsigned p=0;p<periods;++p)for(unsigned l=0;l<lanes;++l){const Amount a{real(r[i]),real(r[i+1]),r[i+2]};i+=3;if(!amount_valid(a,l))return false;}
  i=2;for(auto& p:total)for(auto& a:p){a={real(r[i]),real(r[i+1]),r[i+2]};i+=3;}day=uint32_t(r[1]);return true;
 }
 void advance(uint32_t d){if(d==day)return;if(d/10000!=day/10000)total[2]={};if(d/100!=day/100)total[1]={};total[0]={};day=d;dirty=true;}
 void add(unsigned lane,double e,double q,uint64_t coverage){for(auto& p:total){auto& a=p[lane];a.electric+=e;a.thermal+=q;a.coverage+=coverage;}dirty=true;}
 void checkpoint(Record& storage,uint32_t now){if(initialized&&dirty&&date_valid(day)){encode_into(storage);dirty=false;last_checkpoint=now;}}
 void tick(Record& storage,uint32_t now,int64_t utc,uint32_t d,const Samples& s,Tariff price){
  if(!initialized){initialized=true;restored=load(storage);invalid_record=!restored&&storage[0]!=0;last_checkpoint=now;}
  const uint32_t dt=now-previous_ms;
  const int64_t seconds=utc-previous_utc;
  // Never assign energy to an unknown date, a clock correction or across a date boundary.
  const bool wall=date_valid(d)&&utc>=946684800LL&&utc<4102444800LL;
  const bool coherent=wall&&endpoint&&dt>0&&dt<=7500u&&seconds>=0&&std::abs(seconds*1000-int64_t(dt))<=2000;
  clock_ready=coherent&&d>=day;
  if(clock_ready){
   const bool same=day==d&&previous_day==d;
   if(day!=d)advance(d);
   if(same){
    for(unsigned l=0;l<cost_lane;++l){const auto& a=previous[l];const auto& b=s[l];
     Amount change{};if(!delta(a,b,dt,change))continue;
     const auto cov=change.coverage;const double e=change.electric,q=change.thermal;
     add(l,e,q,cov);
     if(l==0&&price.valid&&previous_tariff.valid&&price.revision==previous_tariff.revision&&price.value==previous_tariff.value&&dt<=previous_tariff.remaining)
      add(cost_lane,e*price.value,0,cov);
    }
   }
  }
  endpoint=wall;previous=s;previous_day=d;previous_ms=now;previous_utc=utc;previous_tariff=price;
  // ESPHome's restoring global sees only checkpoint changes, not each 5s sample.
  if(uint32_t(now-last_checkpoint)>=checkpoint_ms)checkpoint(storage,now);
 }
 float value(unsigned p,unsigned l,unsigned field)const{if(!clock_ready||p>=periods||l>=lanes)return NAN;const auto& a=total[p][l];if(!a.coverage)return NAN;switch(field){case 0:return float(a.electric);case 1:return float(a.thermal);case 2:return float(double(a.coverage)/3600000.0);case 3:return l>=1&&l<=3&&a.electric>0?float(a.thermal/a.electric):NAN;default:return NAN;}}
 const char* status()const{return !initialized?"Waiting for first observation":!clock_ready?"Local date unavailable / clock correction / history retained":invalid_record?"Observed periods / invalid checkpoint ignored / partial":restored?"Observed periods / checkpoint restored / partial coverage":"Observed periods / new ledger / partial coverage";}
};
// Lifetime observation totals are independent from dated periods. The record is
// deliberately separate: existing 816-byte period history and NVS key survive.
// A failed nonzero record is retained, not silently reset or overwritten.
using LifetimeRecord=std::array<uint64_t,2+cost_lane*3>;
inline constexpr uint64_t lifetime_magic=0x5448454E30393301ULL;
static_assert(sizeof(LifetimeRecord)==256,"Lifetime checkpoint layout");
struct Lifetime {
 std::array<Amount,cost_lane> total{};
 Samples previous{};
 uint32_t previous_ms=0,last_checkpoint=0;
 bool initialized=false,dirty=false,restored=false,invalid_record=false;
 bool load(const LifetimeRecord& r){
  if(r[0]!=lifetime_magic||r.back()!=checksum(r))return false;
  unsigned i=1;
  for(unsigned l=0;l<cost_lane;++l){const Amount a{real(r[i]),real(r[i+1]),r[i+2]};i+=3;
   if(!std::isfinite(a.electric)||!std::isfinite(a.thermal)||a.electric<0||a.thermal<0||a.electric>1e9||a.thermal>1e9||a.coverage>1000ULL*366*86400000ULL||(!a.coverage&&(a.electric||a.thermal)))return false;
  }
  i=1;for(auto& a:total){a={real(r[i]),real(r[i+1]),r[i+2]};i+=3;}return true;
 }
 void checkpoint(LifetimeRecord& r,uint32_t now){
  if(!initialized||invalid_record||!dirty)return;
  unsigned i=1;r[0]=lifetime_magic;for(auto& a:total){r[i++]=bits(a.electric);r[i++]=bits(a.thermal);r[i++]=a.coverage;}
  r.back()=checksum(r);dirty=false;last_checkpoint=now;
 }
 void tick(LifetimeRecord& r,uint32_t now,const Samples& s){
  if(!initialized){initialized=true;restored=load(r);invalid_record=!restored&&std::any_of(r.begin(),r.end(),[](uint64_t v){return v!=0;});previous=s;previous_ms=last_checkpoint=now;return;}
  if(invalid_record)return;
  const uint32_t dt=now-previous_ms;
  for(unsigned l=0;l<cost_lane;++l){Amount change{};if(!delta(previous[l],s[l],dt,change))continue;
   auto& a=total[l];if(a.electric+change.electric>1e9||a.thermal+change.thermal>1e9||a.coverage+change.coverage>1000ULL*366*86400000ULL)continue;
   a.electric+=change.electric;a.thermal+=change.thermal;a.coverage+=change.coverage;dirty=true;
  }
  previous=s;previous_ms=now;
  if(uint32_t(now-last_checkpoint)>=checkpoint_ms)checkpoint(r,now);
 }
 float value(unsigned l,unsigned field)const{if(!initialized||invalid_record||l>=cost_lane||!total[l].coverage||field>1)return NAN;return float(field?total[l].thermal:total[l].electric);}
 const char* status()const{return !initialized?"Waiting for first observation":invalid_record?"Invalid lifetime checkpoint / retained / unavailable":restored?"Lifetime checkpoint restored / observed coverage only":"Lifetime since upgrade / observed coverage only";}
};

 // Core 1.1: independent estimate-only lifetime allocation. Do not resize or
 // reinterpret either existing NVS record. All amounts are observed since upgrade.
inline constexpr unsigned mode_count=6, cooling_pair_lane=6;
using ModeRecord=std::array<uint64_t,23>;
inline constexpr uint64_t mode_magic=0x5448454E31313001ULL;
static_assert(sizeof(ModeRecord)==184,"Mode energy checkpoint layout");
struct ModeLifetime {
 std::array<Amount,7> total{};
 ModeRecord* storage=nullptr;
 uint32_t last_checkpoint=0;
 bool initialized=false,dirty=false,invalid_record=false;
 float instant_eer=NAN;
 bool load(const ModeRecord& r){
  if(r[0]!=mode_magic||r.back()!=checksum(r))return false;
  unsigned i=1;
  for(unsigned l=0;l<total.size();++l){
   const Amount a{real(r[i]),real(r[i+1]),r[i+2]};i+=3;
   if(!std::isfinite(a.electric)||!std::isfinite(a.thermal)||a.electric<0||a.thermal<0||
      a.electric>1e9||a.thermal>1e9||a.coverage>1000ULL*366*86400000ULL||
      (!a.coverage&&(a.electric||a.thermal))||(l<mode_count&&a.thermal!=0))return false;
  }
  if(real(r[1+cooling_pair_lane*3])>real(r[1+2*3])||r[3+cooling_pair_lane*3]>r[3+2*3])return false;
  i=1;for(auto& a:total){a={real(r[i]),real(r[i+1]),r[i+2]};i+=3;}return true;
 }
 void checkpoint(uint32_t now){
  if(!initialized||invalid_record||!dirty||!storage)return;
  auto& r=*storage;r[0]=mode_magic;unsigned i=1;
  for(const auto& a:total){r[i++]=bits(a.electric);r[i++]=bits(a.thermal);r[i++]=a.coverage;}
  r.back()=checksum(r);dirty=false;last_checkpoint=now;
 }
 void bind(ModeRecord& r,uint32_t now,bool qualified){
  if(!initialized){
   storage=&r;initialized=true;last_checkpoint=now;
   invalid_record=!load(r)&&std::any_of(r.begin(),r.end(),[](uint64_t v){return v!=0;});
  }
  if(!qualified)instant_eer=NAN;
  if(uint32_t(now-last_checkpoint)>=checkpoint_ms)checkpoint(now);
 }
 static unsigned bucket(unsigned mode,bool known_idle){
  return mode>=1&&mode<=4?mode:known_idle?5u:6u;
 }
 static bool covers(uint32_t elapsed,uint32_t remaining){return elapsed&&elapsed<=7500u&&elapsed<=remaining;}
 static unsigned interval_bucket(unsigned a,unsigned b){
  return a==b&&a>=1&&a<=mode_count?a:6u;
 }
 static bool can_add(const Amount& a,double e,double q,uint32_t ms){
  return std::isfinite(e)&&std::isfinite(q)&&e>=0&&q>=0&&ms&&ms<=7500u&&
    a.electric+e<=1e9&&a.thermal+q<=1e9&&a.coverage+ms<=1000ULL*366*86400000ULL;
 }
 void add(unsigned previous,unsigned current,double electric,uint32_t ms,bool cooling_paired=false,double cooling=0){
  if(!initialized||invalid_record)return;
  const unsigned lane=interval_bucket(previous,current)-1;
  auto& a=total[lane];
  if(!can_add(a,electric,0,ms))return;
  a.electric+=electric;a.coverage+=ms;dirty=true;
  // Paired EER is a subset of cooling electricity, never a seventh mode.
  auto& pair=total[cooling_pair_lane];
  if(lane==2&&cooling_paired&&electric>0&&can_add(pair,electric,cooling,ms)){
   pair.electric+=electric;pair.thermal+=cooling;pair.coverage+=ms;
  }
 }
 float value(unsigned lane,unsigned field=0)const{
  if(!initialized||invalid_record||lane>=total.size()||!total[lane].coverage)return NAN;
  const auto& a=total[lane];
  if(field==0)return float(a.electric);
  if(field==1)return float(a.thermal);
  if(field==2)return float(double(a.coverage)/3600000.0);
  if(field==3&&lane==cooling_pair_lane&&a.electric>0)return float(a.thermal/a.electric);
  return NAN;
 }
};
inline ModeLifetime& mode_lifetime(){static ModeLifetime l;return l;}

// Core 1.1 dated mode observations and tariff-qualified estimated cost.
// Existing dated, lifetime and mode-lifetime checkpoints are never resized.
inline constexpr unsigned mode_cost_lane=7, mode_period_lanes=8;
using ModePeriodRecord=std::array<uint64_t,78>;
inline constexpr uint64_t mode_period_magic=0x5448454E31313101ULL;
static_assert(sizeof(ModePeriodRecord)==624,"Mode period checkpoint layout");
struct ModePeriods {
 using Buckets=std::array<Amount,7>;
 std::array<std::array<Amount,mode_period_lanes>,periods> total{};
 Amount lifetime_cost{}; // electric = EUR (signed), thermal = priced kWh
 Buckets previous{};
 ModePeriodRecord* storage=nullptr;
 uint32_t day=0,previous_day=0,previous_ms=0,last_checkpoint=0;
 int64_t previous_utc=0;
 Tariff previous_tariff{};
 bool initialized=false,invalid_record=false,dirty=false,clock_ready=false,endpoint=false,previous_valid=false;
 static bool valid_amount(const Amount& a,bool cost,uint64_t limit){
  return std::isfinite(a.electric)&&std::isfinite(a.thermal)&&std::abs(a.electric)<=1e10&&
    (cost||a.electric>=0)&&a.thermal>=0&&a.thermal<=1e9&&a.coverage<=limit&&
    (a.coverage||(!a.electric&&!a.thermal))&&(!cost||std::abs(a.electric)<=10.000001*a.thermal);
 }
 static bool valid_pair(const std::array<Amount,mode_period_lanes>& p){
  if(p[cooling_pair_lane].electric>p[2].electric+1e-8||p[cooling_pair_lane].coverage>p[2].coverage)return false;
  double e=0;uint64_t cov=0;
  for(unsigned i=0;i<mode_count;++i){if(p[i].thermal!=0)return false;e+=p[i].electric;cov+=p[i].coverage;}
  return p[mode_cost_lane].thermal<=e+1e-8&&p[mode_cost_lane].coverage<=cov;
 }
 bool load(const ModePeriodRecord& r){
  if(r[0]!=mode_period_magic||r[1]>UINT32_MAX||(r[1]&&!date_valid(uint32_t(r[1])))||r.back()!=checksum(r))return false;
  decltype(total) next{};unsigned i=2;
  for(auto& p:next){
   for(unsigned l=0;l<mode_period_lanes;++l){p[l]={real(r[i]),real(r[i+1]),r[i+2]};i+=3;
    if(!valid_amount(p[l],l==mode_cost_lane,366ULL*86400000ULL)||(!r[1]&&p[l].coverage))return false;}
   if(!valid_pair(p))return false;
  }
  Amount cost{real(r[i]),real(r[i+1]),r[i+2]};
  if(!valid_amount(cost,true,1000ULL*366*86400000ULL))return false;
  total=next;lifetime_cost=cost;day=uint32_t(r[1]);return true;
 }
 void checkpoint(uint32_t now){
  if(!initialized||invalid_record||!dirty||!storage)return;
  auto& r=*storage;r[0]=mode_period_magic;r[1]=day;unsigned i=2;
  auto put=[&](const Amount& a){r[i++]=bits(a.electric);r[i++]=bits(a.thermal);r[i++]=a.coverage;};
  for(const auto& p:total)for(const auto& a:p)put(a);
  put(lifetime_cost);r.back()=checksum(r);dirty=false;last_checkpoint=now;
 }
 static bool add(Amount& a,double e,double q,uint64_t cov,bool cost,uint64_t limit){
  Amount next{a.electric+e,a.thermal+q,a.coverage+cov};
  if(!valid_amount(next,cost,limit))return false;
  a=next;return true;
 }
 void advance(uint32_t d){
  if(d==day)return;
  if(d/10000!=day/10000)total[2]={};
  if(d/100!=day/100)total[1]={};
  total[0]={};day=d;dirty=true;
 }
 void tick(ModePeriodRecord& r,uint32_t now,int64_t utc,uint32_t d,const Buckets& current,bool qualified,Tariff price){
  if(!initialized){initialized=true;storage=&r;last_checkpoint=now;invalid_record=!load(r)&&std::any_of(r.begin(),r.end(),[](uint64_t x){return x!=0;});}
  if(invalid_record)return;
  const uint32_t dt=now-previous_ms;
  const bool wall=date_valid(d)&&utc>=946684800LL&&utc<4102444800LL;
  const bool coherent=wall&&endpoint&&dt&&dt<=7500u&&utc>=previous_utc&&std::abs((utc-previous_utc)*1000-int64_t(dt))<=2000;
  clock_ready=coherent&&d>=day;
  const bool same=clock_ready&&day==d&&previous_day==d;
  if(clock_ready&&d!=day)advance(d);
  if(qualified&&previous_valid&&dt&&dt<=7500u){
   std::array<Amount,7> changes{};
   double electric=0;uint64_t cov=0;
   for(unsigned l=0;l<changes.size();++l){
    const auto& a=previous[l];const auto& b=current[l];
    delta({a.electric,a.thermal,a.coverage,true},{b.electric,b.thermal,b.coverage,true},dt,changes[l]);
    if(l<mode_count){electric+=changes[l].electric;cov+=changes[l].coverage;}
   }
   // One source interval, never bill paired cooling twice.
   if(cov&&cov<=dt+250u){
    if(changes[cooling_pair_lane].coverage>changes[2].coverage||changes[cooling_pair_lane].electric>changes[2].electric+1e-8)changes[cooling_pair_lane]={};
    if(same){
     for(auto& p:total)for(unsigned l=0;l<changes.size();++l){
      const auto& a=changes[l];if(a.coverage&&add(p[l],a.electric,a.thermal,a.coverage,false,366ULL*86400000ULL))dirty=true;
     }
    }
    const bool priced=price.valid&&previous_tariff.valid&&price.revision==previous_tariff.revision&&
      price.value==previous_tariff.value&&dt<=previous_tariff.remaining&&std::isfinite(price.value)&&std::abs(price.value)<=10.f;
    if(priced){
     const double cost=electric*price.value;
     if(add(lifetime_cost,cost,electric,cov,true,1000ULL*366*86400000ULL))dirty=true;
     if(same)for(auto& p:total)if(add(p[mode_cost_lane],cost,electric,cov,true,366ULL*86400000ULL))dirty=true;
    }
   }
  }
  previous=current;previous_valid=qualified;previous_ms=now;previous_day=d;previous_utc=utc;previous_tariff=price;endpoint=wall;
  if(uint32_t(now-last_checkpoint)>=checkpoint_ms)checkpoint(now);
 }
 float value(unsigned p,unsigned l,unsigned field=0)const{
  if(!initialized||invalid_record||p>periods||l>=mode_period_lanes)return NAN;
  if(p==periods&&l!=mode_cost_lane)return NAN;
  if(p<periods&&!clock_ready)return NAN;
  const auto& a=p==periods?lifetime_cost:total[p][l];
  if(field==4&&l==mode_cost_lane&&p<periods){
   uint64_t observed=0;for(unsigned i=0;i<mode_count;++i)observed+=total[p][i].coverage;
   return observed?float(100.0*double(a.coverage)/double(observed)):NAN;
  }
  if(!a.coverage)return NAN;
  if(field==0)return float(a.electric);
  if(field==1)return float(a.thermal);
  if(field==2)return float(double(a.coverage)/3600000.0);
  if(field==3&&l==cooling_pair_lane&&a.electric>0)return float(a.thermal/a.electric);
  return NAN;
 }
};
inline ModePeriods& mode_periods(){static ModePeriods p;return p;}

inline Lifetime& lifetime(){static Lifetime l;return l;}
inline Ledger& ledger(){static Ledger l;return l;}
// ESPHome wall-clock object is supplied by the existing HA time source.
template<class Wall> inline void observe(Record& storage,uint32_t now,const Wall& wall,const Samples& s){auto& l=ledger();const auto& e=universal::energy();uint32_t day=wall.is_valid()&&wall.year>=2000&&wall.year<=2099?uint32_t(wall.year)*10000u+uint32_t(wall.month)*100u+uint32_t(wall.day_of_month):0u;l.tick(storage,now,wall.is_valid()?int64_t(wall.timestamp):0,day,s,l.tariff(e,now));}
template<class Wall> inline void observe(Record& storage,LifetimeRecord& life,uint32_t now,const Wall& wall,const Samples& s){lifetime().tick(life,now,s);observe(storage,now,wall,s);}
template<class Wall> inline void observe_mode_periods(ModePeriodRecord& storage,uint32_t now,const Wall& wall,bool qualified){
 const auto& modes=mode_lifetime();
 const bool valid=wall.is_valid()&&wall.year>=2000&&wall.year<=2099;
 const uint32_t d=valid?uint32_t(wall.year)*10000u+uint32_t(wall.month)*100u+uint32_t(wall.day_of_month):0u;
 mode_periods().tick(storage,now,valid?int64_t(wall.timestamp):0,d,modes.total,qualified&&modes.initialized&&!modes.invalid_record,ledger().tariff(universal::energy(),now));
}
inline void checkpoint_on_shutdown(Record& storage,LifetimeRecord& life,uint32_t now){ledger().checkpoint(storage,now);lifetime().checkpoint(life,now);mode_lifetime().checkpoint(now);mode_periods().checkpoint(now);}
} // namespace thermia_clean::energy_periods

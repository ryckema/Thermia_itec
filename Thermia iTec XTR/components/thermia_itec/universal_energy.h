#pragma once
#include "energy_calibration.h"
namespace thermia_clean::universal {
// External measurement only. Independent of controller/model identity and TX.
// One paired source supplies both W values, on the same measurement boundary.
// Heating is the existing legacy API lane; DHW, cooling and defrost are separate.
struct MeteredHeat {
 energy_review::Pair pair; // retained heating lane and original public helper API
 std::array<energy_review::Pair,3> other{};
 float electrical=NAN,thermal=NAN;
 uint32_t stamp=0,ttl=0;
 unsigned mode=0;
 bool valid=false;
 energy_review::Pair& lane(unsigned m){return m==1?pair:other[m-2];}
 const energy_review::Pair& lane(unsigned m)const{return m==1?pair:other[m-2];}
 bool fresh(uint32_t now) const {return valid&&uint32_t(now-stamp)<ttl;}
 void disconnect(){pair.disconnect();for(auto& p:other)p.disconnect();}
 void accept_mode(uint32_t now,float e,float h,bool ok,int age_seconds,unsigned m){
  const bool good=ok&&m>=1&&m<=4&&age_seconds>=0&&age_seconds<10&&energy_review::nonnegative(e)&&energy_review::nonnegative(h);
  // Expiry between callbacks or source mode changes cannot bridge an interval.
  if(!good||!fresh(now)||mode!=m)disconnect();
  // A delayed sample predating the last integrated endpoint is not a new endpoint.
  if(good&&lane(m).pending&&uint32_t(now-lane(m).last)<uint32_t(age_seconds)*1000u)disconnect();
  valid=good;mode=good?m:0;stamp=now;ttl=good?10000u-1000u*uint32_t(age_seconds):0u;electrical=e;thermal=h;
 }
 void accept(uint32_t now,float e,float h,bool ok,int age_seconds){accept_mode(now,e,h,ok,age_seconds,1);}
 void tick(uint32_t now){if(!fresh(now)){valid=false;disconnect();return;}lane(mode).update(now,electrical,thermal,true,ttl-uint32_t(now-stamp),3600000000.0);}
 float ratio(unsigned m)const{if(m<1||m>3)return NAN;const auto& p=lane(m);return p.coverage_ms&&p.measured>0?float(p.estimated/p.measured):NAN;}
 float cop()const{return ratio(1);}
 float electrical_at(uint32_t now)const{return fresh(now)?electrical:NAN;}
 float thermal_at(uint32_t now)const{return fresh(now)?thermal:NAN;}
};
// Independent external meter lanes. RC14's API shape is retained, but this
// model-neutral observer uses strict 10s input lifetime for all samples.
struct MeterSample {
 float value=NAN;uint32_t stamp=0,ttl=0;bool valid=false;
 bool fresh(uint32_t now)const{return valid&&uint32_t(now-stamp)<ttl;}
 float at(uint32_t now)const{return fresh(now)?value:NAN;}
 bool accept(uint32_t now,float v,bool ok,int age_seconds,float limit){
  valid=ok&&age_seconds>=0&&age_seconds<10&&energy_review::nonnegative(v)&&v<=limit;
  value=valid?v:NAN;stamp=now;ttl=valid?10000u-uint32_t(age_seconds)*1000u:0u;return valid;
 }
 void expire(uint32_t now){if(!fresh(now))valid=false;}
};
struct UniversalEnergy {
 MeteredHeat paired;
 MeterSample electric,flow;
 energy_review::Pair electrical_total; // measured lane only; second endpoint is identical
 energy_review::Price price;
 void accept_electrical(uint32_t now,float w,bool ok,int age){
  const bool previous=electric.fresh(now);
  if(!electric.accept(now,w,ok,age,50000.f)||!previous||
     (electrical_total.pending&&uint32_t(now-electrical_total.last)<uint32_t(age)*1000u))electrical_total.disconnect();
 }
 void accept_flow(uint32_t now,float lmin,bool ok,int age){flow.accept(now,lmin,ok,age,200.f);}
 void tick(uint32_t now){
  paired.tick(now);electric.expire(now);flow.expire(now);
  if(electric.valid)electrical_total.update(now,electric.value,electric.value,true,electric.ttl-uint32_t(now-electric.stamp),3600000000.0);
  else electrical_total.disconnect();
  if(!price.fresh(now))price.valid=false;
 }
 float cost_rate(uint32_t now)const{return price.rate(now,electric.at(now));}
};
inline UniversalEnergy& energy(){static UniversalEnergy value;return value;}
inline MeteredHeat& metered_heat(){return energy().paired;}
} // namespace thermia_clean::universal

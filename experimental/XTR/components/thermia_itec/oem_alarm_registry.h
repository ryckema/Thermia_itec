#pragma once
#include <array>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <string>
namespace thermia_clean::universal {
// Original CM930 Connect 2.1.105 alarm formulas: legacy iTec (1),
// modern iTec (2), ATEC legacy and modern (4). This is presentation only.
// Neither decoded status nor missing conditions grant any TX/write authority.
struct OemAlarmView {
 struct Rule { unsigned family; uint16_t reg; unsigned bit; uint16_t inhibit; unsigned inhibit_bit; uint16_t gate; const char* label; };
 inline static constexpr Rule rules[] = {
  {3,2143,2,0,0,0,"Auxiliary heater fault"},
  {3,2143,10,2143,9,0,"Condenser pump fault"},
  {3,2143,11,0,0,0,"System circulation pump fault"},
  {3,2143,12,2144,4,0,"Circulation pump fault"},
  {3,2143,13,0,0,0,"Outdoor temperature sensor fault"},
  {3,2143,14,0,0,0,"Tank sensor fault"},
  {3,2143,15,0,0,0,"Supply temperature sensor fault"},
  {3,2144,0,0,0,0,"System supply sensor fault"},
  {3,2144,1,0,0,0,"Return temperature sensor fault"},
  {2,2144,2,0,0,0,"Four-way valve fault"},
  {3,2144,3,0,0,0,"Buffer tank sensor fault"},
  {3,2144,5,0,0,0,"Hot water sensor fault"},
  {3,2144,6,0,0,0,"Hot water top sensor fault"},
  {2,2144,9,0,0,1353,"Condenser inlet sensor fault (split)"},
  {2,2144,10,0,0,1353,"Condenser outlet sensor fault (split)"},
  {2,2144,11,0,0,1353,"Refrigerant 1 sensor fault (split)"},
  {3,2144,13,0,0,0,"Outdoor compressor fault"},
  {3,2144,14,0,0,0,"Outdoor unit fault"},
  {3,2144,15,0,0,0,"Outdoor communication kit fault"},
  {3,2145,1,0,0,0,"Room sensor fault"},
  {2,2145,2,0,0,0,"Unsupported HUB card version"},
  {3,2145,3,0,0,0,"Distribution circuit 1 sensor fault"},
  {3,2145,4,0,0,1333,"Distribution circuit 2 sensor fault"},
  {3,2145,5,0,0,1331,"Pool sensor fault"},
  {2,2145,7,0,0,2151,"Unsupported outdoor unit"},
  {3,2145,8,0,0,0,"Indoor HUB communication fault"},
  {3,2145,9,0,0,0,"Communication kit fault"},
  {3,2145,10,0,0,0,"Expansion card communication fault"},
  {3,2145,11,0,0,0,"Internet gateway communication fault"},
  {3,2095,10,0,0,0,"Outdoor compressor down"},
  {4,2143,0,0,0,0,"Compressor motor protection"},
  {4,2143,1,0,0,0,"Fan motor protection"},
  {4,2143,2,0,0,0,"Auxiliary heater fault"},
  {4,2143,3,0,0,0,"Heat or pressure fault"},
  {4,2143,4,0,0,0,"Low pressure fault"},
  {4,2143,5,0,0,0,"Pressure transducer fault"},
  {4,2143,6,0,0,0,"High pressure fault"},
  {4,2143,7,0,0,0,"Flow switch fault"},
  {4,2143,8,0,0,0,"Electronics overtemperature"},
  {4,2143,10,0,0,0,"Condenser circulation pump fault"},
  {4,2143,11,0,0,0,"System circulation pump fault"},
  {4,2143,12,0,0,0,"Brine pump fault"},
  {4,2143,13,0,0,0,"Outdoor temperature sensor fault"},
  {4,2143,14,0,0,0,"Defrost sensor fault"},
  {4,2143,15,0,0,0,"Supply temperature sensor fault"},
  {4,2144,0,0,0,0,"System supply temperature sensor fault"},
  {4,2144,1,0,0,0,"Return temperature sensor fault"},
  {4,2144,2,0,0,0,"High return temperature"},
  {4,2144,3,0,0,0,"Buffer tank sensor fault"},
  {4,2144,4,0,0,0,"HGW sensor fault"},
  {4,2144,5,0,0,0,"Hot water sensor fault"},
  {4,2144,6,0,0,0,"Hot water top sensor fault"},
  {4,2144,8,0,0,0,"Brine inlet sensor fault"},
  {4,2144,9,0,0,0,"Brine outlet sensor fault"},
  {4,2144,10,0,0,0,"Refrigerant 1 sensor fault"},
  {4,2144,11,0,0,0,"Refrigerant 2 sensor fault"},
  {4,2144,12,0,0,0,"Low return temperature 1"},
  {4,2144,13,0,0,0,"Low return temperature 2"},
  {4,2144,14,0,0,0,"Low evaporation temperature 1"},
  {4,2144,15,0,0,0,"Low evaporation temperature 2"},
  {4,2145,0,0,0,0,"Suction temperature sensor fault"},
  {4,2145,1,0,0,0,"Room sensor fault"},
  {4,2145,2,0,0,0,"Discharge pipe sensor fault"},
  {4,2145,3,0,0,0,"Distribution circuit 1 sensor fault"},
  {4,2145,4,0,0,1333,"Distribution circuit 2 sensor fault"},
  {4,2145,5,0,0,1331,"Pool sensor fault"},
  {4,2145,6,0,0,1090,"Cooling sensor fault"},
  {4,2145,7,0,0,0,"Heat pump card communication fault"},
  {4,2145,8,0,0,0,"HUB card communication fault"},
  {4,2145,9,0,0,0,"EXV card communication fault"},
  {4,2145,10,0,0,0,"Expansion card communication fault"},
  {4,2145,11,0,0,0,"Online gateway communication fault"},
  {4,2146,0,0,0,0,"Compressor motor protection (slave)"},
  {4,2146,1,0,0,0,"Fan motor protection (slave)"},
  {4,2146,2,0,0,0,"Auxiliary heater fault (slave)"},
  {4,2146,3,0,0,0,"Heat or pressure fault (slave)"},
  {4,2146,4,0,0,0,"Low pressure fault (slave)"},
  {4,2146,5,0,0,0,"Pressure transducer fault (slave)"},
  {4,2146,6,0,0,0,"High pressure fault (slave)"},
  {4,2146,7,0,0,0,"Flow switch fault (slave)"},
  {4,2146,8,0,0,0,"Electronics overtemperature (slave)"},
  {4,2146,9,0,0,0,"Condenser circulation pump fault (slave)"},
  {4,2146,10,0,0,0,"Brine pump fault (slave)"},
  {4,2146,11,0,0,0,"Defrost sensor fault (slave)"},
  {4,2146,12,0,0,0,"Supply temperature sensor fault (slave)"},
  {4,2146,13,0,0,0,"Return temperature sensor fault (slave)"},
  {4,2147,0,0,0,0,"High return temperature (slave)"},
  {4,2147,1,0,0,0,"HGW sensor fault (slave)"},
  {4,2147,2,0,0,0,"Brine inlet sensor fault (slave)"},
  {4,2147,3,0,0,0,"Brine outlet sensor fault (slave)"},
  {4,2147,4,0,0,0,"Refrigerant 1 sensor fault (slave)"},
  {4,2147,5,0,0,0,"Refrigerant 2 sensor fault (slave)"},
  {4,2147,6,0,0,0,"Low return temperature 1 (slave)"},
  {4,2147,7,0,0,0,"Low return temperature 2 (slave)"},
  {4,2147,8,0,0,0,"Low evaporation temperature 1 (slave)"},
  {4,2147,9,0,0,0,"Low evaporation temperature 2 (slave)"},
  {4,2147,10,0,0,0,"Suction temperature sensor fault (slave)"},
  {4,2147,11,0,0,0,"Discharge pipe sensor fault (slave)"},
  {4,2147,12,0,0,0,"Heat pump card communication fault (slave)"},
  {4,2147,13,0,0,0,"HUB card communication fault (slave)"},
  {4,2147,14,0,0,0,"EXV card communication fault (slave)"},
 };
 struct Result {
  bool qualified=false,incomplete=true;
  unsigned confirmed=0,unmapped=0,conditional=0,excluded=0,shown=0;
  std::string descriptions;
  bool complete()const{return qualified&&!incomplete;}
  float count()const{return complete()?float(confirmed):NAN;}
  float active()const{return confirmed?1.f:complete()?0.f:NAN;}
  std::string summary()const{
   if(!qualified)return "Unavailable / exact controller identity required";
   std::string out=descriptions;
   if(out.empty())out=incomplete?"Alarm status incomplete":"No active mapped OEM alarms";
   char tail[100];
   if(confirmed>shown){std::snprintf(tail,sizeof(tail)," (+%u more)",confirmed-shown);out+=tail;}
   if(incomplete){std::snprintf(tail,sizeof(tail),"; partial (unknown bits %u, conditions %u)",unmapped,conditional);out+=tail;}
   if(excluded){std::snprintf(tail,sizeof(tail),"; %u inapplicable flags",excluded);out+=tail;}
   return out;
  }
 };
 static constexpr unsigned family(uint16_t v){
  if(v>=111u&&v<=210u)return 1u;
  if(v>=230u&&v<=243u)return 2u;
  if((v>=220u&&v<=221u)||(v>=300u&&v<=311u))return 4u;
  return 0u;
 }
 static constexpr unsigned count_rules(unsigned f){
  unsigned n=0;for(const auto& r:rules)if(r.family&f)++n;return n;
 }
 // Only current coherent controller observations. A missing page or
 // sentinel never becomes clear. Independent ODU fault still survives.
 template<class Condition>
 static Result evaluate(unsigned f,uint16_t version,const uint16_t* flags,const uint16_t* odu,Condition condition){
  Result out;if(f!=1u&&f!=2u&&f!=4u)return out;
  out.qualified=true;out.incomplete=false;
  if(flags)for(unsigned i=0;i<5u;++i)if(flags[i]==0xffffu){flags=nullptr;break;}
  if(odu&&*odu==0xffffu)odu=nullptr;
  if(!flags||(f!=4u&&!odu))out.incomplete=true;
  uint16_t mapped[5]={};
  for(const auto& r:rules){
   if(!(r.family&f))continue;
   const bool outdoor=r.reg==2095u;
   if(!outdoor){
    mapped[r.reg-2143u]|=uint16_t(1u<<r.bit);
    if(r.inhibit)mapped[r.inhibit-2143u]|=uint16_t(1u<<r.inhibit_bit);
   }
   if(outdoor?!odu:!flags)continue;
   const uint16_t word=outdoor?*odu:flags[r.reg-2143u];
   if(!(word&(1u<<r.bit)))continue;
   if(r.inhibit&&(flags[r.inhibit-2143u]&(1u<<r.inhibit_bit)))continue;
   if(r.gate){
    const int enabled=r.gate==2151u?int(version>=240u):condition(r.gate);
    if(enabled<0){++out.conditional;out.incomplete=true;continue;}
    // An asserted but inapplicable flag is not an OEM active alarm.
    // Keep aggregate clear/unknown conservative, as in the XTR reference.
    if(!enabled){++out.excluded;out.incomplete=true;continue;}
   }
   ++out.confirmed;
   const std::string part=(out.descriptions.empty()?"":"; ")+std::string(r.label);
   if(out.descriptions.size()+part.size()<=125u&&out.shown+1u==out.confirmed){
    out.descriptions+=part;++out.shown;
   }
  }
  if(flags)for(unsigned i=0;i<5u;++i){
   uint16_t unknown=flags[i]&uint16_t(~mapped[i]);
   for(;unknown;unknown=uint16_t(unknown&(unknown-1u)))++out.unmapped;
  }
  if(out.unmapped)out.incomplete=true;
  return out;
 }
 template<class Cache>
 static const uint16_t* page(const Cache& cache,uint16_t start,unsigned count,uint32_t now,uint32_t ttl){
  const uint32_t stamp=cache.stamp_at(start);
  if(!stamp||uint32_t(now-stamp)>=ttl)return nullptr;
  bool shape=false;
  for(const auto& s:cache.shapes)if(s.start==start&&s.count==count&&s.stamp==stamp){shape=true;break;}
  if(!shape)return nullptr;
  for(unsigned i=0;i<count;++i)if(cache.stamp_at(uint16_t(start+i))!=stamp)return nullptr;
  return cache.page_words(start,count);
 }
 template<class Registry,class Cache,class Words,class Stamps>
 static Result read(const Cache& cache,const Words& w,const Stamps& s,uint32_t now,uint32_t bus,bool controller_fresh){
  if(!controller_fresh||!Registry::bus_fresh(bus,now)||!Registry::recent(s[0],now,300000u)||!Registry::exact(w[0]))return {};
  const auto* p=Registry::profile_for(w[0]);if(!p)return {};
  const unsigned i=p->product_register==1337u?1u:2u;
  if(!Registry::recent(s[i],now,3600000u)||!Registry::model_for(Registry::map_for(w[0]),w[i]))return {};
  const auto* flags=page(cache,2143u,5u,now,300000u);
  const auto* outdoor=page(cache,2080u,18u,now,300000u);
  auto condition=[&](uint16_t reg)->int{
   const uint16_t* a=nullptr;unsigned offset=0;
   switch(reg){
    case 1331u:case 1333u:a=page(cache,1330u,18u,now,3600000u);offset=reg-1330u;break;
    case 1353u:a=page(cache,1350u,20u,now,3600000u);offset=3u;break;
    case 1090u:a=page(cache,1090u,13u,now,3600000u);break;
    default:return -1;
   }
   if(!a||a[offset]>=32768u)return -1;
   return a[offset]>0u?1:0;
  };
  return evaluate(family(w[0]),w[0],flags,outdoor?outdoor+15u:nullptr,condition);
 }
};
static_assert(OemAlarmView::count_rules(1u)==24u);
static_assert(OemAlarmView::count_rules(2u)==30u);
static_assert(OemAlarmView::count_rules(4u)==71u);
} // namespace thermia_clean::universal

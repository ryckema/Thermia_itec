#pragma once
// Universal RC3 passive decoder, MIT notice retained. No native session or write implementation.
#include "model_identity.h"
#include "model_geometry.h"
#include <array>
#include <cmath>
#include <cstdint>
namespace thermia_clean::universal {
struct cm930_universal : Registry {
 using Words=std::array<uint16_t,3>; using Stamps=std::array<uint32_t,3>;
 static constexpr uint16_t unknown=0xffffu;
 static bool recent(uint32_t s,uint32_t now,uint32_t ttl){return s&&uint32_t(now-s)<ttl;}
 static bool bus_fresh(uint32_t bus,uint32_t now){return recent(bus,now,10001u);}
 static uint16_t be(const uint8_t*p){return Identity::be(p);}
 static bool approval_boundary(const uint8_t*b,size_t n){return Identity::observation_boundary(b,n);}
 static bool eco8_reference(uint16_t v,uint16_t m){return v==230u&&m==4u;}
 static uint16_t resolve(uint16_t raw,uint16_t hint){
  if(profile_for(raw))return raw;
  if(raw<100&&hint>=100&&hint/10==raw&&profile_for(hint)&&exact(hint))return hint;
  return unknown;
 }
static const char* dhw_mode_label(uint16_t v,uint16_t m,unsigned raw){
 const auto*p=profile_for(v);const auto*map=map_for(v);const char*name=model_for(map,m);
 if(!p||p->product_register!=1337u||!map||map->number!=v||!name||std::strstr(name,"NO_OUTDOOR_UNIT")||raw>2u)return "Unavailable";
 if(raw==0u)return "Comfort";
 if(raw==1u)return "Eco";
 if(std::strncmp(name,"iTec E ",7u)==0)return "Super Eco";
 // XT/XTR commissioning manual gives Away; generic OEM profiles call it SUPER ECONOMY.
 if(std::strncmp(name,"iTec XT",7u)==0)return "Away";
 return "Super Eco (OEM label; panel unverified)";
}
};

struct cm930_decode {
using Words=cm930_universal::Words;
using Stamps=cm930_universal::Stamps;
static float missing(){return NAN;}
enum : size_t { N=1240 };
struct Shape {uint16_t start=0,count=0;uint32_t stamp=0;};
struct Cache {
 std::array<uint16_t,N> words{};
 std::array<uint32_t,N> stamps{};
 std::array<Shape,64> shapes{};
 uint32_t rejected=0,overflow=0;
 void clear(){stamps.fill(0);shapes.fill(Shape{});}
 static bool allowed(uint16_t start,uint16_t count){
   const uint32_t end=uint32_t(start)+count;
   return count && count<=123 && ((start>=1000&&end<=1800)||(start>=2000&&end<=2240));
 }
 void observe(const uint8_t* b,size_t n,uint32_t now,bool reset){
   if(reset) clear();
   if(n<9||b[0]!=15||b[1]!=16) return;
   const uint16_t start=cm930_universal::be(b+2),count=cm930_universal::be(b+4);
   if(!allowed(start,count)||b[6]!=2u*count||n!=9u+2u*count){++rejected;return;}
   const uint32_t t=now?now:1u;
   // A shorter revision of the same page must not leave the old trailing words current.
   // Keep an overlapping word only if it was received separately after the old page.
   for(auto &old:shapes)if(old.stamp&&old.start==start&&old.count>count){
     for(unsigned i=count;i<old.count;++i)if(stamps[start-1000+i]==old.stamp)stamps[start-1000+i]=0;
   }
   for(unsigned i=0;i<count;++i){words[start-1000+i]=cm930_universal::be(b+7+2*i);stamps[start-1000+i]=t;}
   for(auto &s:shapes)if(s.start==start&&s.count==count){s.stamp=t;return;}
   for(auto &s:shapes)if(!s.stamp){s={start,count,t};return;}
   ++overflow; // diagnostic only; data remains available
 }
 bool get(uint16_t reg,uint32_t now,uint16_t &out)const{
   if(reg<1000||reg>=2240||!cm930_universal::recent(stamps[reg-1000],now,reg<1800?3600000u:90000u))return false;
   out=words[reg-1000];return true;
 }
 unsigned fresh_words(uint32_t now,bool config)const{
   unsigned n=0;uint16_t v;
   for(uint16_t r=config?1000:2000;r<(config?1800:2240);++r)if(get(r,now,v))++n;
   return n;
 }
 std::string geometry(uint32_t now) const {
   unsigned c=0,r=0;char buf[200];
   for(const auto&s:shapes)if(cm930_universal::recent(s.stamp,now,s.start<1800?3600000u:90000u)){if(s.start<1800)++c;else ++r;}
   std::snprintf(buf,sizeof(buf),"FC16 shapes cfg=%u runtime=%u | 03E8=%u/%u 0410=%u/%u 0492=%u/%u 051E=%u/%u | observed, not sync proof",c,r,
    has(1000,13,now),has(1000,14,now),has(1040,21,now),has(1040,22,now),has(1170,9,now),has(1170,11,now),has(1310,9,now),has(1310,10,now));
   return buf;
 }
 unsigned has(uint16_t a,uint16_t n,uint32_t now)const{
   for(const auto&s:shapes)if(s.start==a&&s.count==n&&cm930_universal::recent(s.stamp,now,a<1800?3600000u:90000u))return 1;
   return 0;
 }
};
// Reset observation data on bus/controller gap or contradictory identity; first acquisition keeps prior same-window pages.
static bool reset_needed(const Words& oldw,const Stamps& olds,const Words& w,const Stamps& s,uint32_t now,uint32_t bus,uint32_t ctrl,const uint8_t*b,size_t n){
 if(cm930_universal::approval_boundary(b,n)||(bus&&uint32_t(now-bus)>=5000u)||(n&&b[0]==2u&&ctrl&&uint32_t(now-ctrl)>=5000u))return true;
 if(olds[0]&&s[0]&&oldw[0]!=w[0])return true;
 if(olds[0]&&s[0]&&oldw[0]==w[0]){
  const auto*p=cm930_universal::profile_for(w[0]);
  if(p){const unsigned i=p->product_register==1337?1u:2u;if(olds[i]&&s[i]&&oldw[i]!=w[i])return true;}
  else for(unsigned i=1;i<3;++i)if(olds[i]&&s[i]&&oldw[i]!=w[i])return true;
 }
 return false;
}
struct Field {uint16_t reg;uint8_t mode;float scale;int8_t bit;uint16_t require_positive;};
struct Descriptor {Field fields[4];float lo,hi;};
enum Key {
  supply,
  return_temp,
  outdoor,
  dhw_top,
  dhw_mid,
  room,
  sys_supply,
  supply_target,
  system_target,
  dhw_weighted,
  curve,
  curve_min,
  curve_max,
  heat_stop,
  room_target,
  dhw_start,
  dhw_stop,
  curve_plus,
  curve_zero,
  curve_minus,
  room_factor,
  dhw_enabled,
  dhw_mode,
  dhw_time,
  legionella_interval,
  legionella_time,
  dhw_influence,
  dhw_eco_influence,
  mode,
  cooling,
  integral,
  pid,
  integral_start,
  heat_time,
  condenser_in,
  condenser_out,
  discharge,
  ambient,
  compressor_top,
  frequency,
  fan,
  valve,
  current,
  evap_pressure,
  suction,
  heat_active,
  dhw_active,
  defrost_building,
  defrost_dhw,
  defrost_odu,
  compressor_hours,
  heating_hours,
  dhw_hours,
  defrost_count,
  atec_heat_hysteresis,
  atec_max_return,
  atec_start_interval,
  atec_outdoor_stop,
  setback,
  eco_heat_start,
  eco_heat_stop,
  eco_defrost_priority,
  cooling_hours,
  aux1_hours,
  aux2_hours,
  aux3_hours,
  external_aux_hours,
  key_count
};
static const auto& descriptors() { static constexpr Descriptor data[] = {
  {{{2000,0,1.00000000f,-1,0},{2000,0,1.00000000f,-1,0},{2000,0,1.00000000f,-1,0},{2000,0,1.00000000f,-1,0}},-80,160}, // supply
  {{{2002,0,1.00000000f,-1,0},{2001,0,1.00000000f,-1,0},{2002,0,1.00000000f,-1,0},{2001,0,1.00000000f,-1,0}},-80,160}, // return_temp
  {{{2010,0,1.00000000f,-1,0},{2023,0,1.00000000f,-1,0},{2010,0,1.00000000f,-1,0},{2023,0,1.00000000f,-1,0}},-80,160}, // outdoor
  {{{2003,0,1.00000000f,-1,0},{2003,0,1.00000000f,-1,0},{2003,0,1.00000000f,-1,0},{2003,0,1.00000000f,-1,0}},-80,160}, // dhw_top
  {{{2004,0,1.00000000f,-1,0},{2004,0,1.00000000f,-1,0},{2004,0,1.00000000f,-1,0},{2004,0,1.00000000f,-1,0}},-80,160}, // dhw_mid
  {{{2060,0,0.10000000f,-1,0},{2060,0,0.10000000f,-1,0},{2060,0,0.10000000f,-1,0},{2060,0,0.10000000f,-1,0}},-80,160}, // room
  {{{2007,0,1.00000000f,-1,0},{2007,0,1.00000000f,-1,0},{2007,0,1.00000000f,-1,0},{2007,0,1.00000000f,-1,0}},-80,160}, // sys_supply
  {{{2121,0,1.00000000f,-1,0},{2121,0,1.00000000f,-1,0},{2121,0,1.00000000f,-1,0},{2121,0,1.00000000f,-1,0}},-80,160}, // supply_target
  {{{2122,0,1.00000000f,-1,0},{2122,0,1.00000000f,-1,0},{2122,0,1.00000000f,-1,0},{2122,0,1.00000000f,-1,0}},-80,160}, // system_target
  {{{2129,0,1.00000000f,-1,0},{2129,0,1.00000000f,-1,0},{2129,0,1.00000000f,-1,0},{2129,0,1.00000000f,-1,0}},-80,160}, // dhw_weighted
  {{{1000,0,1.00000000f,-1,0},{1000,0,1.00000000f,-1,0},{1000,0,1.00000000f,-1,0},{1000,0,1.00000000f,-1,0}},-30,100}, // curve
  {{{1001,0,1.00000000f,-1,0},{1001,0,1.00000000f,-1,0},{1001,0,1.00000000f,-1,0},{1001,0,1.00000000f,-1,0}},-30,100}, // curve_min
  {{{1002,0,1.00000000f,-1,0},{1002,0,1.00000000f,-1,0},{1002,0,1.00000000f,-1,0},{1002,0,1.00000000f,-1,0}},-30,100}, // curve_max
  {{{1006,0,1.00000000f,-1,0},{1006,0,1.00000000f,-1,0},{1006,0,1.00000000f,-1,0},{1006,0,1.00000000f,-1,0}},-30,100}, // heat_stop
  {{{1012,0,1.00000000f,-1,0},{1012,0,1.00000000f,-1,0},{1012,0,1.00000000f,-1,0},{1012,0,1.00000000f,-1,0}},-30,100}, // room_target
  {{{1053,0,1.00000000f,-1,0},{1053,0,1.00000000f,-1,0},{1053,0,1.00000000f,-1,0},{1053,0,1.00000000f,-1,0}},-30,100}, // dhw_start
  {{{1060,0,1.00000000f,-1,0},{1061,0,1.00000000f,-1,0},{1060,0,1.00000000f,-1,0},{1061,0,1.00000000f,-1,0}},-30,100}, // dhw_stop
  {{{1003,0,1.00000000f,-1,0},{1003,0,1.00000000f,-1,0},{1003,0,1.00000000f,-1,0},{1003,0,1.00000000f,-1,0}},-20,20}, // curve_plus
  {{{1004,0,1.00000000f,-1,0},{1004,0,1.00000000f,-1,0},{1004,0,1.00000000f,-1,0},{1004,0,1.00000000f,-1,0}},-20,20}, // curve_zero
  {{{1005,0,1.00000000f,-1,0},{1005,0,1.00000000f,-1,0},{1005,0,1.00000000f,-1,0},{1005,0,1.00000000f,-1,0}},-20,20}, // curve_minus
  {{{1008,0,1.00000000f,-1,0},{1008,0,1.00000000f,-1,0},{1008,0,1.00000000f,-1,0},{1008,0,1.00000000f,-1,0}},-20,20}, // room_factor
  {{{1070,0,1.00000000f,-1,0},{1059,0,1.00000000f,-1,0},{1070,0,1.00000000f,-1,0},{1059,0,1.00000000f,-1,0}},0,1}, // dhw_enabled
  {{{1071,0,1.00000000f,-1,0},{0,0,0,0,0},{1071,0,1.00000000f,-1,0},{0,0,0,0,0}},0,2}, // dhw_mode
  {{{1054,0,1.00000000f,-1,0},{1054,0,1.00000000f,-1,0},{1054,0,1.00000000f,-1,0},{1054,0,1.00000000f,-1,0}},0,240}, // dhw_time
  {{{1055,0,1.00000000f,-1,1110},{1055,0,1.00000000f,-1,1110},{1055,0,1.00000000f,-1,1110},{1055,0,1.00000000f,-1,1110}},0,365}, // legionella_interval
  {{{1056,0,1.00000000f,-1,1110},{1056,0,1.00000000f,-1,1110},{1056,0,1.00000000f,-1,1110},{1056,0,1.00000000f,-1,1110}},0,24}, // legionella_time
  {{{1058,0,5.00000000f,-1,0},{0,0,0,0,0},{1058,0,5.00000000f,-1,0},{0,0,0,0,0}},0,100}, // dhw_influence
  {{{1059,0,5.00000000f,-1,0},{0,0,0,0,0},{1059,0,5.00000000f,-1,0},{0,0,0,0,0}},0,100}, // dhw_eco_influence
  {{{1363,0,1.00000000f,-1,0},{1363,0,1.00000000f,-1,0},{1363,0,1.00000000f,-1,0},{1363,0,1.00000000f,-1,0}},0,4}, // mode
  {{{1090,0,1.00000000f,-1,1352},{1090,0,1.00000000f,-1,1352},{1090,0,1.00000000f,-1,1352},{1090,0,1.00000000f,-1,1352}},0,1}, // cooling
  {{{0,0,0,0,0},{2120,0,1.00000000f,-1,0},{0,0,0,0,0},{2120,0,1.00000000f,-1,0}},-32768,32767}, // integral
  {{{2120,0,-1.00000000f,-1,0},{0,0,0,0,0},{2120,0,-1.00000000f,-1,0},{0,0,0,0,0}},-32768,32768}, // pid
  {{{0,0,0,0,0},{1070,0,-1.00000000f,-1,0},{0,0,0,0,0},{1070,0,-1.00000000f,-1,0}},-32768,0}, // integral_start
  {{{0,0,0,0,0},{1072,0,1.00000000f,-1,0},{0,0,0,0,0},{1072,0,1.00000000f,-1,0}},0,240}, // heat_time
  {{{2080,0,0.10000000f,-1,0},{0,0,0,0,0},{2080,0,0.10000000f,-1,0},{0,0,0,0,0}},-80,160}, // condenser_in
  {{{2081,0,0.10000000f,-1,0},{0,0,0,0,0},{2081,0,0.10000000f,-1,0},{0,0,0,0,0}},-80,160}, // condenser_out
  {{{2083,0,0.10000000f,-1,0},{0,0,0,0,0},{2083,0,0.10000000f,-1,0},{0,0,0,0,0}},-80,160}, // discharge
  {{{2085,0,0.10000000f,-1,0},{2024,0,1.00000000f,-1,0},{2085,0,0.10000000f,-1,0},{2024,0,1.00000000f,-1,0}},-80,160}, // ambient
  {{{2086,0,0.10000000f,-1,0},{0,0,0,0,0},{2086,0,0.10000000f,-1,0},{0,0,0,0,0}},-80,160}, // compressor_top
  {{{2088,0,1.00000000f,-1,0},{0,0,0,0,0},{2088,0,1.00000000f,-1,0},{0,0,0,0,0}},0,300}, // frequency
  {{{2091,0,1.00000000f,-1,0},{0,0,0,0,0},{2091,0,1.00000000f,-1,0},{0,0,0,0,0}},0,5000}, // fan
  {{{2093,0,1.00000000f,-1,0},{0,0,0,0,0},{2093,0,1.00000000f,-1,0},{0,0,0,0,0}},0,10000}, // valve
  {{{2090,3,0.10000000f,-1,0},{0,0,0,0,0},{2090,3,0.10000000f,-1,0},{0,0,0,0,0}},0,200}, // current
  {{{0,0,0,0,0},{2080,0,0.10000000f,-1,0},{0,0,0,0,0},{2080,0,0.10000000f,-1,0}},0,100}, // evap_pressure
  {{{0,0,0,0,0},{2081,0,0.10000000f,-1,0},{0,0,0,0,0},{2081,0,0.10000000f,-1,0}},-80,160}, // suction
  {{{2149,4,1.00000000f,0,0},{0,0,0,0,0},{2149,4,1.00000000f,0,0},{0,0,0,0,0}},0,1}, // heat_active
  {{{2149,4,1.00000000f,1,0},{0,0,0,0,0},{2149,4,1.00000000f,1,0},{0,0,0,0,0}},0,1}, // dhw_active
  {{{2149,4,1.00000000f,4,0},{0,0,0,0,0},{2149,4,1.00000000f,4,0},{0,0,0,0,0}},0,1}, // defrost_building
  {{{2149,4,1.00000000f,5,0},{0,0,0,0,0},{2149,4,1.00000000f,5,0},{0,0,0,0,0}},0,1}, // defrost_dhw
  {{{2095,4,1.00000000f,2,0},{0,0,0,0,0},{2095,4,1.00000000f,2,0},{0,0,0,0,0}},0,1}, // defrost_odu
  {{{2160,1,1.00000000f,-1,0},{2160,1,1.00000000f,-1,0},{2160,1,1.00000000f,-1,0},{2160,1,1.00000000f,-1,0}},0,65535}, // compressor_hours
  {{{2162,1,1.00000000f,-1,0},{2162,1,1.00000000f,-1,0},{2162,1,1.00000000f,-1,0},{2162,1,1.00000000f,-1,0}},0,65535}, // heating_hours
  {{{2166,1,1.00000000f,-1,0},{2166,1,1.00000000f,-1,0},{2166,1,1.00000000f,-1,0},{2166,1,1.00000000f,-1,0}},0,65535}, // dhw_hours
  {{{2171,0,1.00000000f,-1,0},{2171,0,1.00000000f,-1,0},{2171,0,1.00000000f,-1,0},{2171,0,1.00000000f,-1,0}},0,32767}, // defrost_count
  // Atec-only: external 2.2.0 step-and-back, same OEM definitions for 3.x; no new write controls.
  {{{0,0,0,0,0},{1073,0,1.0f,-1,0},{0,0,0,0,0},{1073,0,1.0f,-1,0}},1,15},
  {{{0,0,0,0,0},{1074,0,1.0f,-1,0},{0,0,0,0,0},{1074,0,1.0f,-1,0}},30,70},
  {{{0,0,0,0,0},{1075,0,1.0f,-1,0},{0,0,0,0,0},{1075,0,1.0f,-1,0}},10,30},
  {{{0,0,0,0,0},{1077,0,1.0f,-1,0},{0,0,0,0,0},{1077,0,1.0f,-1,0}},-20,-1},
  {{{1007,0,1.0f,-1,0},{1007,0,1.0f,-1,0},{1007,0,1.0f,-1,0},{1007,0,1.0f,-1,0}},10,30}, // U029 heat_setback_temp
  // U035: Eco8 2.3.0/4 panel-verified read semantics only. Do not apply to Atec/other variants.
  {{{0,0,0,0,0},{0,0,0,0,0},{1073,0,-5.0f,-1,0},{0,0,0,0,0}},-100,-5},
  {{{0,0,0,0,0},{0,0,0,0,0},{1074,0,-5.0f,-1,0},{0,0,0,0,0}},0,100},
  {{{0,0,0,0,0},{0,0,0,0,0},{1151,0,1.0f,-1,0},{0,0,0,0,0}},0,1},
  {{{2163,1,1.0f,-1,0},{2163,1,1.0f,-1,0},{2163,1,1.0f,-1,0},{2163,1,1.0f,-1,0}},0,65535}, // cooling_hours
  {{{2167,1,1.0f,-1,0},{2167,1,1.0f,-1,0},{2167,1,1.0f,-1,0},{2167,1,1.0f,-1,0}},0,65535}, // aux1_hours
  {{{2168,1,1.0f,-1,0},{2168,1,1.0f,-1,0},{2168,1,1.0f,-1,0},{2168,1,1.0f,-1,0}},0,65535}, // aux2_hours
  {{{2169,1,1.0f,-1,0},{2169,1,1.0f,-1,0},{2169,1,1.0f,-1,0},{2169,1,1.0f,-1,0}},0,65535}, // aux3_hours
  {{{2170,1,1.0f,-1,0},{2170,1,1.0f,-1,0},{2170,1,1.0f,-1,0},{2170,1,1.0f,-1,0}},0,65535}, // external_aux_hours
}; static_assert(sizeof(data)/sizeof(Descriptor)==key_count,"key table mismatch"); return data; }

static int index(uint16_t v){const auto*p=cm930_universal::profile_for(v);return p?int(p-cm930_universal::profiles()):-1;}
static uint16_t qualified_version(const Words&w,const Stamps&s,uint32_t now,uint32_t bus,uint16_t hint){
 if(!cm930_universal::bus_fresh(bus,now)||!cm930_universal::recent(s[0],now,300000u))return cm930_universal::unknown;
 const uint16_t v=cm930_universal::resolve(w[0],hint);const auto*p=cm930_universal::profile_for(v);if(!p)return cm930_universal::unknown;
 const unsigned i=p->product_register==1337?1u:2u;
 // A known contradictory product means no semantics; missing product is permitted for version-only mappings.
 if(cm930_universal::recent(s[i],now,3600000u)&&!cm930_universal::model_for(cm930_universal::map_for(v),w[i]))return cm930_universal::unknown;
 return v;
}
static bool in_codes(uint16_t code,const uint16_t* a,size_t n){for(size_t i=0;i<n;++i)if(a[i]==code)return true;return false;}
static float value(Key key,const Cache&c,const Words&w,const Stamps&s,uint32_t now,uint32_t bus,uint16_t hint){
 const auto v=qualified_version(w,s,now,bus,hint);const int i=index(v);
 if(i<0||unsigned(key)>=key_count)return missing();
 if(key>=eco_heat_start&&key<=eco_defrost_priority&&
    (!cm930_universal::recent(s[1],now,3600000u)||!cm930_universal::eco8_reference(v,w[1])))return missing();
 const auto& d=descriptors()[key];const auto& f=d.fields[i];uint16_t raw=0,q=0;
 if(!f.reg||!c.get(f.reg,now,raw))return missing();
 if(f.require_positive&&(!c.get(f.require_positive,now,q)||q==0||q>=32768u))return missing();
 float x=0;
 if(f.mode==1)x=float(raw); // explicitly unsigned OEM counters
 else if(f.mode==2)x=float(raw&255u);
 else if(f.mode==4)x=float((raw>>f.bit)&1u);
 else x=float(raw<32768u?int(raw):int(raw)-65536);
 if(f.mode==3){ // OEM phase-specific correction; require actual model and exact firmware map.
   const auto*m=cm930_universal::map_for(v);if(!cm930_universal::recent(s[1],now,3600000u)||!m||m->number!=v||!cm930_universal::model_for(m,w[1]))return missing();
   constexpr uint16_t legacy1[]={0,1,3},legacy2[]={0,1,2,4,6,8,10},modern[]={0,1,2,3,5,7,9,11,13,15,17,19,21,22,24,26};
   if(w[1]==15&&v<240&&v>=230)return missing(); // no outdoor unit
   if(w[1]==254||(v<200&&w[1]==5)||(v>=200&&v<=210&&w[1]==12))return missing();
   const bool twice=i==0?(v<200?in_codes(w[1],legacy1,3):in_codes(w[1],legacy2,7)):in_codes(w[1],modern,16);
   if(twice)x*=2;
 }
 x*=f.scale;
 return x>=d.lo&&x<=d.hi?x:missing();
}
};
struct cm930_behaviour {
// Descriptive capability data, never grants write authority. Unknown stays unknown.
enum class Calendar {unknown, independent_bitmap, controller_derived};
enum class Clock {unknown, utc_observed, local_reported};
enum class Confirmation {unknown, controller_fc16, panel_observation_required};
struct Behaviour { Calendar calendar; Clock clock; Confirmation confirmation; bool foreign_writes; };
static bool atec(uint16_t v){const auto*p=cm930_universal::profile_for(v);return p&&(p->lo==220||p->lo==300);}
static Behaviour select(uint16_t v,uint16_t m){
 if(v==242&&m==23)return {Calendar::independent_bitmap,Clock::utc_observed,Confirmation::controller_fc16,false};
 // U035: supplied Eco8 source identifies 230 / product 4 (3N). Not a write grant.
 if(cm930_universal::eco8_reference(v,m))return {Calendar::controller_derived,Clock::local_reported,Confirmation::controller_fc16,false};
 if(atec(v))return {Calendar::unknown,Clock::unknown,Confirmation::panel_observation_required,false};
 return {Calendar::unknown,Clock::unknown,Confirmation::unknown,false};
}
static const char* describe(uint16_t v,uint16_t m){const auto b=select(v,m);
 if(v==242&&m==23)return "XTR reference / independent bitmap / UTC observed / controller FC16";
 if(b.calendar==Calendar::controller_derived)return "Eco8 3N external reference / derived bitmap / local clock reported / FC16";
 if(atec(v))return "ATEC / calendar and clock unknown / panel confirmation required / no routine writes";
 return "Behaviour unqualified / NO WRITES";
}
};
} // namespace

#pragma once
// Original Universal RC3 typed core, moved out of the YAML RX lambda.
// MIT notice retained. Private migration only. No private approval provider.
#include "model_registry.h"
#include "model_build.h"
#include "model_geometry.h"
#include "read_lifecycle.h"
#include "read_transaction.h"
#include "native_build_policy.h"
#include <array>
#include <algorithm>
#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstring>
#include <cmath>
#include <string>
#include <vector>
#include "universal_user_controls.h"
namespace thermia_clean::universal_rc3 {
// The RC3 reference enabled this bounded INFO continuation; the XTR production
// policy keeps its own historical experiment disabled. No new authority.
inline constexpr bool rc3_info_continuation = true;
struct cm930_universal : ::thermia_clean::universal::Registry {
enum : uint16_t { unknown=0xffffu };
using Words=std::array<uint16_t,3>; // firmware, iTec code, Atec code
using Stamps=std::array<uint32_t,3>;
// U035: descriptive identity only; no permission or transport change.
static bool eco8_reference(uint16_t v,uint16_t m){return v==230u&&m==4u;}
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
static void clear(Words &w,Stamps &s) {w.fill(unknown);s.fill(0);}
static uint16_t be(const uint8_t *p) {return uint16_t((uint16_t(p[0])<<8)|p[1]);}
// New controller approval offer marks an observation boundary, not permission to transmit.
static bool approval_boundary(const uint8_t *b,size_t n) {
 return n==29u && b[0]==15u && b[1]==23u && be(b+2)==0x0730u && be(b+4)==8u &&
        be(b+6)==0x071cu && be(b+8)==8u && b[10]==16u;
}
// Called ONLY after the existing CRC-valid RX path. Acks and malformed geometry ignored.
// Accept page containing both product registers; legacy and newer captures may use other counts.
static void observe(Words &w,Stamps &s,const uint8_t *b,size_t n,uint32_t now,uint32_t last_bus,uint32_t last_controller) {
 if(approval_boundary(b,n) || (last_bus && uint32_t(now-last_bus)>=5000u) ||
    (n && b[0]==2u && last_controller && uint32_t(now-last_controller)>=5000u)) clear(w,s);
 if(n<9u || b[0]!=15u || b[1]!=16u) return;
 const uint16_t start=be(b+2),count=be(b+4);
 if(!count || count>123u || uint32_t(start)+count>65536u || b[6]!=2u*count || n!=9u+2u*count) return;
 const uint16_t targets[]={2151,1337,1340};
 Words next=w; Stamps next_s=s;
 bool change=false; bool seen[3]={};
 for(size_t i=0;i<3;++i) if(targets[i]>=start && uint32_t(targets[i])<uint32_t(start)+count) {
   const uint16_t x=be(b+7u+2u*(targets[i]-start));
   if(i==0 && s[i] && w[i]!=x) change=true;
   next[i]=x; next_s[i]=now?now:1u; seen[i]=true;
 }
 if(change) clear(w,s); // firmware drift invalidates both previously observed product fields
 for(size_t i=0;i<3;++i) if(seen[i]) {w[i]=next[i];s[i]=next_s[i];}
}
static bool recent(uint32_t s,uint32_t now,uint32_t ttl) {return s && uint32_t(now-s)<ttl;}
static bool bus_fresh(uint32_t bus,uint32_t now) {return recent(bus,now,10001u);}
// Old display version 22 is ambiguous (historical capture and external Atec 2.2.0).
// Optional explicit panel hint only for two-digit raw values; never grants native access.
static uint16_t resolve(uint16_t raw,uint16_t hint) {
 if(profile_for(raw)) return raw;
 if(raw<100 && hint>=100 && hint/10==raw && profile_for(hint) && map_for(hint) && map_for(hint)->number==hint) return hint;
 return unknown;
}
 static bool observed_no_outdoor(const Words&w,const Stamps&s,uint32_t now,uint32_t bus){
  if(!bus_fresh(bus,now)||!recent(s[0],now,300000u)||!exact(w[0]))return false;
  const auto*p=profile_for(w[0]);
  const unsigned i=p->product_register==1337u?1u:2u;
  if(!recent(s[i],now,3600000u))return false;
  const char*name=model_for(map_for(w[0]),w[i]);
  return name&&std::strcmp(name,"iTec NO_OUTDOOR_UNIT")==0;
 }
static std::string describe(const Words &w,const Stamps &s,uint32_t now,uint32_t bus,uint16_t hint) {
 if(!bus_fresh(bus,now)) return "UNAVAILABLE / bus stale";
 if(!recent(s[0],now,300000u)) return "UNAVAILABLE / firmware not observed or stale";
 const uint16_t v=resolve(w[0],hint); char text[200];
 const auto *p=profile_for(v);
 if(!p) {std::snprintf(text,sizeof(text),"UNKNOWN / raw firmware %u / %s",unsigned(w[0]),w[0]==22?"ambiguous legacy encoding; check display":"no OEM profile");return text;}
 const unsigned i=p->product_register==1337?1u:2u;
 const auto *m=map_for(v); const bool model_fresh=recent(s[i],now,3600000u);
 const char *name=model_fresh?model_for(m,w[i]):nullptr;
 const char *basis=(v!=w[0])?"PANEL HINT":(m && m->number!=v)?"OEM FALLBACK":"OBSERVED";
 if(name) std::snprintf(text,sizeof(text),"%s / %u.%u.%u / %s / %s",p->name,unsigned(v/100),unsigned(v/10%10),unsigned(v%10),name,basis);
 else if(model_fresh) std::snprintf(text,sizeof(text),"%s / %u.%u.%u / unknown model %u / %s",p->name,unsigned(v/100),unsigned(v/10%10),unsigned(v%10),unsigned(w[i]),basis);
 else std::snprintf(text,sizeof(text),"%s / %u.%u.%u / model awaiting page / %s",p->name,unsigned(v/100),unsigned(v/10%10),unsigned(v%10),basis);
 return text;
}
// Discovery build never transmits. XTR build is explicitly intended only for the existing verified installation.
// Do not introduce identity dependency before startup: the controller can withhold identity until native initialization.
// In XTR mode an observed contradictory full version or matching-version wrong product latches a stop.
static bool contradicts_xtr(const Words &w,const Stamps &s) {
 return s[0] && ((w[0]==22u || (w[0]>=100u && w[0]!=242u)) || (w[0]==242u && s[1] && w[1]!=23u));
}
};

struct cm930_decode {
using Words=cm930_universal::Words;
using Stamps=cm930_universal::Stamps;
static float missing(){return NAN;}
enum : size_t { N=::thermia_clean::universal::ObservedRegisterCache::logical_words };
using Shape=::thermia_clean::universal::ObservedCacheShape;
using Cache=::thermia_clean::universal::ObservedRegisterCache;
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
  atec_evap_temp,
  atec_exv_steps,
  itec_buffer_temp,
  itec_distribution1_temp,
  itec_eq_tank_temp,
  itec_pool_temp,
  itec_distribution2_temp,
  cooling_hours,
  aux1_hours,
  aux2_hours,
  aux3_hours,
  external_aux_hours,
  dhw_topup_active,
  pool_heat_active,
  outdoor_stop_active,
  cooling_active,
  concrete_drying_active,
  heating_queued,
  dhw_queued,
  pool_queued,
  cooling_queued,
  concrete_drying_queued,
  aux_stage1_output,
  aux_stage2_output,
  aux_stage3_output,
  aux_external_output,
  aux_potential_free_output,
  cooling_measured,
  current_limiter_measured,
  atec_ref_superheat,
  atec_superheat,
  itec_odu_setpoint,
  itec_odu_limit_ratio,
  install_pool,
  install_distribution1,
  install_distribution2,
  install_buffer,
  install_current_limiter,
  install_cooling_code,
  install_eq,
  install_atec_flow,
  install_atec_master_slave,
  install_itec_split,
  install_zoning,
  install_energy_performance,
  svc_aux_max_step,
  svc_aux_max_with_compressor,
  svc_aux_max_current,
  svc_atec_aux_hysteresis,
  svc_atec_aux_dhw_stop,
  svc_atec_aux_start_delay,
  svc_ext_aux_enabled,
  svc_atec_ext_aux_legionella,
  svc_atec_ext_aux_shunt_time,
  svc_itec_ext_aux_pid_limit,
  svc_itec_ext_aux_offset,
  svc_atec_aux_integral_start,
  svc_atec_ext_aux_integral_start,
  svc_xtr_heat_start,
  svc_xtr_heat_stop,
  svc_xtr_startup_time,
  svc_xtr_heating_time,
  svc_xtr_optimum_start,
  svc_xtr_optimum_idle,
  svc_xtr_optimum_heat_max,
  svc_xtr_optimum_heat_min,
  svc_xtr_optimum_dhw_min,
  svc_xtr_optimum_cool_min,
  svc_xtr_optimum_dhw_charge_max,
  svc_xtr_optimum_dhw_charge_min,
  atec_buffer_temp,
  atec_distribution1_temp,
  atec_pool_temp,
  atec_distribution2_temp,
  hydraulic_distribution1_target,
  hydraulic_distribution2_target,
  hydraulic_distribution1_constant,
  hydraulic_distribution2_constant,
  hydraulic_pool_start,
  hydraulic_pool_stop,
  hydraulic_buffer_calibration,
  svc_cooling_desired,
  svc_cooling_start_limit,
  svc_cooling_room_sensor,
  svc_atec_defrost_sensor_offset,
  svc_atec_cooling_sensor_offset,
  atec_slave_compressor_hours,
  atec_slave_defrost_count,
  itec_odu_fourway_status,
  itec_odu_flow_detected,
  itec_odu_refrigerant_code,
  itec_odu_split_code,
  install_power_limit_enabled,
  svc_power_limit_kw,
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
  {{{1055,0,1.00000000f,-1,1110},{1055,0,1.00000000f,-1,1110},{1055,0,1.00000000f,-1,1110},{1055,0,1.00000000f,-1,1110}},0,90}, // legionella_interval
  {{{1056,0,1.00000000f,-1,1110},{1056,0,1.00000000f,-1,1110},{1056,0,1.00000000f,-1,1110},{1056,0,1.00000000f,-1,1110}},0,10}, // legionella_time
  {{{1058,0,5.00000000f,-1,0},{0,0,0,0,0},{1058,0,5.00000000f,-1,0},{0,0,0,0,0}},0,100}, // dhw_influence
  {{{1059,0,5.00000000f,-1,0},{0,0,0,0,0},{1059,0,5.00000000f,-1,0},{0,0,0,0,0}},0,30}, // dhw_eco_influence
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
  // ATEC OEM master-unit values; 2085/2088 have different iTec meanings.
  {{{0,0,0,0,0},{2085,0,0.1f,-1,0},{0,0,0,0,0},{2085,0,0.1f,-1,0}},-80,160},
  {{{0,0,0,0,0},{2088,0,1.0f,-1,0},{0,0,0,0,0},{2088,0,1.0f,-1,0}},0,32767},
  {{{2006,0,1.0f,-1,1334},{0,0,0,0,0},{2006,0,1.0f,-1,1334},{0,0,0,0,0}},-80,160}, // itec_buffer_temp
  {{{2008,0,1.0f,-1,0},{0,0,0,0,0},{2008,0,1.0f,-1,0},{0,0,0,0,0}},-80,160}, // itec_distribution1_temp
  {{{2009,0,1.0f,-1,1345},{0,0,0,0,0},{2009,0,1.0f,-1,1345},{0,0,0,0,0}},-80,160}, // itec_eq_tank_temp
  {{{2061,0,1.0f,-1,1331},{0,0,0,0,0},{2061,0,1.0f,-1,1331},{0,0,0,0,0}},-80,160}, // itec_pool_temp
  {{{2063,0,1.0f,-1,0},{0,0,0,0,0},{2063,0,1.0f,-1,0},{0,0,0,0,0}},-80,160}, // itec_distribution2_temp
  {{{2163,1,1.0f,-1,0},{2163,1,1.0f,-1,0},{2163,1,1.0f,-1,0},{2163,1,1.0f,-1,0}},0,65535}, // cooling_hours
  {{{2167,1,1.0f,-1,0},{2167,1,1.0f,-1,0},{2167,1,1.0f,-1,0},{2167,1,1.0f,-1,0}},0,65535}, // aux1_hours
  {{{2168,1,1.0f,-1,0},{2168,1,1.0f,-1,0},{2168,1,1.0f,-1,0},{2168,1,1.0f,-1,0}},0,65535}, // aux2_hours
  {{{2169,1,1.0f,-1,0},{2169,1,1.0f,-1,0},{2169,1,1.0f,-1,0},{2169,1,1.0f,-1,0}},0,65535}, // aux3_hours
  {{{2170,1,1.0f,-1,0},{2170,1,1.0f,-1,0},{2170,1,1.0f,-1,0},{2170,1,1.0f,-1,0}},0,65535}, // external_aux_hours
  {{{2149,4,1.0f,2,0},{0,0,0,0,0},{2149,4,1.0f,2,0},{0,0,0,0,0}},0,1}, // dhw_topup_active
  {{{2149,4,1.0f,3,0},{0,0,0,0,0},{2149,4,1.0f,3,0},{0,0,0,0,0}},0,1}, // pool_heat_active
  {{{2149,4,1.0f,6,0},{0,0,0,0,0},{2149,4,1.0f,6,0},{0,0,0,0,0}},0,1}, // outdoor_stop_active
  {{{2149,4,1.0f,7,0},{0,0,0,0,0},{2149,4,1.0f,7,0},{0,0,0,0,0}},0,1}, // cooling_active
  {{{2149,4,1.0f,9,0},{0,0,0,0,0},{2149,4,1.0f,9,0},{0,0,0,0,0}},0,1}, // concrete_drying_active
  {{{2150,4,1.0f,0,0},{0,0,0,0,0},{2150,4,1.0f,0,0},{0,0,0,0,0}},0,1}, // heating_queued
  {{{2150,4,1.0f,1,0},{0,0,0,0,0},{2150,4,1.0f,1,0},{0,0,0,0,0}},0,1}, // dhw_queued
  {{{2150,4,1.0f,2,0},{0,0,0,0,0},{2150,4,1.0f,2,0},{0,0,0,0,0}},0,1}, // pool_queued
  {{{2150,4,1.0f,4,0},{0,0,0,0,0},{2150,4,1.0f,4,0},{0,0,0,0,0}},0,1}, // cooling_queued
  {{{2150,4,1.0f,6,0},{0,0,0,0,0},{2150,4,1.0f,6,0},{0,0,0,0,0}},0,1}, // concrete_drying_queued
  {{{2013,4,1.0f,7,0},{0,0,0,0,0},{2013,4,1.0f,7,0},{0,0,0,0,0}},0,1}, // aux_stage1_output
  {{{2014,4,1.0f,4,0},{0,0,0,0,0},{2014,4,1.0f,4,0},{0,0,0,0,0}},0,1}, // aux_stage2_output
  {{{2014,4,1.0f,3,0},{0,0,0,0,0},{2014,4,1.0f,3,0},{0,0,0,0,0}},0,1}, // aux_stage3_output
  {{{2013,4,1.0f,3,0},{0,0,0,0,0},{2013,4,1.0f,3,0},{0,0,0,0,0}},0,1}, // aux_external_output
  {{{2013,4,1.0f,2,0},{0,0,0,0,0},{2013,4,1.0f,2,0},{0,0,0,0,0}},0,1}, // aux_potential_free_output
  {{{2062,0,1.0f,-1,1352},{2062,0,1.0f,-1,1352},{2062,0,1.0f,-1,1352},{2062,0,1.0f,-1,1352}},-80,160}, // cooling_measured
  {{{2068,0,1.0f,-1,1336},{2068,0,1.0f,-1,1338},{2068,0,1.0f,-1,1336},{2068,0,1.0f,-1,1338}},0,32767}, // current_limiter_measured
  {{{0,0,0,0,0},{2086,0,1.0f,-1,0},{0,0,0,0,0},{2086,0,1.0f,-1,0}},-32768,32767}, // atec_ref_superheat
  {{{0,0,0,0,0},{2087,0,0.1f,-1,0},{0,0,0,0,0},{2087,0,0.1f,-1,0}},-3276.8f,3276.7f}, // atec_superheat
  {{{2087,0,0.1f,-1,0},{0,0,0,0,0},{2087,0,0.1f,-1,0},{0,0,0,0,0}},-80,160}, // itec_odu_setpoint
  {{{2089,1,1.0f,-1,0},{0,0,0,0,0},{2089,1,1.0f,-1,0},{0,0,0,0,0}},0,65535}, // itec_odu_limit_ratio
  {{{1331,1,1.0f,-1,0},{1331,1,1.0f,-1,0},{1331,1,1.0f,-1,0},{1331,1,1.0f,-1,0}},0,1}, // install_pool
  {{{1332,1,1.0f,-1,0},{1332,1,1.0f,-1,0},{1332,1,1.0f,-1,0},{1332,1,1.0f,-1,0}},0,2}, // install_distribution1
  {{{1333,1,1.0f,-1,0},{1333,1,1.0f,-1,0},{1333,1,1.0f,-1,0},{1333,1,1.0f,-1,0}},0,2}, // install_distribution2
  {{{1334,1,1.0f,-1,0},{1334,1,1.0f,-1,0},{1334,1,1.0f,-1,0},{1334,1,1.0f,-1,0}},0,1}, // install_buffer
  {{{1336,1,1.0f,-1,0},{1338,1,1.0f,-1,0},{1336,1,1.0f,-1,0},{1338,1,1.0f,-1,0}},0,1}, // install_current_limiter
  {{{1352,1,1.0f,-1,0},{1352,1,1.0f,-1,0},{1352,1,1.0f,-1,0},{1352,1,1.0f,-1,0}},0,2}, // install_cooling_code
  {{{1345,1,1.0f,-1,0},{0,0,0,0,0},{1345,1,1.0f,-1,0},{0,0,0,0,0}},0,1}, // install_eq
  {{{0,0,0,0,0},{1337,1,1.0f,-1,0},{0,0,0,0,0},{1337,1,1.0f,-1,0}},0,1}, // install_atec_flow
  {{{0,0,0,0,0},{1353,1,1.0f,-1,0},{0,0,0,0,0},{1353,1,1.0f,-1,0}},0,1}, // install_atec_master_slave
  {{{0,0,0,0,0},{0,0,0,0,0},{1353,1,1.0f,-1,0},{0,0,0,0,0}},0,1}, // install_itec_split
  {{{0,0,0,0,0},{0,0,0,0,0},{1346,1,1.0f,-1,0},{0,0,0,0,0}},0,2}, // install_zoning
  {{{0,0,0,0,0},{0,0,0,0,0},{1347,1,1.0f,-1,0},{0,0,0,0,0}},0,1}, // install_energy_performance
  {{{1110,1,1.0f,-1,0},{1110,1,1.0f,-1,0},{1110,1,1.0f,-1,0},{1110,1,1.0f,-1,0}},0,8}, // svc_aux_max_step
  {{{0,0,0,0,0},{0,0,0,0,0},{1084,1,1.0f,-1,0},{0,0,0,0,0}},0,5}, // svc_aux_max_with_compressor
  {{{1112,1,1.0f,-1,1336},{1113,1,1.0f,-1,0},{1112,1,1.0f,-1,1336},{1113,1,1.0f,-1,1338}},16,35}, // svc_aux_max_current
  {{{0,0,0,0,0},{1112,1,1.0f,-1,1338},{0,0,0,0,0},{1112,1,1.0f,-1,0}},5,30}, // svc_atec_aux_hysteresis
  {{{0,0,0,0,0},{1114,1,1.0f,-1,0},{0,0,0,0,0},{1114,1,1.0f,-1,0}},50,65}, // svc_atec_aux_dhw_stop
  {{{0,0,0,0,0},{1115,1,1.0f,-1,0},{0,0,0,0,0},{1115,1,1.0f,-1,0}},0,120}, // svc_atec_aux_start_delay
  {{{1114,1,1.0f,-1,0},{1116,1,1.0f,-1,0},{1114,1,1.0f,-1,0},{1116,1,1.0f,-1,0}},0,1}, // svc_ext_aux_enabled
  {{{0,0,0,0,0},{1120,1,1.0f,-1,0},{0,0,0,0,0},{1120,1,1.0f,-1,0}},0,1}, // svc_atec_ext_aux_legionella
  {{{0,0,0,0,0},{1121,1,1.0f,-1,0},{0,0,0,0,0},{1121,1,1.0f,-1,0}},10,99}, // svc_atec_ext_aux_shunt_time
  {{{1115,1,1.0f,-1,1114},{0,0,0,0,0},{1115,1,1.0f,-1,1114},{0,0,0,0,0}},10,110}, // svc_itec_ext_aux_pid_limit
  {{{1117,0,1.0f,-1,1114},{0,0,0,0,0},{1117,0,1.0f,-1,1114},{0,0,0,0,0}},-5,0}, // svc_itec_ext_aux_offset
  {{{0,0,0,0,0},{1111,1,-10.0f,-1,0},{0,0,0,0,0},{1111,1,-10.0f,-1,0}},-990,0}, // svc_atec_aux_integral_start
  {{{0,0,0,0,0},{1117,1,-10.0f,-1,0},{0,0,0,0,0},{1117,1,-10.0f,-1,0}},-990,0}, // svc_atec_ext_aux_integral_start
  {{{0,0,0,0,0},{0,0,0,0,0},{1073,0,-5.0f,-1,0},{0,0,0,0,0}},-100,-5}, // svc_xtr_heat_start
  {{{0,0,0,0,0},{0,0,0,0,0},{1074,0,-5.0f,-1,0},{0,0,0,0,0}},0,100}, // svc_xtr_heat_stop
  {{{0,0,0,0,0},{0,0,0,0,0},{1075,1,1.0f,-1,0},{0,0,0,0,0}},1,30}, // svc_xtr_startup_time
  {{{0,0,0,0,0},{0,0,0,0,0},{1076,1,1.0f,-1,0},{0,0,0,0,0}},5,40}, // svc_xtr_heating_time
  {{{0,0,0,0,0},{0,0,0,0,0},{1170,1,1.0f,-1,0},{0,0,0,0,0}},30,100}, // svc_xtr_optimum_start
  {{{0,0,0,0,0},{0,0,0,0,0},{1171,1,1.0f,-1,0},{0,0,0,0,0}},30,100}, // svc_xtr_optimum_idle
  {{{0,0,0,0,0},{0,0,0,0,0},{1172,1,1.0f,-1,0},{0,0,0,0,0}},30,100}, // svc_xtr_optimum_heat_max
  {{{0,0,0,0,0},{0,0,0,0,0},{1174,1,1.0f,-1,0},{0,0,0,0,0}},30,100}, // svc_xtr_optimum_heat_min
  {{{0,0,0,0,0},{0,0,0,0,0},{1175,1,1.0f,-1,0},{0,0,0,0,0}},30,100}, // svc_xtr_optimum_dhw_min
  {{{0,0,0,0,0},{0,0,0,0,0},{1176,1,1.0f,-1,0},{0,0,0,0,0}},30,100}, // svc_xtr_optimum_cool_min
  {{{0,0,0,0,0},{0,0,0,0,0},{1178,1,1.0f,-1,0},{0,0,0,0,0}},45,65}, // svc_xtr_optimum_dhw_charge_max
  {{{0,0,0,0,0},{0,0,0,0,0},{1179,1,1.0f,-1,0},{0,0,0,0,0}},30,65}, // svc_xtr_optimum_dhw_charge_min
  {{{0,0,0,0,0},{2006,0,1.0f,-1,1334},{0,0,0,0,0},{2006,0,1.0f,-1,1334}},-80,160}, // atec_buffer_temp
  {{{0,0,0,0,0},{2008,0,1.0f,-1,0},{0,0,0,0,0},{2008,0,1.0f,-1,0}},-80,160}, // atec_distribution1_temp
  {{{0,0,0,0,0},{2061,0,1.0f,-1,1331},{0,0,0,0,0},{2061,0,1.0f,-1,1331}},-80,160}, // atec_pool_temp
  {{{0,0,0,0,0},{2063,0,1.0f,-1,0},{0,0,0,0,0},{2063,0,1.0f,-1,0}},-80,160}, // atec_distribution2_temp
  {{{2123,0,1.0f,-1,0},{2123,0,1.0f,-1,0},{2123,0,1.0f,-1,0},{2123,0,1.0f,-1,0}},-20,90}, // hydraulic_distribution1_target
  {{{2124,0,1.0f,-1,0},{2124,0,1.0f,-1,0},{2124,0,1.0f,-1,0},{2124,0,1.0f,-1,0}},-20,90}, // hydraulic_distribution2_target
  {{{1028,1,1.0f,-1,0},{1028,1,1.0f,-1,0},{1028,1,1.0f,-1,0},{1028,1,1.0f,-1,0}},10,55}, // hydraulic_distribution1_constant
  {{{1048,1,1.0f,-1,0},{1048,1,1.0f,-1,0},{1048,1,1.0f,-1,0},{1048,1,1.0f,-1,0}},10,55}, // hydraulic_distribution2_constant
  {{{1051,1,1.0f,-1,1331},{1051,1,1.0f,-1,1331},{1051,1,1.0f,-1,1331},{1051,1,1.0f,-1,1331}},3,39}, // hydraulic_pool_start
  {{{1052,1,1.0f,-1,1331},{0,0,0,0,0},{1052,1,1.0f,-1,1331},{0,0,0,0,0}},5,40}, // hydraulic_pool_stop
  {{{1141,0,1.0f,-1,1334},{1141,0,1.0f,-1,1334},{1141,0,1.0f,-1,1334},{1141,0,1.0f,-1,1334}},-5,5}, // hydraulic_buffer_calibration
  {{{1091,1,1.0f,-1,1352},{0,0,0,0,0},{1091,1,1.0f,-1,1352},{0,0,0,0,0}},5,40}, // svc_cooling_desired
  {{{1093,1,1.0f,-1,1352},{1093,1,1.0f,-1,1352},{1093,1,1.0f,-1,1352},{1093,1,1.0f,-1,1352}},0,50}, // svc_cooling_start_limit
  {{{1100,1,1.0f,-1,1352},{1100,1,1.0f,-1,1352},{1100,1,1.0f,-1,1352},{1100,1,1.0f,-1,1352}},0,1}, // svc_cooling_room_sensor
  {{{0,0,0,0,0},{1139,0,1.0f,-1,0},{0,0,0,0,0},{1139,0,1.0f,-1,0}},-5,5}, // svc_atec_defrost_sensor_offset
  {{{0,0,0,0,0},{1145,0,1.0f,-1,0},{0,0,0,0,0},{1145,0,1.0f,-1,0}},-5,5}, // svc_atec_cooling_sensor_offset
  {{{0,0,0,0,0},{2161,0,1.0f,-1,1353},{0,0,0,0,0},{2161,0,1.0f,-1,1353}},0,32767}, // atec_slave_compressor_hours
  {{{0,0,0,0,0},{2174,0,1.0f,-1,1353},{0,0,0,0,0},{2174,0,1.0f,-1,1353}},0,32767}, // atec_slave_defrost_count
  {{{2094,4,1.0f,1,0},{0,0,0,0,0},{2094,4,1.0f,1,0},{0,0,0,0,0}},0,1}, // itec_odu_fourway_status
  {{{2094,4,1.0f,3,0},{0,0,0,0,0},{2094,4,1.0f,3,0},{0,0,0,0,0}},0,1}, // itec_odu_flow_detected
  {{{2094,4,1.0f,4,0},{0,0,0,0,0},{2094,4,1.0f,4,0},{0,0,0,0,0}},0,1}, // itec_odu_refrigerant_code
  {{{2094,4,1.0f,5,0},{0,0,0,0,0},{2094,4,1.0f,5,0},{0,0,0,0,0}},0,1}, // itec_odu_split_code
  {{{0,0,0,0,0},{0,0,0,0,0},{1348,1,1.0f,-1,0},{0,0,0,0,0}},0,1}, // install_power_limit_enabled
  {{{0,0,0,0,0},{0,0,0,0,0},{1014,1,0.1f,-1,1348},{0,0,0,0,0}},0,25}, // svc_power_limit_kw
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
 // XTR reference semantics require exact observed firmware/product and a coherent full page.
 if(key>=svc_xtr_heat_start&&key<=svc_xtr_optimum_dhw_charge_min){
   if(w[0]!=242u||v!=242u||w[1]!=23u||!cm930_universal::recent(s[1],now,3600000u))return missing();
   const uint16_t start=key<=svc_xtr_heating_time?0x042eu:0x0492u;
   const uint16_t count=key<=svc_xtr_heating_time?15u:11u;
   const uint32_t stamp=c.stamp_at(start);
   if(!c.has(start,count,now)||!cm930_universal::recent(stamp,now,300000u))return missing();
   for(uint16_t j=0;j<count;++j)if(c.stamp_at(start+j)!=stamp)return missing();
 }
 // OEM modern iTec configuration availability is version dependent.
 if((key==install_zoning&&v<231u)||(key==install_energy_performance&&v<241u))return missing();
 // OEM power limiting requires an actual >=2.4.2 version receipt, not a panel hint.
 // Neither mapping creates register receipts or expands native page geometry.
 if((key==install_power_limit_enabled||key==svc_power_limit_kw)&&(v<242u||w[0]!=v))return missing();
 // Same exact observation gate as Passive; preserve indoor and historical data.
 if(((key>=condenser_in&&key<=suction)||key==defrost_odu||key==itec_odu_setpoint||key==itec_odu_limit_ratio)&&
    cm930_universal::observed_no_outdoor(w,s,now,bus))return missing();
 if(key>=eco_heat_start&&key<=eco_defrost_priority&&
    (!cm930_universal::recent(s[1],now,3600000u)||!cm930_universal::eco8_reference(v,w[1])))return missing();
 const auto& d=descriptors()[key];const auto& f=d.fields[i];uint16_t raw=0,q=0;
 if(!f.reg||!c.get(f.reg,now,raw))return missing();
 // ODU status/configuration is meaningful only for an identified, installed iTec outdoor unit.
 if(key>=itec_odu_fourway_status&&key<=itec_odu_split_code){
   if(!cm930_universal::recent(s[1],now,3600000u)||
      cm930_universal::observed_no_outdoor(w,s,now,bus)||raw==0xffffu)return missing();
 }
 // Modern iTec stage codes differ from the legacy/ATEC 0..8 enumeration.
 if(key==svc_aux_max_step&&i==2&&raw>6u)return missing();
 if(key==svc_aux_max_with_compressor&&v<242u)return missing();
 // Preserve the established XTR setpoint missing marker before scaling.
 if(key==itec_odu_setpoint&&raw==uint16_t(-100))return missing();
 if((key==itec_distribution1_temp||key==itec_distribution2_temp)&&
    !::thermia_clean::universal::oem_itec_distribution_present(
      [&](uint16_t reg,uint16_t& out){return c.get(reg,now,out);},key==itec_distribution2_temp))return missing();
 // Family-aware optional hydraulics: report only configured circuits and modes.
 const bool dist1=key==atec_distribution1_temp||key==hydraulic_distribution1_target||key==hydraulic_distribution1_constant;
 const bool dist2=key==atec_distribution2_temp||key==hydraulic_distribution2_target||key==hydraulic_distribution2_constant;
 if((dist1||dist2)&&!::thermia_clean::universal::oem_distribution_configured(
    [&](uint16_t reg,uint16_t& out){return c.get(reg,now,out);},i==1||i==3,dist2,
    key==hydraulic_distribution1_constant||key==hydraulic_distribution2_constant))return missing();
 if(f.require_positive&&(!c.get(f.require_positive,now,q)||q==0||q>=32768u||
    ((key>=atec_buffer_temp&&key<=hydraulic_buffer_calibration)&&q!=1u)||
    ((key>=svc_cooling_desired&&key<=svc_cooling_room_sensor)&&q>2u)||
    ((key==atec_slave_compressor_hours||key==atec_slave_defrost_count||key==svc_power_limit_kw)&&q!=1u)))return missing();
 float x=0;
 if(f.mode==1)x=float(raw); // explicitly unsigned OEM counters
 else if(f.mode==2)x=float(raw&255u);
 else if(f.mode==4){
   // Match passive interpretation of the existing controller/ODU status words.
   if((f.reg==2149u||f.reg==2150u||f.reg==2095u)&&raw==0xffffu)return missing();
   // Match the existing XTR relay image: MCU ports B/C carry only a byte.
   if((f.reg==2013u||f.reg==2014u)&&raw>0xffu)return missing();
   x=float((raw>>f.bit)&1u);
 }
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

struct cm930_transport {
static bool atec(uint16_t v){const auto*p=cm930_universal::profile_for(v);return p&&(p->lo==220||p->lo==300);}
static bool exact(uint16_t v,uint16_t m){const auto*p=cm930_universal::map_for(v);return p&&p->number==v&&cm930_universal::model_for(p,m);}
// Raw 22 accepted only for Atec 2.2.0 with explicit matching panel hint.
static bool version_matches(uint16_t raw,uint16_t expected,uint16_t hint){return raw==expected||(raw==22&&expected==220&&hint==220);}
  using Page=::thermia_clean::universal::ObservedGeometry::Page;
  static constexpr const auto& pages() { return ::thermia_clean::universal::ObservedGeometry::pages(); }
  enum : unsigned { config_n=32, runtime_n=10 };
  static int page_index(uint16_t a,uint16_t n,bool is_atec=false){
    const int i=::thermia_clean::universal::ObservedGeometry::matches(a,n,is_atec);
    return i; // Includes the original separate alarm page after runtime_n.
  }
static bool eligible_atec(uint16_t v,uint16_t m){return atec(v)&&m<6&&exact(v,m);}
static unsigned product_index(bool is_atec){return is_atec?2u:1u;}
using Mailbox=std::array<uint16_t,6>;
// Profile-specific read-only mailbox state based on Atec genuine DCM captures and fclauson documentation.
static const Mailbox& atec_idle() { static constexpr Mailbox data{0,0,0,0,1919,6}; return data; }
static const Mailbox& atec_resync() { static constexpr Mailbox data{0,0,32767,65535,128,7}; return data; }
static const Mailbox& modern_boot() { static constexpr Mailbox data{0,0,0,1,0x035f,6}; return data; }
};

struct cm930_atec_write {
// No UART access. One explicit Heat Stop step trial. No autonomous rollback or retry.
enum class Encoding {unsigned_word, twos_complement, positive_magnitude};
static bool encode(int value,int lo,int hi,Encoding e,uint16_t &out){
 if(value<lo||value>hi)return false;
 if(e==Encoding::unsigned_word){if(value<0||value>65535)return false;out=uint16_t(value);}
 else if(e==Encoding::twos_complement){if(value<-32768||value>32767)return false;out=uint16_t(int16_t(value));}
 else {if(value>0||value<-65535)return false;out=uint16_t(-value);}return true;
}
enum : uint16_t { start=1000,qty=13,target=1006,flag=1 };
using Image=std::array<uint16_t,qty>;
enum class Phase {idle,pulse1,pull1,gap,pulse2,pull2,panel,confirmed,uncertain};
struct Trial {
 Phase phase=Phase::idle; Image baseline{},desired{}; uint32_t stamp=0,began=0; unsigned gaps=0,pulses=0,pulls=0; uint16_t original=0;
 bool used=false,controller_echo=false; const char* reason="not requested";
 bool running()const{return phase>=Phase::pulse1&&phase<=Phase::pull2;}
 bool needs_panel()const{return phase==Phase::panel;}
 bool pending()const{return running()||needs_panel();}
 void cancel(const char*r){if(pending()){phase=Phase::uncertain;reason=r;}}
 // A controller update that was not physically acknowledged invalidates the write baseline.
 // Do not infer semantic acceptance from this unacknowledged frame.
 void invalidate(const char*r){stamp=0;cancel(r);}
 void observe_unacked(const Image& image){
  if(!stamp || image!=baseline)invalidate("unacknowledged controller page changed / inspect panel");
 }
 void observe(const Image& image,uint32_t now){
  if(pending()){
   if(image==desired){if(pulls)controller_echo=true;else cancel("target changed before delivery / inspect panel");}
   else if(image!=baseline){cancel("controller page changed / inspect panel");}
   else if(pulls){cancel("controller returned original page / inspect panel");}
  }
  baseline=image;stamp=now?now:1u;
 }
 bool arm(uint32_t now,int delta){
  if(used||!stamp||uint32_t(now-stamp)>90000u||(delta!=1&&delta!=-1))return false;
  uint16_t v=0;if(!encode(int(baseline[target-start])+delta,0,40,Encoding::unsigned_word,v)||baseline[target-start]>40)return false;
  original=baseline[target-start];desired=baseline;desired[target-start]=v;began=now;used=true;phase=Phase::pulse1;reason="await first mailbox";return true;
 }
 void tick(uint32_t now){if(running()&&uint32_t(now-began)>=35000u)cancel("write delivery timeout / inspect panel");}
 uint16_t signal()const{return phase==Phase::pulse1||phase==Phase::pulse2?flag:0;}
 bool can_pull()const{return phase==Phase::pull1||phase==Phase::pull2;}
 void mailbox_sent(){
  if(phase==Phase::pulse1){++pulses;phase=Phase::pull1;reason="await first controller read";}
  else if(phase==Phase::gap){if(++gaps==2){phase=Phase::pulse2;reason="await second mailbox";}}
  else if(phase==Phase::pulse2){++pulses;phase=Phase::pull2;reason="await second controller read";}
 }
 void page_sent(){if(phase==Phase::pull1){++pulls;phase=Phase::gap;reason="two idle mailbox polls";}
  else if(phase==Phase::pull2){++pulls;phase=Phase::panel;reason="two deliveries / panel check required";}}
 bool confirm_panel(){if(!needs_panel())return false;phase=Phase::confirmed;reason="owner reports panel matched target";return true;}
 std::string status()const{char s[180];std::snprintf(s,sizeof(s),"%s | pulses %u/2 pulls %u/2 | original %u target %u | FC16 %s | %s",used?(phase==Phase::confirmed?"PANEL REPORTED":phase==Phase::uncertain?"INCONCLUSIVE":needs_panel()?"DELIVERED / NOT CONFIRMED":"RUNNING"):"OFF",pulses,pulls,unsigned(original),unsigned(desired[target-start]),controller_echo?"matched":"not observed",reason);return s;}
};
};

struct cm930_modern {
static bool eligible(uint16_t v,uint16_t m){const auto*p=cm930_universal::profile_for(v);const auto*map=cm930_universal::map_for(v);return p&&p->lo==230&&map&&map->number==v&&m<28&&cm930_universal::model_for(map,m)&&!(v<240&&m==15)&&!(v==242&&m==23);}
// U022: OEM legacy identities share CM930 flags; native geometry is still a trial.
static bool eligible_legacy(uint16_t v,uint16_t m){const auto*p=cm930_universal::profile_for(v);const auto*map=cm930_universal::map_for(v);return p&&p->lo==111&&map&&map->number==v&&m<(v<200?5u:12u)&&cm930_universal::model_for(map,m);}
static uint16_t crc(const uint8_t*b,size_t n){uint16_t c=0xffff;for(size_t i=0;i<n;++i){c^=b[i];for(int j=0;j<8;++j)c=(c&1)?uint16_t((c>>1)^0xa001):uint16_t(c>>1);}return c;}
static bool crc_ok(const uint8_t*b,size_t n){return n>=5&&crc(b,n-2)==uint16_t(b[n-2]|(uint16_t(b[n-1])<<8));}
static void seal(uint8_t*b,size_t n){uint16_t c=crc(b,n-2);b[n-2]=uint8_t(c);b[n-1]=uint8_t(c>>8);}
static bool challenge(const uint8_t*b,size_t n){return cm930_universal::approval_boundary(b,n);}
static bool peer_reply(const uint8_t*b,size_t n){return b[0]==15&&((b[1]==16&&n==8)||(b[1]==23&&n==21&&b[2]==16)||(b[1]==3&&n!=8&&n==size_t(b[2])+5)||(b[1]&0x80));}
enum Phase:uint8_t{off,waiting,approval_sent,exporting,transport,stopped};
enum Kind:uint8_t{none,auth,ack,mailbox,setting,config_read,calendar_edit_page,user_edit_page};
enum : unsigned { max_config_words=33, max_reply=5+2*max_config_words };
struct ConfigImage {std::array<uint16_t,max_config_words> words{}; uint32_t stamp=0; uint16_t qty=0;};
struct Offer{Kind kind=none;std::array<uint8_t,max_reply> bytes{};size_t len=0;int page=-1;bool join=false; bool has_image=false;cm930_atec_write::Image image{};ConfigImage config{};bool alarm_page=false,alarm_clear=false;bool boost_status_seen=false,boost_status_active=false,boost_variant=false;};
struct Policy{
 using ReadPolicy=::thermia_clean::read_lifecycle::UniversalReadPolicy;
 Phase phase=off;const char* reason="not armed";uint16_t version=0,model=0;
 uint32_t armed=0,started=0,last_service=0,witness=0,tx_ms=0,peer_ms=0,rx_seen=0,first_rx=0;
 uint32_t resync=0,drops=0,ambiguous=0,shadow=0;unsigned tx=0,mailboxes=0;
 bool used=false,peer=false,fw_seen=false,product_seen=false;
 bool is_atec=false,allow_rejoin=false,challenge_seen=false,resync_active=false,resync_pending=false,rejoined=false;
 uint16_t hint=0;uint32_t rejoin_poll=0,resync_started=0,last_runtime=0;unsigned rejoin_polls=0;
 cm930_atec_write::Trial write{};
 bool write_mode=false;
 // U014: explicit profile selection authorizes ongoing operation AFTER fresh transport qualification.
 bool ongoing=false, qualified_once=false, recovery_used=false, stopped_challenge=false;
 uint32_t stopped_since=0, requal_since=0, last_config_refresh=0;
 bool full_refresh=false;
 // U031: one observed XT configuration set per cold session, plus explicit refresh scope.
 uint64_t xt_observed_config=0, refresh_scope=0;
 bool integrity_recovery_used=false;
 // U032: session qualification and maintenance transactions have separate lifetimes.
 bool maintenance_refresh=false;
 uint64_t failed_refresh_pages=0, retry_refresh_pages=0;
 uint32_t refresh_failed_ms=0,alarm_request_ms=0,alarm_failed_ms=0;
 // U033: only Atec uses a transaction-wide backoff; iTec tracks missing pages individually.
 std::array<uint32_t,31> page_refresh_failed_ms{};
 const char* refresh_result="not requested";
 enum : uint32_t { refresh_backoff=120000u, alarm_refresh_age=240000u, alarm_wait=35000u };
 enum : uint32_t { config_ttl=90000u, atec_refresh_age=45000u, modern_refresh_age=60000u, full_refresh_age=1200000u };
 static_assert(config_ttl==ReadPolicy::config_ttl && atec_refresh_age==ReadPolicy::atec_age && modern_refresh_age==ReadPolicy::modern_age && full_refresh_age==ReadPolicy::full_age && refresh_backoff==ReadPolicy::backoff);
 // U030: selected exact Eco/E product mapping. Never alias unknown panel revisions.
 bool eco_profile()const{
  if(is_atec)return false;
  if(version==200u||version==210u)return model==1u||model==2u||model==3u||model==6u||model==7u||model==10u||model==11u;
  if(version==230u||version==232u||version==240u||version==241u||version==242u||version==243u)return model==1u||model==3u||model==4u||model==9u||model==10u||model==13u||model==14u;
  return false;
 }
 bool xt_profile()const{return !is_atec&&version>=240u&&version<=243u&&eligible(version,model)&&model>=15u&&model<=20u;}
 unsigned runtime_required()const{
  // Eco capture evidence supports eight core pages; shared iTec mapping is experimental for other families.
  // XT and Atec observed rings contain 0870; retain that live-data requirement. History is diagnostic only.
  return (is_atec||xt_profile())?9u:8u;
 }
 bool runtime_ready()const{return count(cm930_transport::config_n,runtime_required())==runtime_required();}
 enum : uint64_t { requestable_config=(uint64_t(1)<<31)-1u, all_config=(uint64_t(1)<<32)-1u };
 // XT cold-export anchors: first heating page, product identity, documented export terminator.
 // Other known configuration pages need their own fresh image for feature use, not for transport.
 // The external XT10 report does not identify the missing page: do not guess an address.
 enum : uint64_t { xt_cold_core=(uint64_t(1)<<0)|(uint64_t(1)<<15)|(uint64_t(1)<<31) };
 bool config_ready()const{
  return ReadPolicy::config_ready(page_mask,xt_profile(),rejoined,xt_observed_config);
 }
 uint64_t full_config_mask()const{return ReadPolicy::full_scope(xt_profile(),xt_observed_config);}
 bool integrity_retry_reason()const{return std::strcmp(reason,"RX resync / clean requalification required")==0;}

 bool recoverable()const{
  return ongoing && (qualified_once || (rejoined && stopped_challenge) || integrity_retry_reason()) && !recovery_used && !peer &&
    (integrity_retry_reason() || std::strcmp(reason,"native traffic stalled")==0 || std::strcmp(reason,"ATEC runtime stalled")==0 ||
     std::strcmp(reason,"ongoing runtime stalled")==0 || std::strcmp(reason,"ongoing requalification expired")==0 ||
     std::strcmp(reason,"controller observation reset")==0 || std::strcmp(reason,"new approval challenge during trial")==0 ||
     std::strcmp(reason,"modern retained resync timeout")==0 || std::strcmp(reason,"ATEC rejoin: no resync mailbox offer")==0 ||
     std::strcmp(reason,"ATEC resync timeout")==0 || std::strcmp(reason,"source reset during ATEC resync")==0);
 }
 bool reset_for_recovery(uint32_t now){
  if(!recoverable()||!stopped_since||uint32_t(now-stopped_since)<15000u||!rx_seen||uint32_t(now-rx_seen)>10000u)return false;
  // No old session, configuration, echo, write or identity survives. Preserve only fresh passive listen evidence.
  const uint32_t seen=rx_seen, first=stopped_since;const bool cold=stopped_challenge;
  const bool integrity_used=integrity_recovery_used||integrity_retry_reason();
  // Topology only; no page receipt, value, identity witness or approval survives.
  const uint64_t shape=xt_profile()&&!cold?xt_observed_config:0;
  const uint16_t shape_v=version,shape_m=model;
  *this=Policy{};xt_observed_config=shape;version=shape_v;model=shape_m;rx_seen=seen;first_rx=first;challenge_seen=cold;recovery_used=true;integrity_recovery_used=integrity_used;return true;
 }
 uint32_t source_floor=0;
 std::array<ConfigImage,cm930_transport::config_n> config_images{};
 void invalidate_source(uint32_t now){
  source_floor=now;fw_seen=false;product_seen=false;page_mask=0;refresh_scope=0;mailboxes=0;served.fill(0);
  if(!qualified_once)xt_observed_config=0;
  maintenance_refresh=false;failed_refresh_pages=0;retry_refresh_pages=0;alarm_request_ms=0;refresh_failed_ms=0;page_refresh_failed_ms.fill(0);alarm_failed_ms=0;
  last_runtime=0;last_service=0;boost_status_stamp=0;boost_status_active=false;for(auto &p:config_images)p.stamp=0;
  write.invalidate("controller observation reset / inspect panel");
  edit_fail("controller observation reset / inspect panel");user_fail("controller observation reset / inspect panel");edit_alarm_stamp=0;edit_alarm_clear=false;
  if(phase==transport)phase=exporting;
  if(phase>=exporting){
   if(resync_active||resync_pending){stop("source reset during ATEC resync");return;}
   flags=is_atec?cm930_transport::atec_idle():cm930_transport::modern_boot();
  }
 }
 // Atec normal setting pulls are observed. Eco captures show these two modern shapes
 // following real write signals, NOT proof of ordinary reads. Only a fresh, unchanged
 // controller image may be offered on the explicitly selected ongoing read-only beta.
 // No write flag, calendar, command or invented register is introduced.
 static bool normal_atec_read(uint16_t a,uint16_t c){return (a==1000&&c==13)||(a==1040&&c==21)||(a==1070&&c==15)||(a==1350&&c==20);}
 static bool normal_modern_read(uint16_t a,uint16_t c){return (a==1000&&c==14)||(a==1070&&c==15);}
 bool config_scope(uint16_t a,uint16_t c)const{return is_atec?normal_atec_read(a,c):(ongoing&&qualified_once&&!write_mode&&normal_modern_read(a,c));}
 bool config_image_fresh(int i,uint16_t c,uint32_t now)const{
  if(i<0||i>=int(cm930_transport::config_n))return false;
  const auto &p=config_images[i];return p.stamp&&p.qty==c&&uint32_t(now-p.stamp)<=config_ttl;
 }
 // U016 read-only calendar: reuse the existing controller-origin, physically ACKed
 // config_images and page receipts. No separate cache, UART path, calendar FC03 or write flag.
 enum : unsigned { calendar_first=17u, calendar_pages=12u, calendar_page_words=33u,
                   calendar_block=98u, calendar_slots=8u, calendar_record_words=12u };
 enum : uint32_t { calendar_refresh_age=240000u, calendar_ttl=300000u };
 static bool calendar_page(int i){return i>=int(calendar_first)&&i<int(calendar_first+calendar_pages);}
 bool calendar_session(uint32_t now)const{
  return active()&&phase>=exporting&&qualified_once&&fw_seen&&product_seen&&!peer&&
    last_runtime&&uint32_t(now-last_runtime)<=60000u&&last_service&&uint32_t(now-last_service)<=30000u;
 }
 bool calendar_page_fresh(unsigned p,uint32_t now)const{
  if(p>=calendar_pages)return false;
  const unsigned i=calendar_first+p;const auto &im=config_images[i];
  return (page_mask&(uint64_t(1)<<i))&&im.qty==calendar_page_words&&im.stamp&&uint32_t(now-im.stamp)<=calendar_ttl;
 }
 unsigned calendar_count(uint32_t now)const{
  unsigned n=0;if(!calendar_session(now))return n;
  for(unsigned p=0;p<calendar_pages;++p)if(calendar_page_fresh(p,now))++n;
  return n;
 }
 bool calendar_block_ready(unsigned f,uint32_t now)const{
  if(f>=4u||!calendar_session(now))return false;
  for(unsigned p=f*calendar_block/calendar_page_words;p<=(f*calendar_block+calendar_block-1u)/calendar_page_words;++p)
    if(!calendar_page_fresh(p,now))return false;
  return true;
 }
 uint16_t calendar_word(unsigned offset)const{
  if(offset>=calendar_pages*calendar_page_words)return 0xffffu;
  return config_images[calendar_first+offset/calendar_page_words].words[offset%calendar_page_words];
 }
 uint64_t due_calendar_mask(uint32_t now)const{
  uint64_t mask=0;
  for(unsigned p=0;p<calendar_pages;++p){const unsigned i=calendar_first+p;const auto &im=config_images[i];
   if(!calendar_page_fresh(p,now)||uint32_t(now-im.stamp)>=calendar_refresh_age)mask|=uint64_t(1)<<i;}
  return mask;
 }
 static bool calendar_empty(const std::array<uint16_t,calendar_record_words>&r){
  static constexpr std::array<uint16_t,calendar_record_words> empty{{0,0,0,31,12,0,0,0,31,12,0,0}};
  return r==empty;
 }
 bool calendar_record(unsigned f,unsigned slot,uint32_t now,std::array<uint16_t,calendar_record_words>&r,bool&programmed)const{
  if(slot>=calendar_slots||!calendar_block_ready(f,now))return false;
  const unsigned base=f*calendar_block;const uint16_t bitmap=calendar_word(base+96u);
  if(bitmap>255u)return false;
  programmed=(bitmap&(1u<<slot))!=0;
  for(unsigned j=0;j<calendar_record_words;++j)r[j]=calendar_word(base+slot*calendar_record_words+j);
  return true;
 }
 // U035: Eco8 controller reports a function-level boolean, not an active-slot bitmap.
 int calendar_activity(unsigned f,uint32_t now)const{
  if(f>=4u||is_atec||!cm930_universal::eco8_reference(version,model)||!calendar_session(now))return -1;
  const unsigned offset=f*calendar_block+97u;
  if(!calendar_page_fresh(offset/calendar_page_words,now))return -1;
  const unsigned raw=calendar_word(offset);
  return raw<=1u?int(raw):-1;
 }
 std::string calendar_summary(unsigned f,uint32_t now)const{
  if(!calendar_block_ready(f,now))return "Unavailable - awaiting current calendar pages";
  const unsigned base=f*calendar_block;const unsigned bitmap=calendar_word(base+96u),raw=calendar_word(base+97u);
  if(bitmap>255u)return "Invalid controller calendar metadata";
  unsigned used=0,reserved=0;
  for(unsigned slot=0;slot<calendar_slots;++slot){
   std::array<uint16_t,calendar_record_words> r{};bool programmed=false;
   if(!calendar_record(f,slot,now,r,programmed))return "Invalid controller calendar metadata";
   if(programmed){if(calendar_empty(r))reserved|=1u<<slot;else used|=1u<<slot;}
  }
  char out[180];
  if(!is_atec&&cm930_universal::eco8_reference(version,model)){
   const int active=calendar_activity(f,now);
   std::snprintf(out,sizeof(out),"Programmed %u/8 (0x%02X); reserved empty %u; controller function %s",
    unsigned(__builtin_popcount(used)),used,unsigned(__builtin_popcount(reserved)),active==1?"ACTIVE":active==0?"INACTIVE":"UNKNOWN");
  }else std::snprintf(out,sizeof(out),"Programmed %u/8 (0x%02X); reserved empty %u; controller active word %u (meaning not verified)",
    unsigned(__builtin_popcount(used)),used,unsigned(__builtin_popcount(reserved)),raw);
  return out;
 }
 std::string calendar_status(uint32_t now)const{
  if(!calendar_session(now))return "Unavailable - native session not qualified or stale";
  const unsigned n=calendar_count(now);char out[96];
  std::snprintf(out,sizeof(out),"%s | %u/12 pages | %u/396 words | read-only",n==calendar_pages?"CURRENT":"REFRESHING",n,n*calendar_page_words);
  return out;
 }
 // U018: sequential, controller-confirmed calendar record editing. No bitmap writes.
 // Eco-derived occupancy is experimental outside the documented Eco profile.
 enum EditPhase:uint8_t { edit_idle,edit_staged,edit_queued,edit_signalled,edit_delivered,edit_confirmed,edit_failed,edit_restored,edit_verify,edit_gap };
 struct CalendarEdit {
  EditPhase state=edit_idle; const char *why="load a calendar slot";
  unsigned f=0,slot=0,page=0,done=0,total=0;uint32_t began=0;
  uint16_t bitmap=0,expected_bitmap=0;bool restoring=false,occupancy_change=false;
  std::array<uint16_t,12> original{},before{},target{},partial{};
  std::array<uint16_t,33> baseline{},desired{};
  std::array<uint16_t,98> block{};
  unsigned verify_page=0;uint16_t verify_bit=0;
  unsigned pulls=0,gaps=0;uint32_t page_stamp=0;
 } edit{};
 uint32_t edit_alarm_stamp=0;bool edit_alarm_clear=false;
 // U019: explicit user-level parameter edit, one fresh controller page, no background writes.
 enum UserPhase:uint8_t { user_idle,user_staged,user_queued,user_signalled,user_gap,user_delivered,user_confirmed,user_failed,user_restored };
 struct UserRule {unsigned page,offset;int lo,hi;const char*name;};
 struct UserEdit {UserPhase state=user_idle;const char*why="load a supported setting";
  unsigned key=0,page=0,qty=0,gaps=0,pulls=0;uint32_t began=0,stamp=0,delivered_ms=0;
  uint16_t original=0,target=0;bool restoring=false;int64_t rtc_expected=-1;
  std::array<uint16_t,33> baseline{},desired{};
 } user{};
 uint32_t boost_status_stamp=0;bool boost_status_active=false;
 bool eco8_commands()const{return !is_atec&&version==230u&&model==4u;}
 bool itec_commands()const{return !is_atec&&(eligible(version,model)||legacy_profile());}
 bool boost_idle(uint32_t now)const{return boost_status_stamp&&uint32_t(now-boost_status_stamp)<=30000u&&!boost_status_active;}
 UserRule user_rule(unsigned k)const{
  if(const auto* a=::thermia_clean::universal_user_controls::atec_test(k))return {a->page,a->offset,a->lo,a->hi,a->label};
  switch(k){case 0:return {0,12,10,30,"Room setpoint"};case 1:return {0,0,22,56,"Heating curve"};
  case 2:return {0,6,0,30,"Heat stop"};case 3:return is_atec?UserRule{2,19,0,1,"Hot water enabled"}:UserRule{3,0,0,1,"Hot water enabled"};
  case 4:return {16,13,0,4,"Operating mode"};case 5:return is_atec?UserRule{2,20,0,0,"Hot water boost"}:UserRule{3,2,0,0,"Hot water boost"};case 6:return {29,0,0,59,"RTC sync"};
  // U038: user-level settings; raw values/ranges from matching OEM 930 configuration profiles.
  case 7:return {0,1,10,50,"Heating minimum"};case 8:return {0,2,40,85,"Heating maximum"};
  case 9:return {0,3,-5,5,"Curve +5"};case 10:return {0,4,-5,5,"Curve 0"};case 11:return {0,5,-5,5,"Curve -5"};
  case 12:return {0,7,10,30,"Setback temperature"};case 13:return {0,8,0,4,"Room factor"};
  case 14:return {3,1,0,2,"Hot water mode"};case 15:return {4,0,0,1,"Cooling on"};
  case 16:return {4,1,5,40,"Cooling desired temperature"};case 17:return {4,3,0,50,"Cooling outdoor activation"};
  default:return {99,99,0,0,"Unknown"};}
 }
 bool user_profile(unsigned k)const{
  if(!ongoing||write_mode)return false;
  if(::thermia_clean::universal_user_controls::atec_test(k))
   return !::thermia_clean::native_build_policy::read_only&&is_atec&&version==220u&&cm930_transport::eligible_atec(version,model);
  if(k>17u)return false;
  if(k==5u||k==6u)return is_atec?cm930_transport::eligible_atec(version,model):itec_commands();
  // Atec OEM definitions do not provide the iTec DHW mode or cooling desired register.
  if(is_atec&&(k==14u||k==16u))return false;
  return is_atec?cm930_transport::eligible_atec(version,model):(eligible(version,model)||legacy_profile());
 }
 static bool scalar_user_key(unsigned k){return k<5u||(k>=7u&&k<=17u)||::thermia_clean::universal_user_controls::atec_test(k);}
 int user_value(unsigned k,uint16_t raw)const{return user_rule(k).lo<0?int(static_cast<int16_t>(raw)):int(raw);}
 bool user_cooling_key(unsigned k)const{return k>=15u&&k<=17u;}
 bool user_cooling_installation_fresh(uint32_t now)const{
  const auto& im=config_images[16];return (page_mask&(uint64_t(1)<<16))&&im.qty>2u&&cm930_transport::page_index(0x0546u,im.qty,is_atec)==16&&config_image_fresh(16,im.qty,now);
 }
 // U039: XT/XTR commissioning manual AWIXT01CG0210 sections 7.3/7.6; do not infer a 3 K rule for Eco/Atec.
 bool xt_xtr_pair_policy()const{return xt_profile()||(!is_atec&&version>=242u&&version<=243u&&model>=21u&&model<=27u);}
 static unsigned descriptor_user_key(unsigned d){return ::thermia_clean::universal_user_controls::descriptor_key(d);}
 bool user_word_fresh(unsigned k,uint32_t now)const{
  const auto r=user_rule(k);if(r.page>=cm930_transport::config_n)return false;
  const auto& im=config_images[r.page];const auto& pg=cm930_transport::pages()[r.page];
  return (page_mask&(uint64_t(1)<<r.page))&&r.offset<im.qty&&config_image_fresh(int(r.page),im.qty,now)&&
   cm930_transport::page_index(pg.address,im.qty,is_atec)==int(r.page)&&(!legacy_profile()||im.qty==pg.count);
 }
 bool pair_source_fresh(unsigned k,uint32_t now)const{return !xt_xtr_pair_policy()||(k!=2u&&k!=17u)||user_word_fresh(k==2u?17u:2u,now);}
 // Display only; a value is never an authorization or an optimistic write echo.
 bool user_observed(unsigned k,uint32_t now,int& out)const{
  if(!scalar_user_key(k)||!user_profile(k)||!calendar_session(now)||!user_word_fresh(k,now)||!atec_test_aux_ok(k,now))return false;
  if(user_cooling_key(k)&&(!user_cooling_installation_fresh(now)||config_images[16].words[2]==0u))return false;
  const auto r=user_rule(k);const int v=user_value(k,config_images[r.page].words[r.offset]);
  if(v<r.lo||v>r.hi)return false;
  out=v;return true;
 }
 bool atec_test_aux_ok(unsigned k,uint32_t now)const{
  const auto* a=::thermia_clean::universal_user_controls::atec_test(k);
  if(!a||!a->needs_aux)return true;
  const auto& im=config_images[5];
  return (page_mask&(uint64_t(1)<<5))&&config_image_fresh(5,im.qty,now)&&
    cm930_transport::page_index(1110u,im.qty,true)==5&&im.words[0]>=1u&&im.words[0]<=6u;
 }
 bool user_target_ok(unsigned k,int target,uint32_t now)const{
  const auto r=user_rule(k);if(target<r.lo||target>r.hi||!atec_test_aux_ok(k,now))return false;
  if(k==7u||k==8u){const auto& im=config_images[0];if(im.qty<=2u)return false;
   const int minimum=k==7u?target:int(im.words[1]);const int maximum=k==8u?target:int(im.words[2]);
   if(minimum<10||minimum>50||maximum<40||maximum>85||minimum>maximum)return false;}
  // Manual panel ranges are narrower than generic OEM Connect ranges on XT/XTR.
  if(xt_xtr_pair_policy()&&((k==7u&&target<20)||(k==16u&&target<7)))return false;
  if(xt_xtr_pair_policy()&&(k==2u||k==17u)){
   if(!pair_source_fresh(k,now))return false;
   const int heat=k==2u?target:int(config_images[0].words[6]);
   const int cool=k==17u?target:int(config_images[4].words[3]);
   if(heat<0||heat>30||cool<10||cool>50||cool<heat+3)return false;
  }
  // OEM condition: user cooling controls exist only where cooling is installed (1352 > 0).
  if(user_cooling_key(k)&&(!user_cooling_installation_fresh(now)||config_images[16].words[2]==0u))return false;
  return true;
 }
 // RTC civil fields: payload basis explicitly selected, expected panel/local readback separate.
 // Calculate a monotonic civil timestamp, including rollover, without relying on ESP timezone in the core.
 static int64_t rtc_seconds(const std::array<uint16_t,33>&w){
  const unsigned y=w[5],m=w[4],d=w[3];
  if(y>99u||m<1u||m>12u||d<1u||w[0]>59u||w[1]>59u||w[2]>23u||w[6]>6u)return -1;
  const unsigned md[]={31,28,31,30,31,30,31,31,30,31,30,31};
  if(d>md[m-1]+unsigned(m==2u&&y%4u==0u))return -1;
  unsigned days=0;for(unsigned i=0;i<y;++i)days+=365u+unsigned(i%4u==0u);
  for(unsigned i=1;i<m;++i)days+=md[i-1]+unsigned(i==2u&&y%4u==0u);
  days+=d-1u;if((days+5u)%7u!=w[6])return -1; // 2000-01-01 was Saturday
  return int64_t(days)*86400+int64_t(w[2])*3600+int64_t(w[1])*60+w[0];
 }
 // A clock advances normally while a transaction is in flight. Compare against
 // the controller-origin baseline at its receipt time, or the expected local
 // result of the first Atec delivery. Never accept arbitrary changed time.
 static bool rtc_tracks(int64_t got,int64_t anchor,uint32_t age){
  if(got<0||anchor<0||age>125000u)return false;
  const int64_t elapsed=age/1000u;return got>=anchor+elapsed-2&&got<=anchor+elapsed+2;
 }
 bool clock_progress(const ConfigImage&im,uint32_t now)const{
  if(user.key!=6u||im.qty!=7u||!im.stamp||uint32_t(now-im.stamp)>config_ttl)return false;
  const int64_t got=rtc_seconds(im.words);
  return rtc_tracks(got,rtc_seconds(user.baseline),uint32_t(im.stamp-user.stamp))||
   (is_atec&&user.pulls==1u&&rtc_tracks(got,user.rtc_expected,uint32_t(im.stamp-user.delivered_ms)));
 }
 bool user_pending()const{return user.state==user_queued||user.state==user_signalled||user.state==user_gap||user.state==user_delivered;}
 void user_clear_verify(){
  if(is_atec&&user.state==user_delivered&&user.page<31u){const unsigned w=user.page<16u?3u:2u;const uint16_t bit=uint16_t(1u<<(user.page%16u));flags[w]&=uint16_t(~bit);served[w]&=uint16_t(~bit);}
 }
 void user_fail(const char*r){if(user.state==user_staged||user_pending()){user_clear_verify();user.state=user_failed;user.why=r;}}
 bool user_context(unsigned k,uint32_t now)const{
  return user_profile(k)&&phase==transport&&calendar_session(now)&&!resync_active&&!resync_pending&&
    !write_mode&&!write.pending()&&!edit_pending()&&!alarm_request_ms&&flags[0]==0&&flags[1]==0&&flags[2]==0&&flags[3]==0;
 }
 bool user_image_ok(unsigned k,uint32_t now)const{
  const auto r=user_rule(k);if(r.page>=cm930_transport::config_n)return false;
  const auto &im=config_images[r.page];const auto &p=cm930_transport::pages()[r.page];
  if(!(page_mask&(uint64_t(1)<<r.page))||!config_image_fresh(int(r.page),im.qty,now)||r.offset>=im.qty||
     cm930_transport::page_index(p.address,im.qty,is_atec)!=int(r.page)||user_value(k,im.words[r.offset])<r.lo||user_value(k,im.words[r.offset])>r.hi)return false;
  if(legacy_profile()&&im.qty!=p.count)return false; // U023: no unverified alternate write geometry.
  // No replay of a live command in the DHW settings image (iTec 1072).
  if(!is_atec&&r.page==3u&&im.words[2]!=0u)return false;
  if(is_atec&&r.page==2u&&(im.qty!=21u||im.words[20]!=0u))return false;
  if(!atec_test_aux_ok(k,now))return false;
  if(k==5u)return is_atec||boost_idle(now);
  if(k==6u)return im.qty==7u&&rtc_seconds(im.words)>=0;
  return true;
 }
 bool user_load(unsigned k,uint32_t now){
  if(user_pending()||!scalar_user_key(k))return false;
  if(!user_context(k,now)){user.why="load held: supported qualified profile / idle session required";return false;}
  const auto r=user_rule(k);
  if(!atec_test_aux_ok(k,now)){
   if(!(page_mask&(uint64_t(1)<<5))||!config_image_fresh(5,config_images[5].qty,now))begin_refresh(now,uint64_t(1)<<5,false);
   user.why="ATEC top heating test held: fresh enabled auxiliary setting required";return false;
  }
  if(user_cooling_key(k)){
   if(!user_cooling_installation_fresh(now)){begin_refresh(now,uint64_t(1)<<16,false);user.why="load held: refresh cooling installation setting; load again";return false;}
   if(config_images[16].words[2]==0u){user.why="cooling not installed/enabled in OEM configuration";return false;}
  }
  if(!pair_source_fresh(k,now)){begin_refresh(now,uint64_t(1)<<user_rule(k==2u?17u:2u).page,false);user.why="load held: refresh linked XT/XTR heating/cooling setting";return false;}
  if(!user_image_ok(k,now)||!edit_alarm_ok(now)){
   if(!user_image_ok(k,now))begin_refresh(now,uint64_t(1)<<r.page,false);
   else request_alarm(now);
   user.why="load held: awaiting fresh setting and clear alarm export; load again";return false;
  }
  user=UserEdit{};user.state=user_staged;user.key=k;user.page=r.page;user.qty=config_images[r.page].qty;user.baseline=config_images[r.page].words;
  user.original=user.baseline[r.offset];user.target=user.original;user.began=now;user.why="loaded: record original panel value, stage target";return true;
 }
 bool user_arm(unsigned k,int target,uint32_t now,bool restore=false){
  if constexpr (!::thermia_clean::native_build_policy::user_parameter_control) return false;
  if(user_pending()||!scalar_user_key(k))return false;
  if(!user_context(k,now)||!edit_alarm_ok(now)||!user_image_ok(k,now)||user.key!=k||(!restore&&user.state!=user_staged)||(restore&&user.state!=user_confirmed)){user.why="apply held: load / fresh image / clear alarm required";return false;}
  const auto r=user_rule(k);const auto&im=config_images[r.page];const int current=user_value(k,im.words[r.offset]);
  if((!restore&&uint32_t(now-user.began)>300000u)||im.qty!=user.qty||im.words!=(restore?user.desired:user.baseline)){user.state=user_failed;user.why="loaded page changed or expired; inspect panel / reload";return false;}
  if(restore)target=user_value(k,user.original);
  const bool step_only=((is_atec||legacy_profile())&&k<=2u)||::thermia_clean::universal_user_controls::atec_test(k);
  if(!user_target_ok(k,target,now)||target==current||(step_only&&target+1!=current&&current+1!=target)){user.why="invalid/no change or OEM setting condition not met";return false;}
  user.baseline=im.words;user.desired=im.words;user.desired[r.offset]=uint16_t(target);user.target=uint16_t(target);user.stamp=im.stamp;user.began=now;user.gaps=0;user.pulls=0;user.restoring=restore;user.state=user_queued;user.why="await one write signal and exact controller pull";return true;
 }
 // One deliberate individual HA edit uses precisely the same load/arm transaction.
 // Keep a previous confirmed rollback image if an attempted new edit is rejected.
 bool user_direct(unsigned k,int target,uint32_t now){
  if constexpr (!::thermia_clean::native_build_policy::user_parameter_control) return false;
  if(user_pending()||::thermia_clean::universal_user_controls::atec_test(k))return false;
  const auto previous=user;
  if(user_load(k,now)&&user_arm(k,target,now))return true;
  const char* reason=user.why;user=previous;user.why=reason;return false;
 }
 // A command shares the user transaction; no separate mailbox or UART owner, no automatic retry.
 bool command_arm(unsigned k,const std::array<uint16_t,7>&clock,uint32_t now,const std::array<uint16_t,7>*expected_local=nullptr){
  if constexpr (!::thermia_clean::native_build_policy::user_parameter_control) return false;
  if(user_pending()||k<5u||k>6u)return false;
  if(k==6u){std::array<uint16_t,33> check{};std::copy(clock.begin(),clock.end(),check.begin());
   if(rtc_seconds(check)<0){user.why="invalid HA time payload";return false;}
   if(expected_local){std::copy(expected_local->begin(),expected_local->end(),check.begin());if(rtc_seconds(check)<0){user.why="invalid expected local HA time";return false;}}
  }
  if(!user_context(k,now)){user.why="command held: supported qualified profile / idle session required";return false;}
  const auto r=user_rule(k);
  if(k==5u&&!is_atec&&!boost_idle(now)){
   if(itec_commands()&&(!boost_status_stamp||uint32_t(now-boost_status_stamp)>30000u)){
    flags[4]|=uint16_t(1u<<8);user.why="boost held: read-only status refresh requested; inspect panel and press again";
   }else user.why="boost held: current inactive status required";
   return false;
  }
  if(!user_image_ok(k,now)||!edit_alarm_ok(now)){
   if(!user_image_ok(k,now))begin_refresh(now,uint64_t(1)<<r.page,false);
   else request_alarm(now);
   user.why="command held: refresh required; inspect panel and press again";return false;
  }
  const auto&im=config_images[r.page];auto desired=im.words;int64_t rtc_expected=-1;
  if(k==5u){if(im.words[is_atec?19u:0u]!=1u){user.why="boost held: hot water not enabled";return false;}desired[r.offset]=1u;}
  else {std::copy(clock.begin(),clock.end(),desired.begin());if(rtc_seconds(desired)<0){user.why="invalid HA time payload";return false;}
   auto expected=desired;if(expected_local)std::copy(expected_local->begin(),expected_local->end(),expected.begin());
   rtc_expected=rtc_seconds(expected);if(rtc_expected<0){user.why="invalid expected local HA time";return false;}
  }
  user=UserEdit{};user.state=user_queued;user.key=k;user.page=r.page;user.qty=im.qty;user.stamp=im.stamp;user.began=now;
  user.baseline=im.words;user.desired=desired;user.original=im.words[r.offset];user.target=desired[r.offset];user.rtc_expected=rtc_expected;
  user.why=k==5u?(is_atec?"one-shot boost; await exact pull and controller boost-state readback":"one-shot boost; await exact pull and active runtime status"):(expected_local?"UTC payload; await controller LOCAL RTC readback":"local RTC payload; await controller LOCAL RTC readback");return true;
 }
 bool user_live(uint32_t now)const{
  if(!user_context(user.key,now)||!edit_alarm_ok(now)||!user_pending()||!user.stamp||uint32_t(now-user.stamp)>config_ttl||uint32_t(now-user.began)>=35000u)return false;
  if(user.key==5u&&!is_atec&&!boost_idle(now))return false;
  if(scalar_user_key(user.key)&&!user_target_ok(user.key,user_value(user.key,user.target),now))return false;
  const auto&im=config_images[user.page];
  // RTC is seven changing civil-time words, not a scalar setting. Permit only
  // bounded natural progression of the already controller-acknowledged image.
  if(user.key==6u){
   if(is_atec&&user.pulls==1u&&!im.stamp)return im.qty==user.qty&&im.words==user.baseline;
   return clock_progress(im,now);
  }
  // Second Atec pull is the already-authorized identical image; a contradictory controller export cancels it.
  if(is_atec&&user.pulls==1u)return im.qty==user.qty&&(im.words==user.baseline||im.words==user.desired);
  return im.qty==user.qty&&im.stamp&&uint32_t(now-im.stamp)<=config_ttl&&im.words==user.baseline;
 }
 uint16_t user_signal()const{return user.state==user_queued?uint16_t(1u<<(user.page%16u)):0u;}
 unsigned user_signal_word()const{return user.page<16u?1u:0u;}
 void user_mailbox(std::array<uint16_t,6>&out,uint32_t now)const{
  if(user_signal()&&user_live(now)){unsigned w=user_signal_word();out[w]|=user_signal();if(!is_atec)out[w+2u]|=user_signal();}
 }
 bool user_page_allowed(const Offer&o,uint16_t a,uint16_t c,uint32_t now)const{
  if(user.state!=user_signalled||!user_live(now)||o.kind!=user_edit_page||o.page!=int(user.page)||a!=cm930_transport::pages()[user.page].address||c!=user.qty||o.len!=5u+2u*c||o.bytes[0]!=15u||o.bytes[1]!=3u||o.bytes[2]!=2u*c)return false;
  for(unsigned k=0;k<c;++k)if(cm930_universal::be(o.bytes.data()+3u+2u*k)!=user.desired[k])return false;
  return true;
 }
 void user_readback(const Offer&o,uint32_t now){
  if(!user_pending()||o.page!=int(user.page))return;
  if(o.config.qty!=user.qty){user_fail("controller page geometry changed; inspect panel");return;}
  if(user.state==user_delivered){
   user_clear_verify(); // Controller-origin, ACKed export, not our own transmitted image.
   if(user.key==5u){
    if(is_atec){
     if(o.config.words==user.desired){user.state=user_confirmed;user.why="controller FC16 reports Atec boost active; verify panel";}
     else if(o.config.words==user.baseline)user.why="boost delivered; controller not yet reporting active; no repeat";
     else user_fail("Atec boost readback differs from authorized image; inspect panel");
    }else user.why="boost delivered; awaiting new active runtime status, not command-page ACK";
    return;}
   if(user.key==6u){const int64_t got=rtc_seconds(o.config.words),sent=user.rtc_expected;
    const int64_t elapsed=uint32_t(now-user.delivered_ms)/1000u;
    if(got>=0&&sent>=0&&got>=sent-2&&got<=sent+elapsed+2){user.state=user_confirmed;user.why="controller RTC matches sent local time; verify panel";}
    else {user_fail("controller RTC mismatch; restore time on panel; no retry");}return;}
   if(o.config.words==user.desired){user.state=user.restoring?user_restored:user_confirmed;user.why="controller FC16 matches full page; verify panel";}
   else {user_fail("controller FC16 mismatch; inspect panel; no retry");}return;}
  if(user.key==6u){auto im=o.config;im.stamp=now?now:1u;if(!clock_progress(im,now))user_fail("RTC changed unexpectedly before delivery; inspect panel");return;}
  if(is_atec&&user.pulls==1u){if(o.config.words!=user.baseline&&o.config.words!=user.desired)user_fail("controller changed during two-pull sequence; inspect panel");}
  else if(o.config.words!=user.baseline)user_fail("controller page changed before delivery; inspect panel");
 }
 std::string user_status()const{
  const char* names[]={"IDLE","STAGED","QUEUED","SIGNALLED","GAP","DELIVERED / not confirmed","CONFIRMED","INCONCLUSIVE / HELD","RESTORED"};
  if(user.key==5u&&!is_atec&&user.state==user_confirmed)return std::string("TOP-UP ACTIVE / verify boost on panel | ")+user.why;
  if(user.key==5u||user.key==6u)return std::string(names[user.state])+" | "+user_rule(user.key).name+" | "+user.why;
  char b[220];std::snprintf(b,sizeof(b),"%s | %s | original %d target %d | pulls %u/%u | %s",names[user.state],user_rule(user.key).name,user_value(user.key,user.original),user_value(user.key,user.target),user.pulls,is_atec?2u:1u,user.why);return b;
 }
 bool edit_pending()const{return edit.state==edit_queued||edit.state==edit_signalled||edit.state==edit_delivered||edit.state==edit_verify||edit.state==edit_gap;}
 void edit_clear_verify(){if(edit.verify_bit){flags[2]&=uint16_t(~edit.verify_bit);served[2]&=uint16_t(~edit.verify_bit);edit.verify_bit=0;}}
 void edit_fail(const char*r){if(edit.state==edit_staged||edit_pending()){edit_clear_verify();edit.state=edit_failed;edit.why=r;}}
 bool edit_profile()const{
  const bool supported=is_atec?cm930_transport::eligible_atec(version,model):(eligible(version,model)||legacy_profile());
  return supported&&ongoing&&!write_mode&&!write.pending()&&!user_pending();
 }
 bool edit_alarm_ok(uint32_t now)const{return edit_alarm_clear&&edit_alarm_stamp&&uint32_t(now-edit_alarm_stamp)<=300000u;}
 bool edit_context(uint32_t now)const{return edit_profile()&&phase==transport&&calendar_session(now)&&!resync_active&&!resync_pending&&!alarm_request_ms&&!write_mode&&!write.pending()&&!user_pending()&&flags[0]==0&&flags[1]==0&&flags[2]==0&&flags[3]==0;}
 static std::array<uint16_t,12> empty_record(){return {{0,0,0,31,12,0,0,0,31,12,0,0}};}
 static bool weekly_record(const std::array<uint16_t,12>&r){return r[0]==1u&&r[1]<60u&&r[2]<24u&&r[6]<60u&&r[7]<24u&&r[11]>0u&&r[11]<=127u&&r[2]*60u+r[1]>0u&&r[2]*60u+r[1]<r[7]*60u+r[6];}
 static bool valid_date(unsigned y,unsigned m,unsigned d,unsigned min_year=20u){
  if(y<min_year||y>99u||m<1u||m>12u||d<1u)return false;
  const unsigned md[]={31,28,31,30,31,30,31,31,30,31,30,31};return d<=md[m-1]+unsigned(m==2u&&y%4u==0u);
 }
 static bool date_record(const std::array<uint16_t,12>&r,unsigned min_year=20u){
  if(r[0]||r[11]||r[1]>=60u||r[2]>=24u||r[6]>=60u||r[7]>=24u||!valid_date(r[5],r[4],r[3],min_year)||!valid_date(r[10],r[9],r[8],min_year))return false;
  auto key=[](unsigned y,unsigned m,unsigned d,unsigned h,unsigned mi){return ((((y*13u+m)*32u+d)*24u+h)*60u+mi);};
  return key(r[5],r[4],r[3],r[2],r[1])<key(r[10],r[9],r[8],r[7],r[6]);
 }
 bool edit_record_ok(const std::array<uint16_t,12>&r)const{return calendar_empty(r)||weekly_record(r)||date_record(r,(is_atec||legacy_profile())?0u:20u);}
 uint16_t edit_derived_bitmap(unsigned f,unsigned slot,const std::array<uint16_t,12>&r)const{
  uint16_t bm=0;for(unsigned i=0;i<8u;++i){std::array<uint16_t,12>x{};for(unsigned k=0;k<12u;++k)x[k]=calendar_word(f*98u+i*12u+k);if(i==slot)x=r;if(!calendar_empty(x))bm=uint16_t((1u<<(i+1u))-1u);}return bm;
 }
 bool edit_load(unsigned f,unsigned slot,uint32_t now){
  if(edit_pending())return false;
  if(!edit_context(now)||calendar_count(now)!=12u){edit.why="load denied: qualified supported session and all calendar pages required";return false;}
  std::array<uint16_t,12> r{};bool set=false;
  if(!calendar_record(f,slot,now,r,set)||!edit_record_ok(r)||(!set&&!calendar_empty(r))){edit.why="load denied: invalid or inconsistent slot";return false;}
  if((is_atec||legacy_profile())&&(!set||calendar_empty(r))){edit.why="Atec/legacy: only existing programmed records; create/delete not validated";return false;}
  edit=CalendarEdit{};edit.state=edit_staged;edit.f=f;edit.slot=slot;edit.original=r;edit.before=r;edit.bitmap=calendar_word(f*98u+96u);edit.began=now;
  edit.why="loaded: record original on panel; choose weekly/date/delete action";
  if(!edit_alarm_ok(now)){
   request_alarm(now);
   edit.why="loaded: awaiting clear alarm page and fresh calendar; reload if changed";}return true;
 }
 bool edit_block_matches(uint32_t now)const{
  if(!calendar_block_ready(edit.f,now))return false;
  for(unsigned k=0;k<96u;++k){const unsigned off=edit.slot*12u;const uint16_t want=k>=off&&k<off+12u?edit.partial[k-off]:edit.block[k];if(calendar_word(edit.f*98u+k)!=want)return false;}return true;
 }
 bool edit_live(uint32_t now)const{
  if(is_atec&&edit.pulls==1u){
   // First delivery invalidates the page receipt; only the already authorized second identical image is eligible.
   if(!edit_context(now)||!edit_alarm_ok(now)||!calendar_page(int(edit.page))||!edit.page_stamp||uint32_t(now-edit.page_stamp)>calendar_ttl)return false;
   const auto&im=config_images[edit.page];
   if(im.qty!=33u||(im.words!=edit.baseline&&im.words!=edit.desired))return false;
   for(unsigned p=0;p<calendar_pages;++p)if(calendar_first+p!=edit.page&&!calendar_page_fresh(p,now))return false;
   for(unsigned k=0;k<96u;++k){const unsigned off=edit.slot*12u;
    const uint16_t got=calendar_word(edit.f*98u+k);
    if(k>=off&&k<off+12u){if(got!=edit.before[k-off]&&got!=edit.target[k-off])return false;}
    else if(got!=edit.block[k])return false;}
   return calendar_word(edit.f*98u+96u)==edit.bitmap;
  }
  return edit_context(now)&&edit_alarm_ok(now)&&calendar_count(now)==12u&&calendar_page(int(edit.page))&&edit_block_matches(now)&&calendar_word(edit.f*98u+96u)==edit.bitmap&&config_images[edit.page].qty==33u&&config_images[edit.page].words==edit.baseline;
 }
 bool edit_next_page(uint32_t now){
  if(!edit_context(now)||!edit_alarm_ok(now)||!edit_block_matches(now))return false;
  const unsigned off=edit.f*98u+edit.slot*12u;unsigned page=0;
  for(unsigned k=0;k<12u;++k)if(edit.partial[k]!=edit.target[k]){page=calendar_first+(off+k)/33u;break;}
  if(!page)return false;
  edit.page=page;edit.baseline=config_images[page].words;edit.desired=edit.baseline;edit.pulls=0;edit.gaps=0;edit.page_stamp=config_images[page].stamp;
  for(unsigned k=0;k<12u;++k)if(calendar_first+(off+k)/33u==page)edit.desired[(off+k)%33u]=edit.target[k];
  edit.state=edit_queued;edit.why=is_atec?"await first Atec signal and exact page pull":"await one mailbox and exact page pull";return true;
 }
 bool edit_arm_record(unsigned f,unsigned slot,const std::array<uint16_t,12>&desired,uint32_t now,bool restore=false){
  if constexpr (!::thermia_clean::native_build_policy::user_parameter_control) return false;
  if(edit_pending())return false;
  if(!edit_context(now)||!edit_alarm_ok(now)||calendar_count(now)!=12u){edit.why="apply held: fresh qualified calendar and clear alarm page required";return false;}
  if(edit.f!=f||edit.slot!=slot||(!restore&&edit.state!=edit_staged)||(restore&&edit.state!=edit_confirmed)){edit.why="apply held: load selected slot first (restore only after confirmation)";return false;}
  if(!restore&&uint32_t(now-edit.began)>300000u){edit_fail("staged edit expired; reload");return false;}
  std::array<uint16_t,12>r{};bool set=false;
  if(!calendar_record(f,slot,now,r,set)||r!=(restore?edit.target:edit.original)||calendar_word(f*98u+96u)!=edit.bitmap){edit.state=edit_failed;edit.why="controller record changed; reload / inspect panel";return false;}
  if(!edit_record_ok(desired)||desired==r){edit.why="invalid record or no change";return false;}
  const bool occ=calendar_empty(r)!=calendar_empty(desired);
  // U021: OEM shared page flags + Atec two-pulse upper-page precedent. Calendar acceptance is experimental.
  // Only already-programmed records; do not assume Eco occupancy semantics or atomic cross-page edits.
  if(is_atec||legacy_profile()){
   if(!set||calendar_empty(r)||calendar_empty(desired)||weekly_record(r)!=weekly_record(desired)){edit.why="Atec/legacy: existing same-type program only; no create/delete/convert";return false;}
   unsigned changed_page=99u;
   for(unsigned k=0;k<12u;++k)if(r[k]!=desired[k]){const unsigned pg=(f*98u+slot*12u+k)/33u;
    if(changed_page!=99u&&pg!=changed_page){edit.why="Atec/legacy: one changed calendar page per test; split edit or use panel";return false;}changed_page=pg;}
  }
  if(occ&&edit_derived_bitmap(f,slot,r)!=edit.bitmap){edit.why="occupancy semantics differ from Eco evidence; no create/delete";return false;}
  if(!restore&&calendar_empty(r)&&!calendar_empty(desired)){for(unsigned i=0;i<slot;++i){std::array<uint16_t,12>x{};bool used=false;if(!calendar_record(f,i,now,x,used)||calendar_empty(x)){edit.why="choose lowest empty slot";return false;}}}
  for(unsigned k=0;k<98u;++k)edit.block[k]=calendar_word(f*98u+k);
  edit.before=r;edit.partial=r;edit.target=desired;edit.occupancy_change=occ;edit.expected_bitmap=occ?edit_derived_bitmap(f,slot,desired):edit.bitmap;edit.restoring=restore;edit.began=now;edit.done=0;edit.total=0;
  unsigned last=99u;for(unsigned k=0;k<12u;++k)if(r[k]!=desired[k]){unsigned pg=(f*98u+slot*12u+k)/33u;if(pg!=last){++edit.total;last=pg;}}
  if(!edit_next_page(now)){edit.state=edit_failed;edit.why="cannot prepare first page";return false;}return true;
 }
 bool edit_arm(unsigned f,unsigned slot,unsigned start,unsigned end,unsigned days,uint32_t now,bool restore=false){
  if(restore)return edit_arm_record(f,slot,edit.original,now,true);
  if(start<1u||start>=end||end>1439u||!days||days>127u){edit.why="invalid weekly interval (00:01..23:59, no overnight) or days";return false;}
  std::array<uint16_t,12>r{{1,uint16_t(start%60u),uint16_t(start/60u),31,12,0,uint16_t(end%60u),uint16_t(end/60u),31,12,0,uint16_t(days)}};
  // Preserve non-semantic date words on an existing weekly record.
  if(weekly_record(edit.original)){r=edit.original;r[1]=start%60u;r[2]=start/60u;r[6]=end%60u;r[7]=end/60u;r[11]=days;}
  return edit_arm_record(f,slot,r,now);
 }
 bool edit_date(unsigned f,unsigned slot,unsigned start,unsigned end,unsigned from,unsigned to,uint32_t now){
  if(start>1439u||end>1439u||from>991231u||to>991231u)return false;
  std::array<uint16_t,12>r{{0,uint16_t(start%60u),uint16_t(start/60u),uint16_t(from%100u),uint16_t(from/100u%100u),uint16_t(from/10000u),uint16_t(end%60u),uint16_t(end/60u),uint16_t(to%100u),uint16_t(to/100u%100u),uint16_t(to/10000u),0}};
  if(!date_record(r,(is_atec||legacy_profile())?0u:20u)){edit.why="invalid date range (YYMMDD, check profile year range)";return false;}return edit_arm_record(f,slot,r,now);
 }
 uint16_t edit_signal()const{return edit.state==edit_queued?uint16_t(1u<<(edit.page-16u)):0u;}
 bool edit_page_allowed(const Offer&o,uint16_t a,uint16_t c,uint32_t now)const{
  if(edit.state!=edit_signalled||!edit_live(now)||uint32_t(now-edit.began)>=35000u||o.kind!=calendar_edit_page||c!=33u||o.page!=int(edit.page)||a!=cm930_transport::pages()[edit.page].address||o.len!=71u||o.bytes[0]!=15||o.bytes[1]!=3||o.bytes[2]!=66)return false;
  for(unsigned k=0;k<33u;++k){if(cm930_universal::be(o.bytes.data()+3+2*k)!=edit.desired[k])return false;}return true;
 }
 void edit_finish_page(uint32_t now){
  const uint16_t bm=calendar_word(edit.f*98u+96u);
  if(!edit_block_matches(now)||bm>255u||(!edit.occupancy_change&&bm!=edit.bitmap)||(edit.occupancy_change&&bm!=edit_derived_bitmap(edit.f,edit.slot,edit.partial))){edit_fail("controller bitmap/record mismatch; inspect panel; no retry");return;}
  edit.bitmap=bm;++edit.done;
  if(edit.partial!=edit.target){if(!edit_next_page(now))edit_fail("partial change; cannot prepare next page; restore on panel");return;}
  if(bm!=edit.expected_bitmap){edit_fail("final bitmap mismatch; inspect panel");return;}
  edit.state=edit.restoring?edit_restored:edit_confirmed;edit.why=edit.restoring?"original restored by controller FC16":"controller FC16 matches full record and occupancy; verify panel";
 }
 void edit_readback(const Offer&o,uint32_t now){
  if(edit.state==edit_verify&&o.page==int(edit.verify_page)&&(served[2]&edit.verify_bit)){
   edit_clear_verify();edit_finish_page(now);return;
  }
  if(is_atec&&edit_pending()&&edit.pulls==1u&&o.page==int(edit.page)){
   if(o.config.qty!=33u||(o.config.words!=edit.baseline&&o.config.words!=edit.desired))edit_fail("Atec export changed between pulls; inspect panel; no retry");
   return;
  }
  if(edit.state!=edit_delivered||o.page!=int(edit.page))return;
  if(is_atec)edit_clear_verify(); // post-delivery page read request, if still outstanding
  bool same=o.config.qty==33u;
  for(unsigned k=0;k<33u;++k){unsigned off=(edit.page-calendar_first)*33u+k;
   if(off<392u&&(off%98u==97u||(edit.occupancy_change&&off==edit.f*98u+96u)))continue;
   if(o.config.words[k]!=edit.desired[k])same=false;}
  if(!same){edit_fail("controller FC16 mismatch / inspect panel; no retry");return;}
  const unsigned off=edit.f*98u+edit.slot*12u;
  for(unsigned k=0;k<12u;++k)if(calendar_first+(off+k)/33u==edit.page)edit.partial[k]=edit.target[k];
  const unsigned bp=calendar_first+(edit.f*98u+96u)/33u;
  if((edit.occupancy_change||is_atec||legacy_profile())&&bp!=edit.page){edit.verify_page=bp;edit.verify_bit=uint16_t(1u<<(bp-16u));flags[2]|=edit.verify_bit;served[2]&=uint16_t(~edit.verify_bit);edit.state=edit_verify;edit.why="await fresh controller occupancy export before continuing";return;}
  edit_finish_page(now);
 }
 std::string edit_status()const{
  if(!edit_profile())return "Unavailable - use XTR editor or unsupported profile / discovery";
  const char *states[]={"IDLE","STAGED","QUEUED","SIGNALLED","DELIVERED / not confirmed","CONFIRMED","INCONCLUSIVE / HELD","RESTORED","VERIFY BITMAP","ATEC GAP"};
  char b[240];std::snprintf(b,sizeof(b),"%s | F%u slot %u | pages %u/%u | %s",states[edit.state],edit.f+1u,edit.slot+1u,edit.done,edit.total,edit.why);return b;
 }
 bool config_read_allowed(const Offer&o,uint16_t a,uint16_t c,uint32_t now)const{
  // During a read-only refresh, an already qualified same-session image may still
  // answer an exact pull until its original TTL. A refresh never renews its stamp.
  const bool continuous=ongoing&&qualified_once&&!write_mode;
  if(!active()||phase<exporting||!fw_seen||!product_seen||((resync_active||resync_pending)&&!continuous)||write.pending()||o.kind!=config_read||!config_scope(a,c)||!c||c>max_config_words||o.len!=5u+2u*c||o.bytes[0]!=15||o.bytes[1]!=3||o.bytes[2]!=2u*c)return false;
  if(continuous&&(!last_runtime||uint32_t(now-last_runtime)>60000u||!last_service||uint32_t(now-last_service)>30000u))return false;
  const int i=cm930_transport::page_index(a,c,is_atec);if(o.page!=i||!config_image_fresh(i,c,now))return false;
  const auto &p=config_images[i];
  // Atec top-up at 1060 is a command, never replay a nonzero command as a normal read.
  if(is_atec&&a==1040&&p.words[20]!=0)return false;
  if(!is_atec&&a==1070&&p.words[2]!=0)return false;
  for(unsigned j=0;j<c;++j)if(cm930_universal::be(o.bytes.data()+3+2*j)!=p.words[j])return false;
  return true;
 }
 bool arm_write(uint32_t now,int delta){return write_mode&&is_atec&&(version==220||version==310)&&cm930_transport::eligible_atec(version,model)&&phase==transport&&fw_seen&&product_seen&&!resync_active&&!resync_pending&&!alarm_request_ms&&!edit_pending()&&!user_pending()&&uint32_t(now-started)<=130000u&&tx<=175u&&arm_write_image(now,delta);}
 bool arm_write_image(uint32_t now,int delta){
  if constexpr (!::thermia_clean::native_build_policy::user_parameter_control) return false;if(!write.arm(now,delta))return false;config_images[0].stamp=0;return true;}
 bool setting_allowed(const Offer&o)const{
  if(!active()||phase!=transport||!fw_seen||!product_seen||!write_mode||!is_atec||!write.can_pull()||o.kind!=setting||o.len!=31||o.bytes[0]!=15||o.bytes[1]!=3||o.bytes[2]!=26)return false;
  for(unsigned i=0;i<cm930_atec_write::qty;++i)if(cm930_universal::be(o.bytes.data()+3+2*i)!=write.desired[i])return false;
  return true;
 }
 bool legacy_profile()const{return !is_atec&&eligible_legacy(version,model);}
 bool legacy_write_offer_allowed(const Offer&o,uint16_t a,uint16_t c,uint32_t now)const{
   if(!legacy_profile())return true;
   if(o.kind==setting)return false;
   if(o.kind==calendar_edit_page)return edit.total==1u&&!edit.occupancy_change&&edit_page_allowed(o,a,c,now);
   if(o.kind==user_edit_page)return user_profile(user.key)&&user_page_allowed(o,a,c,now);
   if(o.kind==mailbox){
    if(o.len!=17u||!mailbox_allowed(o,now))return false;
    const bool writing=cm930_universal::be(o.bytes.data()+3)||cm930_universal::be(o.bytes.data()+5);
    return !writing||(user_profile(user.key)&&user_signal()!=0u&&user_live(now))||
      (edit.total==1u&&!edit.occupancy_change&&edit_signal()!=0u&&edit_live(now));
   }
   return true;
 }
 bool matches_version(uint16_t raw)const{return is_atec?cm930_transport::version_matches(raw,version,hint):raw==version;}
 unsigned product_index()const{return cm930_transport::product_index(is_atec);}
 bool mailbox_allowed(const Offer&o,uint32_t now=0u)const{
  if(o.len!=17||o.kind!=mailbox||o.bytes[0]!=15||o.bytes[1]!=3||o.bytes[2]!=12)return false;
  auto expected=flags;
  if(alarm_request_ms){
   if(write_mode||write.pending()||edit_pending()||user_pending()||resync_active||resync_pending||flags[0]||flags[1]||flags[2]||flags[3])return false;
   if(!is_atec)expected[4]=uint16_t(1u<<7); // defer other runtime requests until alarm completes
  }
  if(write_mode&&is_atec&&phase==transport&&fw_seen&&product_seen&&!resync_active&&!resync_pending)expected[1]=write.signal();
  if(o.join)return false;
  const uint16_t sig=edit_signal();
  if(sig){if(!now||!edit_live(now)||uint32_t(now-edit.began)>=35000u)return false;expected[0]=sig;if(!is_atec)expected[2]|=sig;}
  const uint16_t us=user_signal();
  if(us){if(!now||sig||!user_live(now))return false;user_mailbox(expected,now);}
  if((expected[0]&&expected[0]!=sig&&!(us&&user_signal_word()==0u&&expected[0]==us))||
     (expected[1]&&(!write_mode||!is_atec||expected[1]!=cm930_atec_write::flag)&&!(us&&user_signal_word()==1u&&expected[1]==us)))return false;
  for(unsigned i=0;i<6;++i)if(cm930_universal::be(o.bytes.data()+3+2*i)!=expected[i])return false;
  return true;
 }
 uint64_t page_mask=0;std::array<uint16_t,6> flags{},served{};
 // Eco/iTec read-only resynchronization: at most four outstanding mapped configuration pages.
 // 31 requestable pages; the final bootstrap-only page is not required on retained rejoin.
 void modern_next_group(){
  if(is_atec||!resync_active||flags[2]||flags[3])return;
  const uint64_t scope=maintenance_refresh?refresh_scope:(full_config_mask()|refresh_scope);
  const auto group=ReadPolicy::next_group(scope,page_mask);
  for(unsigned i=0;i<31;++i)if(group&ReadPolicy::bit(i)){
    const unsigned word=i<16?3:2,bit=i%16;
    flags[word]|=uint16_t(1u<<bit);
  }
  if(!group){resync_active=false;if(!maintenance_refresh)refresh_scope=0;}
 }
 // U015: cache images used for FC03 have a 90s TTL. Schedule a refresh ahead of
 // expiry, not a 20-minute timer with an 18-minute stale window. Full Atec resync
 // is the captured path; modern only requests due pages in its existing <=4-bit groups.
 uint64_t refresh_allowed_mask(uint32_t now)const{
  return ReadPolicy::allowed(now,is_atec,full_config_mask(),refresh_failed_ms,page_refresh_failed_ms);
 }
 bool periodic_config_page(unsigned i)const{return ReadPolicy::periodic(i,is_atec);}
 uint64_t due_config_mask(uint32_t now)const{
  return ReadPolicy::due(now,is_atec,config_images,full_config_mask(),is_atec?0u:due_calendar_mask(now),failed_refresh_pages,retry_refresh_pages,refresh_allowed_mask(now));
 }
 bool begin_refresh(uint32_t now,uint64_t mask,bool all){
  if(!ongoing||!qualified_once||phase!=transport||write_mode||write.pending()||edit_pending()||user_pending()||resync_active||resync_pending||alarm_request_ms||flags[0]||flags[1]||flags[2]||flags[3]||!fw_seen||!product_seen||!mask)return false;
  if(is_atec||all){mask=full_config_mask();all=true;}
  refresh_scope=mask&refresh_allowed_mask(now)&requestable_config;if(!refresh_scope)return false;
  if(!is_atec&&all&&refresh_scope!=full_config_mask())all=false;
  maintenance_refresh=true;refresh_result="pending";
  ::thermia_clean::read_transaction::ReceiptLedger::revoke(page_mask,refresh_scope);resync_started=now;full_refresh=all;
  served[2]=served[3]=0;
  if(is_atec){resync_pending=true;flags=cm930_transport::atec_resync();served.fill(0);}
  else {resync_active=true;modern_next_group();}
  return true;
 }
 // Only maintenance may time out without revoking the session. Initial/retained
 // qualification still requires fresh evidence and retains its original deadlines.
 void finish_refresh(uint32_t now,bool timeout){
  if(!maintenance_refresh)return;
  uint64_t invalid_receipts=0;
  for(unsigned i=0;i<31u;++i)if((refresh_scope&page_mask)&(uint64_t(1)<<i)){
   const auto &im=config_images[i];const auto &q=cm930_transport::pages()[i];
   if(!im.stamp||!im.qty||im.qty>max_config_words||cm930_transport::page_index(q.address,im.qty,is_atec)!=int(i))invalid_receipts|=uint64_t(1)<<i;
  }
  const auto completed=ReadPolicy::finish(refresh_scope,page_mask,invalid_receipts,uint64_t(flags[3])|(uint64_t(flags[2])<<16),is_atec);
  const auto missing=completed.missing,requested_missing=completed.requested_missing;
  failed_refresh_pages|=requested_missing;retry_refresh_pages|=missing;
  // No successful completion based on a receipt bit without a complete image.
  ::thermia_clean::read_transaction::ReceiptLedger::revoke(page_mask,requested_missing);
  for(unsigned i=0;i<31u;++i)if((missing&~requested_missing)&(uint64_t(1)<<i))if(config_images[i].stamp)::thermia_clean::read_transaction::ReceiptLedger::credit(page_mask,uint64_t(1)<<i);
  for(unsigned i=0;i<31u;++i)if(requested_missing&(uint64_t(1)<<i)){config_images[i].stamp=0;page_refresh_failed_ms[i]=now?now:1u;}
  if(timeout||missing){refresh_failed_ms=now?now:1u;refresh_result="partial / stale pages / cooldown";}
  else {refresh_failed_ms=0;refresh_result="controller pages received";}
  // A modern full sweep is attempted once; only missing pages need a retry after cooldown.
  if(full_refresh&&(!is_atec||(!timeout&&!missing)))last_config_refresh=now?now:1u;
  maintenance_refresh=false;full_refresh=false;refresh_scope=0;resync_active=false;resync_pending=false;
  // Clear only the read flags owned by the finished maintenance transaction.
  flags[2]=flags[3]=0;served[2]=served[3]=0;
  if(is_atec){flags=cm930_transport::atec_idle();served.fill(0);}
 }
 bool display_register_available(uint16_t reg,uint32_t now)const{
  // New iTec circuit sensors depend on the exact OEM installation condition.
  // For a qualified foreign session, also require the relevant confirmed
  // configuration receipts (including failed-refresh exclusion).
  if(!is_atec&&(reg==2008u||reg==2063u)){
   return ::thermia_clean::universal::oem_itec_distribution_present(
    [&](uint16_t address,uint16_t& out){
     if(!display_register_available(address,now))return false;
     for(unsigned i=0;i<cm930_transport::config_n;++i){
      const auto& page=cm930_transport::pages()[i];const auto& im=config_images[i];
      if(address>=page.address&&uint32_t(address)<uint32_t(page.address)+im.qty){
       out=im.words[address-page.address];return true;
      }
     }
     return false;
    },reg==2063u);
  }
  for(unsigned i=0;i<cm930_transport::config_n;++i){
   const auto&q=cm930_transport::pages()[i];const unsigned qty=is_atec&&q.alt?q.alt:q.count;
   if(reg<q.address||uint32_t(reg)>=uint32_t(q.address)+qty)continue;
   const auto& im=config_images[i];
   // Display TTL is independent of the 90s write TTL. Less frequently requested
   // installation pages keep the existing one-hour observation limit.
   const uint32_t ttl=calendar_page(int(i))?static_cast<uint32_t>(calendar_ttl):periodic_config_page(i)?static_cast<uint32_t>(config_ttl):3600000u;
   return !(failed_refresh_pages&(uint64_t(1)<<i))&&im.stamp&&uint32_t(now-im.stamp)<=ttl&&uint32_t(reg)<uint32_t(q.address)+im.qty;
  }return true; // runtime uses its existing decoder TTL
 }
 bool request_alarm(uint32_t now){
  if(!ongoing||!qualified_once||phase!=transport||!calendar_session(now)||write_mode||write.pending()||edit_pending()||user_pending()||resync_active||resync_pending||alarm_request_ms||flags[0]||flags[1]||flags[2]||flags[3]||
    (alarm_failed_ms&&uint32_t(now-alarm_failed_ms)<refresh_backoff))return false;
  alarm_request_ms=now?now:1u;flags[4]|=uint16_t(1u<<7);served[4]&=uint16_t(~(1u<<7));return true;
 }
 void finish_alarm(uint32_t now,bool timeout){
  if(!alarm_request_ms){if(!timeout)alarm_failed_ms=0;return;}
  alarm_request_ms=0;flags[4]&=uint16_t(~(1u<<7));served[4]&=uint16_t(~(1u<<7));
  if(timeout){alarm_failed_ms=now?now:1u;edit_alarm_stamp=0;edit_alarm_clear=false;}
  else alarm_failed_ms=0;
 }
 std::array<uint8_t,max_reply> echo{};size_t echo_len=0;bool echo_consumed=false;
 bool active()const{return phase>=waiting&&phase<=transport;}
 // U037: one authorization boundary for every Universal profile. No reference replay fallback.
 // The local provider performs authorization; this function only transports its result.
 using ApprovalProvider=bool (*)(const uint8_t*,uint8_t*);
 bool approval_ready(uint32_t now,bool isolated)const{
  return phase==waiting&&!peer&&isolated&&witness&&uint32_t(now-witness)<=10000u;
 }
 bool build_private_approval(const uint8_t* req,size_t n,uint32_t now,bool isolated,
                             bool enabled,ApprovalProvider provider,std::array<uint8_t,21>&out)const{ return false; }
 void stop(const char*r){
  if(phase==stopped)return;
  write.cancel(r);edit_fail(r);user_fail(r);edit_alarm_stamp=0;edit_alarm_clear=false;phase=stopped;reason=r;stopped_since=0;
  stopped_challenge=stopped_challenge||std::strcmp(r,"new approval challenge during trial")==0;
 }
 bool arm(uint32_t now,uint16_t v,uint16_t m,uint32_t rs,uint32_t dr,uint32_t am,uint32_t sh,bool target_atec=false,uint16_t panel_hint=0,bool rejoin=false){
  if(!::thermia_clean::model_build::foreign_allowed(v,m)||used||peer||!(target_atec?cm930_transport::eligible_atec(v,m):(eligible(v,m)||eligible_legacy(v,m)))||!rx_seen||uint32_t(now-rx_seen)>10000u||!first_rx||uint32_t(now-first_rx)<15000u||sh)return false;
  if(target_atec||v!=version||m!=model)xt_observed_config=0;
  is_atec=target_atec;hint=panel_hint;allow_rejoin=rejoin;used=true;phase=waiting;reason="waiting for fresh controller approval offer";version=v;model=m;armed=now;source_floor=now;resync=rs;drops=dr;ambiguous=am;shadow=sh;witness=0;return true;
 }
 void tick(uint32_t now,bool abort,uint32_t rs,uint32_t dr,uint32_t am,uint32_t sh,bool schedule=true){
  if(!active())return;
  write.tick(now);
  if(abort||peer){stop("ABORT or foreign gateway");return;}
  // U031: never transmit on an uncertain RX event. Drops, ambiguity, CRC disagreement and
  // any interrupted semantic transaction remain nonrecoverable. A lone resync-counter event
  // may re-arm the explicitly selected ongoing route once, after 15s stable counters and fresh RX.
  if(dr!=drops||am!=ambiguous||sh!=shadow){stop("RX integrity changed");return;}
  if(rs!=resync){
   if(ongoing&&(qualified_once||(phase==waiting&&!challenge_seen))&&!recovery_used&&!integrity_recovery_used&&!write_mode&&!write.pending()&&!edit_pending()&&!user_pending()){
    resync=rs;stop("RX resync / clean requalification required");
   }else stop("RX integrity changed");
   return;
  }
  if(edit_pending()&&(uint32_t(now-edit.began)>=35000u||!edit_alarm_ok(now)||!calendar_session(now)||
    ((edit.state==edit_queued||edit.state==edit_signalled||edit.state==edit_gap)&&!edit_live(now))))edit_fail("timeout or stale/changed baseline; inspect panel; no retry");
  if(user_pending()&&(uint32_t(now-user.began)>=35000u||!edit_alarm_ok(now)||!calendar_session(now)||
    (user.state!=user_delivered&&!user_live(now))))user_fail("timeout or stale/changed baseline; inspect panel; no retry");
  if(alarm_request_ms&&uint32_t(now-alarm_request_ms)>=alarm_wait)finish_alarm(now,true);
  if(resync_pending&&uint32_t(now-resync_started)>10000u){if(maintenance_refresh)finish_refresh(now,true);else {stop("ATEC rejoin: no resync mailbox offer");return;}}
  if(resync_active&&uint32_t(now-resync_started)>=(is_atec?35000u:90000u)){
   if(maintenance_refresh)finish_refresh(now,true);
   else {if(!is_atec){stop("modern retained resync timeout");return;}
    if(ongoing){stop("ATEC resync timeout");return;}
    resync_active=false;flags=cm930_transport::atec_idle();}
  }
  if(is_atec&&phase==transport&&!resync_active&&last_runtime&&uint32_t(now-last_runtime)>60000u){stop("ATEC runtime stalled");return;}
  if(phase==waiting&&uint32_t(now-armed)>=300000u){stop("approval wait expired");return;}
  if(phase>=approval_sent&&!(ongoing&&qualified_once)&&(uint32_t(now-started)>=180000u||tx>=200u)){stop("bounded transport trial ended");return;}
  if(ongoing&&qualified_once){
   if(phase==transport){requal_since=0;if(!last_runtime||uint32_t(now-last_runtime)>60000u){stop("ongoing runtime stalled");return;}}
   else {if(!requal_since)requal_since=now?now:1u;if(uint32_t(now-requal_since)>=((resync_active||resync_pending)?100000u:30000u)){stop("ongoing requalification expired");return;}}
  }
  if(schedule&&ongoing&&qualified_once&&phase>=exporting&&!write_mode&&!write.pending()&&!edit_pending()&&!user_pending()&&!resync_active&&!resync_pending&&
     last_service&&uint32_t(now-last_service)<10000u){
    if(!edit_alarm_stamp||uint32_t(now-edit_alarm_stamp)>=alarm_refresh_age)request_alarm(now);
    const bool all=last_config_refresh&&uint32_t(now-last_config_refresh)>=full_refresh_age&&(is_atec||((refresh_allowed_mask(now)&full_config_mask())==full_config_mask()));
    const uint64_t due=all?full_config_mask():due_config_mask(now);
    if(due)begin_refresh(now,due,all);
  }
  if(phase==approval_sent&&uint32_t(now-started)>10000u){stop("no first controller export");return;}
  if(phase>=exporting&&uint32_t(now-(last_service?last_service:source_floor))>30000u)stop("native traffic stalled");
 }
 // Peer latch is maintained even while unarmed. One exact prompt self-echo is consumed at most once.
 void observe(const uint8_t*b,size_t n,uint32_t now){
  if(!crc_ok(b,n))return;
  rx_seen=now;
  if(!first_rx)first_rx=now?now:1u;
  if(challenge(b,n)){challenge_seen=true;if(phase!=off&&phase!=waiting)stopped_challenge=true;}
  if(peer_reply(b,n)){
   if(active()&&!echo_consumed&&echo_len==n&&uint32_t(now-tx_ms)<=100u&&std::equal(b,b+n,echo.begin())){echo_consumed=true;return;}
   peer=true;peer_ms=now;if(active())stop("foreign gateway reply");return;
  }
  if(phase==waiting&&allow_rejoin&&!challenge_seen){
   if(n==8&&b[0]==15&&b[1]==3&&cm930_universal::be(b+2)==0x0708&&cm930_universal::be(b+4)==6){
    if(!rejoin_poll||uint32_t(now-rejoin_poll)>=1000u){++rejoin_polls;rejoin_poll=now;}
   }
  }
  if(phase==waiting&&is_atec&&n==27&&b[0]==2&&b[1]==23&&cm930_universal::be(b+2)==0xa7f8&&(cm930_universal::be(b+4)==13||cm930_universal::be(b+4)==15)&&cm930_universal::be(b+6)==0xa80c&&cm930_universal::be(b+8)==7&&b[10]==14){
   // Atec controller-origin state, not the XTR-specific cold value predicate. Genuine approval still required.
   witness=now;
  }
  if(phase==waiting&&!is_atec&&n==27&&b[0]==2&&b[1]==23&&cm930_universal::be(b+2)==0xa7f8&&cm930_universal::be(b+4)==15&&cm930_universal::be(b+6)==0xa80c&&cm930_universal::be(b+8)==7&&b[10]==14){
   // U031: shared iTec controller-origin shape; presence, never authorization.
   // Both preparation and final owner require the genuine private provider for all Universal cold starts.
   witness=now;
  }
 }
 void identity(const cm930_universal::Words&w,const cm930_universal::Stamps&s,uint32_t now){
  if(!active())return;
  // Only observations from this explicit arm are authority. Lost provenance revokes writes.
  // Do not count past identity as current after the observer clears its stamps.
  const unsigned pi=product_index();
  bool fw_current=s[0]&&uint32_t(now-s[0])<=uint32_t(now-(source_floor?source_floor:armed))&&cm930_universal::recent(s[0],now,300000u);
  bool product_current=s[pi]&&uint32_t(now-s[pi])<=uint32_t(now-(source_floor?source_floor:armed))&&cm930_universal::recent(s[pi],now,3600000u);
  if((fw_seen&&!fw_current)||(product_seen&&!product_current)){
   if(ongoing&&qualified_once){stop("controller observation reset");invalidate_source(now);return;}
   invalidate_source(now);if(!active())return;fw_current=fw_current&&s[0]==now;product_current=product_current&&s[pi]==now;
  }
  // U022: runtime-version request bit (0864, includes 0867) is reasserted before
  // the 5-minute observational identity TTL. Never extend identity from our own TX.
  if(ongoing&&qualified_once&&!is_atec&&fw_current&&uint32_t(now-s[0])>=240000u)flags[4]|=uint16_t(1u<<8);
  // Contradictions abort even before first TX.
  if(fw_current){if(!matches_version(w[0])){stop("controller firmware mismatch");return;}fw_seen=true;}
  if(product_current){if(w[pi]!=model){stop("controller product mismatch");return;}product_seen=true;}
 }
 Offer prepare(const uint8_t*b,size_t n,uint32_t now,bool isolated,const uint8_t*approved_response=nullptr){
  Offer o;if(!active()||!crc_ok(b,n)||b[0]!=15||peer_reply(b,n))return o;
  if(challenge(b,n)){
   if(phase!=waiting){stop("new approval challenge during trial");return o;}
   if(!witness||uint32_t(now-witness)>10000u)return o;
   if(!isolated)return o;
   if(!approved_response){stop("approval provider unavailable or declined request");return o;}
   if(approved_response[0]!=15||approved_response[1]!=23||approved_response[2]!=16||!crc_ok(approved_response,21)){stop("invalid approval response");return o;}
   o.kind=auth;o.len=21;std::copy(approved_response,approved_response+21,o.bytes.begin());return o;
  }
  if(phase<approval_sent){
   // An already-approved session, not a cold-start shortcut. Actual 25 Sep Atec capture:
   // repeated runtime FC16 + mailbox offers while DCM absent, first runtime ACK, then resync poll.
   if(!(allow_rejoin&&!challenge_seen&&phase==waiting&&isolated&&rejoin_polls>=2&&rejoin_poll&&uint32_t(now-rejoin_poll)<=10000u&&
     b[1]==16&&n>=9))return o;
   const uint16_t a=cm930_universal::be(b+2),c=cm930_universal::be(b+4);const int i=cm930_transport::page_index(a,c,is_atec);
   if(i<int(cm930_transport::config_n)||i>=int(cm930_transport::config_n+cm930_transport::runtime_n)||b[6]!=2u*c||n!=9u+2u*c)return o;
   const bool version_page=a<=2151u&&uint32_t(a)+c>2151u;
   if(version_page&&!matches_version(cm930_universal::be(b+7+2u*(2151u-a)))){stop("rejoin firmware mismatch");return o;}
   // New modern path needs a fresh matching version witness before joining, never a challenge response shortcut.
   if(!is_atec&&((legacy_profile()&&!version_page)||(!fw_seen&&!version_page)))return o;
   o.kind=ack;o.join=true;o.page=i;o.len=8;std::copy(b,b+6,o.bytes.begin());seal(o.bytes.data(),o.len);return o;
  }
  if(b[1]==16&&n>=9){
   const uint16_t a=cm930_universal::be(b+2),c=cm930_universal::be(b+4);const int i=cm930_transport::page_index(a,c,is_atec);
   if(i<0||b[6]!=2u*c||n!=9u+2u*c){
    const bool boost_variant=eco8_commands()&&qualified_once&&fw_seen&&product_seen&&!resync_active&&!resync_pending&&
      user.key==5u&&user.pulls==1u&&(user.state==user_delivered||user.state==user_confirmed)&&uint32_t(now-user.began)<35000u&&
      a==1070u&&c>=3u&&c<=20u&&b[6]==2u*c&&n==9u+2u*c&&cm930_universal::be(b+11)==0u;
    if(boost_variant){
     if(!isolated){config_images[3].stamp=0;user_fail("alternate boost export not acknowledged; inspect panel");return o;}
     o.kind=ack;o.page=3;o.boost_variant=true;o.len=8;std::copy(b,b+6,o.bytes.begin());seal(o.bytes.data(),o.len);return o;
    }
    stop("unqualified FC16 geometry");return o;}
   if(phase==approval_sent&&a!=0x03e8){stop("first export not 03E8");return o;}
   // Do not ACK any identity page inconsistent with the configured target, even if observer resets.
   for(uint16_t reg:{uint16_t(is_atec?1340:1337),uint16_t(2151)})if(reg>=a&&uint32_t(reg)<uint32_t(a)+c){const auto raw=cm930_universal::be(b+7+2u*(reg-a));if(reg==2151?!matches_version(raw):raw!=model){stop("identity page mismatch");return o;}}
   if(is_atec&&a==cm930_atec_write::start&&c==cm930_atec_write::qty){
    o.has_image=true;for(unsigned j=0;j<c;++j)o.image[j]=cm930_universal::be(b+7+2*j);
    if(!isolated)write.observe_unacked(o.image);
   }
   // U034: cache every exact controller configuration page, not just write baselines.
   // config_scope/user_rule/edit_profile remain the independent outbound authority.
   if(i<int(cm930_transport::config_n)){
    if(c>max_config_words)return Offer{};
    o.config.qty=c;
    ::thermia_clean::read_transaction::copy_controller_words(b,c,o.config.words.data());
    auto &old=config_images[i];
    if(!isolated&&is_atec&&edit_pending()&&calendar_page(i)){edit_fail("Atec calendar export not acknowledged; inspect panel");old.stamp=0;::thermia_clean::read_transaction::ReceiptLedger::revoke(page_mask,uint64_t(1)<<i);if(phase==transport&&!qualified_once)phase=exporting;}
    if(!isolated&&user_pending()&&i==int(user.page)){user_fail("setting export not acknowledged; inspect panel");old.stamp=0;::thermia_clean::read_transaction::ReceiptLedger::revoke(page_mask,uint64_t(1)<<i);if(phase==transport&&!qualified_once)phase=exporting;}
    // Only skip normal changed-image invalidation for a valid isolated ticking
    // RTC in an explicitly armed command. Cache is updated only by commit.
    auto incoming_clock=o.config;incoming_clock.stamp=now?now:1u;
    const bool ticking_clock=isolated&&user_pending()&&user.key==6u&&i==int(user.page)&&clock_progress(incoming_clock,now);
    if(old.stamp&&(old.qty!=c||old.words!=o.config.words)&&!ticking_clock){old.stamp=0;::thermia_clean::read_transaction::ReceiptLedger::revoke(page_mask,uint64_t(1)<<i);if(phase==transport&&!qualified_once)phase=exporting;if(!isolated){write.cancel("configuration page changed without ACK / inspect panel");if(user_pending()&&i==int(user.page))user_fail("unacknowledged page changed; inspect panel");}}
   }
    if(itec_commands()&&a==0x0864u&&c==4u){
     if(!isolated){boost_status_stamp=0;if(user_pending()&&user.key==5u)user_fail("boost status not acknowledged; inspect panel");}
     else {o.boost_status_seen=true;o.boost_status_active=(cm930_universal::be(b+9)&4u)!=0u;}
    }
   if(a==0x085fu&&c==5u){
    o.alarm_page=true;o.alarm_clear=true;
    for(unsigned j=0;j<5u;++j)if(cm930_universal::be(b+7+2*j)!=0u)o.alarm_clear=false;
    if(!o.alarm_clear||!isolated){edit_alarm_stamp=0;edit_alarm_clear=false;edit_fail("alarm or unacknowledged alarm export; inspect panel");user_fail("alarm or unacknowledged alarm export; inspect panel");}
   }
   if(!isolated)return Offer{};
   o.kind=ack;o.page=i;o.len=8;std::copy(b,b+6,o.bytes.begin());seal(o.bytes.data(),o.len);
   return o;
  }
  if(b[1]==3&&n==8){
   if(cm930_universal::be(b+2)!=0x0708||cm930_universal::be(b+4)!=6){
    if(user_pending()&&cm930_universal::be(b+2)==cm930_transport::pages()[user.page].address){
     if(user.state==user_signalled&&isolated&&cm930_universal::be(b+4)==user.qty&&user_live(now)){
      o.kind=user_edit_page;o.page=int(user.page);o.len=5u+2u*user.qty;o.bytes[0]=15;o.bytes[1]=3;o.bytes[2]=uint8_t(2u*user.qty);
      for(unsigned j=0;j<user.qty;++j){o.bytes[3+2*j]=uint8_t(user.desired[j]>>8);o.bytes[4+2*j]=uint8_t(user.desired[j]);}
      seal(o.bytes.data(),o.len);if(user_page_allowed(o,cm930_universal::be(b+2),uint16_t(user.qty),now))return o;
     }
     if(!isolated)return Offer{};
     stop("user setting pull outside armed scope / inspect panel");return Offer{};
    }
    if(edit_pending()&&edit.page>=calendar_first&&edit.page<calendar_first+calendar_pages&&cm930_universal::be(b+2)==cm930_transport::pages()[edit.page].address){
     if(edit.state==edit_signalled&&isolated&&cm930_universal::be(b+4)==33u&&edit_live(now)){
      o.kind=calendar_edit_page;o.page=int(edit.page);o.len=71u;o.bytes[0]=15;o.bytes[1]=3;o.bytes[2]=66;
      for(unsigned j=0;j<33u;++j){o.bytes[3+2*j]=uint8_t(edit.desired[j]>>8);o.bytes[4+2*j]=uint8_t(edit.desired[j]);}
      seal(o.bytes.data(),o.len);if(edit_page_allowed(o,cm930_universal::be(b+2),33u,now))return o;
     }
     if(!isolated)return Offer{};
     // Do not send a second modified page, or substitute an unqualified image.
     stop("calendar pull outside armed scope / inspect panel");return Offer{};
    }
    if(write_mode&&is_atec&&phase==transport&&write.can_pull()&&cm930_universal::be(b+2)==cm930_atec_write::start&&cm930_universal::be(b+4)==cm930_atec_write::qty&&isolated){
      o.kind=setting;o.len=31;o.bytes[0]=15;o.bytes[1]=3;o.bytes[2]=26;
      for(unsigned j=0;j<cm930_atec_write::qty;++j){o.bytes[3+2*j]=uint8_t(write.desired[j]>>8);o.bytes[4+2*j]=uint8_t(write.desired[j]);}
      seal(o.bytes.data(),o.len);return o;
    }
    // Only exact known profile pages; no synthesized data or setting flag.
    const uint16_t a=cm930_universal::be(b+2),c=cm930_universal::be(b+4);const int i=cm930_transport::page_index(a,c,is_atec);
    if(config_scope(a,c)&&i>=0&&i<int(cm930_transport::config_n)&&c<=max_config_words){
     const bool continuous=ongoing&&qualified_once&&!write_mode&&!write.pending()&&fw_seen&&product_seen;
     if(continuous&&!isolated)return Offer{}; // no collision, no retrying an old slot
     if(continuous&&!config_image_fresh(i,c,now)){
      if(!is_atec&&config_images[i].qty&&config_images[i].qty!=c)return Offer{}; // different observed geometry; do not loop
      begin_refresh(now,uint64_t(1)<<i,false);return Offer{}; // await a new controller export, not a fabricated FC03 reply
     }
     if(continuous&&((is_atec&&a==1040u&&config_images[i].words[20]!=0u)||(!is_atec&&a==1070u&&config_images[i].words[2]!=0u)))return Offer{};
    if(isolated){
      o.kind=config_read;o.page=i;o.len=5u+2u*c;o.bytes[0]=15;o.bytes[1]=3;o.bytes[2]=uint8_t(2u*c);
      for(unsigned j=0;j<c;++j){o.bytes[3+2*j]=uint8_t(config_images[i].words[j]>>8);o.bytes[4+2*j]=uint8_t(config_images[i].words[j]);}
      seal(o.bytes.data(),o.len);if(config_read_allowed(o,a,c,now))return o;
     }
    }
    stop("non-mailbox FC03 refused: no qualified image or scope");return Offer{};
   }
   if(phase==approval_sent||!isolated)return o;
   o.kind=mailbox;o.len=17;o.bytes[0]=15;o.bytes[1]=3;o.bytes[2]=12;
   auto outgoing=flags; if(alarm_request_ms&&!is_atec)outgoing[4]=uint16_t(1u<<7); if(write_mode&&is_atec&&phase==transport&&fw_seen&&product_seen&&!resync_active&&!resync_pending)outgoing[1]=write.signal();
   if(edit_signal()){
    if(!edit_live(now)||uint32_t(now-edit.began)>=35000u)edit_fail("calendar baseline stale before mailbox");
    else {outgoing[0]=edit_signal();if(!is_atec)outgoing[2]|=edit_signal();}
   }
   if(user_signal()){if(!user_live(now))user_fail("user baseline stale before mailbox");else user_mailbox(outgoing,now);}
   for(unsigned i=0;i<6;++i){o.bytes[3+2*i]=uint8_t(outgoing[i]>>8);o.bytes[4+2*i]=uint8_t(outgoing[i]);}
   seal(o.bytes.data(),o.len);return o;
  }
  stop("unsupported gateway request");return o;
 }
 void commit(const Offer&o,uint32_t now){
  if(!active()||!o.len||o.kind==none)return;
  ++tx;tx_ms=now;last_service=now;echo=o.bytes;echo_len=o.len;echo_consumed=false;
  if(o.kind==auth){xt_observed_config=0;phase=approval_sent;started=now;flags=is_atec?cm930_transport::atec_idle():cm930_transport::modern_boot();return;}
  if(o.join){
   phase=exporting;started=now;rejoined=true;::thermia_clean::read_transaction::ReceiptLedger::credit(page_mask,uint64_t(1)<<o.page);last_runtime=now;
   if(is_atec){resync_pending=true;resync_started=now;flags=cm930_transport::atec_resync();}
   else {resync_active=true;resync_started=now;flags=cm930_transport::modern_boot();flags[3]=0;modern_next_group();}
   return;
  }
  if(o.kind==setting){config_images[0].stamp=0;write.page_sent();return;}
  if(o.kind==config_read)return; // never refresh controller provenance from our own reply
  if(o.kind==user_edit_page){failed_refresh_pages|=uint64_t(1)<<user.page;if(is_atec&&user.key==6u&&user.pulls==0u){user.baseline=config_images[user.page].words;user.stamp=config_images[user.page].stamp;}++user.pulls;user.delivered_ms=now;config_images[user.page].stamp=0;::thermia_clean::read_transaction::ReceiptLedger::revoke(page_mask,uint64_t(1)<<user.page);
   user.state=is_atec&&user.key!=5u&&user.pulls==1u?user_gap:user_delivered;user.why=user.state==user_gap?"first delivery; await two idle polls then second signal":"page delivered; awaiting controller FC16";
   if(is_atec&&user.state==user_delivered){const unsigned w=user.page<16u?3u:2u;const uint16_t bit=uint16_t(1u<<(user.page%16u));flags[w]|=bit;served[w]&=uint16_t(~bit);user.why="page delivered; read-only controller verification requested";}return;}
  if(o.kind==calendar_edit_page){
   ++edit.pulls;failed_refresh_pages|=uint64_t(1)<<edit.page;config_images[edit.page].stamp=0;::thermia_clean::read_transaction::ReceiptLedger::revoke(page_mask,uint64_t(1)<<edit.page);
   if(is_atec&&edit.pulls==1u){edit.state=edit_gap;edit.why="first Atec pull delivered; two idle polls before second signal";return;}
   edit.state=edit_delivered;edit.why="modified page delivered; awaiting controller FC16";
   if(is_atec){edit.verify_page=edit.page;edit.verify_bit=uint16_t(1u<<(edit.page-16u));flags[2]|=edit.verify_bit;served[2]&=uint16_t(~edit.verify_bit);}
   return; }
  if(o.kind==ack){
   if(o.boost_variant){config_images[3].stamp=0;::thermia_clean::read_transaction::ReceiptLedger::revoke(page_mask,uint64_t(1)<<3);if(!qualified_once)phase=exporting;return;}
   // U034: a configuration receipt is valid only after the actual ACK commit
   // has installed its complete, exact-shape controller image. Never clear a
   // request/cooldown based on a transport-only or image-less config offer.
   if(o.page<0||o.page>=int(cm930_transport::config_n+cm930_transport::runtime_n+1u))return;
   if(o.page<int(cm930_transport::config_n)){
    const auto &q=cm930_transport::pages()[o.page];
    if(!o.config.qty||o.config.qty>max_config_words||o.len!=8u||
       cm930_transport::page_index(q.address,o.config.qty,is_atec)!=o.page)return;
    auto &stored=config_images[o.page];
    if(!::thermia_clean::read_transaction::commit_owned_image(
       {cm930_universal::be(o.bytes.data()+2),cm930_universal::be(o.bytes.data()+4)},
       {q.address,o.config.qty},o.config.words.size(),stored.words.size(),stored.words.data(),
       stored.stamp,now?now:1u,[&](unsigned j){return o.config.words[j];}))return;
    stored.qty=o.config.qty;
   }
   if(o.has_image)write.observe(o.image,now);
   if(phase==approval_sent)phase=exporting;
   ::thermia_clean::read_transaction::ReceiptLedger::credit_maintenance(page_mask,failed_refresh_pages,retry_refresh_pages,uint64_t(1)<<o.page);
   if(o.page<31)page_refresh_failed_ms[o.page]=0;
   const uint16_t a=cm930_transport::pages()[o.page].address;
   if(o.alarm_page){finish_alarm(now,false);edit_alarm_stamp=now?now:1u;edit_alarm_clear=o.alarm_clear;if(!o.alarm_clear){edit_fail("controller alarm / inspect panel");user_fail("controller alarm / inspect panel");}}
   edit_readback(o,now);user_readback(o,now);
   if(o.boost_status_seen){boost_status_stamp=now?now:1u;boost_status_active=o.boost_status_active;
    if(boost_status_active&&user.key==5u&&user_pending()){
     if(user.state==user_delivered){user.state=user_confirmed;user.why="new controller top-up status active; verify boost on panel; no automatic stop";}
     else user_fail("boost already active before delivery; no retry");
    }
   }
   if(o.page>=int(cm930_transport::config_n)&&o.page<int(cm930_transport::config_n+runtime_required()))last_runtime=now;
   if(is_atec&&resync_active&&a==0x06f1){if(maintenance_refresh)finish_refresh(now,false);else {resync_active=false;flags=cm930_transport::atec_idle();}} // genuine resync last page
   if(!is_atec){
   if(resync_active&&o.page>=0&&o.page<31){
    const unsigned word=o.page<16?3u:2u,bit=unsigned(o.page)%16u;const uint16_t mask=uint16_t(1u<<bit);
    if((served[word]&mask)||(maintenance_refresh&&(refresh_scope&(uint64_t(1)<<o.page)))){flags[word]&=uint16_t(~mask);served[word]&=uint16_t(~mask);}
   }
   const uint16_t targets[]={0x03e8,0x07d0,0x07e4,0x07f8,0x080c,0x0820,0x0848,0x0864,0x0870,0x085f};
   const unsigned bits[]={0,0,1,2,3,4,6,8,9,7};
   for(unsigned i=0;i<10;++i)if(a==targets[i]){unsigned w=i?4:3;uint16_t mask=uint16_t(1u<<bits[i]);if(served[w]&mask){flags[w]&=uint16_t(~mask);served[w]&=uint16_t(~mask);}}
   modern_next_group();if(maintenance_refresh&&!resync_active)finish_refresh(now,false);
  }}else if(o.kind==mailbox){
   if(user.state==user_queued&&cm930_universal::be(o.bytes.data()+3u+2u*user_signal_word())==user_signal()){user.state=user_signalled;user.why="write signal delivered; await exact pull";}
   else if(user.state==user_gap&&++user.gaps==2u){user.state=user_queued;user.why="await second Atec write signal";}
   if(edit.state==edit_queued&&cm930_universal::be(o.bytes.data()+3)==edit_signal()){edit.state=edit_signalled;edit.why="write signal delivered; await exact page pull";}
   else if(is_atec&&edit.state==edit_gap&&++edit.gaps==2u){edit.state=edit_queued;edit.why="await second Atec write signal";}
   if(is_atec&&resync_pending){resync_pending=false;resync_active=true;resync_started=now;}++mailboxes;if(write_mode&&is_atec&&phase==transport&&fw_seen&&product_seen&&!resync_active&&!resync_pending)write.mailbox_sent();for(unsigned i=0;i<6;++i)served[i]|=uint16_t(flags[i]&cm930_universal::be(o.bytes.data()+3u+2u*i));}
  if((!qualified_once||phase==exporting)&&fw_seen&&product_seen&&mailboxes&&runtime_ready()&&config_ready()&&!resync_active&&!resync_pending){if(xt_profile()&&!rejoined&&!xt_observed_config)xt_observed_config=page_mask&all_config;if(phase!=transport&&(!qualified_once||full_refresh))last_config_refresh=now?now:1u;full_refresh=false;phase=transport;if(!qualified_once)recovery_used=false;qualified_once=true;}
 }
 unsigned count(unsigned start,unsigned n)const{unsigned c=0;for(unsigned i=start;i<start+n;++i)c+=unsigned((page_mask>>i)&1u);return c;}
 unsigned runtime_count()const{return count(cm930_transport::config_n,cm930_transport::runtime_n);}
 std::string status()const{char b[220];const char*p=phase==off?"OFF":phase==waiting?"WAIT":phase==approval_sent?"APPROVAL SENT":phase==exporting?"EXPORT":phase==transport?"TRANSPORT OBSERVED":"STOPPED";std::snprintf(b,sizeof(b),"%s | %s | cfg %u/32 observed (min %u), runtime %u/10 (core %u/%u), mailbox %u, TX %u | identity %u/%u",p,phase==stopped||phase==off?reason:legacy_profile()?(rejoined?(resync_active?"legacy retained resync beta":"legacy retained DCM / user test beta"):"legacy cold DCM / user test beta"):is_atec?(resync_pending?"ATEC rejoin awaiting resync":resync_active?"ATEC read-only resync":rejoined?"ATEC rejoin read-only":"ATEC cold read-only"):rejoined?(resync_active?"modern retained resync":"modern retained read-only"):"modern cold read-only",count(0,32),(rejoined||xt_profile())?31u:32u,runtime_count(),count(cm930_transport::config_n,runtime_required()),runtime_required(),mailboxes,tx,unsigned(fw_seen),unsigned(product_seen));return b;}
};
};

} // namespace thermia_clean::universal_rc3

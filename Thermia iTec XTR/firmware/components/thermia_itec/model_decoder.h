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
// Exact observed sentinel only; a fallback or panel hint is not exact identity.
 static bool observed_no_outdoor(const Words&w,const Stamps&s,uint32_t now,uint32_t bus){
  if(!bus_fresh(bus,now)||!recent(s[0],now,300000u)||!exact(w[0]))return false;
  const auto*p=profile_for(w[0]);
  const unsigned i=p->product_register==1337u?1u:2u;
  if(!recent(s[i],now,3600000u))return false;
  const char*name=model_for(map_for(w[0]),w[i]);
  return name&&std::strcmp(name,"iTec NO_OUTDOOR_UNIT")==0;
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
 // Indoor/installation data and historical counters remain available.
 // A configured absence of outdoor unit cannot qualify live outdoor readings.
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
   // 0865/082F are status words. Match the existing Monitor activity and
   // defrost/alarm validity checks; an all-ones sentinel is not active bits.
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
} // namespace

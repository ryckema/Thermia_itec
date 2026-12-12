#pragma once
// Universal RC3 passive decoder, MIT notice retained. No native session or write implementation.
#include "model_identity.h"
#include "model_geometry.h"
#include "parameter_registry.h"
#include "oem_alarm_registry.h"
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
 static bool eco8_reference(uint16_t v,uint16_t m){return Registry::eco8_reference_model(v,m);}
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
  return Registry::family_for(w[0],w[i])==Registry::Family::no_outdoor;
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
 if(Identity::source_boundary(b,n,now,bus!=0u,bus,ctrl!=0u,ctrl))return true;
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
  oem_dist1_curve,
  oem_dist1_minimum,
  oem_dist1_maximum,
  oem_dist1_plus5,
  oem_dist1_zero,
  oem_dist1_minus5,
  oem_dist2_curve,
  oem_dist2_minimum,
  oem_dist2_maximum,
  oem_dist2_plus5,
  oem_dist2_zero,
  oem_dist2_minus5,
  oem_ep_heat_delivered,
  oem_ep_heat_consumed,
  oem_ep_dhw_delivered,
  oem_ep_dhw_consumed,
  oem_ep_cool_delivered,
  oem_ep_cool_consumed,
  oem_ep_pool_delivered,
  oem_ep_pool_consumed,
  oem_ep_flow,
  oem_odu_com_error,
  oem_odu_error,
  oem_odu_status,
  oem_odu_fan2,
  oem_odu_compressor_status,
  oem_odu_fan_status,
  oem_odu_operation_status,
  oem_odu_unit_on,
  oem_odu_heating_mode,
  oem_odu_dhw_mode,
  oem_odu_cooling_mode,
  oem_odu_thermal_on,
  oem_odu_defrost_elapsed,
  oem_odu_defrost_duration,
  eco5_optimum_circ_flow,
  eco5_optimum_standby_flow,
  eco5_optimum_heat_max,
  eco5_optimum_heat_min,
  eco5_optimum_dhw_min,
  eco5_optimum_dhw_charge_max,
  eco5_optimum_dhw_charge_min,
  eco5_optimum_circ_delta,
  eco5_refrigerant_1,
  eco5_refrigerant_2,
  oem_buffer_target_min,
  oem_buffer_target_reduced,
  oem_relay_hub_b,
  oem_relay_hub_c,
  oem_relay_hub_d,
  oem_relay_exp_b,
  oem_relay_exp_d,
  oem_odu_high_pressure,
  key_count
};
static constexpr Descriptor eco5_optimum_descriptor(unsigned i){
 const auto& d=::thermia_clean::parameter_registry::eco5_optimum_reads[i];
 return {{{0,0,0,0,0},{0,0,0,0,0},{d.address,1,1.0f,-1,0},{0,0,0,0,0}},
          float(d.minimum),float(d.maximum)};
}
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
  {{{0,0,0,0,0},{0,0,0,0,0},{OemPowerLimitGeometry::enabled_word,1,1.0f,-1,0},{0,0,0,0,0}},0,1}, // install_power_limit_enabled
  {{{0,0,0,0,0},{0,0,0,0,0},{OemPowerLimitGeometry::limit_word,1,0.1f,-1,OemPowerLimitGeometry::enabled_word},{0,0,0,0,0}},0,25}, // svc_power_limit_kw
  {{{1020,0,1.0f,-1,0},{0,0,0,0,0},{1020,0,1.0f,-1,0},{0,0,0,0,0}},22,56}, // oem_dist1_curve
  {{{1021,0,1.0f,-1,0},{0,0,0,0,0},{1021,0,1.0f,-1,0},{0,0,0,0,0}},10,50}, // oem_dist1_minimum
  {{{1022,0,1.0f,-1,0},{0,0,0,0,0},{1022,0,1.0f,-1,0},{0,0,0,0,0}},40,85}, // oem_dist1_maximum
  {{{1023,0,1.0f,-1,0},{0,0,0,0,0},{1023,0,1.0f,-1,0},{0,0,0,0,0}},-5,5}, // oem_dist1_plus5
  {{{1024,0,1.0f,-1,0},{0,0,0,0,0},{1024,0,1.0f,-1,0},{0,0,0,0,0}},-5,5}, // oem_dist1_zero
  {{{1025,0,1.0f,-1,0},{0,0,0,0,0},{1025,0,1.0f,-1,0},{0,0,0,0,0}},-5,5}, // oem_dist1_minus5
  {{{1040,0,1.0f,-1,0},{0,0,0,0,0},{1040,0,1.0f,-1,0},{0,0,0,0,0}},22,56}, // oem_dist2_curve
  {{{1041,0,1.0f,-1,0},{0,0,0,0,0},{1041,0,1.0f,-1,0},{0,0,0,0,0}},10,50}, // oem_dist2_minimum
  {{{1042,0,1.0f,-1,0},{0,0,0,0,0},{1042,0,1.0f,-1,0},{0,0,0,0,0}},40,85}, // oem_dist2_maximum
  {{{1043,0,1.0f,-1,0},{0,0,0,0,0},{1043,0,1.0f,-1,0},{0,0,0,0,0}},-5,5}, // oem_dist2_plus5
  {{{1044,0,1.0f,-1,0},{0,0,0,0,0},{1044,0,1.0f,-1,0},{0,0,0,0,0}},-5,5}, // oem_dist2_zero
  {{{1045,0,1.0f,-1,0},{0,0,0,0,0},{1045,0,1.0f,-1,0},{0,0,0,0,0}},-5,5}, // oem_dist2_minus5
  {{{0,0,0,0,0},{0,0,0,0,0},{2040,1,0.1f,-1,1347},{0,0,0,0,0}},0,6553.5f}, // oem_ep_heat_delivered
  {{{0,0,0,0,0},{0,0,0,0,0},{2041,1,0.1f,-1,1347},{0,0,0,0,0}},0,6553.5f}, // oem_ep_heat_consumed
  {{{0,0,0,0,0},{0,0,0,0,0},{2042,1,0.1f,-1,1347},{0,0,0,0,0}},0,6553.5f}, // oem_ep_dhw_delivered
  {{{0,0,0,0,0},{0,0,0,0,0},{2043,1,0.1f,-1,1347},{0,0,0,0,0}},0,6553.5f}, // oem_ep_dhw_consumed
  {{{0,0,0,0,0},{0,0,0,0,0},{2044,1,0.1f,-1,1347},{0,0,0,0,0}},0,6553.5f}, // oem_ep_cool_delivered
  {{{0,0,0,0,0},{0,0,0,0,0},{2045,1,0.1f,-1,1347},{0,0,0,0,0}},0,6553.5f}, // oem_ep_cool_consumed
  {{{0,0,0,0,0},{0,0,0,0,0},{2046,1,0.1f,-1,1347},{0,0,0,0,0}},0,6553.5f}, // oem_ep_pool_delivered
  {{{0,0,0,0,0},{0,0,0,0,0},{2047,1,0.1f,-1,1347},{0,0,0,0,0}},0,6553.5f}, // oem_ep_pool_consumed
  {{{0,0,0,0,0},{0,0,0,0,0},{2048,1,0.1f,-1,1347},{0,0,0,0,0}},0,6553.5f}, // oem_ep_flow
  {{{2028,0,1.0f,-1,0},{0,0,0,0,0},{2028,0,1.0f,-1,0},{0,0,0,0,0}},-32768,32767}, // oem_odu_com_error
  {{{2029,0,1.0f,-1,0},{0,0,0,0,0},{2029,0,1.0f,-1,0},{0,0,0,0,0}},-32768,32767}, // oem_odu_error
  {{{2036,0,1.0f,-1,0},{0,0,0,0,0},{2036,0,1.0f,-1,0},{0,0,0,0,0}},-32768,32767}, // oem_odu_status
  {{{2092,0,1.0f,-1,0},{0,0,0,0,0},{2092,0,1.0f,-1,0},{0,0,0,0,0}},0,32767}, // oem_odu_fan2
  {{{2094,4,1.0f,0,0},{0,0,0,0,0},{2094,4,1.0f,0,0},{0,0,0,0,0}},0,1}, // oem_odu_compressor_status
  {{{2094,4,1.0f,2,0},{0,0,0,0,0},{2094,4,1.0f,2,0},{0,0,0,0,0}},0,1}, // oem_odu_fan_status
  {{{2095,0,1.0f,-1,0},{0,0,0,0,0},{2095,0,1.0f,-1,0},{0,0,0,0,0}},-32768,32767}, // oem_odu_operation_status
  {{{2095,4,1.0f,0,0},{0,0,0,0,0},{2095,4,1.0f,0,0},{0,0,0,0,0}},0,1}, // oem_odu_unit_on
  {{{2095,4,1.0f,5,0},{0,0,0,0,0},{2095,4,1.0f,5,0},{0,0,0,0,0}},0,1}, // oem_odu_heating_mode
  {{{2095,4,1.0f,6,0},{0,0,0,0,0},{2095,4,1.0f,6,0},{0,0,0,0,0}},0,1}, // oem_odu_dhw_mode
  {{{2095,4,1.0f,7,0},{0,0,0,0,0},{2095,4,1.0f,7,0},{0,0,0,0,0}},0,1}, // oem_odu_cooling_mode
  {{{2095,4,1.0f,9,0},{0,0,0,0,0},{2095,4,1.0f,9,0},{0,0,0,0,0}},0,1}, // oem_odu_thermal_on
  {{{2172,0,1.0f,-1,0},{0,0,0,0,0},{2172,0,1.0f,-1,0},{0,0,0,0,0}},0,32767}, // oem_odu_defrost_elapsed
  {{{2173,0,1.0f,-1,0},{0,0,0,0,0},{2173,0,1.0f,-1,0},{0,0,0,0,0}},0,32767}, // oem_odu_defrost_duration
  eco5_optimum_descriptor(0u), // eco5_optimum_circ_flow
  eco5_optimum_descriptor(1u), // eco5_optimum_standby_flow
  eco5_optimum_descriptor(2u), // eco5_optimum_heat_max
  eco5_optimum_descriptor(3u), // eco5_optimum_heat_min
  eco5_optimum_descriptor(4u), // eco5_optimum_dhw_min
  eco5_optimum_descriptor(5u), // eco5_optimum_dhw_charge_max
  eco5_optimum_descriptor(6u), // eco5_optimum_dhw_charge_min
  eco5_optimum_descriptor(7u), // eco5_optimum_circ_delta
  // OEM formulas in both iTec profiles; captured valid data on Eco5 only.
  // XTR historical data contradicts universal interpretation of 2082.
  {{{0,0,0,0,0},{0,0,0,0,0},{2082,0,0.1f,-1,0},{0,0,0,0,0}},-80,160}, // eco5_refrigerant_1
  {{{0,0,0,0,0},{0,0,0,0,0},{2084,0,0.1f,-1,0},{0,0,0,0,0}},-80,160}, // eco5_refrigerant_2
  // OEM indoor runtime: direct signed targets and raw byte-sized relay masks.
  // Zero is a reported value; no relay-bit meaning is inferred here.
  {{{2130,0,1.0f,-1,0},{0,0,0,0,0},{2130,0,1.0f,-1,0},{0,0,0,0,0}},-80,160}, // oem_buffer_target_min
  {{{2131,0,1.0f,-1,0},{0,0,0,0,0},{2131,0,1.0f,-1,0},{0,0,0,0,0}},-80,160}, // oem_buffer_target_reduced
  {{{2013,1,1.0f,-1,0},{0,0,0,0,0},{2013,1,1.0f,-1,0},{0,0,0,0,0}},0,255}, // oem_relay_hub_b
  {{{2014,1,1.0f,-1,0},{0,0,0,0,0},{2014,1,1.0f,-1,0},{0,0,0,0,0}},0,255}, // oem_relay_hub_c
  {{{2015,1,1.0f,-1,0},{0,0,0,0,0},{2015,1,1.0f,-1,0},{0,0,0,0,0}},0,255}, // oem_relay_hub_d
  {{{2074,1,1.0f,-1,0},{0,0,0,0,0},{2074,1,1.0f,-1,0},{0,0,0,0,0}},0,255}, // oem_relay_exp_b
  {{{2075,1,1.0f,-1,0},{0,0,0,0,0},{2075,1,1.0f,-1,0},{0,0,0,0,0}},0,255}, // oem_relay_exp_d
  // Both OEM releases use direct signed 2096 and describe bar. Local XTR
  // logs show raw 110/111 and the established pressure display 11.0/11.1.
  // Preserve OEM raw reporting without asserting a physical unit or applying
  // an unproven universal scale; existing pressure telemetry stays unchanged.
  {{{2096,0,1.0f,-1,0},{0,0,0,0,0},{2096,0,1.0f,-1,0},{0,0,0,0,0}},0,32767}, // oem_odu_high_pressure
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
// Significant *configuration* registers used by the existing iTec
// telemetry decoder. Reuse its model/version filters and optional hydraulic
// predicates. Runtime delivery, passive-only words, and transport admission
// are deliberately outside this planning scope.
static constexpr bool eco5_refrigerant_key(Key key){return key==eco5_refrigerant_1||key==eco5_refrigerant_2;}
// Reuse the existing native extended runtime receipt and selected-session gate.
static constexpr bool oem_indoor_runtime_key(Key key){return key>=oem_buffer_target_min&&key<=oem_relay_exp_d;}
static constexpr bool extended_itec_key(Key key){return (key>=oem_dist1_curve&&key<=oem_odu_defrost_duration)||eco5_refrigerant_key(key)||oem_indoor_runtime_key(key)||key==oem_odu_high_pressure;}
static constexpr bool eco5_optimum_key(Key key){return key>=eco5_optimum_circ_flow&&key<=eco5_optimum_circ_delta;}
static constexpr bool extended_itec_curve(Key key){return key>=oem_dist1_curve&&key<=oem_dist2_minus5;}
static constexpr bool extended_itec_odu(Key key){return (key>=oem_odu_com_error&&key<=oem_odu_defrost_duration)||key==oem_odu_high_pressure;}
static constexpr bool extended_itec_energy(Key key){return key>=oem_ep_heat_delivered&&key<=oem_ep_flow;}
// One version rule for both configuration demand and presentation. These
// are OEM field-availability thresholds, not a native transport permission.
static constexpr bool itec_config_version_applicable(Key key,uint16_t v){
 return !( (key==install_zoning&&v<231u)||(key==install_energy_performance&&v<241u)||
           (key==svc_aux_max_with_compressor&&v<242u) );
}
static constexpr bool power_limit_key(Key key){return key==install_power_limit_enabled||key==svc_power_limit_kw;}
static bool itec_config_descriptor_applicable(Key key,uint16_t v,uint16_t product){
 if(eco5_optimum_key(key))return ::thermia_clean::parameter_registry::eco5_optimum_profile(v,product);
 if(key>=svc_xtr_heat_start&&key<=svc_xtr_optimum_dhw_charge_min)
  return Registry::xtr_model(v,product);
 if(key>=eco_heat_start&&key<=eco_defrost_priority)return cm930_universal::eco8_reference(v,product);
 if(!itec_config_version_applicable(key,v))return false;
 // Passive-only fields are not a native geometry expansion.
 if(power_limit_key(key))return false;
 if(eco5_refrigerant_key(key)||oem_indoor_runtime_key(key)||key==oem_odu_high_pressure)return false; // runtime only, no configuration demand
 return true;
}
template<class ReadWord,class VisitWord> static uint64_t itec_config_read_scope(uint16_t v,uint16_t product,ReadWord&& read,VisitWord&& visit){
 using ::thermia_clean::parameter_registry::config_page_bit;
 const int i=index(v);
 if((i!=0&&i!=2)||!cm930_universal::exact(v))return 0;
 if(!Registry::itec_outdoor(v,product))return 0;
 uint64_t scope=0;
 auto condition=[&](uint16_t reg,uint16_t& out){
  const auto bit=config_page_bit(reg);scope|=bit;
  return bit&&read(reg,out);
 };
 for(unsigned j=0;j<key_count;++j){
  const auto key=static_cast<Key>(j);
  if(!itec_config_descriptor_applicable(key,v,product))continue;
  const auto& f=descriptors()[j].fields[i];
  if(!f.reg)continue;
  uint16_t q=0;
  if(f.require_positive&&(!condition(f.require_positive,q)||q==0||q>=32768u||
     ((key>=atec_buffer_temp&&key<=hydraulic_buffer_calibration)&&q!=1u)||
     ((key>=svc_cooling_desired&&key<=svc_cooling_room_sensor)&&q>2u)))continue;
  const bool dist1=key==itec_distribution1_temp||key==hydraulic_distribution1_target||key==hydraulic_distribution1_constant;
  const bool dist2=key==itec_distribution2_temp||key==hydraulic_distribution2_target||key==hydraulic_distribution2_constant;
  if((dist1||dist2)&&!oem_distribution_configured(condition,false,dist2,
     key==hydraulic_distribution1_constant||key==hydraulic_distribution2_constant))continue;
  if(extended_itec_curve(key)&&!oem_itec_distribution_curve_configured(condition,key>=oem_dist2_curve))continue;
  const auto bit=config_page_bit(f.reg);
  scope|=bit;
  if(bit)visit(f.reg);
 }
 return scope;
}
template<class ReadWord> static uint64_t itec_config_read_scope(uint16_t v,uint16_t product,ReadWord&& read){
 return itec_config_read_scope(v,product,read,[](uint16_t){});
}
// Shared projection from already recognized identity and current-source words.
// The caller retains all transport and receipt authority.
template<class ReadWord> static ::thermia_clean::parameter_registry::OemConfigDemand
derive_itec_config_demand(uint16_t version,uint16_t model,bool legacy,bool xtr,
                         uint64_t topology,ReadWord&& read){
  using namespace ::thermia_clean::parameter_registry;
  OemConfigDemand plan{};
  // A direct projection caller must not manufacture ready/installation
  // demand for unknown, no-outdoor or ATEC identities. Native callers
  // still need their independent current-session/receipt checks.
  if(!Registry::itec_outdoor(version,model)||
     legacy!=Registry::legacy_itec_model(version,model)||
     xtr!=Registry::xtr_model(version,model))return plan;
  plan.identity=true;
  const auto read_condition=[&](uint16_t address,uint16_t& value,bool primary){
    const auto bit=config_page_bit(address);
    if(!bit)return false;
    const bool present=read(address,value,primary);
    if(!present)plan.missing_conditions|=bit;
    return present;
  };
  const auto read_target=[&](uint16_t address,bool primary){
    const auto bit=config_page_bit(address);uint16_t value=0;
    if(bit&&!read(address,value,primary))plan.missing_values|=bit;
  };
  const auto condition=[&](uint16_t a,uint16_t& v){return read_condition(a,v,false);};
  const auto target=[&](uint16_t a){read_target(a,false);};
  const auto service_condition=[&](uint16_t a,uint16_t& v){return read_condition(a,v,xtr);};
  const auto service_target=[&](uint16_t a){read_target(a,xtr);};
  plan.scope=oem_user_read_scope(condition,target)|oem_service_read_scope(legacy,service_condition,service_target,xtr)|
    itec_config_read_scope(version,model,condition,target);
  plan.excluded=plan.scope&~topology;
  return plan;
}
 // Keep exact page shape and strict freshness from the caller's source.
 // Coherence uses the same word-stamp comparator as native receipt views.
 template<class Source> static bool coherent_source_page(const Source& c,uint16_t start,uint16_t count,uint32_t now,uint32_t ttl){
  const uint32_t stamp=c.stamp_at(start);
  return c.has(start,count,now)&&cm930_universal::recent(stamp,now,ttl)&&
   coherent_receipt_span(count,stamp,[&](unsigned j){return c.stamp_at(uint16_t(start+j));},[](unsigned){return true;});
 }
 template<class Source> static bool eco5_refrigerant_current(const Source& c,const Words&w,const Stamps&s,uint16_t v,uint32_t now){
  if(w[0]!=v||!::thermia_clean::parameter_registry::eco5_optimum_profile(v,w[1])||
     !cm930_universal::recent(s[1],now,3600000u))return false;
  constexpr uint16_t start=2080u,count=18u;
  return coherent_source_page(c,start,count,now,90000u);
 }
 template<class Source> static bool coherent_runtime_word(const Source& c,uint16_t reg,uint32_t now){
  for(const auto& pg:ObservedGeometry::data){
   if(pg.address<2000u||reg<pg.address||uint32_t(reg)>=uint32_t(pg.address)+pg.count)continue;
   return coherent_source_page(c,pg.address,pg.count,now,90000u);
  }
  return false;
 }
// Same decoder for passive observations and native owned controller images.
template<class Source>
static float value(Key key,const Source&c,const Words&w,const Stamps&s,uint32_t now,uint32_t bus,uint16_t hint){
 const auto v=qualified_version(w,s,now,bus,hint);const int i=index(v);
 if(i<0||unsigned(key)>=key_count)return missing();
 // Candidate XTR family readback: exact observed identity and coherent full page.
 // This decoder does not grant parameter writes or establish session ownership.
 if(key>=svc_xtr_heat_start&&key<=svc_xtr_optimum_dhw_charge_min){
   if(w[0]!=v||!Registry::xtr_model(v,w[1])||
      !cm930_universal::recent(s[1],now,3600000u))return missing();
   const uint16_t start=key<=svc_xtr_heating_time?0x042eu:0x0492u;
   const uint16_t count=key<=svc_xtr_heating_time?15u:11u;
   if(!coherent_source_page(c,start,count,now,300000u))return missing();
 }
 // Eco5 candidate: same captured full page and exact observed identity.
 // No hinted identity, partial ATEC-shaped page or cross-model promotion.
 if(eco5_optimum_key(key)){
   if(w[0]!=v||!::thermia_clean::parameter_registry::eco5_optimum_profile(v,w[1])||
      !cm930_universal::recent(s[1],now,3600000u))return missing();
   constexpr uint16_t start=0x0492u,count=11u;
   if(!coherent_source_page(c,start,count,now,300000u))return missing();
 }
 // These two runtime values require the actual captured identity and coherent page.
 if(eco5_refrigerant_key(key)&&!eco5_refrigerant_current(c,w,s,v,now))return missing();
 // OEM modern iTec configuration availability is version dependent.
 if(!itec_config_version_applicable(key,v))return missing();
 // OEM power limiting requires an actual >=2.4.2 version receipt, not a panel hint.
 // Neither mapping creates register receipts or expands native page geometry.
 if(power_limit_key(key)&&(v<242u||w[0]!=v))return missing();
 // Indoor/installation data and historical counters remain available.
 // A configured absence of outdoor unit cannot qualify live outdoor readings.
 if(((key>=condenser_in&&key<=suction)||key==defrost_odu||key==itec_odu_setpoint||key==itec_odu_limit_ratio)&&
    cm930_universal::observed_no_outdoor(w,s,now,bus))return missing();
 if(key>=eco_heat_start&&key<=eco_defrost_priority&&
    (!cm930_universal::recent(s[1],now,3600000u)||!cm930_universal::eco8_reference(v,w[1])))return missing();
 // New OEM mappings require exact iTec identity, not a hint, and the
 // actual optional installation data; legacy/ATEC fields remain absent.
 if(extended_itec_key(key)){
   if((i!=0&&i!=2)||w[0]!=v||!cm930_universal::recent(s[1],now,3600000u)||
      (!oem_indoor_runtime_key(key)&&cm930_universal::observed_no_outdoor(w,s,now,bus)))return missing();
   if(extended_itec_curve(key)&&!oem_itec_distribution_curve_configured(
       [&](uint16_t reg,uint16_t& out){return c.get(reg,now,out);},key>=oem_dist2_curve))return missing();
 }
 const auto& d=descriptors()[key];const auto& f=d.fields[i];uint16_t raw=0,q=0;
 if(!f.reg||!c.get(f.reg,now,raw))return missing();
 // Modern Connect exposes 2096 only at actual firmware >= 2.4.0.
 // Exact observed identity is already enforced by the extended iTec gate.
 // The complete existing ODU page is required; no new native request.
 if(key==oem_odu_high_pressure&&((i==2&&v<240u)||!coherent_runtime_word(c,f.reg,now)))return missing();
 if(oem_indoor_runtime_key(key)&&!coherent_runtime_word(c,f.reg,now))return missing();
 // 0xffff is already rejected as invalid ODU bitfield data by the
 // existing bit decoder. Raw error/status words retain the OEM signed
 // encoding; no invented fault-code enumeration or fan-count heuristic.
 if(key==oem_odu_operation_status&&raw==0xffffu)return missing();
 // ODU status/configuration is meaningful only for an identified, installed iTec outdoor unit.
 if(key>=itec_odu_fourway_status&&key<=itec_odu_split_code){
   if(!cm930_universal::recent(s[1],now,3600000u)||
      cm930_universal::observed_no_outdoor(w,s,now,bus)||raw==0xffffu)return missing();
 }
 // Modern iTec stage codes differ from the legacy/ATEC 0..8 enumeration.
 if(key==svc_aux_max_step&&i==2&&raw>6u)return missing();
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
   // 2094 also carries outdoor-unit bitfields; an invalid all-ones word
   // must not publish the new compressor/fan bits as active.
   if((f.reg==2149u||f.reg==2150u||f.reg==2094u||f.reg==2095u)&&raw==0xffffu)return missing();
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
   const unsigned xtr_multiplier=Registry::xtr_current_multiplier(v,w[1]);
   const bool twice=xtr_multiplier?xtr_multiplier==2u:
     i==0?(v<200?in_codes(w[1],legacy1,3):in_codes(w[1],legacy2,7)):in_codes(w[1],modern,16);
   if(twice)x*=2;
 }
 x*=f.scale;
 return x>=d.lo&&x<=d.hi?x:missing();
}
// Observation-only projection for native HA profiles. Both settings and
// identity must be from the currently selected source. No owned receipt,
// controller acceptance, refresh request or write grant is created.
template<class Source> static float power_limit_observation(Key key,const Source& c,
    const Words& w,const Stamps& s,uint32_t now,uint32_t bus,uint32_t floor){
 const auto current=[&](uint32_t stamp){return floor&&stamp&&uint32_t(now-stamp)<=uint32_t(now-floor);};
 if(!power_limit_key(key)||w[0]<242u||!Registry::itec_outdoor(w[0],w[1])||
    !current(s[0])||!current(s[1])||!cm930_universal::recent(s[1],now,3600000u)||
    !current(c.stamp_at(OemPowerLimitGeometry::enabled_word))||
    (key==svc_power_limit_kw&&!current(c.stamp_at(OemPowerLimitGeometry::limit_word))))return missing();
 return value(key,c,w,s,now,bus,w[0]);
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
 if(Registry::xtr_reference_model(v,m))return {Calendar::independent_bitmap,Clock::utc_observed,Confirmation::controller_fc16,false};
 // U035: supplied Eco8 source identifies 230 / product 4 (3N). Not a write grant.
 if(cm930_universal::eco8_reference(v,m))return {Calendar::controller_derived,Clock::local_reported,Confirmation::controller_fc16,false};
 if(atec(v))return {Calendar::unknown,Clock::unknown,Confirmation::panel_observation_required,false};
 return {Calendar::unknown,Clock::unknown,Confirmation::unknown,false};
}
static const char* describe(uint16_t v,uint16_t m){const auto b=select(v,m);
 if(Registry::xtr_reference_model(v,m))return "XTR reference / independent bitmap / UTC observed / controller FC16";
 if(b.calendar==Calendar::controller_derived)return "Eco8 3N external reference / derived bitmap / local clock reported / FC16";
 if(atec(v))return "ATEC / calendar and clock unknown / panel confirmation required / no routine writes";
 return "Behaviour unqualified / NO WRITES";
}
};
} // namespace

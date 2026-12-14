#pragma once
#include "migration_runtime.h"
#include "private_energy.h"
#include "bindings.h"
#include "universal_energy.h"
namespace thermia_clean::migration_energy {
// RC14 runtime adapter: references existing Universal globals, not a second bus/cache.
inline PrivateEnergyState& state(){return migration_runtime::runtime().private_energy;}
struct XtrGate {
 bool active=false, fence=false;uint32_t floor=0, identity=0;
 static bool exact(uint32_t now,const std::array<uint16_t,3>& w,const std::array<uint32_t,3>& t,uint32_t bus,bool conflict,bool foreign){
  return !conflict&&!foreign&&bus&&uint32_t(now-bus)<=10000u&&t[0]&&uint32_t(now-t[0])<300000u&&t[1]&&uint32_t(now-t[1])<3600000u&&w[0]==242u&&w[1]==23u;
 }
 static bool alternate(uint32_t now,const std::array<uint16_t,3>& w,const std::array<uint32_t,3>& t,uint32_t bus,bool conflict){
  return !conflict&&bus&&uint32_t(now-bus)<=10000u&&t[0]&&uint32_t(now-t[0])<300000u&&t[1]&&uint32_t(now-t[1])<3600000u&&
   universal::xtr_energy::family(w[0],w[1])>=0&&!(w[0]==242u&&w[1]==23u);
 }
 bool update(uint32_t now,bool ok){
  const bool lost=active&&!ok;
  if(ok&&!active){floor=now;fence=true;}
  active=ok;if(!ok||uint32_t(now-floor)>=300000u)fence=false;return lost;
 }
 bool stamp_allowed(uint32_t now,uint32_t stamp)const{return active&&stamp&&(!fence||uint32_t(now-stamp)<=uint32_t(now-floor));}
};
inline XtrGate& gate(){static XtrGate g;return g;}
inline void disconnect(){energy_review::performance_map().disconnect();energy_review::cycle_review().disconnect();auto& s=state();s.dev085_prev_mask=0;s.e851_prev_valid=false;s.e856_mask=0;s.e853_mask=0;s.e855_prev_mask=0;s.calibration.model_valid=false;s.calibration.electrical.disconnect();for(auto& x:s.calibration.flow)x.disconnect();}
struct CacheView {
 uint32_t c5dn_hydraulic_rx_ms;
 std::array<uint16_t, 19>& c5dn_hydraulic_words;
 uint32_t c5dn_targets_rx_ms;
 std::array<uint16_t, 23>& c5dn_targets_words;
};
struct ClockView {
 bool& service_ha_time_synced;
};
struct ServiceView {
 uint32_t& user_c8_compressor_completed_count;
 uint32_t& user_c8_compressor_sample_ms;
};
struct SessionView {
 uint32_t& main01_cm930_shadow_epoch;
 uint8_t& main01_cm930_shadow_state;
 uint16_t& main01_cm930_shadow_version;
 uint32_t& main01_m6_session_epoch;
 uint8_t& main01_m6_session_state;
 uint32_t& main01_native_accepted_epoch;
 uint32_t& native_session_order_floor;
 bool& write_active;
 uint32_t& write_arm_ms;
 uint8_t& write_stage;
};
struct TelemetryView {
 double& dev082_hz_ms;
 uint64_t& dev082_observed_ms;
 uint64_t& dev082_running_ms;
 uint32_t& dev083_cday;
 std::array<uint64_t,4>& dev083_cday_stats;
 uint64_t& dev083_d_active_ms;
 uint32_t& dev083_d_count;
 uint32_t& dev083_d_last_ms;
 uint64_t& dev083_d_observed_ms;
 uint32_t& dev083_d_starts;
 uint64_t& dev083_d_total_ms;
 uint32_t& dev083_dday;
 std::array<uint64_t,3>& dev083_dday_stats;
 float& dev083_last_run_hz;
 uint32_t& dev083_off_count;
 uint32_t& dev083_off_last_ms;
 uint32_t& dev083_off_start;
 uint64_t& dev083_off_total_ms;
 uint32_t& e851_d_completed;
 float& e851_d_last_duration;
 uint32_t& e851_d_last_ms;
 bool& e851_d_prev;
 uint32_t& e851_d_start_ms;
 uint64_t& e851_d_sum_ms;
 bool& native_direct_active_context_complete;
 std::array<uint32_t, 21>& native_direct_odu_sample_ms;
 std::array<bool, 21> native_direct_odu_sample_valid;
 uint32_t& native_odu_comp_down_epoch;
 bool& thermia_compressor_last_running;
 bool& thermia_compressor_state_initialized;
 uint32_t w2r65_0820_ms;
 std::array<uint16_t, 18>& w2r65_0820_words;
 uint32_t w2r65_0870_ms;
 std::array<uint16_t, 17>& w2r65_0870_words;
};
struct TransportView {
 uint32_t thermia_last_valid_frame_ms;
};
struct RuntimeView {
 CacheView cache;
 ClockView clock;
 ServiceView service;
 SessionView session;
 TelemetryView telemetry;
 TransportView transport;
 PrivateEnergyState& private_energy;
 uint16_t energy_version=242u,energy_product=23u;
 bool alternate_energy=false;
 universal::xtr_energy::Assumptions alternate_assumptions{};
};
inline RuntimeView& bind(std::array<uint16_t, 19>& c5dn_hydraulic_words,
 std::array<uint16_t, 23>& c5dn_targets_words,
 bool& service_ha_time_synced,
 uint32_t& user_c8_compressor_completed_count,
 uint32_t& user_c8_compressor_sample_ms,
 uint32_t& main01_cm930_shadow_epoch,
 uint8_t& main01_cm930_shadow_state,
 uint16_t& main01_cm930_shadow_version,
 uint32_t& main01_m6_session_epoch,
 uint8_t& main01_m6_session_state,
 uint32_t& main01_native_accepted_epoch,
 uint32_t& native_session_order_floor,
 bool& write_active,
 uint32_t& write_arm_ms,
 uint8_t& write_stage,
 double& dev082_hz_ms,
 uint64_t& dev082_observed_ms,
 uint64_t& dev082_running_ms,
 uint32_t& dev083_cday,
 std::array<uint64_t,4>& dev083_cday_stats,
 uint64_t& dev083_d_active_ms,
 uint32_t& dev083_d_count,
 uint32_t& dev083_d_last_ms,
 uint64_t& dev083_d_observed_ms,
 uint32_t& dev083_d_starts,
 uint64_t& dev083_d_total_ms,
 uint32_t& dev083_dday,
 std::array<uint64_t,3>& dev083_dday_stats,
 float& dev083_last_run_hz,
 uint32_t& dev083_off_count,
 uint32_t& dev083_off_last_ms,
 uint32_t& dev083_off_start,
 uint64_t& dev083_off_total_ms,
 uint32_t& e851_d_completed,
 float& e851_d_last_duration,
 uint32_t& e851_d_last_ms,
 bool& e851_d_prev,
 uint32_t& e851_d_start_ms,
 uint64_t& e851_d_sum_ms,
 bool& native_direct_active_context_complete,
 std::array<uint32_t, 21>& native_direct_odu_sample_ms,
 uint32_t& native_odu_comp_down_epoch,
 bool& thermia_compressor_last_running,
 bool& thermia_compressor_state_initialized,
 std::array<uint16_t, 18>& w2r65_0820_words,
 std::array<uint16_t, 17>& w2r65_0870_words){
 static RuntimeView v{
  {{}, c5dn_hydraulic_words, {}, c5dn_targets_words},
  {service_ha_time_synced},
  {user_c8_compressor_completed_count, user_c8_compressor_sample_ms},
  {main01_cm930_shadow_epoch, main01_cm930_shadow_state, main01_cm930_shadow_version, main01_m6_session_epoch, main01_m6_session_state, main01_native_accepted_epoch, native_session_order_floor, write_active, write_arm_ms, write_stage},
  {dev082_hz_ms, dev082_observed_ms, dev082_running_ms, dev083_cday, dev083_cday_stats, dev083_d_active_ms, dev083_d_count, dev083_d_last_ms, dev083_d_observed_ms, dev083_d_starts, dev083_d_total_ms, dev083_dday, dev083_dday_stats, dev083_last_run_hz, dev083_off_count, dev083_off_last_ms, dev083_off_start, dev083_off_total_ms, e851_d_completed, e851_d_last_duration, e851_d_last_ms, e851_d_prev, e851_d_start_ms, e851_d_sum_ms, native_direct_active_context_complete, native_direct_odu_sample_ms, {}, native_odu_comp_down_epoch, thermia_compressor_last_running, thermia_compressor_state_initialized, {}, w2r65_0820_words, {}, w2r65_0870_words},
  {{}},
  state()};return v;
}
inline void refresh(RuntimeView& v,uint32_t now,uint32_t bus,const std::array<bool,21>& valid,uint32_t hydraulic,uint32_t targets,uint32_t odu,uint32_t aux){
 const auto& g=gate();v.transport.thermia_last_valid_frame_ms=g.active?bus:0u;
 for(unsigned i=0;i<valid.size();++i)v.telemetry.native_direct_odu_sample_valid[i]=valid[i]&&g.stamp_allowed(now,v.telemetry.native_direct_odu_sample_ms[i]);
 v.cache.c5dn_hydraulic_rx_ms=g.stamp_allowed(now,hydraulic)?hydraulic:0u;
 v.cache.c5dn_targets_rx_ms=g.stamp_allowed(now,targets)?targets:0u;
 v.telemetry.w2r65_0820_ms=g.stamp_allowed(now,odu)?odu:0u;
 v.telemetry.w2r65_0870_ms=g.stamp_allowed(now,aux)?aux:0u;
}
} // namespace thermia_clean::migration_energy

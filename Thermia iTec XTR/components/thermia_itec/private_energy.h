#pragma once
#include "common.h"
#include "initializers.h"
#include "runtime_state.h"
#include "energy_periods.h"
namespace thermia_clean {
using namespace esphome;
// Service-dev085.6 PRIVATE source line 152: api / actions / 0 / then / 0
template <class Bindings, class Arg0, class Arg1, class Arg2>
inline void api_energy_electrical_sample_then_0(Bindings& bindings, Arg0& power_w, Arg1& sample_valid, Arg2& age_seconds) {
  static Bindings& thermia_ctx = bindings;
  // Measurement input only: never schedules a native transaction.
  const uint32_t now=millis();
  auto &valid=thermia_ctx.runtime.private_energy.dev085_input_valid;
  auto &stamp=thermia_ctx.runtime.private_energy.dev085_input_stamp;
  auto &age=thermia_ctx.runtime.private_energy.dev085_input_age;
  const bool previous=valid[0] && uint32_t(now-stamp[0])<=30000u-age[0];
  const bool accepted=sample_valid && std::isfinite(power_w) && power_w>=0.0f && power_w<=50000.0f && age_seconds>=0 && age_seconds<=30;
  if (!previous || !accepted) thermia_ctx.runtime.private_energy.dev085_prev_mask&=~1u;
  if (!accepted || !energy_review::input_fresh(valid[0],now,stamp[0],age[0],energy_review::pair_ttl_ms) || uint32_t(age_seconds)*1000u>energy_review::pair_ttl_ms)
    thermia_ctx.runtime.private_energy.calibration.break_input(0);
  valid[0]=accepted;
  if (accepted) {thermia_ctx.runtime.private_energy.dev085_input_value[0]=power_w; stamp[0]=now; age[0]=uint32_t(age_seconds)*1000u;}
}

// Service-dev085.6 PRIVATE source line 169: api / actions / 1 / then / 0
template <class Bindings, class Arg0, class Arg1, class Arg2>
inline void api_energy_flow_sample_then_0(Bindings& bindings, Arg0& flow_l_min, Arg1& sample_valid, Arg2& age_seconds) {
  static Bindings& thermia_ctx = bindings;
  // Measurement input only: never schedules a native transaction.
  const uint32_t now=millis();
  auto &valid=thermia_ctx.runtime.private_energy.dev085_input_valid;
  auto &stamp=thermia_ctx.runtime.private_energy.dev085_input_stamp;
  auto &age=thermia_ctx.runtime.private_energy.dev085_input_age;
  const bool previous=valid[1] && uint32_t(now-stamp[1])<=30000u-age[1];
  const bool accepted=sample_valid && std::isfinite(flow_l_min) && flow_l_min>=0.0f && flow_l_min<=200.0f && age_seconds>=0 && age_seconds<=30;
  if (!previous || !accepted) thermia_ctx.runtime.private_energy.dev085_prev_mask&=~2u;
  if (!accepted || !energy_review::input_fresh(valid[1],now,stamp[1],age[1],energy_review::pair_ttl_ms) || uint32_t(age_seconds)*1000u>energy_review::pair_ttl_ms)
    thermia_ctx.runtime.private_energy.calibration.break_input(1);
  valid[1]=accepted;
  if (accepted) {thermia_ctx.runtime.private_energy.dev085_input_value[1]=flow_l_min; stamp[1]=now; age[1]=uint32_t(age_seconds)*1000u;}
}

// Service-dev085.6 PRIVATE source line 18631: sensor / 33
template <class Bindings>
inline std::optional<float> e852_frequency_hours_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  if (!thermia_ctx.runtime.telemetry.dev082_observed_ms) return NAN;
  return float(thermia_ctx.runtime.telemetry.dev082_hz_ms/3600000.0);
}

// Service-dev085.6 PRIVATE source line 18641: sensor / 34
template <class Bindings>
inline std::optional<float> e852_frequency_hours_today_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  const auto wall=thermia_ctx.service_ha_time->now();
  const uint32_t day=(thermia_ctx.runtime.clock.service_ha_time_synced && wall.is_valid() && wall.year>=2000u && wall.year<=2099u) ?
    uint32_t(wall.year)*10000u+uint32_t(wall.month)*100u+uint32_t(wall.day_of_month) : 0u;
  const auto &d=thermia_ctx.runtime.telemetry.dev083_cday_stats;
  if (!day || day!=thermia_ctx.runtime.telemetry.dev083_cday || !d[0]) return NAN;
  return float(double(d[2])/3600000000.0);
}

// Service-dev085.6 PRIVATE source line 18888: sensor / 65
template <class Bindings>
inline std::optional<float> dev085_electric_boot_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  return thermia_ctx.runtime.private_energy.dev085_coverage[0] ? float(thermia_ctx.runtime.private_energy.dev085_total[0]) : NAN;
}

// Service-dev085.6 PRIVATE source line 18898: sensor / 66
template <class Bindings>
inline std::optional<float> dev085_heat_boot_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  return thermia_ctx.runtime.private_energy.dev085_coverage[1] ? float(thermia_ctx.runtime.private_energy.dev085_total[1]) : NAN;
}

// Service-dev085.6 PRIVATE source line 18908: sensor / 67
template <class Bindings>
inline std::optional<float> dev085_extract_boot_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  return thermia_ctx.runtime.private_energy.dev085_coverage[1] ? float(thermia_ctx.runtime.private_energy.dev085_total[2]) : NAN;
}

// Service-dev085.6 PRIVATE source line 18916: sensor / 68
template <class Bindings>
inline std::optional<float> dev085_netcop_boot_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  const auto &a=thermia_ctx.runtime.private_energy.dev085_total; return thermia_ctx.runtime.private_energy.dev085_coverage[2] && a[3]>0.0 ? float(a[4]/a[3]) : NAN;
}

// Service-dev085.6 PRIVATE source line 18924: sensor / 69
template <class Bindings>
inline std::optional<float> dev085_coolratio_boot_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  const auto &a=thermia_ctx.runtime.private_energy.dev085_total; return thermia_ctx.runtime.private_energy.dev085_coverage[3] && a[5]>0.0 ? float(a[6]/a[5]) : NAN;
}

// Service-dev085.6 PRIVATE source line 18935: sensor / 70
template <class Bindings>
inline std::optional<float> dev085_paired_boot_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  return thermia_ctx.runtime.private_energy.dev085_coverage[2] ? float(thermia_ctx.runtime.private_energy.dev085_total[3]) : NAN;
}

// Service-dev085.6 PRIVATE source line 18946: sensor / 71
template <class Bindings>
inline std::optional<float> dev085_electric_hours_boot_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  return thermia_ctx.runtime.private_energy.dev085_coverage[0] ? float(double(thermia_ctx.runtime.private_energy.dev085_coverage[0])/3600000.0) : NAN;
}

// Service-dev085.6 PRIVATE source line 18957: sensor / 72
template <class Bindings>
inline std::optional<float> dev085_thermal_hours_boot_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  return thermia_ctx.runtime.private_energy.dev085_coverage[1] ? float(double(thermia_ctx.runtime.private_energy.dev085_coverage[1])/3600000.0) : NAN;
}

// Service-dev085.6 PRIVATE source line 18968: sensor / 73
template <class Bindings>
inline std::optional<float> dev085_paired_hours_boot_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  return thermia_ctx.runtime.private_energy.dev085_coverage[2] ? float(double(thermia_ctx.runtime.private_energy.dev085_coverage[2])/3600000.0) : NAN;
}

// Service-dev085.6 PRIVATE source line 18978: sensor / 74
template <class Bindings>
inline std::optional<float> dev085_electric_today_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  return thermia_ctx.runtime.private_energy.dev085_daily_coverage[0] ? float(thermia_ctx.runtime.private_energy.dev085_daily[0]) : NAN;
}

// Service-dev085.6 PRIVATE source line 18988: sensor / 75
template <class Bindings>
inline std::optional<float> dev085_heat_today_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  return thermia_ctx.runtime.private_energy.dev085_daily_coverage[1] ? float(thermia_ctx.runtime.private_energy.dev085_daily[1]) : NAN;
}

// Service-dev085.6 PRIVATE source line 18998: sensor / 76
template <class Bindings>
inline std::optional<float> dev085_extract_today_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  return thermia_ctx.runtime.private_energy.dev085_daily_coverage[1] ? float(thermia_ctx.runtime.private_energy.dev085_daily[2]) : NAN;
}

// Service-dev085.6 PRIVATE source line 19006: sensor / 77
template <class Bindings>
inline std::optional<float> dev085_netcop_today_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  const auto &a=thermia_ctx.runtime.private_energy.dev085_daily; return thermia_ctx.runtime.private_energy.dev085_daily_coverage[2] && a[3]>0.0 ? float(a[4]/a[3]) : NAN;
}

// Service-dev085.6 PRIVATE source line 19014: sensor / 78
template <class Bindings>
inline std::optional<float> dev085_coolratio_today_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  const auto &a=thermia_ctx.runtime.private_energy.dev085_daily; return thermia_ctx.runtime.private_energy.dev085_daily_coverage[3] && a[5]>0.0 ? float(a[6]/a[5]) : NAN;
}

// Service-dev085.6 PRIVATE source line 19025: sensor / 79
template <class Bindings>
inline std::optional<float> dev085_paired_today_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  return thermia_ctx.runtime.private_energy.dev085_daily_coverage[2] ? float(thermia_ctx.runtime.private_energy.dev085_daily[3]) : NAN;
}

// Service-dev085.6 PRIVATE source line 19036: sensor / 80
template <class Bindings>
inline std::optional<float> dev085_electric_hours_today_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  return thermia_ctx.runtime.private_energy.dev085_daily_coverage[0] ? float(double(thermia_ctx.runtime.private_energy.dev085_daily_coverage[0])/3600000.0) : NAN;
}

// Service-dev085.6 PRIVATE source line 19047: sensor / 81
template <class Bindings>
inline std::optional<float> dev085_thermal_hours_today_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  return thermia_ctx.runtime.private_energy.dev085_daily_coverage[1] ? float(double(thermia_ctx.runtime.private_energy.dev085_daily_coverage[1])/3600000.0) : NAN;
}

// Service-dev085.6 PRIVATE source line 19058: sensor / 82
template <class Bindings>
inline std::optional<float> dev085_paired_hours_today_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  return thermia_ctx.runtime.private_energy.dev085_daily_coverage[2] ? float(double(thermia_ctx.runtime.private_energy.dev085_daily_coverage[2])/3600000.0) : NAN;
}

// Service-dev085.6 PRIVATE source line 19068: sensor / 83
template <class Bindings>
inline std::optional<float> dev085_mode_heating_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  return thermia_ctx.runtime.private_energy.dev085_coverage[0] ? float(thermia_ctx.runtime.private_energy.dev085_total[7]) : NAN;
}

// Service-dev085.6 PRIVATE source line 19078: sensor / 84
template <class Bindings>
inline std::optional<float> dev085_mode_dhw_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  return thermia_ctx.runtime.private_energy.dev085_coverage[0] ? float(thermia_ctx.runtime.private_energy.dev085_total[8]) : NAN;
}

// Service-dev085.6 PRIVATE source line 19088: sensor / 85
template <class Bindings>
inline std::optional<float> dev085_mode_cooling_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  return thermia_ctx.runtime.private_energy.dev085_coverage[0] ? float(thermia_ctx.runtime.private_energy.dev085_total[9]) : NAN;
}

// Service-dev085.6 PRIVATE source line 19098: sensor / 86
template <class Bindings>
inline std::optional<float> dev085_mode_defrost_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  return thermia_ctx.runtime.private_energy.dev085_coverage[0] ? float(thermia_ctx.runtime.private_energy.dev085_total[10]) : NAN;
}

// Service-dev085.6 PRIVATE source line 19108: sensor / 87
template <class Bindings>
inline std::optional<float> dev085_mode_off_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  return thermia_ctx.runtime.private_energy.dev085_coverage[0] ? float(thermia_ctx.runtime.private_energy.dev085_total[11]) : NAN;
}

// Service-dev085.6 PRIVATE source line 19118: sensor / 88
template <class Bindings>
inline std::optional<float> dev085_mode_other_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  return thermia_ctx.runtime.private_energy.dev085_coverage[0] ? float(thermia_ctx.runtime.private_energy.dev085_total[12]) : NAN;
}

// Service-dev085.6 PRIVATE source line 19129: sensor / 89
template <class Bindings>
inline std::optional<float> dev083_current_off_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  const uint32_t t=thermia_ctx.runtime.service.user_c8_compressor_sample_ms;
  if (!t || uint32_t(millis()-t)>30000u || !thermia_ctx.runtime.telemetry.thermia_compressor_state_initialized) return NAN;
  if (thermia_ctx.runtime.telemetry.thermia_compressor_last_running) return 0.0f;
  if (!thermia_ctx.runtime.telemetry.dev083_off_start) return NAN;
  return float(uint32_t(t-thermia_ctx.runtime.telemetry.dev083_off_start))/60000.0f;
}

// Service-dev085.6 PRIVATE source line 19143: sensor / 90
template <class Bindings>
inline std::optional<float> dev083_last_off_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  return thermia_ctx.runtime.telemetry.dev083_off_count?float(thermia_ctx.runtime.telemetry.dev083_off_last_ms)/60000.0f:NAN;
}

// Service-dev085.6 PRIVATE source line 19153: sensor / 91
template <class Bindings>
inline std::optional<float> dev083_mean_off_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  return thermia_ctx.runtime.telemetry.dev083_off_count?float(double(thermia_ctx.runtime.telemetry.dev083_off_total_ms)/double(thermia_ctx.runtime.telemetry.dev083_off_count)/60000.0):NAN;
}

// Service-dev085.6 PRIVATE source line 19163: sensor / 92
template <class Bindings>
inline std::optional<float> dev083_last_run_mean_hz_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  return thermia_ctx.runtime.service.user_c8_compressor_completed_count?thermia_ctx.runtime.telemetry.dev083_last_run_hz:NAN;
}

// Service-dev085.6 PRIVATE source line 19173: sensor / 93
template <class Bindings>
inline std::optional<float> dev083_today_observed_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  const auto wall=thermia_ctx.service_ha_time->now();
  const uint32_t day=(thermia_ctx.runtime.clock.service_ha_time_synced && wall.is_valid() && wall.year>=2000u && wall.year<=2099u) ?
    uint32_t(wall.year)*10000u+uint32_t(wall.month)*100u+uint32_t(wall.day_of_month) : 0u;
  const auto &d=thermia_ctx.runtime.telemetry.dev083_cday_stats;
  if (!day || day!=thermia_ctx.runtime.telemetry.dev083_cday || !d[0]) return NAN;
  return float(double(d[0])/3600000.0);
}

// Service-dev085.6 PRIVATE source line 19188: sensor / 94
template <class Bindings>
inline std::optional<float> dev083_today_running_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  const auto wall=thermia_ctx.service_ha_time->now();
  const uint32_t day=(thermia_ctx.runtime.clock.service_ha_time_synced && wall.is_valid() && wall.year>=2000u && wall.year<=2099u) ?
    uint32_t(wall.year)*10000u+uint32_t(wall.month)*100u+uint32_t(wall.day_of_month) : 0u;
  const auto &d=thermia_ctx.runtime.telemetry.dev083_cday_stats;
  if (!day || day!=thermia_ctx.runtime.telemetry.dev083_cday || !d[0]) return NAN;
  return float(double(d[1])/3600000.0);
}

// Service-dev085.6 PRIVATE source line 19202: sensor / 95
template <class Bindings>
inline std::optional<float> dev083_today_duty_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  const auto wall=thermia_ctx.service_ha_time->now();
  const uint32_t day=(thermia_ctx.runtime.clock.service_ha_time_synced && wall.is_valid() && wall.year>=2000u && wall.year<=2099u) ?
    uint32_t(wall.year)*10000u+uint32_t(wall.month)*100u+uint32_t(wall.day_of_month) : 0u;
  const auto &d=thermia_ctx.runtime.telemetry.dev083_cday_stats;
  if (!day || day!=thermia_ctx.runtime.telemetry.dev083_cday || !d[0]) return NAN;
  return float(100.0*double(d[1])/double(d[0]));
}

// Service-dev085.6 PRIVATE source line 19217: sensor / 96
template <class Bindings>
inline std::optional<float> dev083_today_hz_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  const auto wall=thermia_ctx.service_ha_time->now();
  const uint32_t day=(thermia_ctx.runtime.clock.service_ha_time_synced && wall.is_valid() && wall.year>=2000u && wall.year<=2099u) ?
    uint32_t(wall.year)*10000u+uint32_t(wall.month)*100u+uint32_t(wall.day_of_month) : 0u;
  const auto &d=thermia_ctx.runtime.telemetry.dev083_cday_stats;
  if (!day || day!=thermia_ctx.runtime.telemetry.dev083_cday || !d[0]) return NAN;
  return float(d[1]?double(d[2])/double(d[1])/1000.0:NAN);
}

// Service-dev085.6 PRIVATE source line 19230: sensor / 97
template <class Bindings>
inline std::optional<float> dev083_today_starts_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  const auto wall=thermia_ctx.service_ha_time->now();
  const uint32_t day=(thermia_ctx.runtime.clock.service_ha_time_synced && wall.is_valid() && wall.year>=2000u && wall.year<=2099u) ?
    uint32_t(wall.year)*10000u+uint32_t(wall.month)*100u+uint32_t(wall.day_of_month) : 0u;
  const auto &d=thermia_ctx.runtime.telemetry.dev083_cday_stats;
  if (!day || day!=thermia_ctx.runtime.telemetry.dev083_cday || !d[0]) return NAN;
  return float(double(d[3]));
}

// Service-dev085.6 PRIVATE source line 19245: sensor / 98
template <class Bindings>
inline std::optional<float> dev083_d_observed_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  if (!thermia_ctx.runtime.telemetry.dev083_d_observed_ms) return NAN;
  return float(double(thermia_ctx.runtime.telemetry.dev083_d_observed_ms)/3600000.0);
}

// Service-dev085.6 PRIVATE source line 19256: sensor / 99
template <class Bindings>
inline std::optional<float> dev083_d_minutes_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  if (!thermia_ctx.runtime.telemetry.dev083_d_observed_ms) return NAN;
  return float(double(thermia_ctx.runtime.telemetry.dev083_d_active_ms)/60000.0);
}

// Service-dev085.6 PRIVATE source line 19265: sensor / 100
template <class Bindings>
inline std::optional<float> dev083_d_starts_sensor_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  if (!thermia_ctx.runtime.telemetry.dev083_d_observed_ms) return NAN;
  return float(double(thermia_ctx.runtime.telemetry.dev083_d_starts));
}

// Service-dev085.6 PRIVATE source line 19274: sensor / 101
template <class Bindings>
inline std::optional<float> dev083_d_complete_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  if (!thermia_ctx.runtime.telemetry.dev083_d_observed_ms) return NAN;
  return float(double(thermia_ctx.runtime.telemetry.dev083_d_count));
}

// Service-dev085.6 PRIVATE source line 19284: sensor / 102
template <class Bindings>
inline std::optional<float> dev083_d_rate_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  if (!thermia_ctx.runtime.telemetry.dev083_d_observed_ms) return NAN;
  return float(3600000.0*double(thermia_ctx.runtime.telemetry.dev083_d_starts)/double(thermia_ctx.runtime.telemetry.dev083_d_observed_ms));
}

// Service-dev085.6 PRIVATE source line 19295: sensor / 103
template <class Bindings>
inline std::optional<float> dev083_d_last_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  return thermia_ctx.runtime.telemetry.dev083_d_count?float(thermia_ctx.runtime.telemetry.dev083_d_last_ms)/60000.0f:NAN;
}

// Service-dev085.6 PRIVATE source line 19305: sensor / 104
template <class Bindings>
inline std::optional<float> dev083_d_mean_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  return thermia_ctx.runtime.telemetry.dev083_d_count?float(double(thermia_ctx.runtime.telemetry.dev083_d_total_ms)/double(thermia_ctx.runtime.telemetry.dev083_d_count)/60000.0):NAN;
}

// Service-dev085.6 PRIVATE source line 19315: sensor / 105
template <class Bindings>
inline std::optional<float> dev083_d_today_obs_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  const auto wall=thermia_ctx.service_ha_time->now();
  const uint32_t day=(thermia_ctx.runtime.clock.service_ha_time_synced && wall.is_valid() && wall.year>=2000u && wall.year<=2099u) ?
    uint32_t(wall.year)*10000u+uint32_t(wall.month)*100u+uint32_t(wall.day_of_month) : 0u;
  const auto &d=thermia_ctx.runtime.telemetry.dev083_dday_stats;
  if (!day || day!=thermia_ctx.runtime.telemetry.dev083_dday || !d[0]) return NAN;
  return float(double(d[0])/3600000.0);
}

// Service-dev085.6 PRIVATE source line 19330: sensor / 106
template <class Bindings>
inline std::optional<float> dev083_d_today_minutes_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  const auto wall=thermia_ctx.service_ha_time->now();
  const uint32_t day=(thermia_ctx.runtime.clock.service_ha_time_synced && wall.is_valid() && wall.year>=2000u && wall.year<=2099u) ?
    uint32_t(wall.year)*10000u+uint32_t(wall.month)*100u+uint32_t(wall.day_of_month) : 0u;
  const auto &d=thermia_ctx.runtime.telemetry.dev083_dday_stats;
  if (!day || day!=thermia_ctx.runtime.telemetry.dev083_dday || !d[0]) return NAN;
  return float(double(d[1])/60000.0);
}

// Service-dev085.6 PRIVATE source line 19343: sensor / 107
template <class Bindings>
inline std::optional<float> dev083_d_today_starts_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  const auto wall=thermia_ctx.service_ha_time->now();
  const uint32_t day=(thermia_ctx.runtime.clock.service_ha_time_synced && wall.is_valid() && wall.year>=2000u && wall.year<=2099u) ?
    uint32_t(wall.year)*10000u+uint32_t(wall.month)*100u+uint32_t(wall.day_of_month) : 0u;
  const auto &d=thermia_ctx.runtime.telemetry.dev083_dday_stats;
  if (!day || day!=thermia_ctx.runtime.telemetry.dev083_dday || !d[0]) return NAN;
  return float(double(d[2]));
}

// Service-dev085.6 PRIVATE source line 19360: sensor / 108
template <class Bindings>
inline std::optional<float> dev082_compressor_observed_hours_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  if (!thermia_ctx.runtime.telemetry.thermia_compressor_state_initialized) return NAN;
  return float(double(thermia_ctx.runtime.telemetry.dev082_observed_ms)/3600000.0);
}

// Service-dev085.6 PRIVATE source line 19371: sensor / 109
template <class Bindings>
inline std::optional<float> dev082_compressor_running_hours_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  if (!thermia_ctx.runtime.telemetry.thermia_compressor_state_initialized) return NAN;
  return float(double(thermia_ctx.runtime.telemetry.dev082_running_ms)/3600000.0);
}

// Service-dev085.6 PRIVATE source line 19381: sensor / 110
template <class Bindings>
inline std::optional<float> dev082_compressor_duty_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  const auto observed=thermia_ctx.runtime.telemetry.dev082_observed_ms;
  if (!observed) return NAN;
  return float(100.0*double(thermia_ctx.runtime.telemetry.dev082_running_ms)/double(observed));
}

// Service-dev085.6 PRIVATE source line 19393: sensor / 111
template <class Bindings>
inline std::optional<float> dev082_compressor_mean_hz_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  const auto running=thermia_ctx.runtime.telemetry.dev082_running_ms;
  if (!running) return NAN;
  return float(thermia_ctx.runtime.telemetry.dev082_hz_ms/double(running));
}

// Service-dev085.6 PRIVATE source line 19405: sensor / 112
template <class Bindings>
inline std::optional<float> dev082_supply_deviation_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  const uint32_t now=millis(), epoch=thermia_ctx.runtime.session.write_arm_ms;
  if (!epoch || !thermia_ctx.runtime.session.write_active || thermia_ctx.runtime.session.write_stage!=40u ||
      !::thermia_clean::initializers::native_session_identity(epoch,thermia_ctx.runtime.session.main01_m6_session_epoch,thermia_ctx.runtime.session.main01_native_accepted_epoch,thermia_ctx.runtime.session.main01_cm930_shadow_epoch,thermia_ctx.runtime.session.main01_cm930_shadow_version) ||
      (thermia_ctx.runtime.session.main01_m6_session_state!=4u && thermia_ctx.runtime.session.main01_m6_session_state!=5u) ||
      (thermia_ctx.runtime.session.main01_cm930_shadow_state!=1u && thermia_ctx.runtime.session.main01_cm930_shadow_state!=2u) ||
      !thermia_ctx.runtime.transport.thermia_last_valid_frame_ms || uint32_t(now-thermia_ctx.runtime.transport.thermia_last_valid_frame_ms)>10000u) return NAN;
  const uint32_t measured=thermia_ctx.runtime.cache.c5dn_hydraulic_rx_ms, wanted=thermia_ctx.runtime.cache.c5dn_targets_rx_ms;
  if (!measured || !wanted || !::thermia_clean::initializers::native_stamp_since_floor(measured,thermia_ctx.runtime.session.native_session_order_floor,now) ||
      !::thermia_clean::initializers::native_stamp_since_floor(wanted,thermia_ctx.runtime.session.native_session_order_floor,now)) return NAN;
  const uint32_t a=uint32_t(now-measured), b=uint32_t(now-wanted);
  // Existing page TTL, tighter pair skew: no unrelated historical samples.
  if (a>300000u || b>300000u || (a>b?a-b:b-a)>30000u) return NAN;
  const int16_t actual=int16_t(thermia_ctx.runtime.cache.c5dn_hydraulic_words[0u]);
  const int16_t target=int16_t(thermia_ctx.runtime.cache.c5dn_targets_words[1u]);
  if (actual < -20 || actual > 90 || target < -20 || target > 90) return NAN;
  return float(actual-target);
}

// Service-dev085.6 PRIVATE source line 28071: script / 0 / then / 0
template <class Bindings, class Arg0>
inline void e853_record_then_0(Bindings& bindings, Arg0& operation) {
  static Bindings& thermia_ctx = bindings;
  // ESP-local only. 0=tick, 1=start, 2=stop, 3=discard, 4=submit net kWh.
  const uint32_t now=millis();
  const auto wall=thermia_ctx.service_ha_time->now();
  const bool clock=thermia_ctx.runtime.clock.service_ha_time_synced&&wall.is_valid()&&wall.year>=2000&&wall.year<=2099;
  auto &phase=thermia_ctx.runtime.private_energy.e853_phase; // 0 idle, 1 running, 2 stopped, 3 submitted, 4 discarded
  bool starting=false;
  if(operation==1) {
    if(phase==1) return; // never restart an active measurement
    if(!clock) {thermia_ctx.e853_status->publish_state("Start refused: HA time not synchronized");return;}
    phase=1;starting=true;
    thermia_ctx.runtime.private_energy.e853_start_ms=now;thermia_ctx.runtime.private_energy.e853_last_ms=now;thermia_ctx.runtime.private_energy.e853_start_utc=uint32_t(wall.timestamp);thermia_ctx.runtime.private_energy.e853_end_utc=0;
    thermia_ctx.runtime.private_energy.e853_duration_ms=0;thermia_ctx.runtime.private_energy.e853_core_ms=0;thermia_ctx.runtime.private_energy.e853_ext_ms=0;thermia_ctx.runtime.private_energy.e853_mask=0;thermia_ctx.runtime.private_energy.e853_prev_mode=0;
    thermia_ctx.runtime.private_energy.e853_prev.fill(0);thermia_ctx.runtime.private_energy.e853_core.fill(0);thermia_ctx.runtime.private_energy.e853_ext.fill(0);thermia_ctx.runtime.private_energy.e853_modes_ms.fill(0);
    thermia_ctx.runtime.private_energy.e855_prev_mask=0;thermia_ctx.runtime.private_energy.e855_temp_ms=0;thermia_ctx.runtime.private_energy.e855_joint_ms=0;thermia_ctx.runtime.private_energy.e855_bin_ms=0;
    thermia_ctx.runtime.private_energy.e855_mode.fill(0);thermia_ctx.runtime.private_energy.e855_bins.fill(0);
    thermia_ctx.runtime.private_energy.e855_aux_first.fill(0);thermia_ctx.runtime.private_energy.e855_aux_last.fill(0);
    thermia_ctx.runtime.private_energy.e855_aux_first_epoch=0;thermia_ctx.runtime.private_energy.e855_aux_last_epoch=0;
    thermia_ctx.runtime.private_energy.e855_aux_first_age=0;thermia_ctx.runtime.private_energy.e855_aux_last_age=0;
    thermia_ctx.runtime.private_energy.e853_meter=NAN;thermia_ctx.e853_meter_input->publish_state(-1.f);
  } else if(operation==3) {
    phase=4;thermia_ctx.runtime.private_energy.e853_meter=NAN;thermia_ctx.e853_meter_input->publish_state(-1.f);
  } else if(operation==4) {
    if(phase!=2&&phase!=3) return;
    const float input=thermia_ctx.e853_meter_input->state;
    if(!thermia_ctx.e853_meter_input->has_state()||!std::isfinite(input)||input<0.f||input>1000.f||!thermia_ctx.runtime.private_energy.e853_duration_ms) {
      thermia_ctx.e853_status->publish_state("Rejected: enter nonnegative net heat pump kWh for stopped window");return;
    }
    thermia_ctx.runtime.private_energy.e853_meter=input;phase=3;
  } else if(phase!=1) return;
  if(phase==1) {
    const auto &ts=thermia_ctx.runtime.telemetry.native_direct_odu_sample_ms;const auto &tv=thermia_ctx.runtime.telemetry.native_direct_odu_sample_valid;
    const uint32_t bus_ms=thermia_ctx.runtime.transport.thermia_last_valid_frame_ms;
    const bool bus=bus_ms&&uint32_t(now-bus_ms)<=10000u;
    auto fresh=[&](unsigned i,uint32_t ttl=10000u){return bus&&tv[i]&&uint32_t(now-ts[i])<=ttl;};
    auto get=[&](unsigned i,auto *v)->double{return fresh(i)&&v->has_state()&&std::isfinite(v->state)?double(v->state):NAN;};
    std::array<double,9> v={get(1,thermia_ctx.thermia_compressor_frequency),get(2,thermia_ctx.thermia_compressor_current),get(0,thermia_ctx.thermia_high_pressure),get(3,thermia_ctx.thermia_fan_speed),get(20,thermia_ctx.thermia_demand_raw),get(5,thermia_ctx.thermia_condenser_in),get(6,thermia_ctx.thermia_condenser_out),get(11,thermia_ctx.thermia_average_outdoor_temperature),0.0};
    v[8]=v[1]*v[2];
    const bool core=std::isfinite(v[0])&&std::isfinite(v[1])&&v[0]>=0&&v[1]>=0&&ts[1]==ts[2];
    bool ext=core&&v[4]>=0&&v[4]<=100;
    for(unsigned i=2;i<9;++i) ext=ext&&std::isfinite(v[i]);
    for(unsigned slot:{0u,3u,5u,6u,11u}) ext=ext&&ts[slot]==ts[1];
    const uint8_t mask=(core?1u:0u)|(ext?2u:0u);
    // Independent hydraulic coverage: no requirement for compressor current/pressure/fan.
    const bool temp=std::isfinite(v[5])&&std::isfinite(v[6])&&ts[5]==ts[6];
    const bool joint=temp&&std::isfinite(v[4])&&v[4]>=0.0&&v[4]<=100.0;
    const uint8_t hmask=(temp?1u:0u)|(joint?2u:0u);
    // Whole-hour OEM counters, not live stage activity or electrical power.
    // Capture only at the actual start/stop endpoints and only if qualified.
    auto capture_aux=[&](auto &values,uint32_t &age,uint32_t &out_epoch){
      const uint32_t e=thermia_ctx.runtime.session.write_arm_ms, stamp=thermia_ctx.runtime.telemetry.w2r65_0870_ms;
      if(!bus||!e||!stamp||uint32_t(now-stamp)>300000u||!thermia_ctx.runtime.session.write_active||thermia_ctx.runtime.session.write_stage!=40u||
        !::thermia_clean::initializers::native_session_identity(e,thermia_ctx.runtime.session.main01_m6_session_epoch,thermia_ctx.runtime.session.main01_native_accepted_epoch,thermia_ctx.runtime.session.main01_cm930_shadow_epoch,thermia_ctx.runtime.session.main01_cm930_shadow_version)||
        (thermia_ctx.runtime.session.main01_m6_session_state!=4u&&thermia_ctx.runtime.session.main01_m6_session_state!=5u)||
        (thermia_ctx.runtime.session.main01_cm930_shadow_state!=1u&&thermia_ctx.runtime.session.main01_cm930_shadow_state!=2u)||
        !::thermia_clean::initializers::native_stamp_since_floor(stamp,thermia_ctx.runtime.session.native_session_order_floor,now))return;
      for(unsigned i=0;i<4;i++)if(thermia_ctx.runtime.telemetry.w2r65_0870_words[7u+i]==0xFFFFu)return;
      for(unsigned i=0;i<4;i++)values[i]=thermia_ctx.runtime.telemetry.w2r65_0870_words[7u+i];
      age=uint32_t(now-stamp);out_epoch=e;
    };
    if(starting)capture_aux(thermia_ctx.runtime.private_energy.e855_aux_first,thermia_ctx.runtime.private_energy.e855_aux_first_age,thermia_ctx.runtime.private_energy.e855_aux_first_epoch);
    unsigned mode=0; // 0 unknown/transition, 1 heat, 2 DHW, 3 cool, 4 defrost, 5 compressor off
    const bool d=fresh(15)&&thermia_ctx.dev081_defrost_direct->has_state();
    if(core&&d) {
      if(thermia_ctx.dev081_defrost_direct->state) mode=4;
      else if(v[0]==0) mode=5;
      else if(fresh(18,30000u)&&fresh(19,30000u)&&thermia_ctx.runtime.telemetry.native_direct_active_context_complete&&
        thermia_ctx.thermia_heating_active->has_state()&&thermia_ctx.thermia_dhw_active->has_state()&&thermia_ctx.thermia_cooling_active->has_state()) {
        const unsigned m=(thermia_ctx.thermia_heating_active->state?1u:0u)|(thermia_ctx.thermia_dhw_active->state?2u:0u)|(thermia_ctx.thermia_cooling_active->state?4u:0u);
        mode=m==1?1:m==2?2:m==4?3:0;
      }
    }
    const uint32_t dt=uint32_t(now-thermia_ctx.runtime.private_energy.e853_last_ms);
    const unsigned both=mask&thermia_ctx.runtime.private_energy.e853_mask;
    if(!starting&&dt) {
      const bool continuous=dt<=7500u;
      const double h=double(dt)/3600000.0;
      const auto &prev=thermia_ctx.runtime.private_energy.e853_prev;
      if(continuous&&(both&1u)) {
        for(unsigned i=0;i<2;++i) thermia_ctx.runtime.private_energy.e853_core[i]+=(prev[i]+v[i])*0.5*h;
        thermia_ctx.runtime.private_energy.e853_core_ms+=dt;
      }
      if(continuous&&(both&2u)) {
        for(unsigned i=0;i<9;++i) thermia_ctx.runtime.private_energy.e853_ext[i]+=(prev[i]+v[i])*0.5*h;
        thermia_ctx.runtime.private_energy.e853_ext_ms+=dt;
      }
      const unsigned m=continuous&&(both&1u)&&mode==thermia_ctx.runtime.private_energy.e853_prev_mode?mode:0u;
      thermia_ctx.runtime.private_energy.e853_modes_ms[m]+=dt;
      // Mode attribution is deliberately identical to the existing recorder.
      // If mode is unavailable or changes, retain observations in Unknown.
      auto &r=thermia_ctx.runtime.private_energy.e855_mode;const unsigned k=11u*m;
      if(continuous&&(both&1u)){
        r[k+0]+=double(dt)/1000.;r[k+1]+=(prev[0]+v[0])*0.5*h;r[k+2]+=(prev[1]+v[1])*0.5*h;
      }
      const unsigned hb=hmask&thermia_ctx.runtime.private_energy.e855_prev_mask;
      if(continuous&&(hb&1u)){
        const double a=prev[6]-prev[5],b=v[6]-v[5];
        double pos=0.,neg=0.;
        if(a>=0.&&b>=0.)pos=(a+b)*0.5*h;
        else if(a<=0.&&b<=0.)neg=-(a+b)*0.5*h;
        else {const double p=a>0.?a:b,n=a<0.?-a:-b;pos=0.5*p*p/(p+n)*h;neg=0.5*n*n/(p+n)*h;}
        thermia_ctx.runtime.private_energy.e855_temp_ms+=dt;r[k+3]+=double(dt)/1000.;r[k+4]+=pos;r[k+5]+=neg;
        if(hb&2u){
          thermia_ctx.runtime.private_energy.e855_joint_ms+=dt;r[k+6]+=double(dt)/1000.;r[k+7]+=(prev[4]+v[4])*0.5*h;
          // Exact integral of product for linearly interpolated endpoints.
          r[k+8]+=(2.*prev[4]*a+prev[4]*b+v[4]*a+2.*v[4]*b)*h/6.;
          r[k+9]+=pos;r[k+10]+=neg;
          auto bin=[](double p)->unsigned{return p==0.?0u:unsigned(std::ceil(p/10.));};
          const unsigned x=bin(prev[4]),y=bin(v[4]);
          if(x==y&&x<=10u){
            const unsigned z=(m*11u+x)*3u;auto &bins=thermia_ctx.runtime.private_energy.e855_bins;
            bins[z]+=double(dt)/1000.;bins[z+1]+=pos;bins[z+2]+=neg;
            thermia_ctx.runtime.private_energy.e855_bin_ms+=dt;
          }
        }
      }
    }
    thermia_ctx.runtime.private_energy.e855_prev_mask=hmask;
    thermia_ctx.runtime.private_energy.e853_prev=v;thermia_ctx.runtime.private_energy.e853_prev_mode=uint8_t(mode);thermia_ctx.runtime.private_energy.e853_mask=mask;thermia_ctx.runtime.private_energy.e853_last_ms=now;
    thermia_ctx.runtime.private_energy.e853_duration_ms=uint32_t(now-thermia_ctx.runtime.private_energy.e853_start_ms);
    if(operation==2 || thermia_ctx.runtime.private_energy.e853_duration_ms>=86400000u) {
      capture_aux(thermia_ctx.runtime.private_energy.e855_aux_last,thermia_ctx.runtime.private_energy.e855_aux_last_age,thermia_ctx.runtime.private_energy.e855_aux_last_epoch);
      phase=2;thermia_ctx.runtime.private_energy.e853_end_utc=clock?uint32_t(wall.timestamp):0u;
    }
  }
  auto pub=[](auto *s,float v){if(!s->has_state()||(std::isnan(v)?!std::isnan(s->state):s->state!=v))s->publish_state(v);};
  auto text=[](auto *s,const char *v){if(!s->has_state()||s->state!=v)s->publish_state(v);};
  const bool record=phase>=1&&phase<=3;
  const uint32_t dur=record?thermia_ctx.runtime.private_energy.e853_duration_ms:0u, cm=thermia_ctx.runtime.private_energy.e853_core_ms, em=thermia_ctx.runtime.private_energy.e853_ext_ms;
  const float core_pct=dur?100.f*cm/dur:NAN, ext_pct=dur?100.f*em/dur:NAN;
  pub(thermia_ctx.e853_duration,record?float(dur)/60000.f:NAN);
  pub(thermia_ctx.e853_core_coverage,core_pct);pub(thermia_ctx.e853_extended_coverage,ext_pct);
  pub(thermia_ctx.e855_temp_coverage,dur?100.f*thermia_ctx.runtime.private_energy.e855_temp_ms/dur:NAN);
  pub(thermia_ctx.e855_joint_coverage,dur?100.f*thermia_ctx.runtime.private_energy.e855_joint_ms/dur:NAN);
  pub(thermia_ctx.e855_bin_coverage,dur?100.f*thermia_ctx.runtime.private_energy.e855_bin_ms/dur:NAN);
  pub(thermia_ctx.e853_avg_hz,record&&cm?float(thermia_ctx.runtime.private_energy.e853_core[0]*3600000.0/cm):NAN);
  pub(thermia_ctx.e853_avg_amps,record&&cm?float(thermia_ctx.runtime.private_energy.e853_core[1]*3600000.0/cm):NAN);
  pub(thermia_ctx.e853_measured_energy,phase==3?thermia_ctx.runtime.private_energy.e853_meter:NAN);
  pub(thermia_ctx.e853_measured_mean,phase==3&&dur?float(double(thermia_ctx.runtime.private_energy.e853_meter)*3600000000.0/dur):NAN);
  // Export separate short HA state strings (<255 characters). No streaming during recording.
  auto summary=[&](unsigned m,auto *s){
    const auto &r=thermia_ctx.runtime.private_energy.e855_mode;const unsigned k=m*11u;
    char b[248];const int n=snprintf(b,sizeof(b),"core_s=%.1f Hz_h=%.4f A_h=%.4f temp_s=%.1f Kplus_h=%.4f Kminus_h=%.4f joint_s=%.1f pump_pct_h=%.3f pump_dT_h=%.4f joint_Kplus_h=%.4f joint_Kminus_h=%.4f",r[k],r[k+1],r[k+2],r[k+3],r[k+4],r[k+5],r[k+6],r[k+7],r[k+8],r[k+9],r[k+10]);text(s,n<0||size_t(n)>=sizeof(b)?"Export overflow / invalid":b);
  };
  auto bins=[&](unsigned m,unsigned c,auto *s){
    char b[248];size_t used=0;const auto &a=thermia_ctx.runtime.private_energy.e855_bins;
    for(unsigned i=0;i<11u;i++){
      const int n=snprintf(b+used,sizeof(b)-used,c==0?"%s%.1f":"%s%.5f",i?",":"",a[(m*11u+i)*3u+c]);
      if(n<0||size_t(n)>=sizeof(b)-used){text(s,"Export overflow / invalid");return;}used+=size_t(n);
    }text(s,b);
  };
  if(!record||phase==1){text(thermia_ctx.e855_mode_0,record?"Recording":"None");text(thermia_ctx.e855_seconds_0,record?"Recording":"None");text(thermia_ctx.e855_pos_0,record?"Recording":"None");text(thermia_ctx.e855_neg_0,record?"Recording":"None");}
  else {summary(0u,thermia_ctx.e855_mode_0);bins(0u,0u,thermia_ctx.e855_seconds_0);bins(0u,1u,thermia_ctx.e855_pos_0);bins(0u,2u,thermia_ctx.e855_neg_0);}
  if(!record||phase==1){text(thermia_ctx.e855_mode_1,record?"Recording":"None");text(thermia_ctx.e855_seconds_1,record?"Recording":"None");text(thermia_ctx.e855_pos_1,record?"Recording":"None");text(thermia_ctx.e855_neg_1,record?"Recording":"None");}
  else {summary(1u,thermia_ctx.e855_mode_1);bins(1u,0u,thermia_ctx.e855_seconds_1);bins(1u,1u,thermia_ctx.e855_pos_1);bins(1u,2u,thermia_ctx.e855_neg_1);}
  if(!record||phase==1){text(thermia_ctx.e855_mode_2,record?"Recording":"None");text(thermia_ctx.e855_seconds_2,record?"Recording":"None");text(thermia_ctx.e855_pos_2,record?"Recording":"None");text(thermia_ctx.e855_neg_2,record?"Recording":"None");}
  else {summary(2u,thermia_ctx.e855_mode_2);bins(2u,0u,thermia_ctx.e855_seconds_2);bins(2u,1u,thermia_ctx.e855_pos_2);bins(2u,2u,thermia_ctx.e855_neg_2);}
  if(!record||phase==1){text(thermia_ctx.e855_mode_3,record?"Recording":"None");text(thermia_ctx.e855_seconds_3,record?"Recording":"None");text(thermia_ctx.e855_pos_3,record?"Recording":"None");text(thermia_ctx.e855_neg_3,record?"Recording":"None");}
  else {summary(3u,thermia_ctx.e855_mode_3);bins(3u,0u,thermia_ctx.e855_seconds_3);bins(3u,1u,thermia_ctx.e855_pos_3);bins(3u,2u,thermia_ctx.e855_neg_3);}
  if(!record||phase==1){text(thermia_ctx.e855_mode_4,record?"Recording":"None");text(thermia_ctx.e855_seconds_4,record?"Recording":"None");text(thermia_ctx.e855_pos_4,record?"Recording":"None");text(thermia_ctx.e855_neg_4,record?"Recording":"None");}
  else {summary(4u,thermia_ctx.e855_mode_4);bins(4u,0u,thermia_ctx.e855_seconds_4);bins(4u,1u,thermia_ctx.e855_pos_4);bins(4u,2u,thermia_ctx.e855_neg_4);}
  if(!record||phase==1){text(thermia_ctx.e855_mode_5,record?"Recording":"None");text(thermia_ctx.e855_seconds_5,record?"Recording":"None");text(thermia_ctx.e855_pos_5,record?"Recording":"None");text(thermia_ctx.e855_neg_5,record?"Recording":"None");}
  else {summary(5u,thermia_ctx.e855_mode_5);bins(5u,0u,thermia_ctx.e855_seconds_5);bins(5u,1u,thermia_ctx.e855_pos_5);bins(5u,2u,thermia_ctx.e855_neg_5);}
  if(!record||phase==1)text(thermia_ctx.e855_aux_record,record?"Recording / coarse counters only":"None");
  else {
    char b[248];const auto &a=thermia_ctx.runtime.private_energy.e855_aux_first;const auto &z=thermia_ctx.runtime.private_energy.e855_aux_last;
    const uint32_t f=thermia_ctx.runtime.private_energy.e855_aux_first_epoch,l=thermia_ctx.runtime.private_energy.e855_aux_last_epoch;
    snprintf(b,sizeof(b),"start_valid=%u start_age_s=%.1f start_h=%u,%u,%u,%u end_valid=%u end_age_s=%.1f end_h=%u,%u,%u,%u same_epoch=%u | whole hours; not live activity",unsigned(f!=0),thermia_ctx.runtime.private_energy.e855_aux_first_age/1000.,unsigned(a[0]),unsigned(a[1]),unsigned(a[2]),unsigned(a[3]),unsigned(l!=0),thermia_ctx.runtime.private_energy.e855_aux_last_age/1000.,unsigned(z[0]),unsigned(z[1]),unsigned(z[2]),unsigned(z[3]),unsigned(f&&f==l));text(thermia_ctx.e855_aux_record,b);
  }
  char buf[248];
  const uint32_t su=thermia_ctx.runtime.private_energy.e853_start_utc,eu=thermia_ctx.runtime.private_energy.e853_end_utc;
  const bool time_ok=su&&eu>=su&&std::fabs(double(eu-su)-double(dur)/1000.0)<=5.0;
  if(!record) {
    text(thermia_ctx.e853_status,"Discarded / no record");text(thermia_ctx.e853_window,"None");text(thermia_ctx.e853_core_record,"None");text(thermia_ctx.e853_ext_record,"None");text(thermia_ctx.e853_mode_record,"None");return;
  }
  snprintf(buf,sizeof(buf),"start_epoch=%lu end_epoch=%lu duration_s=%.3f clock=%s",(unsigned long)su,(unsigned long)eu,double(dur)/1000.0,phase==1?"running":time_ok?"consistent":"check");
  if(starting||phase!=1) text(thermia_ctx.e853_window,buf);
  // Do not stream long records during the window; publish frozen, exportable features on stop.
  if(phase==1) {
    text(thermia_ctx.e853_status,"Recording / no controller actions");text(thermia_ctx.e853_core_record,"Recording");text(thermia_ctx.e853_ext_record,"Recording");text(thermia_ctx.e853_mode_record,"Recording");return;
  }
  const auto &c=thermia_ctx.runtime.private_energy.e853_core;const auto &e=thermia_ctx.runtime.private_energy.e853_ext;const auto &m=thermia_ctx.runtime.private_energy.e853_modes_ms;
  snprintf(buf,sizeof(buf),"covered_s=%.3f Hz_h=%.6f A_h=%.6f",double(cm)/1000.,c[0],c[1]);text(thermia_ctx.e853_core_record,buf);
  snprintf(buf,sizeof(buf),"covered_s=%.3f Hz_h=%.5f A_h=%.5f bar_h=%.5f rpm_h=%.5f pump_pct_h=%.5f Tin_C_h=%.5f Tout_C_h=%.5f air_C_h=%.5f Abar_h=%.5f",double(em)/1000.,e[0],e[1],e[2],e[3],e[4],e[5],e[6],e[7],e[8]);text(thermia_ctx.e853_ext_record,buf);
  snprintf(buf,sizeof(buf),"unknown_s=%.3f heating_s=%.3f dhw_s=%.3f cooling_s=%.3f defrost_s=%.3f compressor_off_s=%.3f",m[0]/1000.,m[1]/1000.,m[2]/1000.,m[3]/1000.,m[4]/1000.,m[5]/1000.);text(thermia_ctx.e853_mode_record,buf);
  snprintf(buf,sizeof(buf),"%s | %s | %s | core %s | extended %s | NO FIT",phase==3?"Meter accepted (user supplied)":"Stopped / enter net kWh",time_ok?"clock consistent":"check UTC",dur>=300000u?"duration >=5 min":"short window",core_pct>=95.f?"coverage >=95%":"low coverage",ext_pct>=95.f?"coverage >=95%":"low coverage");text(thermia_ctx.e853_status,buf);
}

// Service-dev085.6 PRIVATE source line 33073: button / 0 / on_press / 0
template <class Bindings>
inline void e853_start_on_press_0(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  thermia_ctx.e853_record->execute(1);
}

// Service-dev085.6 PRIVATE source line 33081: button / 1 / on_press / 0
template <class Bindings>
inline void e853_stop_on_press_0(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  thermia_ctx.e853_record->execute(2);
}

// Service-dev085.6 PRIVATE source line 33089: button / 2 / on_press / 0
template <class Bindings>
inline void e853_discard_on_press_0(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  thermia_ctx.e853_record->execute(3);
}

// Service-dev085.6 PRIVATE source line 33097: button / 3 / on_press / 0
template <class Bindings>
inline void e853_submit_on_press_0(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  thermia_ctx.e853_record->execute(4);
}

// Service-dev085.6 PRIVATE source line 38798: interval / 23 / then / 0
template <class Bindings>
inline void interval_23_then_0(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  // DEV085.1 independent read-only observer; no bus or controller actions.
  const uint32_t now=millis();
  const uint32_t bus_ms=thermia_ctx.runtime.transport.thermia_last_valid_frame_ms;
  const bool bus=bus_ms && uint32_t(now-bus_ms)<=10000u;
  const auto &ts=thermia_ctx.runtime.telemetry.native_direct_odu_sample_ms;
  const auto &tv=thermia_ctx.runtime.telemetry.native_direct_odu_sample_valid;
  auto fresh=[&](unsigned i,uint32_t ttl=10000u){return bus && tv[i] && uint32_t(now-ts[i])<=ttl;};
  auto pub=[](auto *sensor,float v){if(!sensor->has_state() || (std::isnan(v)?!std::isnan(sensor->state):sensor->state!=v)) sensor->publish_state(v);};
  auto text=[](auto *sensor,const char *v){if(!sensor->has_state() || sensor->state!=v) sensor->publish_state(v);};
  const float raw=thermia_ctx.thermia_demand_raw->state;
  const bool pump_ok=fresh(20) && thermia_ctx.thermia_demand_raw->has_state() && std::isfinite(raw) && raw>=0 && raw<=100;
  const float pump=pump_ok?raw:NAN;
  pub(thermia_ctx.e851_pump,pump);
  const uint32_t epoch=thermia_ctx.runtime.session.write_arm_ms;
  const bool native=bus && epoch && thermia_ctx.runtime.session.write_active && thermia_ctx.runtime.session.write_stage==40u &&
    ::thermia_clean::initializers::native_session_identity(epoch,thermia_ctx.runtime.session.main01_m6_session_epoch,thermia_ctx.runtime.session.main01_native_accepted_epoch,thermia_ctx.runtime.session.main01_cm930_shadow_epoch,thermia_ctx.runtime.session.main01_cm930_shadow_version) &&
    (thermia_ctx.runtime.session.main01_m6_session_state==4u || thermia_ctx.runtime.session.main01_m6_session_state==5u) && (thermia_ctx.runtime.session.main01_cm930_shadow_state==1u || thermia_ctx.runtime.session.main01_cm930_shadow_state==2u);
  auto page=[&](uint32_t t,uint32_t ttl){return native && t && uint32_t(now-t)<=ttl && ::thermia_clean::initializers::native_stamp_since_floor(t,thermia_ctx.runtime.session.native_session_order_floor,now);};
  const bool secondary=page(thermia_ctx.runtime.cache.c5dn_hydraulic_rx_ms,30000u) && thermia_ctx.runtime.cache.c5dn_hydraulic_words[16]<=100u;
  pub(thermia_ctx.e851_pump_diff,pump_ok && secondary?pump-float(thermia_ctx.runtime.cache.c5dn_hydraulic_words[16]):NAN);
  const bool direct=fresh(15) && thermia_ctx.dev081_defrost_direct->has_state();
  const bool oem=page(thermia_ctx.runtime.telemetry.w2r65_0820_ms,30000u) && thermia_ctx.runtime.telemetry.native_odu_comp_down_epoch==epoch && thermia_ctx.runtime.telemetry.w2r65_0820_words[15]!=0xFFFFu;
  const bool d_known=direct || oem;
  const bool d_active=direct?thermia_ctx.dev081_defrost_direct->state:(oem && (thermia_ctx.runtime.telemetry.w2r65_0820_words[15]&4u));
  const bool disagree=direct && oem && thermia_ctx.dev081_defrost_direct->state!=bool(thermia_ctx.runtime.telemetry.w2r65_0820_words[15]&4u);
  auto *db=thermia_ctx.e851_defrost;
  if(d_known){if(!db->has_state() || db->state!=d_active) db->publish_state(d_active);}else if(db->has_state())db->invalidate_state();
  text(thermia_ctx.e851_defrost_source,direct?(disagree?"Direct 0015 / OEM differs (possible lag)":"Direct 0015 / locally supported"):oem?"OEM 0820 fallback":"Unknown / stale");
  // Count only uninterrupted direct-sample cycles; an already-active cycle is incomplete.
  if(!direct) {thermia_ctx.runtime.telemetry.e851_d_last_ms=0u;thermia_ctx.runtime.telemetry.e851_d_start_ms=0u;}
  else if(ts[15]!=thermia_ctx.runtime.telemetry.e851_d_last_ms || !thermia_ctx.runtime.telemetry.e851_d_last_ms) {
    const uint32_t t=ts[15], last=thermia_ctx.runtime.telemetry.e851_d_last_ms;
    if(!last || uint32_t(t-last)>10000u) thermia_ctx.runtime.telemetry.e851_d_start_ms=0u;
    else if(d_active && !thermia_ctx.runtime.telemetry.e851_d_prev) thermia_ctx.runtime.telemetry.e851_d_start_ms=t;
    else if(!d_active && thermia_ctx.runtime.telemetry.e851_d_prev && thermia_ctx.runtime.telemetry.e851_d_start_ms) {
      const uint32_t duration=uint32_t(t-thermia_ctx.runtime.telemetry.e851_d_start_ms);
      ++thermia_ctx.runtime.telemetry.e851_d_completed; thermia_ctx.runtime.telemetry.e851_d_sum_ms+=duration;thermia_ctx.runtime.telemetry.e851_d_last_duration=float(duration)/60000.f;thermia_ctx.runtime.telemetry.e851_d_start_ms=0u;
    }
    thermia_ctx.runtime.telemetry.e851_d_prev=d_active;thermia_ctx.runtime.telemetry.e851_d_last_ms=t;
  }
  pub(thermia_ctx.e851_d_count,float(thermia_ctx.runtime.telemetry.e851_d_completed));
  pub(thermia_ctx.e851_d_last,thermia_ctx.runtime.telemetry.e851_d_last_duration);
  pub(thermia_ctx.e851_d_mean,thermia_ctx.runtime.telemetry.e851_d_completed?float(double(thermia_ctx.runtime.telemetry.e851_d_sum_ms)/60000.0/thermia_ctx.runtime.telemetry.e851_d_completed):NAN);
  const bool temp=fresh(5)&&fresh(6)&&fresh(7)&&ts[5]==ts[6]&&ts[6]==ts[7] && thermia_ctx.thermia_condenser_out->has_state() && thermia_ctx.thermia_condenser_delta_t->has_state() && std::isfinite(thermia_ctx.thermia_condenser_out->state) && std::isfinite(thermia_ctx.thermia_condenser_delta_t->state);
  const float water=temp?thermia_ctx.thermia_condenser_out->state:NAN;
  const float dt=temp?thermia_ctx.thermia_condenser_delta_t->state:NAN;
  // Direct FC04 ambient sensor (Outdoor Unit Ambient Temperature).
  const float ambient=fresh(11)&&thermia_ctx.thermia_average_outdoor_temperature->has_state()?thermia_ctx.thermia_average_outdoor_temperature->state:NAN;
  pub(thermia_ctx.e851_lift,std::isfinite(ambient)&&temp?water-ambient:NAN);
  const bool production=fresh(1)&&fresh(15)&&fresh(18,30000u)&&fresh(19,30000u)&&thermia_ctx.runtime.telemetry.native_direct_active_context_complete&&
    thermia_ctx.thermia_compressor_running->has_state()&&thermia_ctx.thermia_compressor_running->state&&thermia_ctx.thermia_heating_active->has_state()&&thermia_ctx.thermia_dhw_active->has_state()&&thermia_ctx.thermia_cooling_active->has_state();
  unsigned mode=0u;
  if(d_known && d_active) mode=4u;
  else if(d_known && production) {
    unsigned m=(thermia_ctx.thermia_heating_active->state?1u:0u)|(thermia_ctx.thermia_dhw_active->state?2u:0u)|(thermia_ctx.thermia_cooling_active->state?4u:0u);
    if(m==1u)mode=1u;else if(m==2u)mode=2u;else if(m==4u)mode=3u;
  }
  // IVAR/Thermia 2025 technical list p35 section 6.2, XTR M (8 kW), kW.
  // Interpolate power pair, then compute ratio; no extrapolation, no part-load claim.
  static constexpr float a_axis[]={-25,-20,-15,-10,-7,-2,2,7,12,15,20,25,30,35};
  static constexpr float w_axis[]={25,35,45,55,65};
  static constexpr float q_table[14][5]={{5.70f,5.25f,5.02f,4.90f,4.72f},{6.60f,6.25f,6.01f,5.65f,5.45f},{7.40f,7.14f,6.82f,6.49f,6.25f},{8.25f,8.00f,7.88f,7.58f,7.32f},{8.62f,8.00f,8.00f,8.00f,8.00f},{8.81f,8.00f,8.00f,8.00f,8.00f},{8.91f,8.00f,8.00f,8.00f,8.00f},{9.19f,8.00f,8.00f,8.00f,8.00f},{9.85f,9.45f,9.25f,9.15f,9.05f},{10.40f,9.75f,9.55f,9.33f,9.18f},{11.30f,10.51f,10.25f,9.98f,9.78f},{12.11f,11.44f,11.16f,10.80f,10.45f},{12.85f,12.22f,11.90f,11.70f,11.50f},{13.70f,12.98f,12.40f,12.20f,12.00f}};
  static constexpr float p_table[14][5]={{3.02f,2.98f,3.08f,3.38f,3.63f},{2.97f,3.23f,3.32f,3.53f,3.82f},{2.88f,3.38f,3.43f,3.71f,4.03f},{2.61f,3.08f,3.58f,3.91f,4.36f},{2.46f,2.67f,3.33f,3.92f,4.42f},{2.08f,2.11f,2.81f,3.40f,3.88f},{1.82f,1.90f,2.50f,2.99f,3.62f},{1.52f,1.63f,2.16f,2.67f,3.11f},{1.47f,1.77f,2.13f,2.73f,3.28f},{1.39f,1.68f,2.11f,2.67f,3.12f},{1.32f,1.68f,2.18f,2.60f,3.14f},{1.27f,1.66f,2.19f,2.62f,3.21f},{1.20f,1.61f,2.18f,2.64f,3.29f},{1.14f,1.57f,2.11f,2.58f,3.19f}};
  float rq=NAN,rp=NAN;
  if((mode==1u || mode==2u) && temp && std::isfinite(ambient) && ambient>=a_axis[0] && ambient<=a_axis[13] && water>=w_axis[0] && water<=w_axis[4]) {
    unsigned i=0,j=0;while(i<12u && ambient>a_axis[i+1])++i;while(j<3u && water>w_axis[j+1])++j;
    const float x=(ambient-a_axis[i])/(a_axis[i+1]-a_axis[i]),y=(water-w_axis[j])/(w_axis[j+1]-w_axis[j]);
    auto interp=[&](const float (&t)[14][5]){return (1-x)*((1-y)*t[i][j]+y*t[i][j+1])+x*((1-y)*t[i+1][j]+y*t[i+1][j+1]);};
    rq=1000.f*interp(q_table);rp=1000.f*interp(p_table);
  }
  pub(thermia_ctx.e851_ref_thermal,rq);pub(thermia_ctx.e851_ref_electric,rp);pub(thermia_ctx.e851_ref_cop,std::isfinite(rp)&&rp>0?rq/rp:NAN);
  const std::array<float,4> config={thermia_ctx.e851_q0->state,thermia_ctx.e851_q1->state,thermia_ctx.e851_q2->state,thermia_ctx.e851_q3->state};
  bool changed=false;for(unsigned i=0;i<4;++i)if(config[i]!=thermia_ctx.runtime.private_energy.e851_config[i])changed=true;
  if(changed){thermia_ctx.runtime.private_energy.e851_config=config;thermia_ctx.runtime.private_energy.e851_total.fill(0);thermia_ctx.runtime.private_energy.e851_daily.fill(0);thermia_ctx.runtime.private_energy.e851_coverage.fill(0);thermia_ctx.runtime.private_energy.e851_day_coverage.fill(0);thermia_ctx.runtime.private_energy.e851_prev_valid=false;}
  const auto wall=thermia_ctx.service_ha_time->now();
  const uint32_t day=(thermia_ctx.runtime.clock.service_ha_time_synced&&wall.is_valid()&&wall.year>=2000u&&wall.year<=2099u)?uint32_t(wall.year)*10000u+uint32_t(wall.month)*100u+uint32_t(wall.day_of_month):0u;
  const bool same_day=day&&day==thermia_ctx.runtime.private_energy.e851_day;
  if(day!=thermia_ctx.runtime.private_energy.e851_day){thermia_ctx.runtime.private_energy.e851_day=day;thermia_ctx.runtime.private_energy.e851_daily.fill(0);thermia_ctx.runtime.private_energy.e851_day_coverage.fill(0);}
  // q75 is an explicit per-mode assumption, NOT the 7 L/min flow-switch threshold.
  const float anchor=mode?config[mode-1]:NAN;
  const float flow=pump_ok&&pump>0&&mode&&std::isfinite(anchor)&&anchor>0?anchor*pump/75.f:NAN;
  const float heat=temp&&std::isfinite(flow)?flow*dt*(4186.f/60.f):NAN;
  pub(thermia_ctx.e851_flow,flow);pub(thermia_ctx.e851_heat,heat);
  // Only expected-sign intervals of the same qualified mode contribute. Opposite sign is omitted and visible in quality.
  const bool valid=std::isfinite(heat)&&((mode<=2u&&mode>0u&&heat>=0)||(mode>=3u&&heat<=0));
  const uint32_t elapsed=uint32_t(now-thermia_ctx.runtime.private_energy.e851_prev_ms);
  if(valid&&thermia_ctx.runtime.private_energy.e851_prev_valid&&mode==thermia_ctx.runtime.private_energy.e851_prev_mode&&elapsed&&elapsed<=7500u){
    unsigned k=mode-1;double e=(std::abs(double(heat))+std::abs(double(thermia_ctx.runtime.private_energy.e851_prev_heat)))*0.5*double(elapsed)/3600000000.0;
    thermia_ctx.runtime.private_energy.e851_total[k]+=e;thermia_ctx.runtime.private_energy.e851_coverage[k]+=elapsed;
    if(same_day){thermia_ctx.runtime.private_energy.e851_daily[k]+=e;thermia_ctx.runtime.private_energy.e851_day_coverage[k]+=elapsed;}
  }
  // DEV085.6: independent electrical coverage and signed paired heat/electricity.
  // This uses the SAME fresh current/frequency source as the calibration recorder.
  const float amps=thermia_ctx.thermia_compressor_current->state, hz=thermia_ctx.thermia_compressor_frequency->state;
  const std::array<float,2> ecfg={thermia_ctx.e856_gain->state,thermia_ctx.e856_base->state};
  const bool cfg_ok=std::isfinite(ecfg[0])&&ecfg[0]>0.f&&ecfg[0]<=1500.f&&std::isfinite(ecfg[1])&&ecfg[1]>=0.f&&ecfg[1]<=1000.f;
  const bool electrical_ok=cfg_ok&&fresh(1)&&fresh(2)&&ts[1]==ts[2]&&thermia_ctx.thermia_compressor_current->has_state()&&thermia_ctx.thermia_compressor_frequency->has_state()&&std::isfinite(amps)&&amps>=0.f&&std::isfinite(hz)&&hz>=0.f;
  const float estimated_w=electrical_ok?ecfg[1]+ecfg[0]*amps:NAN;
  const bool paired=electrical_ok&&std::isfinite(heat)&&(mode==1u||mode==2u||mode==4u);
  auto &et=thermia_ctx.runtime.private_energy.e856_total;auto &ed=thermia_ctx.runtime.private_energy.e856_day_total;auto &ec=thermia_ctx.runtime.private_energy.e856_cov;auto &edc=thermia_ctx.runtime.private_energy.e856_day_cov;
  const bool echange=ecfg!=thermia_ctx.runtime.private_energy.e856_config;
  if(echange){thermia_ctx.runtime.private_energy.e856_config=ecfg;et.fill(0);ed.fill(0);ec.fill(0);edc.fill(0);thermia_ctx.runtime.private_energy.e856_mask=0;}
  if(changed){et[1]=et[2]=ed[1]=ed[2]=0;ec[1]=edc[1]=0;thermia_ctx.runtime.private_energy.e856_mask&=1u;}
  if(!same_day){ed.fill(0);edc.fill(0);}
  const uint8_t emask=(electrical_ok?1u:0u)|(paired?2u:0u);
  const unsigned eboth=emask&thermia_ctx.runtime.private_energy.e856_mask;
  const auto &eprev=thermia_ctx.runtime.private_energy.e856_prev;
  auto& modes=energy_periods::mode_lifetime();
  const bool known_idle=d_known&&!d_active&&fresh(1)&&thermia_ctx.thermia_compressor_running->has_state()&&!thermia_ctx.thermia_compressor_running->state;
  const unsigned bucket=energy_periods::ModeLifetime::bucket(mode,known_idle);
  // Do not bridge a previous sample's expiry even when the new endpoint is fresh.
  auto remaining=[&](uint32_t stamp,uint32_t ttl=10000u){return energy_review::remaining(now,stamp,0u,ttl);};
  const uint32_t bus_ttl=bus?remaining(bus_ms):0u;
  const uint32_t electric_ttl=electrical_ok&&std::isfinite(estimated_w)?std::min(bus_ttl,remaining(ts[1])):0u;
  const uint32_t defrost_ttl=direct?remaining(ts[15]):oem?remaining(thermia_ctx.runtime.telemetry.w2r65_0820_ms,30000u):0u;
  uint32_t mode_ttl=std::min(bus_ttl,defrost_ttl);
  if(mode>=1u&&mode<=3u)mode_ttl=std::min({mode_ttl,remaining(ts[1]),remaining(ts[15]),remaining(ts[18],30000u),remaining(ts[19],30000u)});
  else if(bucket==5u)mode_ttl=std::min(mode_ttl,remaining(ts[1]));
  else if(bucket==6u)mode_ttl=0u;
  const uint32_t cooling_ttl=mode==3u&&valid?std::min({electric_ttl,mode_ttl,remaining(ts[20]),remaining(ts[5])}):0u;
  modes.instant_eer=cooling_ttl&&estimated_w>0?-heat/estimated_w:NAN;
  // Maps are observed, not an interpolation of the manufacturer's full-load table.
  // Source 7 is measured system supply, not the condenser outlet nor desired supply.
  const auto hyd_stamp=thermia_ctx.runtime.cache.c5dn_hydraulic_rx_ms;
  const int16_t hyd_supply=int16_t(thermia_ctx.runtime.cache.c5dn_hydraulic_words[7u]);
  const bool supply_ok=mode==1u&&page(hyd_stamp,30000u)&&hyd_supply>=-20&&hyd_supply<=90;
  const uint32_t pair_life=mode>=1u&&mode<=3u&&valid?std::min({electric_ttl,mode_ttl,remaining(ts[20]),remaining(ts[5])}):0u;
  const energy_review::PerformanceMap::Coordinates coords{ambient,water,hz,supply_ok?float(hyd_supply):NAN};
  const energy_review::PerformanceMap::Ttls coord_life{fresh(11)?remaining(ts[11]):0u,temp?remaining(ts[5]):0u,electric_ttl,supply_ok?remaining(hyd_stamp,30000u):0u};
  energy_review::performance_map().observe(now,mode,estimated_w,std::abs(heat),pair_life,coords,coord_life,echange||changed);
  const bool mode_continuous=mode_ttl&&energy_periods::ModeLifetime::covers(elapsed,thermia_ctx.runtime.private_energy.core11_prev_mode_ttl);
  if(electric_ttl&&(eboth&1u)&&energy_periods::ModeLifetime::covers(elapsed,thermia_ctx.runtime.private_energy.core11_prev_electric_ttl)){
    const double k=double(elapsed)/3600000000.0;
    const double e=(double(estimated_w)+eprev[0])*0.5*k;
    et[0]+=e;ec[0]+=elapsed;if(same_day){ed[0]+=e;edc[0]+=elapsed;}
    const bool cooling_pair=mode_continuous&&cooling_ttl&&
      energy_periods::ModeLifetime::covers(elapsed,thermia_ctx.runtime.private_energy.core11_prev_cooling_ttl)&&
      mode==3u&&thermia_ctx.runtime.private_energy.e851_prev_mode==3u&&
      valid&&thermia_ctx.runtime.private_energy.e851_prev_valid&&estimated_w>0&&eprev[0]>0;
    const double extracted=cooling_pair?-(double(heat)+eprev[1])*0.5*k:0.0;
    modes.add(mode_continuous?thermia_ctx.runtime.private_energy.core11_prev_bucket:6u,bucket,e,elapsed,cooling_pair,extracted);
    // Only like-mode endpoints; signed heat including defrost, not average COP.
    if((eboth&2u)&&mode==thermia_ctx.runtime.private_energy.e851_prev_mode){
      const double q=(double(heat)+eprev[1])*0.5*k;
      et[1]+=e;et[2]+=q;ec[1]+=elapsed;
      if(same_day){ed[1]+=e;ed[2]+=q;edc[1]+=elapsed;}
    }
  }
  thermia_ctx.runtime.private_energy.core11_prev_bucket=uint8_t(bucket);
  thermia_ctx.runtime.private_energy.core11_prev_electric_ttl=electric_ttl;
  thermia_ctx.runtime.private_energy.core11_prev_mode_ttl=mode_ttl;
  thermia_ctx.runtime.private_energy.core11_prev_cooling_ttl=cooling_ttl;
  thermia_ctx.runtime.private_energy.e856_mask=emask;thermia_ctx.runtime.private_energy.e856_prev[0]=estimated_w;thermia_ctx.runtime.private_energy.e856_prev[1]=heat;
  pub(thermia_ctx.e856_power_sensor,estimated_w);
  pub(thermia_ctx.e856_total_sensor,ec[0]?float(et[0]):NAN);
  pub(thermia_ctx.e856_day_sensor,edc[0]?float(ed[0]):NAN);
  pub(thermia_ctx.e856_cov_sensor,float(double(ec[0])/3600000.0));
  pub(thermia_ctx.e856_day_cov_sensor,day?float(double(edc[0])/3600000.0):NAN);
  pub(thermia_ctx.e856_cop_sensor,paired&&(mode==1u||mode==2u)&&estimated_w>0&&heat>0?heat/estimated_w:NAN);
  pub(thermia_ctx.e856_cop_total_sensor,et[1]>0&&et[2]>0?float(et[2]/et[1]):NAN);
  pub(thermia_ctx.e856_cop_day_sensor,ed[1]>0&&ed[2]>0?float(ed[2]/ed[1]):NAN);
  pub(thermia_ctx.e856_paired_e_day_sensor,edc[1]?float(ed[1]):NAN);
  pub(thermia_ctx.e856_paired_q_day_sensor,edc[1]?float(ed[2]):NAN);
  pub(thermia_ctx.e856_paired_cov_day_sensor,day?float(double(edc[1])/3600000.0):NAN);
  pub(thermia_ctx.e856_paired_cov_sensor,float(double(ec[1])/3600000.0));
  char eq[320];snprintf(eq,sizeof(eq),"ESTIMATED / not measured | Current: %s | Flow: assumed | Aux power not included | Net COP: paired heat/DHW/defrost only | Cooling flow: %s | Mode ledger: %s | Day: %s",electrical_ok?"fresh":"missing/disabled",std::isfinite(config[2])&&config[2]>0?"assumed":"unset",modes.invalid_record?"invalid checkpoint retained":"observed since upgrade",day?"partial":"unknown");
  text(thermia_ctx.e856_quality,eq);
  thermia_ctx.runtime.private_energy.e851_prev_valid=valid;thermia_ctx.runtime.private_energy.e851_prev_mode=mode;thermia_ctx.runtime.private_energy.e851_prev_ms=now;thermia_ctx.runtime.private_energy.e851_prev_heat=heat;
  // Keep the tariff-only estimated power freshness contract. No meter pairing.
  auto &review=thermia_ctx.runtime.private_energy.calibration;
  constexpr uint32_t ttl=energy_review::pair_ttl_ms;
  const uint32_t mt=electrical_ok?std::min(energy_review::remaining(now,ts[1],0u,ttl),energy_review::remaining(now,bus_ms,0u,ttl)):0u;
  review.model_stamp=now;review.model_lifetime=mt;review.model_power=estimated_w;
  review.model_valid=energy_review::nonnegative(estimated_w)&&mt>0;
  char quality[240];snprintf(quality,sizeof(quality),"Scenario / UNCALIBRATED | Pump: %s | Mode: %u | Flow anchor: %s | Delta T: %s | Integration: %s | OEM ref: %s",pump_ok?"fresh":"missing",mode, std::isfinite(anchor)&&anchor>0?"assumed":"unset",temp?"fresh":"missing",valid?"qualified sign":"excluded",std::isfinite(rq)?"in table":"unavailable");
  text(thermia_ctx.e851_quality,quality);
  pub(thermia_ctx.e851_energy_0_total,thermia_ctx.runtime.private_energy.e851_coverage[0]?float(thermia_ctx.runtime.private_energy.e851_total[0]):NAN);
  pub(thermia_ctx.e851_energy_0_day,thermia_ctx.runtime.private_energy.e851_day_coverage[0]?float(thermia_ctx.runtime.private_energy.e851_daily[0]):NAN);
  pub(thermia_ctx.e851_coverage_0,thermia_ctx.runtime.private_energy.e851_coverage[0]?float(double(thermia_ctx.runtime.private_energy.e851_coverage[0])/3600000.0):NAN);
  pub(thermia_ctx.e851_energy_1_total,thermia_ctx.runtime.private_energy.e851_coverage[1]?float(thermia_ctx.runtime.private_energy.e851_total[1]):NAN);
  pub(thermia_ctx.e851_energy_1_day,thermia_ctx.runtime.private_energy.e851_day_coverage[1]?float(thermia_ctx.runtime.private_energy.e851_daily[1]):NAN);
  pub(thermia_ctx.e851_coverage_1,thermia_ctx.runtime.private_energy.e851_coverage[1]?float(double(thermia_ctx.runtime.private_energy.e851_coverage[1])/3600000.0):NAN);
  pub(thermia_ctx.e851_energy_2_total,thermia_ctx.runtime.private_energy.e851_coverage[2]?float(thermia_ctx.runtime.private_energy.e851_total[2]):NAN);
  pub(thermia_ctx.e851_energy_2_day,thermia_ctx.runtime.private_energy.e851_day_coverage[2]?float(thermia_ctx.runtime.private_energy.e851_daily[2]):NAN);
  pub(thermia_ctx.e851_coverage_2,thermia_ctx.runtime.private_energy.e851_coverage[2]?float(double(thermia_ctx.runtime.private_energy.e851_coverage[2])/3600000.0):NAN);
  pub(thermia_ctx.e851_energy_3_total,thermia_ctx.runtime.private_energy.e851_coverage[3]?float(thermia_ctx.runtime.private_energy.e851_total[3]):NAN);
  pub(thermia_ctx.e851_energy_3_day,thermia_ctx.runtime.private_energy.e851_day_coverage[3]?float(thermia_ctx.runtime.private_energy.e851_daily[3]):NAN);
  pub(thermia_ctx.e851_coverage_3,thermia_ctx.runtime.private_energy.e851_coverage[3]?float(double(thermia_ctx.runtime.private_energy.e851_coverage[3])/3600000.0):NAN);
}

// Service-dev085.6 PRIVATE source line 38956: interval / 24 / then / 0
template <class Bindings>
inline void interval_24_then_0(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  const uint32_t now=millis();
  const uint32_t bus_ms=thermia_ctx.runtime.transport.thermia_last_valid_frame_ms;
  const bool bus=bus_ms && uint32_t(now-bus_ms)<=10000u;
  const auto &ts=thermia_ctx.runtime.telemetry.native_direct_odu_sample_ms;
  const auto &tv=thermia_ctx.runtime.telemetry.native_direct_odu_sample_valid;
  auto fresh=[&](unsigned i,uint32_t ttl=10000u){return bus && tv[i] && uint32_t(now-ts[i])<=ttl;};
  auto get=[&](unsigned i,auto *s)->float {return fresh(i) && s->has_state() && std::isfinite(s->state)?s->state:NAN;};
  auto pub=[](auto *s,float v){if(!s->has_state() || (std::isnan(v)?!std::isnan(s->state):s->state!=v))s->publish_state(v);};
  const float hz=get(1,thermia_ctx.thermia_compressor_frequency);
  const float amps=get(2,thermia_ctx.thermia_compressor_current);
  const float pressure=get(0,thermia_ctx.thermia_high_pressure);
  const float water=get(6,thermia_ctx.thermia_condenser_out);
  const float air=get(11,thermia_ctx.thermia_average_outdoor_temperature);
  const float gas=get(9,thermia_ctx.thermia_discharge_gas_temperature);
  // Direct state only: do not use stale or ambiguous production modes or defrost fallback.
  const bool context=fresh(15)&&fresh(18,30000u)&&fresh(19,30000u)&&thermia_ctx.runtime.telemetry.native_direct_active_context_complete&&
    thermia_ctx.dev081_defrost_direct->has_state()&&!thermia_ctx.dev081_defrost_direct->state&&
    thermia_ctx.thermia_heating_active->has_state()&&thermia_ctx.thermia_dhw_active->has_state()&&thermia_ctx.thermia_cooling_active->has_state();
  const bool heat=context&&thermia_ctx.thermia_heating_active->state&&!thermia_ctx.thermia_dhw_active->state&&!thermia_ctx.thermia_cooling_active->state;
  const bool dhw=context&&thermia_ctx.thermia_dhw_active->state&&!thermia_ctx.thermia_heating_active->state&&!thermia_ctx.thermia_cooling_active->state;
  const bool running=std::isfinite(hz)&&hz>0.f&&std::isfinite(amps)&&amps>=0.2f&&ts[1]==ts[2];
  const bool production=running&&(heat||dhw);
  const bool paired_water=production&&std::isfinite(water)&&ts[6]==ts[1];
  const bool paired_air=paired_water&&std::isfinite(air)&&ts[11]==ts[6];
  const bool paired_pressure=paired_water&&std::isfinite(pressure)&&pressure>0.f&&ts[0]==ts[6];
  const bool paired_gas=paired_water&&std::isfinite(gas)&&ts[9]==ts[6];
  auto saturation=[](float p_abs)->float {
    // NIST SRD69 propane: Helgeson and Sage (1967), 277.6..360.8 K.
    // log10(P/bar)=4.53678-1149.36/(T/K+24.906). Do not extrapolate.
    if(!std::isfinite(p_abs) || p_abs<=0.f) return NAN;
    const double denom=4.53678-std::log10(double(p_abs));
    if(denom<=0.0) return NAN;
    const double kelvin=1149.36/denom-24.906;
    return kelvin>=277.6 && kelvin<=360.8 ? float(kelvin-273.15) : NAN;
  };
  // Gauge scenario uses standard atmosphere, not a measured atmospheric pressure.
  const float sa=paired_pressure?saturation(pressure):NAN;
  const float sg=paired_pressure?saturation(pressure+1.01325f):NAN;
  pub(thermia_ctx.e852_sat_abs,sa);pub(thermia_ctx.e852_sat_gauge,sg);
  pub(thermia_ctx.e852_approach_abs,std::isfinite(sa)?sa-water:NAN);
  pub(thermia_ctx.e852_approach_gauge,std::isfinite(sg)?sg-water:NAN);
  const auto reference=thermia_ctx.e852_pressure_reference->current_option();
  const bool abs_selected=reference=="Absolute (assumption)";
  const bool gauge_selected=reference=="Gauge (assumption)";
  const float sat=abs_selected?sa:gauge_selected?sg:NAN;
  pub(thermia_ctx.e852_sat,sat);
  pub(thermia_ctx.e852_approach,std::isfinite(sat)?sat-water:NAN);
  pub(thermia_ctx.e852_discharge,std::isfinite(sat)&&paired_gas?gas-sat:NAN);
  pub(thermia_ctx.e852_lift,std::isfinite(sat)&&paired_air?sat-air:NAN);
  // Idealized reservoir proxy only, not refrigerant Carnot COP or actual COP.
  const float lift=paired_air?water-air:NAN;
  pub(thermia_ctx.e852_carnot,paired_air&&lift>=5.f&&water>-273.15f&&air>-273.15f?(water+273.15f)/lift:NAN);
  // At matched operating conditions: current per 10 Hz, not electrical power or percent capacity.
  pub(thermia_ctx.e852_current_index,running&&hz>=10.f?10.f*amps/hz:NAN);
  pub(thermia_ctx.e852_gas_water,paired_gas?gas-water:NAN);
  const char *quality=!bus?"Unknown / bus stale":!production?"Inactive / no qualified heating or DHW":!paired_pressure?"Unknown / incomplete or stale paired pressure and water":!abs_selected&&!gauge_selected?"Pressure reference UNCONFIRMED / diagnostic scenarios only":!std::isfinite(sat)?"Selected assumption / outside NIST correlation domain":gauge_selected?"Gauge ASSUMPTION / +1.01325 bar / not calibrated":"Absolute ASSUMPTION / not calibrated";
  auto *q=thermia_ctx.e852_quality;if(!q->has_state()||q->state!=quality)q->publish_state(quality);
}

// Service-dev085.6 PRIVATE source line 39018: interval / 25 / then / 0
template <class Bindings>
inline void interval_25_then_0(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  if(thermia_ctx.runtime.private_energy.e853_phase==1) thermia_ctx.e853_record->execute(0);
}

// Service-dev085.6 PRIVATE source line 38695: interval / 22 / then / 0
template <class Bindings>
inline void interval_22_then_0(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  const uint32_t now=millis();
  auto &valid=thermia_ctx.runtime.private_energy.dev085_input_valid;
  const auto &stamp=thermia_ctx.runtime.private_energy.dev085_input_stamp;
  const auto &age=thermia_ctx.runtime.private_energy.dev085_input_age;
  const auto &values=thermia_ctx.runtime.private_energy.dev085_input_value;
  for (unsigned i=0;i<2u;++i)
    if (valid[i] && uint32_t(now-stamp[i])>30000u-age[i]) valid[i]=false;
  const bool electric=valid[0], flow=valid[1];
  const uint32_t bus_ms=thermia_ctx.runtime.transport.thermia_last_valid_frame_ms;
  const bool bus=bus_ms && uint32_t(now-bus_ms)<=10000u;
  const auto &ts=thermia_ctx.runtime.telemetry.native_direct_odu_sample_ms;
  const auto &tv=thermia_ctx.runtime.telemetry.native_direct_odu_sample_valid;
  const auto *dt=thermia_ctx.thermia_condenser_delta_t;
  // All three values originate in the same direct FC04 frame. No cached OEM fallback.
  const bool temp=bus && tv[5] && tv[6] && tv[7] && ts[5]==ts[6] && ts[6]==ts[7] &&
    uint32_t(now-ts[7])<=10000u && dt->has_state() && std::isfinite(dt->state);
  const bool thermal=flow && temp;
  const float power=electric?values[0]:NAN;
  const float rate=flow?values[1]:NAN;
  // Water approximation: 4.186 kJ/(L K), 1 L/min = 1/60 L/s.
  const float heat=thermal?rate*dt->state*(4186.0f/60.0f):NAN;
  // Activity is presentation-only; qualify direct evidence again for attribution.
  const uint32_t fresh=::thermia_clean::initializers::native_runtime_fresh_mask(now,ts,tv);
  constexpr uint32_t required=(1u<<1)|(1u<<15)|(1u<<18)|(1u<<19);
  const bool comp=bus && (fresh&(1u<<1)) && thermia_ctx.thermia_compressor_running->has_state();
  const bool active=comp && thermia_ctx.runtime.telemetry.native_direct_active_context_complete && (fresh&required)==required &&
    thermia_ctx.thermia_heating_active->has_state() && thermia_ctx.thermia_dhw_active->has_state() && thermia_ctx.thermia_cooling_active->has_state();
  const uint32_t epoch=thermia_ctx.runtime.session.write_arm_ms;
  const uint32_t dms=thermia_ctx.runtime.telemetry.w2r65_0820_ms;
  const bool oem_defrost_known=bus && epoch && thermia_ctx.runtime.session.write_active && thermia_ctx.runtime.session.write_stage==40u &&
    ::thermia_clean::initializers::native_session_identity(epoch,thermia_ctx.runtime.session.main01_m6_session_epoch,thermia_ctx.runtime.session.main01_native_accepted_epoch,thermia_ctx.runtime.session.main01_cm930_shadow_epoch,thermia_ctx.runtime.session.main01_cm930_shadow_version) &&
    (thermia_ctx.runtime.session.main01_m6_session_state==4u || thermia_ctx.runtime.session.main01_m6_session_state==5u) &&
    (thermia_ctx.runtime.session.main01_cm930_shadow_state==1u || thermia_ctx.runtime.session.main01_cm930_shadow_state==2u) &&
    thermia_ctx.runtime.telemetry.native_odu_comp_down_epoch==epoch && dms && uint32_t(now-dms)<=30000u &&
    ::thermia_clean::initializers::native_stamp_since_floor(dms,thermia_ctx.runtime.session.native_session_order_floor,now) && thermia_ctx.runtime.telemetry.w2r65_0820_words[15u]!=0xFFFFu;
  const bool direct_defrost_known=bus && (fresh&(1u<<15)) && thermia_ctx.dev081_defrost_direct->has_state() && uint32_t(now-ts[15])<=10000u;
  const bool defrost_known=direct_defrost_known || oem_defrost_known;
  const bool defrost=direct_defrost_known?thermia_ctx.dev081_defrost_direct->state:
    (oem_defrost_known && (thermia_ctx.runtime.telemetry.w2r65_0820_words[15u]&0x0004u));
  // 0 unclassified, 1 heat, 2 DHW, 3 cooling, 4 defrost, 5 compressor off.
  // Unknown defrost is deliberately not classified as confirmed non-defrost.
  unsigned mode=0u;
  if (defrost) mode=4u;
  else if (defrost_known && comp) {
    if (!thermia_ctx.thermia_compressor_running->state) mode=5u;
    else if (active) {
      const unsigned m=(thermia_ctx.thermia_heating_active->state?1u:0u)|(thermia_ctx.thermia_dhw_active->state?2u:0u)|(thermia_ctx.thermia_cooling_active->state?4u:0u);
      if (m==1u) mode=1u; else if (m==2u) mode=2u; else if (m==4u) mode=3u;
    }
  }
  const auto wall=thermia_ctx.service_ha_time->now();
  const uint32_t day=(thermia_ctx.runtime.clock.service_ha_time_synced && wall.is_valid() && wall.year>=2000u && wall.year<=2099u)?
    uint32_t(wall.year)*10000u+uint32_t(wall.month)*100u+uint32_t(wall.day_of_month):0u;
  auto &daily=thermia_ctx.runtime.private_energy.dev085_daily; auto &dcov=thermia_ctx.runtime.private_energy.dev085_daily_coverage;
  const bool same_day=day && day==thermia_ctx.runtime.private_energy.dev085_day;
  if (day!=thermia_ctx.runtime.private_energy.dev085_day) { daily.fill(0.0); dcov.fill(0u); thermia_ctx.runtime.private_energy.dev085_day=day; }
  auto &a=thermia_ctx.runtime.private_energy.dev085_total; auto &cov=thermia_ctx.runtime.private_energy.dev085_coverage;
  const uint32_t mask=(electric?1u:0u)|(thermal?2u:0u);
  const uint32_t both=mask&thermia_ctx.runtime.private_energy.dev085_prev_mask;
  const uint32_t elapsed=uint32_t(now-thermia_ctx.runtime.private_energy.dev085_prev_ms);
  if (both && elapsed && elapsed<=7500u) {
    const double hours=double(elapsed)/3600000000.0; // W*ms -> kWh
    const auto &prev=thermia_ctx.runtime.private_energy.dev085_prev_values;
    const unsigned m=(mode==thermia_ctx.runtime.private_energy.dev085_prev_mode)?mode:0u;
    auto add=[&](unsigned i,double e){ a[i]+=e; if(same_day) daily[i]+=e; };
    auto cover=[&](unsigned i){cov[i]+=elapsed; if(same_day) dcov[i]+=elapsed;};
    double ep=0.0, positive=0.0, negative=0.0;
    if (both&1u) {
      ep=(double(prev[0])+double(power))*0.5*hours;
      add(0,ep); cover(0); add(m?6u+m:12u,ep);
    }
    if (both&2u) {
      const double x=prev[1], y=heat;
      // Split a sign crossing linearly so heating/cooling are not both overcounted.
      if(x>=0.0 && y>=0.0) positive=(x+y)*0.5*hours;
      else if(x<=0.0 && y<=0.0) negative=-(x+y)*0.5*hours;
      else {
        const double pos=x>0.0?x:y, neg=x<0.0?-x:-y;
        positive=0.5*pos*pos/(pos+neg)*hours;
        negative=0.5*neg*neg/(pos+neg)*hours;
      }
      add(1,positive); add(2,negative); cover(1);
    }
    // COP is a ratio of energy over identical qualified intervals, never an average of instantaneous ratios.
    // Defrost is included as signed heat; idle and unclassified intervals are excluded.
    if (both==3u && (m==1u || m==2u || m==4u)) {add(3,ep); add(4,positive-negative); cover(2);}
    if (both==3u && m==3u) {add(5,ep); add(6,negative-positive); cover(3);}
  }
  thermia_ctx.runtime.private_energy.dev085_prev_mask=mask; thermia_ctx.runtime.private_energy.dev085_prev_ms=now; thermia_ctx.runtime.private_energy.dev085_prev_mode=mode;
  thermia_ctx.runtime.private_energy.dev085_prev_values[0]=power; thermia_ctx.runtime.private_energy.dev085_prev_values[1]=heat;
  auto pub=[](auto *s,float v){if(!s->has_state() || (std::isnan(v)?!std::isnan(s->state):s->state!=v)) s->publish_state(v);};
  pub(thermia_ctx.dev085_electrical,power); pub(thermia_ctx.dev085_flow,rate); pub(thermia_ctx.dev085_thermal,heat);
  pub(thermia_ctx.dev085_cop,electric && thermal && power>0.0f && heat>0.0f && (mode==1u || mode==2u)?heat/power:NAN);
  pub(thermia_ctx.dev085_eer,electric && thermal && power>0.0f && heat<0.0f && mode==3u?-heat/power:NAN);
  char quality[220];
  snprintf(quality,sizeof(quality),"Power: %s | Flow: %s | Condenser pair: %s | Mode: %s | Local day: %s | Observed only; water approximation",
    electric?"fresh":"missing/stale",flow?"fresh":"missing/stale",temp?"fresh":"missing/stale",mode?"qualified":"unclassified",day?"partial since boot/sync":"unknown");
  if (!thermia_ctx.dev085_quality->has_state() || thermia_ctx.dev085_quality->state!=quality) thermia_ctx.dev085_quality->publish_state(quality);
}

} // namespace thermia_clean

#pragma once
#include "energy_calibration.h"
#include <array>
#include <cstdint>
#include <cmath>
namespace thermia_clean {
struct PrivateEnergyState {
  energy_review::State calibration;
  std::array<float,2> e856_config = std::array<float,2>{-1.f,-1.f};
  std::array<float,2> e856_prev = std::array<float,2>{};
  uint8_t e856_mask = 0;
  uint8_t core11_prev_bucket = 6;
  uint32_t core11_prev_electric_ttl = 0;
  uint32_t core11_prev_mode_ttl = 0;
  uint32_t core11_prev_cooling_ttl = 0;
  std::array<double,3> e856_total = std::array<double,3>{};
  std::array<double,3> e856_day_total = std::array<double,3>{};
  std::array<uint64_t,2> e856_cov = std::array<uint64_t,2>{};
  std::array<uint64_t,2> e856_day_cov = std::array<uint64_t,2>{};
  uint8_t e853_phase = 0;
  uint32_t e853_start_ms = 0;
  uint32_t e853_last_ms = 0;
  uint32_t e853_start_utc = 0;
  uint32_t e853_end_utc = 0;
  uint32_t e853_duration_ms = 0;
  uint32_t e853_core_ms = 0;
  uint32_t e853_ext_ms = 0;
  uint8_t e853_mask = 0;
  uint8_t e853_prev_mode = 0;
  std::array<double,9> e853_prev = std::array<double,9>{};
  std::array<double,2> e853_core = std::array<double,2>{};
  std::array<double,9> e853_ext = std::array<double,9>{};
  std::array<uint32_t,6> e853_modes_ms = std::array<uint32_t,6>{};
  float e853_meter = NAN;
  uint8_t e855_prev_mask = 0;
  uint32_t e855_temp_ms = 0;
  uint32_t e855_joint_ms = 0;
  uint32_t e855_bin_ms = 0;
  std::array<double,66> e855_mode = std::array<double,66>{};
  std::array<double,198> e855_bins = std::array<double,198>{};
  std::array<uint16_t,4> e855_aux_first = std::array<uint16_t,4>{};
  std::array<uint16_t,4> e855_aux_last = std::array<uint16_t,4>{};
  uint32_t e855_aux_first_age = 0;
  uint32_t e855_aux_last_age = 0;
  uint32_t e855_aux_first_epoch = 0;
  uint32_t e855_aux_last_epoch = 0;
  uint32_t e851_prev_ms = 0;
  uint8_t e851_prev_mode = 0;
  float e851_prev_heat = 0;
  bool e851_prev_valid = false;
  uint32_t e851_day = 0;
  std::array<double,4> e851_total = std::array<double,4>{};
  std::array<double,4> e851_daily = std::array<double,4>{};
  std::array<uint64_t,4> e851_coverage = std::array<uint64_t,4>{};
  std::array<uint64_t,4> e851_day_coverage = std::array<uint64_t,4>{};
  std::array<float,4> e851_config = std::array<float,4>{};
  std::array<bool,2> dev085_input_valid = std::array<bool,2>{};
  std::array<uint32_t,2> dev085_input_stamp = std::array<uint32_t,2>{};
  std::array<uint32_t,2> dev085_input_age = std::array<uint32_t,2>{};
  std::array<float,2> dev085_input_value = std::array<float,2>{};
  uint32_t dev085_prev_mask = 0;
  uint32_t dev085_prev_ms = 0;
  uint32_t dev085_prev_mode = 0;
  std::array<float,2> dev085_prev_values = std::array<float,2>{};
  uint32_t dev085_day = 0;
  std::array<double,13> dev085_total = std::array<double,13>{};
  std::array<double,13> dev085_daily = std::array<double,13>{};
  std::array<uint64_t,4> dev085_coverage = std::array<uint64_t,4>{};
  std::array<uint64_t,4> dev085_daily_coverage = std::array<uint64_t,4>{};
};
} // namespace thermia_clean

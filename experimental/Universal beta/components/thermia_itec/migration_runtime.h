#pragma once
// Core 0.6: one native RAM state, with the original Universal boot defaults.
// Persistent ESPHome preferences remain outside this state. No authorization
// or transaction behavior is introduced by this storage consolidation.
#include "runtime_state.h"
#include <functional>
namespace thermia_clean::migration_runtime {
struct UniversalFields {
  uint32_t cm930u_individual_profile = 0;
  uint32_t cm930u_individual_session = 0;
  unsigned cm930u_user_key = 0;
  unsigned cm930u_edit_slot = 0;
  std::array<uint16_t, 3> cm930u_words = std::array<uint16_t, 3>{65535u,65535u,65535u};
  std::array<uint32_t, 3> cm930u_stamps = std::array<uint32_t, 3>{};
  bool cm930u_native_conflict = false;
  bool cm930u_pending_start = false;
  uint32_t cm930u_trial_target = 0;
  uint8_t cm930u_trial_route = 0;
  std::string cm930u_trial_label = std::string{};
  std::array<uint32_t,14> cm930u_passive_sample_ms = std::array<uint32_t,14>{{}};
  std::array<bool,14> cm930u_passive_sample_valid = std::array<bool,14>{{}};
  uint8_t rc02_cold_geometry = 0;
  uint32_t user_c8_compressor_sample_ms = 0;
  uint32_t user_c8_compressor_completed_count = 0;
  uint32_t user_c8_compressor_last_completed_s = 0;
  uint64_t user_c8_compressor_completed_total_s = 0;
  std::function<uint32_t()> cm930u_individual_session_source = std::function<uint32_t()>{};
  std::function<float(unsigned)> cm930u_observed_setting = std::function<float(unsigned)>{};
  std::function<void(unsigned,uint32_t)> cm930u_modern = std::function<void(unsigned,uint32_t)>{};
  std::function<float(unsigned)> cm930u_cache = std::function<float(unsigned)>{};
  std::function<void(unsigned,std::array<uint16_t,7>,std::array<uint16_t,7>)> cm930u_command_action = std::function<void(unsigned,std::array<uint16_t,7>,std::array<uint16_t,7>)>{};
  std::function<void(unsigned,unsigned,int)> cm930u_user_action = std::function<void(unsigned,unsigned,int)>{};
  std::function<void(unsigned,unsigned,unsigned,unsigned,unsigned)> cm930u_edit_action = std::function<void(unsigned,unsigned,unsigned,unsigned,unsigned)>{};
  std::function<std::string(unsigned)> cm930u_text = std::function<std::string(unsigned)>{};
};
struct Runtime final : RuntimeState {
  UniversalFields universal;
  Runtime() { session.svc16_auto_cold_armed=false; } // Universal default, not standalone default
};
inline Runtime& runtime() { static Runtime value; return value; }
} // namespace thermia_clean::migration_runtime

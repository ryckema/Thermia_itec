#pragma once
// Core 0.6: one native RAM state, with the original Universal boot defaults.
// Persistent ESPHome preferences remain outside this state. No authorization
// or transaction behavior is introduced by this storage consolidation.
#include "runtime_state.h"
#include "universal_rc3_native_policy.h"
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
  // UART setup installs captureless callbacks once. Preserve null-before-init
  // and existing call-site guards; no ownership or heap-backed callable needed.
  uint32_t (*cm930u_individual_session_source)() = nullptr;
  float (*cm930u_observed_setting)(unsigned) = nullptr;
  void (*cm930u_modern)(unsigned,uint32_t) = nullptr;
  float (*cm930u_cache)(unsigned) = nullptr;
  void (*cm930u_command_action)(unsigned,std::array<uint16_t,7>,std::array<uint16_t,7>) = nullptr;
  void (*cm930u_user_action)(unsigned,unsigned,int) = nullptr;
  void (*cm930u_edit_action)(unsigned,unsigned,unsigned,unsigned,unsigned) = nullptr;
  std::string (*cm930u_text)(unsigned) = nullptr;
};
struct Runtime final : RuntimeState {
  UniversalFields universal;
  // Actual native session and register storage previously owned by the
  // UART-local engine. The same runtime now owns both route states.
  // Never alias observed, committed and desired images.
  universal_rc3::cm930_modern::RuntimePolicy native_policy{};
  universal_rc3::cm930_decode::Cache native_observed{};
  read_lifecycle::ReferenceCadence reference_read_cadence{};
  Runtime() {
    native_policy.config_images.bind_reference(cache,refresh);
    session.svc16_auto_cold_armed=false;
  } // Universal default, not standalone default
  // RuntimeState owns shared bytes, and must be copied before policy-local
  // storage. Rebind on construction; assignment keeps this Runtime's pointers.
  Runtime(const Runtime& other):Runtime(){*this=other;}
  Runtime& operator=(const Runtime&)=default;
};
inline Runtime& runtime() { static Runtime value; return value; }
} // namespace thermia_clean::migration_runtime

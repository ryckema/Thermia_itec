#pragma once
// Native-only immutable helpers whose exact Universal implementation differs from the standalone source.
// No new semantics, authorization or register mappings.
#include "common.h"
#include "model_build.h"
#include "native_lifecycle_coordinator.h"
#include "parameter_registry.h"
#include "shared_core_helpers.h"
namespace thermia_clean::migration_helpers {
inline constexpr auto cm930u_profile_label = [](uint32_t key)->std::string { return ::thermia_clean::model_build::label(key); };

inline constexpr auto cm930u_xtr_selected = [](uint8_t profile,bool legacy_opt_in)->bool {
  return ::thermia_clean::model_build::xtr && ::thermia_clean::native_engine::LifecycleCoordinator::legacy_selected(profile,legacy_opt_in);
};

inline constexpr auto cm930u_propagated_outdoor = [](int16_t value)->float {
  const uint16_t raw=uint16_t(value);
  const int decoded=(raw>=0x0080u && raw<=0x00FFu)?int(raw)-256:int(value);
  return decoded>-50 && decoded<70 ? float(decoded) : NAN;
};

inline constexpr auto cm930u_eco8_output_identity = [](uint32_t now,const std::array<uint16_t,3>& words,const std::array<uint32_t,3>& stamps)->bool {
  return words[0]==230u && words[1]==4u && stamps[0] && stamps[1] &&
         uint32_t(now-stamps[0])<300000u && uint32_t(now-stamps[1])<3600000u;
};

// Use the same committed image storage and independent observation equality
// as Service, CURRENT and the alternate configuration engine.
using ::thermia_clean::core_helpers::native_owned_page_fresh;
using ::thermia_clean::core_helpers::native_owned_page_credit;

// Compatibility name: use the same validated policy as the shared registry.
using ::thermia_clean::initializers::svc61_heat_cool_pair;

inline constexpr auto wu11_user_descriptor_allowed = [](int d)->bool {return d==1 || d==3 || d==4 || d==5 || d==6 || d==7 || d==8 || d==9 || d==10 || d==11 || d==12 || d==13 || d==15 || d==16 || d==17 || d==24 || d==25;};

} // namespace thermia_clean::migration_helpers

#pragma once
// Native-only immutable helpers whose exact Universal implementation differs from the standalone source.
// No new semantics, authorization or register mappings.
#include "common.h"
#include "model_build.h"
#include "native_lifecycle_coordinator.h"
#include "parameter_registry.h"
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

inline constexpr auto native_owned_page_fresh = [](unsigned base,unsigned count,uint32_t epoch,uint32_t t,uint32_t owned_epoch,uint32_t owned_ms,const uint16_t* owned,const auto& words,const auto& metadata)->bool {
  if(owned_epoch!=epoch || !owned_ms || uint32_t(t-owned_ms)>300000u || base>words.size() || count>words.size()-base || !count)return false;
  const uint32_t ms=metadata[0][base];
  if(!ms || uint32_t(t-ms)>300000u)return false;
  for(unsigned i=0;i<count;i++)if(metadata[0][base+i]!=ms || metadata[1][base+i]!=epoch || words[base+i]!=owned[i])return false;
  return true;
};

inline constexpr auto native_owned_page_credit = [](uint32_t epoch,uint32_t now,const uint8_t* frame,unsigned count,uint32_t& owned_epoch,uint32_t& owned_ms,uint16_t* owned) {
  owned_epoch=epoch; owned_ms=now;
  for(unsigned i=0;i<count;i++)owned[i]=(uint16_t(frame[7u+2u*i])<<8u)|frame[8u+2u*i];
};

// Compatibility name: use the same validated policy as the shared registry.
using ::thermia_clean::initializers::svc61_heat_cool_pair;

inline constexpr auto wu11_user_descriptor_allowed = [](int d)->bool {return d==1 || d==3 || d==4 || d==5 || d==6 || d==7 || d==8 || d==9 || d==10 || d==11 || d==12 || d==13 || d==15 || d==16 || d==17 || d==24 || d==25;};

} // namespace thermia_clean::migration_helpers

#pragma once
#include "migration_runtime.h"
// Core 0.3: one RAM-only cache and refresh state for the Universal YAML.
// Existing standalone state types, no second shadow cache or session authority.
#include "runtime_state.h"
#include "read_lifecycle.h"
#include "shared_core_helpers.h"
namespace thermia_clean::migration_registers {
inline CacheState& cache() noexcept { return migration_runtime::runtime().cache; }
inline RefreshState& refresh() noexcept { return migration_runtime::runtime().refresh; }
// Preserve Core 0.1 exact unsent-generation deferral before delegating the
// original APP state transition to the common helper. Fixed page timestamps
// always have 39 entries. Reject an invalid stamp index rather than indexing it.
inline constexpr auto app_transition = [](uint8_t event,uint64_t scope,uint32_t epoch,uint32_t stamp,
    std::array<uint64_t,3>& mask,std::array<uint32_t,4>& t,std::array<uint8_t,2>& phase,
    std::array<bool,2>& flags,AppPageTimestamps& page_ms) {
  if(event==8u && !read_lifecycle::exact_unsent(scope,epoch,stamp,mask,t,phase,flags))return;
  if((event==34u || event==35u) && scope>=page_ms.size())return;
  core_helpers::native_app_transition<true>(event,scope,epoch,stamp,mask,t,phase,flags,page_ms);
};
} // namespace thermia_clean::migration_registers

#pragma once
#include <cstdint>
#include <string>
#include <array>
#include "model_registry.h"
#ifndef THERMIA_MODEL_MASK
#error "Thermia: missing model-module mask; use the composed Core 0.4 YAML."
#endif
#if THERMIA_MODEL_MASK < 1 || THERMIA_MODEL_MASK > 63
#error "Thermia: select at least one valid heat pump family."
#endif
namespace thermia_clean::model_build {
inline constexpr unsigned mask=THERMIA_MODEL_MASK;
inline constexpr bool xtr=(mask&16u)!=0;
struct Target {const char* name; uint16_t version,model;};

#define THERMIA_MODEL_TARGET_ROWS
inline constexpr Target targets[]={
#if (THERMIA_MODEL_MASK & 1)
#include "model_targets_itec_1stgen.h"
#endif
#if (THERMIA_MODEL_MASK & 2)
#include "model_targets_eco.h"
#endif
#if (THERMIA_MODEL_MASK & 4)
#include "model_targets_split.h"
#endif
#if (THERMIA_MODEL_MASK & 8)
#include "model_targets_xt.h"
#endif
#if (THERMIA_MODEL_MASK & 16)
#include "model_targets_xtr.h"
#endif
#if (THERMIA_MODEL_MASK & 32)
#include "model_targets_atec.h"
#endif
 };
#undef THERMIA_MODEL_TARGET_ROWS
inline const Target* find(uint16_t v,uint16_t m) {
  for(const auto& t:targets) if(t.version==v && t.model==m) return &t;
  return nullptr;
}
inline bool foreign_allowed(uint16_t v,uint16_t m) {return find(v,m)!=nullptr;}
// Exact XTR family membership, independent of session qualification.
inline bool xtr_family(uint16_t v,uint16_t m) {
  return ::thermia_clean::universal::Registry::xtr_model(v,m)&&foreign_allowed(v,m);
}
// The sole locally qualified reference for this native contract. Keep evidence
// separate from family membership; candidates use the same protocol machinery.
inline bool xtr_native_reference(uint16_t v,uint16_t m) {
  return ::thermia_clean::universal::Registry::xtr_reference_model(v,m)&&foreign_allowed(v,m);
}
// Exact passive identity, not a session grant. No compile hint or fallback
// mapping can select a target; all compiled model families use one lookup.
inline uint32_t observed_target(const std::array<uint16_t,3>& words,
    const std::array<uint32_t,3>& stamps,uint32_t now,bool bus_current){
  using R=::thermia_clean::universal::Registry;
  const uint16_t v=words[0];
  if(!bus_current||!stamps[0]||uint32_t(now-stamps[0])>=300000u||!R::exact(v))return 0u;
  const auto* p=R::profile_for(v);if(!p)return 0u;
  const unsigned i=p->product_register==1337u?1u:2u;
  if(!stamps[i]||uint32_t(now-stamps[i])>=3600000u||!find(v,words[i]))return 0u;
  return (uint32_t(v)<<16)|words[i];
}
// A saved but never-qualified selection is not a session or authorization.
// A deliberate Start/Recover press may request recovery after reboot or a stopped trial;
// admission still belongs to the existing native lifecycle coordinator.
inline bool manual_resume_selection(uint32_t saved, uint8_t install_profile,
                                    uint8_t active_route, bool pending,
                                    bool blocked) {
  return !blocked && !pending && install_profile==2u && active_route<=2u &&
         saved!=0u && !(saved&0x80000000u) &&
         foreign_allowed(uint16_t(saved>>16),uint16_t(saved));
}
// HA preference projection only. The existing installation selector and
// lifecycle remain the sole action/admission paths; this is not connection status.
inline constexpr const char* installation_preference(uint8_t install,uint32_t saved,bool aborted) {
  return !aborted&&(install==0u||install==1u||saved!=0u)?"Automatic (DCM)":"Disabled (RX only)";
}
inline std::string label(uint32_t key) {
  key &= 0x7fffffffu;
  const auto* t=find(uint16_t(key>>16),uint16_t(key));
  return t?std::string(t->name):std::string{};
}
} // namespace thermia_clean::model_build

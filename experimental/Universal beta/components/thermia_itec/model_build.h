#pragma once
#include <cstdint>
#include <string>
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
inline std::string label(uint32_t key) {
  key &= 0x7fffffffu;
  const auto* t=find(uint16_t(key>>16),uint16_t(key));
  return t?std::string(t->name):std::string{};
}
} // namespace thermia_clean::model_build

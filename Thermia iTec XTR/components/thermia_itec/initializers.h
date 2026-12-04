#pragma once
#include "common.h"
#include "pure_initializers.h"
namespace thermia_clean::initializers {
inline const std::function<void(uint32_t,bool,const std::array<esphome::binary_sensor::BinarySensor*,9>&)> native_runtime_evaluate = [](uint32_t fresh,bool complete,const std::array<esphome::binary_sensor::BinarySensor*,9>& v) {
  // Inputs: compressor, heat/DHW/cool context, cycle request, run enable.
  // Outputs: heat/DHW/cool Active. All required sources must be known.
  constexpr uint32_t required=(1u<<1)|(1u<<15)|(1u<<18)|(1u<<19);
  bool known=complete && (fresh&required)==required;
  for(size_t i=0;i<6u;++i) known=known && v[i]->has_state();
  if(!known){
    for(size_t i=6u;i<9u;++i) if(v[i]->has_state()) v[i]->invalidate_state();
    return;
  }
  const bool active=v[0]->state && v[4]->state && v[5]->state;
  for(size_t i=0;i<3u;++i){
    const bool value=active && v[i+1u]->state;
    if(!v[i+6u]->has_state() || v[i+6u]->state!=value) v[i+6u]->publish_state(value);
  }
};

} // namespace thermia_clean::initializers

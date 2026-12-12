#pragma once
#include "common.h"
#include "pure_initializers.h"
#include <cmath>
namespace thermia_clean::initializers {
// XTR S 1N 2.4.3 community trial: observation only, never native admission or TX.
enum class XtrSObservation { legacy, no_evidence, heating, defrost };
template<class Runtime> inline bool xtr_s_243_identity(const Runtime& rt,uint32_t now) {
  const auto& u=rt.universal;
  const auto& t=u.cm930u_stamps;
  const auto bus=rt.transport.thermia_last_valid_frame_ms;
  return !u.cm930u_native_conflict && bus && uint32_t(now-bus)<=10000u &&
    t[0] && uint32_t(now-t[0])<300000u && t[1] && uint32_t(now-t[1])<3600000u &&
    u.cm930u_words[0]==243u && u.cm930u_words[1]==21u;
}
template<class Runtime> inline float observed_compressor_current(const Runtime& rt,uint32_t now,uint16_t raw,bool require_xtr) {
  if(raw==0xffffu)return NAN;
  const auto& u=rt.universal;
  const auto& t=u.cm930u_stamps;
  const auto bus=rt.transport.thermia_last_valid_frame_ms;
  const bool fresh=bus && uint32_t(now-bus)<=10000u &&
    t[0] && uint32_t(now-t[0])<300000u && t[1] && uint32_t(now-t[1])<3600000u;
  const unsigned multiplier=fresh?::thermia_clean::universal::Registry::xtr_current_multiplier(u.cm930u_words[0],u.cm930u_words[1]):0u;
  // Do not publish a guessed XTR phase scale before the controller identity is fresh.
  // Non-XTR builds retain their previous direct conversion.
  if(require_xtr && !multiplier)return NAN;
  return (float(raw)/10.0f)*float(multiplier?multiplier:1u);
}
template<class Runtime> inline XtrSObservation xtr_s_243_observe(const Runtime& rt,uint32_t now,bool enabled,
    bool defrost_known,bool defrost,float fan,float delta) {
  if(!enabled || !xtr_s_243_identity(rt,now)) return XtrSObservation::legacy;
  const auto& tele=rt.telemetry;
  const auto fresh=[&](unsigned i){return tele.native_direct_odu_sample_valid[i] &&
    tele.native_direct_odu_sample_ms[i] && uint32_t(now-tele.native_direct_odu_sample_ms[i])<=10000u;};
  if(!defrost_known || !fresh(15))return XtrSObservation::no_evidence;
  if(defrost)return XtrSObservation::defrost;
  if(fresh(1)&&fresh(3)&&fresh(7)&&std::isfinite(fan)&&fan>0.f&&std::isfinite(delta)&&delta>=0.5f)
    return XtrSObservation::heating;
  return XtrSObservation::no_evidence;
}
inline void native_runtime_evaluate(uint32_t fresh,bool complete,const std::array<esphome::binary_sensor::BinarySensor*,9>& v,
    XtrSObservation observation=XtrSObservation::legacy) {
  // Inputs: compressor, heat/DHW/cool context, cycle request, run enable.
  // Outputs: heat/DHW/cool Active. Existing required source freshness is preserved.
  constexpr uint32_t required=(1u<<1)|(1u<<15)|(1u<<18)|(1u<<19);
  bool known=complete && (fresh&required)==required;
  for(size_t i=0;i<6u;++i) known=known && v[i]->has_state();
  if(!known){
    for(size_t i=6u;i<9u;++i) if(v[i]->has_state()) v[i]->invalidate_state();
    return;
  }
  const bool active=v[0]->state && v[4]->state && v[5]->state;
  // Do not infer the destination from heat alone. Require exclusive direct heating context.
  // The only relaxed condition is the existing command-level gate, for this opt-in S observation.
  const bool observed_heating=observation==XtrSObservation::heating && v[0]->state &&
    v[1]->state && !v[2]->state && !v[3]->state;
  for(size_t i=0;i<3u;++i){
    const bool value=observation!=XtrSObservation::defrost &&
      ((active && v[i+1u]->state) || (i==0u && observed_heating));
    if(!v[i+6u]->has_state() || v[i+6u]->state!=value) v[i+6u]->publish_state(value);
  }
}
} // namespace thermia_clean::initializers

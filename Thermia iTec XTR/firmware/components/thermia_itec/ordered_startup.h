#pragma once
#include "model_geometry.h"
#include <array>
#include <cstddef>
#include <cstdint>
namespace thermia_clean::ordered_startup {
// Existing XTR ordered export policy, NOT the non-XTR admission policy.
// This classifier has no wire effects. The original owner, admission,
// per-stage effects and failure callbacks remain authoritative.
enum class Decision : uint8_t { Refuse, Previous, Expected };
using Geometry = universal::ObservedGeometry;
constexpr uint16_t selected_count(const Geometry::Page& p, unsigned geometry) {
  return geometry == 1u && p.alt ? p.alt : p.count;
}
constexpr Decision classify(unsigned stage, unsigned geometry, uint16_t address,
    uint16_t count, unsigned byte_count, size_t length, uint32_t now,
    uint32_t first_tx, unsigned post_tx_challenges,
    const std::array<bool,32>& used, const std::array<uint32_t,32>& stamps) {
  if(stage < 3u || stage > 34u) return Decision::Refuse;
  const unsigned i=stage-3u;
  const auto& expected=Geometry::data[i];
  // Original stage 7 checks 0546, not the immediately preceding 042E.
  // Preserve this exception, including the original duplicate branch's
  // lack of a separate payload/age test; the enclosing RX guards remain.
  if(i) {
    const auto& previous=Geometry::data[stage==7u ? 16u : i-1u];
    if(address==previous.address && count==selected_count(previous,geometry))
      return Decision::Previous;
  }
  if(address!=expected.address || used[i]) return Decision::Refuse;
  if(i==0u) {
    if((count!=expected.count && count!=expected.alt) || post_tx_challenges!=0u ||
       uint32_t(now-first_tx)>5000u) return Decision::Refuse;
  } else {
    if(count!=selected_count(expected,geometry) || !stamps[i-1u] ||
       uint32_t(now-stamps[i-1u])>5000u) return Decision::Refuse;
  }
  if(byte_count!=unsigned(count)*2u || length!=size_t(9u+byte_count))
    return Decision::Refuse;
  return Decision::Expected;
}
// Preserve latch-before-clock ordering, and leave the final-stage special
// recovery/transition effects in the original callsite. No additional state.
template<class Clock> inline void consume(unsigned i, std::array<bool,32>& used,
    std::array<uint32_t,32>& stamps, Clock&& clock) {
  used[i]=true;
  stamps[i]=clock();
}
// Ordinary ordered stages retain their existing pre-send latch and stage
// advancement. The caller must still invoke its original guarded owner.
template<class Clock> inline void consume_and_advance(unsigned i, uint8_t& stage,
    std::array<bool,32>& used, std::array<uint32_t,32>& stamps, Clock&& clock) {
  consume(i,used,stamps,clock);
  stage=uint8_t(i+4u);
}
}

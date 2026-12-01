#pragma once
#include "common.h"
#include "initializers.h"
#include "runtime_state.h"
namespace thermia_clean {
using namespace esphome;
// Service-dev085.6 PRIVATE source line 28265: script / 1 / then / 0
template <class Bindings, class Arg0, class Arg1>
inline void svc36_request_then_0(Bindings& bindings, Arg0& word_offset, Arg1& requested) {
  (void)word_offset; (void)requested;
  bindings.svc13_trial_status->publish_state("DENIED / installer writes not available in PUBLIC / NO TX");
}
} // namespace thermia_clean

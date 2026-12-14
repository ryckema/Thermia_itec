#pragma once
#include <array>
#include <vector>
#include <string>
#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <cmath>
#include <ctime>
#include <type_traits>
#include <esphome/core/hal.h>
#include <esphome/core/log.h>
#include "native_build_policy.h"
#include "read_transaction.h"
namespace thermia_clean::native_engine {
using namespace esphome;
template<class T> inline decltype(auto) legacy_fc16_ack_object(T& value) {
  if constexpr (std::is_pointer_v<T>) return *value;
  else return (value);
}
template<class T0,class T1,class T2,class T3,class T4,class T5,class T6,class T7,class T8,class T9,class T10,class T11>
struct LegacyFC16AckBindings {
  T0& native_startup_ack_ms;
  T1& native_startup_ack_used;
  T2& svc32_peer_latched;
  T3& write_peer_fc16_ack_count;
  T4& write_runtime_last_ack_count;
  T5& write_runtime_last_ack_ms;
  T6& write_runtime_last_ack_start;
  T7& write_runtime_self_echo_ack_count;
  T8& write_self_echo_03fc_ack_count;
  T9& write_self_echo_0410_ack_count;
  T10& write_self_echo_ack_count;
  T11& write_stage;
};
template<class T0,class T1,class T2,class T3,class T4,class T5,class T6,class T7,class T8,class T9,class T10,class T11>
LegacyFC16AckBindings(T0&,T1&,T2&,T3&,T4&,T5&,T6&,T7&,T8&,T9&,T10&,T11&)->LegacyFC16AckBindings<T0,T1,T2,T3,T4,T5,T6,T7,T8,T9,T10,T11>;
template <class D0,class D1,class D2,class D3,class D4,class D5>
inline void legacy_fc16_ack_migration(D0& refs, D1& bytes, D2& fc, D3& now_ms, D4& raw325, D5& write_stop, bool private_diagnostics, bool& continue_frame) {
  continue_frame=false;
#define THERMIA_FC16_ACK_BODY_ACTIVE
#define THERMIA_FC16_ACK_MIGRATION_BODY
#define THERMIA_FC16_ACK_FIELD(name) refs.name
#define THERMIA_FC16_ACK_OBJECT(name) legacy_fc16_ack_object(refs.name)
#include "legacy_fc16_ack_body.h"
#undef THERMIA_FC16_ACK_OBJECT
#undef THERMIA_FC16_ACK_FIELD
#undef THERMIA_FC16_ACK_MIGRATION_BODY
#undef THERMIA_FC16_ACK_BODY_ACTIVE
  continue_frame=true;
}
}

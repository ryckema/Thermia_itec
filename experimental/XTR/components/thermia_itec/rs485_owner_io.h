#pragma once
#include "esphome/core/hal.h"
#include <cstddef>
#include <cstdint>
namespace thermia_clean::owner_io {
// PRIVATE internal transport primitive. Only the already-admitted sole owner
// may call this. No model selection, lease, permission or retry is granted here.
// Preserve both source owners' latch, DE timing and flush order exactly.
template<class Direction, class Uart>
inline void send_admitted(bool& busy, Direction& direction, Uart& uart, const uint8_t* payload, size_t length) {
  busy=true;
  direction.turn_on();
  esphome::delay_microseconds_safe(1000);
  uart.write_array(payload,length);
  uart.flush();
  esphome::delay_microseconds_safe(1000);
  direction.turn_off();
  busy=false;
}
}

#pragma once
// Thermia iTec XTR — Thermia Core dev085.6 PRIVATE C++ extraction.
// Copyright (c) 2026 Thermia_itec contributors; original source license notice retained.
#include "esphome/core/component.h"
#include "esphome/core/hal.h"
#include "esphome/core/helpers.h"
#include "esphome/core/log.h"
#include "esphome/core/time.h"
#include "esphome/components/binary_sensor/binary_sensor.h"
#include <cstdlib>
#include <ctime>
#include <limits>
#include <utility>
#include <array>
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <functional>
#include <optional>
#include <string>
#include <vector>

namespace thermia_clean {
using std::isnan;
}

// Production trace switch: compile out selected routine successful native events.
// Actual errors, ABORTs, session transitions and semantic write confirmations
// keep their existing log levels. Private/raw logging gates remain independent.
#ifndef THERMIA_RUNTIME_PROTOCOL_TRACE
#define THERMIA_RUNTIME_PROTOCOL_TRACE 0
#endif
#if THERMIA_RUNTIME_PROTOCOL_TRACE
#define THERMIA_RUNTIME_TRACE_E(...) ESP_LOGE(__VA_ARGS__)
#else
#define THERMIA_RUNTIME_TRACE_E(...) do {} while (false)
#endif

namespace thermia_clean::production {
// Default builds use literal labels only. The optional buffer is instantiated
// exclusively in private-trace builds; FC23 payloads are always redacted.
// The single synchronous receive owner consumes the returned label immediately.
template<bool PrivateTrace>
inline const char* frame_trace_label(const std::vector<uint8_t>& frame, uint8_t slave, uint8_t fc) {
  if(slave==0x0Fu && fc==0x17u) return "[FC23 REDACTED]";
  if constexpr (!PrivateTrace) {
    return "[PRIVATE TRACE WITHHELD]";
  } else {
    static char buffer[360];
    constexpr char hex[]="0123456789ABCDEF";
    size_t pos=0;
    for(size_t i=0;i<frame.size() && pos+2<sizeof(buffer);++i) {
      buffer[pos++]=hex[(frame[i]>>4)&0xFu];
      buffer[pos++]=hex[frame[i]&0xFu];
    }
    buffer[pos]='\0';
    return buffer;
  }
}
}

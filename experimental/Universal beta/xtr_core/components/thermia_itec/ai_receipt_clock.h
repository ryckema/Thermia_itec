#pragma once
// Candidate export-only lift of existing 32-bit receipt stamps. No native state writes.
#include <array>
#include <cstddef>
#include <cstdint>
#include <limits>
namespace thermia_clean::ai_telemetry {
struct ReceiptSlot {
  static constexpr uint64_t unknown=std::numeric_limits<uint64_t>::max();
  uint64_t receipt=unknown;
  uint32_t raw=0;
  bool seen=false;
};
// One snapshot call every 5s, using the SAME 64-bit time for low-word age
// and publication. A non-contiguous exporter may not lift an old stamp.
template <size_t N> struct ReceiptClock {
  std::array<ReceiptSlot,N> slots{};
  uint64_t now=0, previous=0;
  bool started=false, continuous=false;
  void begin(uint64_t t) {
    continuous=started && t>=now && t-now<=120000u;
    previous=now; now=t; started=true;
  }
  // Observe raw stamp on EVERY export, including invalid source gates when retained.
  // Source must write this stamp only upon native receipt (not publication).
  // An unchanged raw stamp is NEVER relifted at a later wrap.
  uint64_t observe(size_t i,uint32_t raw) {
    if(i>=N)return ReceiptSlot::unknown;
    auto& s=slots[i];
    if(s.seen && s.raw==raw)return s.receipt;
    const uint32_t modular_age=uint32_t(uint32_t(now)-raw);
    uint64_t candidate=ReceiptSlot::unknown;
    if(now<=UINT32_MAX && raw<=now)candidate=raw;
    else if(continuous && uint64_t(modular_age)<=now-previous && uint64_t(modular_age)<=now)
      candidate=now-modular_age;
    s.raw=raw;s.seen=true;s.receipt=candidate;
    return candidate;
  }
  bool fresh(size_t i,uint32_t raw,uint32_t ttl) {
    const uint64_t r=observe(i,raw);
    return r!=ReceiptSlot::unknown && r<=now && now-r<=ttl;
  }
};
} // namespace

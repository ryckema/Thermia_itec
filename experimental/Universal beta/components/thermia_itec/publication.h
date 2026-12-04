#pragma once
#include <array>
#include <cmath>
#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <optional>
#include <string>
#include <string_view>
#include <utility>

namespace thermia_clean::publication {
// Return no new state for unchanged, unfiltered read-only diagnostics.
// Compare the entity's actual published state: no shadow state or heap cache.
// An initial value, loss of freshness (NaN), and recovery are always emitted.
template<class Entity>
inline std::optional<float> number_if_changed(std::optional<float> value, Entity& entity) {
  if (!value) return std::nullopt;
  if (entity.has_state() && (entity.state == *value || (std::isnan(entity.state) && std::isnan(*value))))
    return std::nullopt;
  return value;
}

template<class Entity>
inline std::optional<std::string> text_if_changed(std::string_view value, Entity& entity) {
  if (entity.has_state() && std::string_view(entity.state) == value) return std::nullopt;
  return std::string(value);
}

// Preserve exact values and freshness transitions; periodic live telemetry heartbeat.
// A missing optional means no sample, never a request to repeat stale state.
template<class Entity>
inline std::optional<float> number_with_heartbeat(std::optional<float> value, Entity& entity,
                                                   uint32_t now, uint32_t& last_emitted) {
  if (!value) return std::nullopt;
  if (number_if_changed(value, entity) || uint32_t(now - last_emitted) >= 60000u) {
    last_emitted = now;
    return value;
  }
  return std::nullopt;
}

// Move the already formatted text instead of allocating a second copy.
template<class Entity>
inline std::optional<std::string> text_optional_if_changed(std::optional<std::string> value, Entity& entity) {
  if (!value || (entity.has_state() && entity.state == *value)) return std::nullopt;
  return value;
}

// Same uppercase hexadecimal text as RC09, without per-word snprintf or
// incremental string allocations. Only construct a string when publishing.
// This helper is presentation-only; the caller checks each word's freshness,
// exact count, and shared receipt timestamp before supplying the page.
template<std::size_t MaxWords, class Entity>
inline std::optional<std::string> raw_page_if_changed(const char (&label)[5], unsigned count,
                                                       const uint16_t* words, Entity& entity) {
  static_assert(MaxWords > 0 && MaxWords <= 99);
  if (!words || !count || count > MaxWords) return std::nullopt; // unreachable for the checked page counts
  std::array<char, 24 + 5 * MaxWords> buffer{};
  const int header = std::snprintf(buffer.data(), 24, "%s/%u raw:", label, count);
  if (header < 0 || header >= 24) return std::nullopt;
  std::size_t offset = static_cast<std::size_t>(header);
  constexpr char hex[] = "0123456789ABCDEF";
  for (unsigned j = 0; j < count; ++j) {
    const uint16_t word = words[j];
    buffer[offset++] = ' ';
    for (int shift = 12; shift >= 0; shift -= 4) buffer[offset++] = hex[(word >> shift) & 0xFu];
  }
  return text_if_changed(std::string_view(buffer.data(), offset), entity);
}
} // namespace thermia_clean::publication

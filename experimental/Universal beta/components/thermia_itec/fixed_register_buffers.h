#pragma once
#include <array>
#include <cstddef>
#include <cstdint>

namespace thermia_clean {
// CURRENT bank has two snapshots of four pages, with fixed logical geometry.
// Storage is inline; no resize operation is exposed. Unused words are not part
// of the logical page. Existing size/index/receipt checks remain at callers.
class CurrentPageBuffer {
 public:
  explicit constexpr CurrentPageBuffer(uint8_t words) noexcept : words_(words) {}
  constexpr std::size_t size() const noexcept { return words_; }
  constexpr uint16_t* data() noexcept { return data_.data(); }
  constexpr const uint16_t* data() const noexcept { return data_.data(); }
  constexpr uint16_t& operator[](std::size_t i) noexcept { return data_[i]; }
  constexpr const uint16_t& operator[](std::size_t i) const noexcept { return data_[i]; }
 private:
  std::array<uint16_t,20> data_{};
  uint8_t words_;
};
using CurrentBank = std::array<CurrentPageBuffer,4>;
using CurrentBanks = std::array<CurrentBank,2>;
constexpr CurrentBank make_current_bank() noexcept {
  return {{CurrentPageBuffer{14},CurrentPageBuffer{15},CurrentPageBuffer{13},CurrentPageBuffer{20}}};
}
constexpr CurrentBanks make_current_banks() noexcept {
  return {{make_current_bank(),make_current_bank()}};
}
using AppPageTimestamps = std::array<uint32_t,39>;
static_assert(make_current_bank()[0].size()==14 && make_current_bank()[1].size()==15 &&
              make_current_bank()[2].size()==13 && make_current_bank()[3].size()==20);
} // namespace thermia_clean

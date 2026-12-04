#pragma once
#include "model_geometry.h"
#include <array>
#include <cstddef>
#include <cstdint>

namespace thermia_clean {
namespace native_metadata_detail {
using Geometry = universal::ObservedGeometry;
inline constexpr unsigned first=0x03E8u, logical_words=1200u;
constexpr bool valid_geometry() noexcept {
  for(const auto& p:Geometry::pages()) {
    if(!(p.xtr_flags&Geometry::XtrCache))continue;
    if(p.address<first || !p.count || p.count>33u || p.alt>=p.count ||
       unsigned(p.address)+p.count>first+logical_words)return false;
    for(const auto& q:Geometry::pages()) {
      if(&p==&q || !(q.xtr_flags&Geometry::XtrCache))continue;
      if(p.address<unsigned(q.address)+q.count && q.address<unsigned(p.address)+p.count)return false;
    }
  }
  return true;
}
static_assert(valid_geometry(), "Cache geometry must be disjoint; revisit metadata segmentation if it changes");
constexpr unsigned segment_count() noexcept {
  unsigned n=0;
  for(const auto& p:Geometry::pages())if(p.xtr_flags&Geometry::XtrCache)n+=p.alt?2u:1u;
  return n;
}
inline constexpr unsigned segments=segment_count();
static_assert(segments<255u);
constexpr auto make_segment_map() noexcept {
  std::array<uint8_t,logical_words> map{};
  uint8_t id=0;
  for(const auto& p:Geometry::pages()) {
    if(!(p.xtr_flags&Geometry::XtrCache))continue;
    ++id;
    for(unsigned i=0;i<p.count;++i) {
      if(p.alt && i==p.alt)++id;
      map[p.address-first+i]=id;
    }
  }
  return map;
}
// Zero denotes an address which cannot receive a qualified cache update.
inline constexpr auto segment_map=make_segment_map();
} // namespace native_metadata_detail

// Exact logical per-word provenance, stored once per independent receipt segment.
// A short variant refreshes only the common prefix, never the older suffix.
// No timestamp truncation, epoch remapping, allocation or write authority.
class NativeRegisterMetadata {
  using DetailGeometry=native_metadata_detail::Geometry;
 public:
  static constexpr unsigned logical_words=native_metadata_detail::logical_words;
  static constexpr unsigned segments=native_metadata_detail::segments;
  class Row {
   public:
    constexpr std::size_t size() const noexcept {return logical_words;}
    constexpr uint32_t operator[](std::size_t i) const noexcept {
      if(i>=logical_words)return 0u;
      const unsigned segment=native_metadata_detail::segment_map[i];
      return segment?values_[segment-1u]:0u;
    }
   private:
    friend class NativeRegisterMetadata;
    explicit constexpr Row(const uint32_t* values) noexcept:values_(values){}
    const uint32_t* values_;
  };
  constexpr Row operator[](std::size_t row) const noexcept {return Row{rows_[row].data()};}
  constexpr bool record(uint16_t page,uint16_t count,uint32_t stamp,uint32_t epoch) noexcept {
    if(!DetailGeometry::xtr_cache(page,count) || !count || page<native_metadata_detail::first ||
       unsigned(page)+count>native_metadata_detail::first+logical_words || count>33u)return false;
    const unsigned start=page-native_metadata_detail::first;
    const unsigned a=native_metadata_detail::segment_map[start];
    const unsigned b=native_metadata_detail::segment_map[start+count-1u];
    if(!a || !b || b<a || b-a>1u)return false;
    for(unsigned id=a;id<=b;++id) {rows_[0][id-1u]=stamp;rows_[1][id-1u]=epoch;}
    return true;
  }
  constexpr void retire(uint32_t now,uint32_t horizon) noexcept {
    for(unsigned i=0;i<segments;++i) {
      const uint32_t stamp=rows_[0][i];
      if(stamp && uint32_t(now-stamp)>horizon) {rows_[0][i]=0u;rows_[1][i]=0u;}
    }
  }
 private:
  std::array<std::array<uint32_t,segments>,2> rows_{};
};
static_assert(sizeof(NativeRegisterMetadata)==2u*NativeRegisterMetadata::segments*sizeof(uint32_t));
} // namespace thermia_clean

namespace thermia_clean {
namespace native_metadata_detail {
struct WordLayout {
  std::array<uint16_t,segments> delta{};
  unsigned count=0;
};
constexpr WordLayout make_word_layout() noexcept {
  WordLayout layout{};
  for(unsigned i=0;i<logical_words;++i) {
    const unsigned id=segment_map[i];
    if(!id)continue;
    if(!i || segment_map[i-1u]!=id)layout.delta[id-1u]=uint16_t(i-layout.count);
    ++layout.count;
  }
  return layout;
}
inline constexpr auto word_layout=make_word_layout();
constexpr std::size_t packed_index(std::size_t i) noexcept {
  if(i>=logical_words)return word_layout.count;
  const unsigned id=segment_map[i];
  return id?i-word_layout.delta[id-1u]:word_layout.count;
}
constexpr bool valid_word_layout() noexcept {
  unsigned next=0;
  for(unsigned i=0;i<logical_words;++i) {
    if(segment_map[i]) {if(packed_index(i)!=next++)return false;}
    else if(packed_index(i)!=word_layout.count)return false;
  }
  return next==word_layout.count;
}
static_assert(valid_word_layout());
} // namespace native_metadata_detail

// Logical addresses and raw 16-bit values are unchanged. Only qualified cache
// words have storage. Uncovered positions retain their original initial zero.
// This bank does not validate freshness, accept a receipt or authorize TX.
class NativeRegisterWords {
 public:
  static constexpr unsigned logical_words=native_metadata_detail::logical_words;
  static constexpr unsigned packed_words=native_metadata_detail::word_layout.count;
  constexpr std::size_t size() const noexcept {return logical_words;}
  constexpr uint16_t operator[](std::size_t i) const noexcept {
    const auto index=native_metadata_detail::packed_index(i);
    return index<packed_words?words_[index]:0u;
  }
  constexpr bool store(std::size_t i,uint16_t value) noexcept {
    const auto index=native_metadata_detail::packed_index(i);
    if(index>=packed_words)return false;
    words_[index]=value;
    return true;
  }
  // Read-only contiguous span for already freshness-checked raw diagnostics.
  // Never expose a pointer across a logical hole or beyond the bank.
  constexpr const uint16_t* page_data(std::size_t base,std::size_t count) const noexcept {
    if(!count || base>=logical_words || count>logical_words-base)return nullptr;
    const auto a=native_metadata_detail::packed_index(base);
    const auto b=native_metadata_detail::packed_index(base+count-1u);
    if(a>=packed_words || b>=packed_words || b-a!=count-1u)return nullptr;
    return words_.data()+a;
  }
 private:
  std::array<uint16_t,packed_words> words_{};
};
static_assert(sizeof(NativeRegisterWords)==NativeRegisterWords::packed_words*sizeof(uint16_t));
} // namespace thermia_clean

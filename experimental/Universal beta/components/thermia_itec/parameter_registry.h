#pragma once
// PRIVATE dev085.6 geometry registry. Geometry is not write permission.
// Legacy index order and sentinel entries are intentional; read descriptors are separate from writes.
#include "model_geometry.h"
#include <array>
#include <cstdint>
#include <functional>
#include <cstddef>
#include <limits>
namespace thermia_clean::parameter_registry {
inline constexpr std::array<uint16_t,39> native_app_page_starts = {0x03E8,0x03FC,0x0410,0x042E,0x0442,0x0456,0x046A,0x04A6,0x04BA,0x0532,0x0546,0x055A,0x057B,0x059C,0x05BD,0x05DE,0x05FF,0x0620,0x0641,0x0662,0x0683,0x06A4,0x06C5,0x06EA,0x06F4,0x07D0,0x07E4,0x07F8,0x080C,0x0820,0x0848,0x0864,0x0870,0x047E,0x0492,0x04D8,0x04F6,0x050A,0x051E};
constexpr auto app_counts_from_geometry() {
  std::array<uint8_t,39> counts{};
  for(size_t i=0;i<counts.size();++i) counts[i]=uint8_t(universal::ObservedGeometry::primary_count(native_app_page_starts[i]));
  return counts;
}
inline constexpr auto native_app_page_counts = app_counts_from_geometry();
constexpr bool app_geometry_complete(){for(auto n:native_app_page_counts)if(!n)return false;return true;}
static_assert(app_geometry_complete());
inline constexpr std::array<uint8_t,12> native_service_page_indices = {9,5,1,6,8,7,33,34,35,36,37,38};
inline constexpr std::array<uint16_t,175> w2r6_descriptor_geometry = {0x03E8,14,0,3,0x0001,1,0x0001,0x0442,13,11,3,0x0010,1,0x0010,0x0546,20,13,2,0x0001,0,0x0001,0x03E8,14,1,3,0x0001,1,0x0001,0x03E8,14,2,3,0x0001,1,0x0001,0x03E8,14,3,3,0x0001,1,0x0001,0x03E8,14,4,3,0x0001,1,0x0001,0x03E8,14,5,3,0x0001,1,0x0001,0x03E8,14,6,3,0x0001,1,0x0001,0x03E8,14,7,3,0x0001,1,0x0001,0x03E8,14,8,3,0x0001,1,0x0001,0x03E8,14,12,3,0x0001,1,0x0001,0x042E,15,1,3,0x0008,1,0x0008,0x042E,15,5,3,0x0008,1,0x0008,0x0442,13,0,3,0x0010,1,0x0010,0x0442,13,1,3,0x0010,1,0x0010,0x0442,13,3,3,0x0010,1,0x0010,0x0442,13,7,3,0x0010,1,0x0010,0x0442,13,10,3,0x0010,1,0x0010,0x0442,13,12,3,0x0010,1,0x0010,0x057B,33,0,2,0x0004,0,0x0004,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0x042E,15,0,3,0x0008,1,0x0008,0x042E,15,2,3,0x0008,1,0x0008};

static_assert(w2r6_descriptor_geometry.size() == 25u * 7u);
static_assert(native_app_page_starts.size() == native_app_page_counts.size());
constexpr bool service_page_indices_valid() {
  for (auto index : native_service_page_indices)
    if (index >= native_app_page_starts.size()) return false;
  return true;
}
static_assert(service_page_indices_valid());
// A single geometry decision supplies all four legacy Service accessors.
struct ServiceGeometry { unsigned page, count, word, mask; };
constexpr ServiceGeometry service_geometry(unsigned d) noexcept {
  if (d == 140u) return {0x0546u,20u,0u,1u};
  if ((d>=121u && d<=125u) || d==136u) return {0x0532u,18u,d-120u,0x8000u};
  if ((d>=100u && d<=105u) || d==110u || d==111u) return {0x046Au,18u,d-100u,64u};
  if (d==80u || d==81u || d==82u || d==83u || d==91u) return {0x0456u,12u,d-80u,32u};
  if (d==70u || d==71u) return {0x047Eu,19u,d-70u,128u};
  if (d>=60u && d<=69u && d!=63u) return {0x0492u,11u,d-60u,256u};
  if (d>=45u && d<=52u) return {0x0442u,13u,d-40u,16u};
  if (d>=33u && d<=36u) return {0x042Eu,15u,d-30u,8u};
  // Preserve the original fallback even for non-admitted descriptor IDs.
  return {0x0410u,22u,d,4u};
}
// RC11: read-only presentation descriptors, never consulted for write permission.
// Local accepted read range and existing word interpretation are authoritative.
// Optional dependency is descriptive; the reader's original freshness/applicability gate remains in force.
enum class ReadEncoding : uint8_t { Signed, Unsigned };
enum class ReadEvidence : uint8_t { OemFormula, OemConflict, LocalCandidate };
struct ReadDescriptor {
  uint16_t address;
  ReadEncoding encoding;
  float scale, minimum, maximum;
  uint16_t dependency;
  ReadEvidence evidence;
};
inline constexpr std::array<ReadDescriptor,30> read_descriptors = {{
  {0x0422u, ReadEncoding::Unsigned, 5.0f, 0.0f, 100.0f, 0x0000u, ReadEvidence::OemFormula},
  {0x0423u, ReadEncoding::Unsigned, 5.0f, 0.0f, 30.0f, 0x0000u, ReadEvidence::OemFormula},
  {0x0424u, ReadEncoding::Unsigned, 1.0f, 30.0f, 65.0f, 0x0000u, ReadEvidence::OemFormula},
  {0x043Cu, ReadEncoding::Unsigned, 1.0f, 0.0f, 5.0f, 0x0000u, ReadEvidence::OemFormula},
  {0x045Au, ReadEncoding::Unsigned, 1.0f, 0.0f, 1.0f, 0x0000u, ReadEvidence::OemFormula},
  {0x045Bu, ReadEncoding::Unsigned, 1.0f, 10.0f, 110.0f, 0x045Au, ReadEvidence::OemFormula},
  {0x045Du, ReadEncoding::Signed, 1.0f, -5.0f, 0.0f, 0x045Au, ReadEvidence::OemFormula},
  {0x046Au, ReadEncoding::Signed, 1.0f, -5.0f, 5.0f, 0x0000u, ReadEvidence::OemFormula},
  {0x046Bu, ReadEncoding::Signed, 1.0f, -5.0f, 5.0f, 0x0000u, ReadEvidence::OemFormula},
  {0x046Cu, ReadEncoding::Signed, 1.0f, -5.0f, 5.0f, 0x0000u, ReadEvidence::OemFormula},
  {0x046Du, ReadEncoding::Signed, 1.0f, -5.0f, 5.0f, 0x0541u, ReadEvidence::OemFormula},
  {0x046Eu, ReadEncoding::Signed, 1.0f, -5.0f, 5.0f, 0x0000u, ReadEvidence::OemFormula},
  {0x046Fu, ReadEncoding::Signed, 1.0f, -5.0f, 5.0f, 0x0000u, ReadEvidence::OemFormula},
  {0x0474u, ReadEncoding::Signed, 1.0f, -5.0f, 5.0f, 0x0541u, ReadEvidence::OemFormula},
  {0x0475u, ReadEncoding::Signed, 1.0f, -5.0f, 5.0f, 0x0536u, ReadEvidence::OemFormula},
  {0x0537u, ReadEncoding::Unsigned, 1.0f, 0.0f, 1.0f, 0x0000u, ReadEvidence::LocalCandidate},
  {0x0538u, ReadEncoding::Unsigned, 1.0f, 0.0f, 1.0f, 0x0000u, ReadEvidence::LocalCandidate},
  {0x0546u, ReadEncoding::Unsigned, 1.0f, 1.0f, 60.0f, 0x0000u, ReadEvidence::LocalCandidate},
  {0x0549u, ReadEncoding::Unsigned, 1.0f, 0.0f, 1.0f, 0x0000u, ReadEvidence::OemFormula},
  {0x0870u, ReadEncoding::Unsigned, 1.0f, 0.0f, 65535.0f, 0x0000u, ReadEvidence::OemFormula},
  {0x0872u, ReadEncoding::Unsigned, 1.0f, 0.0f, 65535.0f, 0x0000u, ReadEvidence::OemFormula},
  {0x0873u, ReadEncoding::Unsigned, 1.0f, 0.0f, 65535.0f, 0x0000u, ReadEvidence::OemFormula},
  {0x0876u, ReadEncoding::Unsigned, 1.0f, 0.0f, 65535.0f, 0x0000u, ReadEvidence::OemFormula},
  {0x0877u, ReadEncoding::Unsigned, 1.0f, 0.0f, 65535.0f, 0x0000u, ReadEvidence::OemFormula},
  {0x0878u, ReadEncoding::Unsigned, 1.0f, 0.0f, 65535.0f, 0x0000u, ReadEvidence::OemFormula},
  {0x0879u, ReadEncoding::Unsigned, 1.0f, 0.0f, 65535.0f, 0x0000u, ReadEvidence::OemFormula},
  {0x087Au, ReadEncoding::Unsigned, 1.0f, 0.0f, 65535.0f, 0x0000u, ReadEvidence::OemFormula},
  {0x087Bu, ReadEncoding::Signed, 1.0f, 0.0f, 32767.0f, 0x0000u, ReadEvidence::OemFormula},
  {0x087Cu, ReadEncoding::Signed, 1.0f, 0.0f, 32767.0f, 0x0000u, ReadEvidence::OemConflict},
  {0x087Du, ReadEncoding::Signed, 1.0f, 0.0f, 32767.0f, 0x0000u, ReadEvidence::OemConflict},
}};
constexpr size_t read_descriptor_index(uint16_t address) noexcept {
  for (size_t i=0;i<read_descriptors.size();++i)
    if (read_descriptors[i].address==address) return i;
  return read_descriptors.size();
}
constexpr bool valid_read_descriptors() noexcept {
  for (size_t i=0;i<read_descriptors.size();++i) {
    const auto& d=read_descriptors[i];
    if (i && d.address<=read_descriptors[i-1].address) return false;
    if (d.scale<=0 || d.minimum>d.maximum) return false;
    bool found=false;
    for (size_t p=0;p<native_app_page_starts.size();++p)
      if (d.address>=native_app_page_starts[p] && d.address<native_app_page_starts[p]+native_app_page_counts[p]) found=true;
    if (!found) return false;
  }
  return true;
}
static_assert(valid_read_descriptors());
template<uint16_t Address> inline float decode_read_value(uint16_t raw) noexcept {
  constexpr size_t index=read_descriptor_index(Address);
  static_assert(index<read_descriptors.size(), "No registered read descriptor");
  constexpr auto d=read_descriptors[index];
  const int32_t word=d.encoding==ReadEncoding::Signed && raw>=0x8000u ? int32_t(raw)-65536 : int32_t(raw);
  const float value=float(word)*d.scale;
  return value>=d.minimum && value<=d.maximum ? value : std::numeric_limits<float>::quiet_NaN();
}
} // namespace thermia_clean::parameter_registry

namespace thermia_clean::initializers {
inline constexpr auto svc58_is_install = [](unsigned d)->bool {return (d>=121u && d<=125u) || d==136u || d==140u;};

inline constexpr auto svc57_is_cal = [](unsigned d)->bool {return (d>=100u && d<=105u) || d==110u || d==111u;};

inline constexpr auto svc55_is_aux = [](unsigned d)->bool {return (d==80u || d==81u || d==82u || d==83u || d==91u);};

inline constexpr auto svc54_is_defrost = [](unsigned d)->bool {return d==70u || d==71u;};

inline constexpr auto svc52_is_optimum = [](unsigned d)->bool {return d>=60u && d<=69u && d!=63u;};

inline constexpr auto svc53_receipt_match = [](unsigned word,uint16_t target,const uint16_t* before,const uint16_t* after,unsigned count)->unsigned {
  if(count!=11u || word>=count || after[word]!=target)return 0u;
  bool coupled=false;
  for(unsigned i=0;i<count;i++) {
    if(i==word || before[i]==after[i])continue;
    // Local dev052 2026-11-25: 0498 80->81 also raised 0492 80->81.
    // Accept only this direction, this pair, and exact target equality.
    if(word==6u && i==0u && target>=30u && target<=100u &&
       target>before[6] && target>before[0] && after[0]==target)coupled=true;
    else return 0u;
  }
  return coupled?2u:1u;
};

inline constexpr auto svc52_pair_valid = [](unsigned d,unsigned target,const uint16_t* words)->bool {
  if(d==62u)return target>=words[4];
  if(d==64u)return target<=words[2];
  if(d==68u)return target>=words[9];
  if(d==69u)return target<=words[8];
  return true;
};

inline constexpr auto svc48_is_current = [](unsigned d)->bool {return (d>=33u && d<=36u) || (d>=45u && d<=52u);};

inline constexpr unsigned svc43_page(unsigned d) noexcept { return parameter_registry::service_geometry(d).page; }

inline constexpr unsigned svc43_count(unsigned d) noexcept { return parameter_registry::service_geometry(d).count; }

inline constexpr unsigned svc43_word(unsigned d) noexcept { return parameter_registry::service_geometry(d).word; }

inline constexpr unsigned svc43_mask(unsigned d) noexcept { return parameter_registry::service_geometry(d).mask; }

inline constexpr auto svc38_is_trial = [](unsigned off)->bool {return (off>=14u && off<=20u) || (off>=33u && off<=36u) || (off>=45u && off<=47u) || (off>=50u && off<=52u) || (off>=60u && off<=69u && off!=63u) || off==70u || off==71u || (off>=80u && off<=83u) || off==91u || (off>=100u && off<=105u) || off==110u || off==111u || (off>=121u && off<=125u) || off==136u || off==140u;};

inline constexpr auto svc61_heat_cool_pair = [](unsigned d,unsigned target,uint32_t epoch,uint32_t now,uint32_t floor,const std::array<uint16_t,1200>& words,const std::array<uint32_t,1200>& stamps,const std::array<uint32_t,1200>& epochs)->bool {
  // SVC63: validate the prospective minimum/maximum pair from controller data.
  if(d==4u || d==5u) {
    const unsigned lo=1u, hi=2u;
    if(!epoch || epochs[lo]!=epoch || epochs[hi]!=epoch || !stamps[lo] || stamps[lo]!=stamps[hi] ||
       uint32_t(now-stamps[lo])>300000u || uint32_t(now-stamps[lo])>uint32_t(now-floor))return false;
    const unsigned minimum=d==4u?target:words[lo];
    const unsigned maximum=d==5u?target:words[hi];
    return minimum>=10u && minimum<=50u && maximum>=40u && maximum<=85u && minimum<=maximum;
  }
  if(d!=9u && d!=17u)return true;
  const unsigned ix=(d==9u?0x0445u:0x03EEu)-0x03E8u;
  if(!epoch || epochs[ix]!=epoch || !stamps[ix] || uint32_t(now-stamps[ix])>300000u || uint32_t(now-stamps[ix])>uint32_t(now-floor))return false;
  const unsigned heat=d==9u?target:words[ix];
  const unsigned cool=d==17u?target:words[ix];
  return heat<=30u && cool>=10u && cool<=50u && cool>=heat+3u;
};

inline constexpr auto svc38_valid = [](unsigned off,unsigned target,unsigned original,unsigned start,unsigned stop)->bool {
  // Values are exact 16-bit wire words. Full OEM ranges; signed Cooling thresholds use local XTR polarity.
  const int a=int(int16_t(uint16_t(original))), b=int(int16_t(uint16_t(target)));
  if(target>65535u || original>65535u)return false;
  switch(off){
    case 33u: return a>=1 && a<=20 && b>=1 && b<=20;
    case 34u: return a>=-20 && a<=0 && b>=-20 && b<=0;
    case 35u: return a>=1 && a<=30 && b>=1 && b<=30;
    case 36u: return a>=5 && a<=40 && b>=5 && b<=40;
    case 13u: return target>=30u && target<=55u && stop>=31u && stop<=65u && target<stop;
    case 14u: return original>=5u && original<=40u && target>=5u && target<=40u;
    case 15u: return original<=90u && target<=90u; // OEM 041F: 0=Off; explicit manual edit only
    case 16u: return original<=10u && target<=10u;
    case 17u: return original>=50u && original<=65u && target>=50u && target<=65u;
    case 18u: return original<=20u && target<=20u;
    case 19u: return original<=6u && target<=6u;
    case 20u: return start>=30u && start<=55u && original>=30u && original<=65u && target>=31u && target<=65u && target>start;
    case 45u: return a>=-20 && a<=-1 && b>=-20 && b<=-1;
    case 46u: return a>=0 && a<=20 && b>=0 && b<=20;
    case 47u: return original>=5u && original<=40u && target>=5u && target<=40u;
    case 50u: case 70u: case 71u: return original<=1u && target<=1u;
    case 51u: case 52u: return original>=5u && original<=50u && target>=5u && target<=50u;
    case 80u: return original<=6u && target<=6u;
    case 81u: return original>=2u && original<=7u && target>=2u && target<=7u;
    case 82u: return original>=16u && original<=35u && target>=16u && target<=35u;
    case 83u: return original<=120u && target<=120u;
    case 91u: return original<=1u && target<=1u;
    case 121u: case 124u: case 125u: return original<=1u && target<=1u;
    case 122u: case 123u: case 136u: return original<=2u && target<=2u;
    case 140u: return original>=1u && original<=60u && target>=1u && target<=60u;
    case 100u: case 101u: case 102u: case 103u: case 104u: case 105u: case 110u: case 111u: return a>=-5 && a<=5 && b>=-5 && b<=5;
    case 60u: return original>=30u && original<=100u && target>=30u && target<=100u;
    case 61u: return original>=30u && original<=100u && target>=30u && target<=100u;
    case 62u: return original>=30u && original<=100u && target>=30u && target<=100u;
    case 64u: return original>=30u && original<=100u && target>=30u && target<=100u;
    case 65u: return original>=30u && original<=100u && target>=30u && target<=100u;
    case 66u: return original>=30u && original<=100u && target>=30u && target<=100u;
    case 67u: return original>=30u && original<=100u && target>=30u && target<=100u;
    case 68u: return original>=45u && original<=65u && target>=45u && target<=65u;
    case 69u: return original>=30u && original<=65u && target>=30u && target<=65u;
    default: return false;
  }
};

} // namespace thermia_clean::initializers

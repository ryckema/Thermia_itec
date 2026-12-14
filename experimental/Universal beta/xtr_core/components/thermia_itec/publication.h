#pragma once
#include <array>
#include <cmath>
#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstring>
#include <limits>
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

// Community report is presentation only: last published identity/session/readiness,
// not a new authorization predicate. Bound the text before allocating; never build
// intermediate substrings. Limits keep the entire report <= 249 bytes.
template<class Entity>
inline std::string_view reported_text(const Entity& entity) {
  return entity.has_state() ? std::string_view(entity.state) : std::string_view("unknown");
}
template<class Entity>
inline std::optional<std::string> community_report_if_changed(
    std::string_view prefix, uint32_t frames, uint32_t drops, uint32_t resync,
    uint32_t ambiguous, std::string_view identity, std::string_view session,
    std::string_view readiness, Entity& entity) {
  char report[251];
  const auto clip=[](std::string_view text, size_t max)->int {
    return static_cast<int>(text.size()<max?text.size():max);
  };
  const auto ptr=[](std::string_view text)->const char* {
    return text.empty()?"":text.data();
  };
  const int n=std::snprintf(report,sizeof(report),
    "%.*s | frames=%lu drops=%lu resync=%lu ambiguous=%lu | id=%.*s | session=%.*s | write=%.*s",
    clip(prefix,32),ptr(prefix),static_cast<unsigned long>(frames),
    static_cast<unsigned long>(drops),static_cast<unsigned long>(resync),
    static_cast<unsigned long>(ambiguous),clip(identity,35),ptr(identity),
    clip(session,40),ptr(session),clip(readiness,40),ptr(readiness));
  if(n<0||size_t(n)>=sizeof(report))return text_if_changed("Unknown / report overflow",entity);
  return text_if_changed(std::string_view(report,size_t(n)),entity);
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

// Periodic Service select presentation only. Empty optional retains the
// existing no-sample semantics. Explicit set_action/readback paths do not use
// this helper and remain responsible for acknowledging controller writes.
template<class Entity>
inline std::optional<std::string> select_optional_if_changed(std::optional<std::string> value, Entity& entity) {
  if (!value || (entity.has_state() && entity.current_option() == *value)) return std::nullopt;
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

// OEM CM930 2.4.2 relay-output image, not contactor feedback or measured power.
// Port B/C are byte-sized MCU ports carried in 16-bit registers. A malformed
// port does not suppress valid bits from the other port.
inline constexpr std::array<int8_t,5> aux_output_image(bool qualified,uint16_t b,uint16_t c) {
  const auto bit=[qualified](uint16_t w,unsigned n)->int8_t {
    return qualified && w<=0xffu ? int8_t((w>>n)&1u) : int8_t(-1);
  };
  return {bit(b,7),bit(c,4),bit(c,3),bit(b,3),bit(b,2)};
}
inline constexpr bool aux_image_equals(const std::array<int8_t,5>& a,const std::array<int8_t,5>& b) { for(unsigned i=0;i<a.size();++i) if(a[i]!=b[i])return false; return true; }
static_assert(aux_image_equals(aux_output_image(true,0x40,0),{0,0,0,0,0}));
static_assert(aux_image_equals(aux_output_image(true,0x80,0),{1,0,0,0,0}));
static_assert(aux_image_equals(aux_output_image(true,0,0x10),{0,1,0,0,0}));
static_assert(aux_image_equals(aux_output_image(true,0,0x08),{0,0,1,0,0}));
static_assert(aux_image_equals(aux_output_image(true,0x08,0),{0,0,0,1,0}));
static_assert(aux_image_equals(aux_output_image(true,0x04,0),{0,0,0,0,1}));
static_assert(aux_image_equals(aux_output_image(true,0xffff,0x18),{-1,1,1,-1,-1}));
static_assert(aux_image_equals(aux_output_image(false,0x8c,0x18),{-1,-1,-1,-1,-1}));

// Read-only installation presentation. No capability/permission inference.
// A missing qualified register is -1; an out-of-range received code is
// reported as unknown with its value, never converted to an enabled flag.
// Presentation-only builder: bounded stack storage, no intermediate strings.
// All input domains are bounded (32-bit int/uint32_t); the largest possible
// installation summary is below 320 bytes, including out-of-range values.
// An unexpected future extension fails visibly rather than truncating a label.
template<size_t Capacity>
class SummaryBuffer {
  char data_[Capacity];
  size_t used_=0;
  bool overflow_=false;
 public:
  void operator+=(std::string_view text) {
    if(text.size()>Capacity-used_){overflow_=true;return;}
    if(!text.empty())std::memcpy(data_+used_,text.data(),text.size());
    used_+=text.size();
  }
  void unsigned_value(uint32_t value) {
    char text[11];
    const int n=std::snprintf(text,sizeof(text),"%lu",static_cast<unsigned long>(value));
    if(n<0||size_t(n)>=sizeof(text)){overflow_=true;return;}
    *this+=std::string_view(text,size_t(n));
  }
  std::string_view view() const {
    return overflow_?std::string_view("Unknown / summary overflow"):std::string_view(data_,used_);
  }
  std::string str() const { return std::string(view()); }
};
static_assert(std::numeric_limits<int>::digits<=31);

inline std::string installation_summary(const std::array<int,9>& v) {
  constexpr const char* labels[]={"Pool","Circuit 1","Circuit 2","Buffer","EQ","Zoning","Energy performance","Cooling","System"};
  SummaryBuffer<320> out;
  for(unsigned i=0;i<v.size();++i) {
    if(i)out+="; ";
    out+=labels[i];out+=": ";
    const int n=v[i];
    if(n<0)out+="Unknown";
    else if(i==1||i==2) {
      if(n==0)out+="Off";else if(n==1)out+="Curve";else if(n==2)out+="Constant";else {out+="Unknown (";out.unsigned_value(uint32_t(n));out+=")";}
    } else if(i==5) {
      if(n==0)out+="Off";else if(n==1)out+="1 zone";else if(n==2)out+="2 zones";else {out+="Unknown (";out.unsigned_value(uint32_t(n));out+=")";}
    } else if(i==8) {
      if(n==0)out+="Mono";else if(n==1)out+="Split";else {out+="Unknown (";out.unsigned_value(uint32_t(n));out+=")";}
    } else {
      if(n==0)out+="Off";else if(n==1)out+="On";else {out+="Unknown (";out.unsigned_value(uint32_t(n));out+=")";}
    }
  }
  return out.str();
}
inline constexpr uint32_t oem_version_unknown=0xffffffffu;
// The OEM formula concatenates a base-10000 suffix. Reject invalid
// suffixes and negative/sentinel first words rather than display a false version.
inline constexpr uint32_t oem_version_pair(uint16_t first,uint16_t second) {
  return first<0x8000u && second<10000u ? uint32_t(first)*10000u+second : oem_version_unknown;
}
inline std::string oem_firmware_summary(uint8_t mask,uint16_t hub,uint16_t expansion,uint32_t comm,uint32_t micom) {
  SummaryBuffer<96> out;
  auto word=[&](bool received,uint16_t value) {
    if(received && value<0x8000u)out.unsigned_value(value);else out+="Unknown";
  };
  auto pair=[&](bool received,uint32_t value) {
    if(received && value!=oem_version_unknown)out.unsigned_value(value);else out+="Unknown";
  };
  out+="Hub: ";word(mask&1u,hub);
  out+="; Expansion: ";word(mask&4u,expansion);
  out+="; Comm kit: ";pair((mask&0x0au)==0x0au,comm);
  out+="; MICOM: ";pair((mask&0x12u)==0x12u,micom);
  return out.str();
}
static_assert(oem_version_pair(11,1234)==111234u);
static_assert(oem_version_pair(11,0xff9c)==oem_version_unknown);
static_assert(oem_version_pair(0xff9c,0xff9c)==oem_version_unknown);
static_assert(oem_version_pair(12,10000)==oem_version_unknown);
// OEM CM930 2.4.2 runtime status (2149) and ODU max-frequency ratio (2089).
// Negative inputs represent unavailable qualified observations. A zero flag
// image is not proof of idle; a zero ratio is not proof of unrestricted operation.
template<size_t N>
inline void append_operational_summary(SummaryBuffer<N>& out,int activity,int ratio) {
  out+="Activity: ";
  const bool valid=activity>=0 && activity<65535;
  if(!valid) out+="Unknown";
  else {
    constexpr unsigned bits[]={0,1,2,3,4,5,7,9};
    constexpr const char* labels[]={"Heating","Hot water","Top-up","Pool","Defrost building/pool","Defrost hot water","Cooling","Concrete drying"};
    bool any=false;
    for(unsigned i=0;i<8;++i) if(unsigned(activity)&(1u<<bits[i])) {
      if(any) out+=", ";
      out+=labels[i]; any=true;
    }
    if(!any) out+="No mapped activity";
    const unsigned extra=unsigned(activity)&~0x02ffu;
    if(extra) {
      char buf[20]; std::snprintf(buf,sizeof(buf)," + raw 0x%04X",extra);
      out+=buf;
    }
  }
  out+="; Outdoor cold stop: ";
  out+=!valid?"Unknown":(activity&0x40)?"On":"Off";
  out+="; Frequency reduction: ";
  if(ratio<0 || ratio>=0x8000) out+="Unknown";
  else if(ratio==0) out+="Not indicated (raw 0)";
  else {out+="Indicated (raw ";out.unsigned_value(uint32_t(ratio));out+=")";}
}
inline std::string operational_summary(int activity,int ratio) {
  SummaryBuffer<256> out;
  append_operational_summary(out,activity,ratio);
  return out.str();
}
// OEM CM930 2.4.2 queued demands (2150), from the same qualified status page.
// A queued demand is not active production or authority to start equipment.
template<size_t N>
inline void append_queued_demands(SummaryBuffer<N>& out,int value) {
  if(value<0 || value>=65535) {out+="Unknown";return;}
  constexpr unsigned bits[]={0,1,2,4,6};
  constexpr const char* labels[]={"Heating","Hot water","Pool","Cooling","Drying"};
  bool any=false;
  for(unsigned i=0;i<5;++i) if(unsigned(value)&(1u<<bits[i])) {
    if(any) out+=", ";
    out+=labels[i];any=true;
  }
  if(!any) out+="No mapped demand";
  const unsigned extra=unsigned(value)&~0x0057u;
  if(extra) {
    char buf[20]; std::snprintf(buf,sizeof(buf)," + raw 0x%04X",extra);
    out+=buf;
  }
}
inline std::string queued_demands(int value) {
  SummaryBuffer<96> out;
  append_queued_demands(out,value);
  return out.str();
}
inline std::string operational_summary(int activity,int ratio,int queued) {
  SummaryBuffer<256> out;
  append_operational_summary(out,activity,ratio);
  out+="; Queue: ";
  append_queued_demands(out,queued);
  return out.str();
}
// OEM CM930 2.4.2 outdoor-unit operation indications, register 2095.
// Separate from controller activity (2149), compressor running and actual thermal output.
inline std::string odu_operating_summary(int value) {
  const bool valid=value>=0 && value<65535;
  const auto flag=[&](unsigned bit)->const char* {
    return !valid ? "Unknown" : ((unsigned(value)&(1u<<bit)) ? "On" : "Off");
  };
  SummaryBuffer<160> out;
  out+="ODU unit: ";out+=flag(0);out+="; ODU thermal: ";out+=flag(9);out+="; ODU modes: ";
  if(!valid) out+="Unknown";
  else {
    constexpr unsigned bits[]={5,6,7};
    constexpr const char* labels[]={"Heating","Hot water","Cooling"};
    bool any=false;
    for(unsigned i=0;i<3;++i) if(unsigned(value)&(1u<<bits[i])) {
      if(any) out+=", ";
      out+=labels[i]; any=true;
    }
    if(!any) out+="No mapped mode";
  }
  out+="; ODU defrost: ";
  out+=flag(2);
  if(valid) {
    const unsigned extra=unsigned(value)&~0x02e5u;
    if(extra) {
      char buf[20]; std::snprintf(buf,sizeof(buf),"0x%04X",extra);
      out+="; ODU unmapped: "; out+=buf;
    }
  }
  return out.str();
}
} // namespace thermia_clean::publication

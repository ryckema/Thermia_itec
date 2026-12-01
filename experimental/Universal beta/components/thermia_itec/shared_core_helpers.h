#pragma once
#include <array>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <string>
#include <algorithm>
#include <limits>
#include <cmath>
#include "fixed_register_buffers.h"
#include "read_transaction.h"

namespace thermia_clean::core_helpers {
// Exact bodies common to all three RC06 C++ profiles; no hardware or permissions added.
inline constexpr auto native_bus_counters_clean = [](uint32_t resync,uint32_t resync_base,uint32_t drops,uint32_t drop_base,uint32_t crc_diff,uint32_t ambiguous)->bool {
  return resync==resync_base && drops==drop_base && crc_diff==0u && ambiguous==0u;
};

inline constexpr auto native_clock_terminal = [](uint8_t state)->bool { return state==0u || state==4u || state==5u; };

inline constexpr auto native_current_receipt_revoke = [](uint8_t& stage_mask,uint32_t& stage_epoch,uint32_t& confirmed_epoch,uint32_t& oldest_ms) {
  stage_mask=0u; stage_epoch=0u; confirmed_epoch=0u; oldest_ms=0u;
};

inline constexpr auto native_current_refresh_begin = [](uint32_t new_epoch, uint32_t new_generation, bool& active, uint32_t& epoch, uint8_t& mask, uint32_t& generation) {
  epoch=new_epoch; mask=0; generation=new_generation; active=true;
};

inline constexpr auto native_current_refresh_reset = [](bool full, bool& active, uint32_t& epoch, uint8_t& mask, uint32_t& generation, uint8_t& attempts, uint32_t& last_tx) {
  active=false; epoch=0; mask=0; generation=0;
  if (full) { attempts=0; last_tx=0; }
};

inline constexpr auto native_owned_page_credit = [](uint32_t epoch,uint32_t now,const uint8_t* frame,unsigned count,uint32_t& owned_epoch,uint32_t& owned_ms,uint16_t* owned) {
  // The actual Service caller has already checked scope, shape and owner ACK.
  const read_transaction::ReceiptKey key{read_transaction::be16(frame+2),uint16_t(count)};
  if(read_transaction::commit_wire_image(key,key,frame,count,owned,owned_ms,now))owned_epoch=epoch;
};

inline constexpr auto native_owned_page_fresh = [](unsigned base,unsigned count,uint32_t epoch,uint32_t t,uint32_t owned_epoch,uint32_t owned_ms,const uint16_t* owned,const std::array<uint16_t,1200>& words,const std::array<std::array<uint32_t,1200>,2>& metadata)->bool {
  if(owned_epoch!=epoch || !owned_ms || uint32_t(t-owned_ms)>300000u || base>words.size() || count>words.size()-base || !count)return false;
  const uint32_t ms=metadata[0][base];
  if(!ms || uint32_t(t-ms)>300000u)return false;
  for(unsigned i=0;i<count;i++)if(metadata[0][base+i]!=ms || metadata[1][base+i]!=epoch)return false;
  return read_transaction::same_words(words.data()+base,owned,count);
};

inline constexpr auto native_physical_ledger_idle = [](uint8_t phase,bool alert,bool read)->bool { return phase==0u && !alert && !read; };

inline constexpr auto native_read_intents_revoke = [](uint8_t& pending_kind, uint32_t& pending_epoch, uint32_t& pending_generation, uint8_t& retry_kind, uint32_t& retry_epoch, uint32_t& retry_generation, uint8_t& inflight_kind, bool& retry_consumed, bool& calendar_waiting, uint32_t& calendar_arm_ms) {
  pending_kind=0; pending_epoch=0; pending_generation=0; retry_kind=0; retry_epoch=0; retry_generation=0; inflight_kind=0; retry_consumed=false; calendar_waiting=false; calendar_arm_ms=0;
};

inline constexpr auto native_receipt_order = [](uint32_t stamp,uint32_t since,uint32_t now,uint32_t horizon,bool strict)->bool {
  if(!stamp || !since)return false;
  const uint32_t age=now-stamp, anchor_age=now-since;
  return anchor_age<=horizon && (strict?age<anchor_age:age<=anchor_age);
};

inline constexpr auto native_refresh_admit = [](uint8_t lane,uint8_t service_index,bool delete_pending,bool calendar_batch,bool legacy_batch,bool physical_idle,uint8_t current_pending,uint8_t retry_pending,uint8_t alarm_state,const std::array<uint8_t,4>& queue)->bool {
  if(lane>3u)return false;
  if((lane!=3u && service_index<12u) || delete_pending || calendar_batch || legacy_batch || !physical_idle)return false;
  if(lane!=0u && (current_pending || retry_pending))return false;
  if(lane>=2u && (alarm_state==1u || alarm_state==2u))return false;
  for(const auto d:queue)if(d!=0u)return false;
  return true;
};

inline constexpr auto native_register_fresh = [](bool qualified,unsigned reg,uint32_t epoch,uint32_t now,uint32_t maxAge,uint32_t floor,const std::array<uint16_t,1200>& words,const std::array<std::array<uint32_t,1200>,2>& metadata)->bool {
  if(!qualified || reg<0x03E8u || reg-0x03E8u>=words.size())return false;
  const unsigned i=reg-0x03E8u;const uint32_t t=metadata[0][i];
  return t && metadata[1][i]==epoch && uint32_t(now-t)<=uint32_t(now-floor) && uint32_t(now-t)<=maxAge;
};

inline constexpr auto native_runtime_fresh_mask = [](uint32_t now,const std::array<uint32_t,21>& ms,const std::array<bool,21>& valid)->uint32_t {
  uint32_t mask=0u;
  for(size_t i=0;i<valid.size();++i)
    if(valid[i] && uint32_t(now-ms[i])<=30000u) mask|=uint32_t(1u)<<i;
  return mask;
};

inline constexpr auto native_session_identity = [](uint32_t epoch,uint32_t session,uint32_t accepted,uint32_t profile_epoch,uint32_t version)->bool { return session==epoch && accepted==epoch && profile_epoch==epoch && version==242u; };

inline constexpr auto native_stamp_since_floor = [](uint32_t stamp,uint32_t floor,uint32_t now)->bool {
  return stamp!=0u && uint32_t(now-stamp)<=uint32_t(now-floor);
};

inline constexpr auto native_write_queue_empty = [](const std::array<uint8_t,4>& queue)->bool {
  for(const auto d:queue)if(d!=0u)return false;
  return true;
};

inline constexpr auto passive_alarm_fresh = [](uint32_t stamp,uint32_t now,uint32_t bus,uint32_t controller,uint32_t ttl) {
  return stamp && bus && uint32_t(now-stamp)<ttl && uint32_t(now-bus)<=10000u &&
    (!controller || uint32_t(now-controller)<=10000u);
};

inline constexpr auto passive_alarm_profile = [](const std::array<uint16_t,2>& ident) {return ident[0]==242u && ident[1]==23u;};

inline constexpr auto svc27_wall_seconds = [](unsigned y,unsigned m,unsigned d,unsigned h,unsigned min,unsigned sec)->int64_t {
  if(y<2000u || y>2099u || m<1u || m>12u || d<1u || h>23u || min>59u || sec>59u)return -1;
  static constexpr unsigned md[12]={31,28,31,30,31,30,31,31,30,31,30,31};
  if(d>md[m-1u]+(m==2u && y%4u==0u?1u:0u))return -1;
  int64_t days=10957; // 2000-01-01 on a timezone-free civil axis
  for(unsigned yr=2000u;yr<y;yr++)days+=365+(yr%4u==0u?1:0);
  for(unsigned mo=1u;mo<m;mo++)days+=md[mo-1u]+(mo==2u && y%4u==0u?1:0);
  return (days+d-1u)*86400LL+h*3600LL+min*60LL+sec;
};

inline constexpr auto svc62_fault_text = [](uint16_t raw) -> std::string {
  if(raw==0u) return "Fault code not supplied";
  const char *label=nullptr;
  switch(raw) {
    case 101u: label="Communication fault indoor<->outdoor; indoor receives no signal"; break;
    case 108u: label="Duplicate outdoor address setting"; break;
    case 109u: label="Communication fault due incomplete indoor address"; break;
    case 111u: label="Modbus communication fault; COMM.KIT receives no signals"; break;
    case 162u: label="COMM.KIT EEPROM hardware fault"; break;
    case 163u: label="Outdoor EEPROM option-setting fault"; break;
    case 177u: label="Emergency fault"; break;
    case 201u: label="COMM.KIT/outdoor communication coupling fault"; break;
    case 202u: label="COMM.KIT/outdoor communication fault (3 min)"; break;
    case 203u: label="Communication fault inverter <-> main MICOM (6 min)"; break;
    case 205u: label="Outdoor inverter MICOM <-> fan motor MICOM communication fault"; break;
    case 221u: label="Outdoor temperature sensor fault"; break;
    case 231u: label="Condenser temperature sensor fault"; break;
    case 241u: label="Outdoor COND OUT sensor disconnected"; break;
    case 251u: label="Discharge temperature sensor fault"; break;
    case 262u: label="Discharge sensor disconnected"; break;
    case 266u: label="Upper compressor sensor disconnected"; break;
    case 269u: label="Suction sensor disconnected"; break;
    case 276u: label="Compressor upper-temperature sensor open/short"; break;
    case 291u: label="High-pressure sensor open/short"; break;
    case 296u: label="Low-pressure sensor open/short"; break;
    case 308u: label="Suction sensor open/short"; break;
    case 320u: label="OLP sensor fault"; break;
    case 321u: label="EVI inlet sensor open/short"; break;
    case 322u: label="EVI outlet sensor open/short"; break;
    case 403u: label="Compressor freeze protection detected during cooling"; break;
    case 404u: label="Outdoor overload protection"; break;
    case 407u: label="Compressor blocked by high pressure"; break;
    case 410u: label="Compressor blocked by low-pressure sensor protection"; break;
    case 416u: label="Compressor discharge overtemperature"; break;
    case 425u: label="Missing supply cable; 3-phase models"; break;
    case 428u: label="Compressor blocked by compression-ratio control fault"; break;
    case 436u: label="Frost-protection control fault"; break;
    case 438u: label="EVI EEV opening fault"; break;
    case 439u: label="Refrigerant leak detection while system idle"; break;
    case 440u: label="Heating blocked because outdoor temperature >35 \u00b0C"; break;
    case 441u: label="Cooling blocked because outdoor temperature <9 \u00b0C"; break;
    case 443u: label="No start due to low pressure"; break;
    case 458u: label="Outdoor fan 1 fault"; break;
    case 461u: label="Inverter compressor start fault"; break;
    case 462u: label="Inverter total-current / PFC overcurrent fault"; break;
    case 463u: label="OLP overtemperature"; break;
    case 464u: label="Inverter IPM overcurrent"; break;
    case 465u: label="Compressor voltage-limit fault"; break;
    case 466u: label="DC-link voltage too high/low"; break;
    case 467u: label="Inverter compressor running fault"; break;
    case 468u: label="Inverter current-sensor fault"; break;
    case 469u: label="DC-link voltage-sensor fault"; break;
    case 470u: label="Outdoor EEPROM read/write fault"; break;
    case 471u: label="Outdoor EEPROM read/write OTP fault"; break;
    case 474u: label="IPM/PFCM temperature sensor fault"; break;
    case 475u: label="Outdoor fan 2 fault"; break;
    case 483u: label="Hardware DC-link overvoltage"; break;
    case 484u: label="PFC overload"; break;
    case 485u: label="Input current-sensor fault"; break;
    case 488u: label="AC input voltage-sensor fault"; break;
    case 500u: label="IPM overtemperature"; break;
    case 507u: label="Compressor blocked by high pressure or open high-pressure switch"; break;
    case 536u: label="Refrigerant leak detected"; break;
    case 554u: label="Refrigerant leak fault"; break;
    case 590u: label="Inverter EEPROM checksum fault"; break;
    case 901u: label="PHE water-in temperature sensor open/short"; break;
    case 902u: label="PHE water-out temperature sensor open/short"; break;
    case 906u: label="PHE refrigerant-gas inlet temperature sensor open/short"; break;
    case 911u: label="Flow-switch off after repeated start attempts; source COMM.KIT"; break;
    case 973u: label="Pressure-sensor open/short"; break;
    default: break;
  }
  char out[190];
  // OEM supplies a numeric register. Decimal E-code correspondence is not yet locally verified.
  if(label) snprintf(out,sizeof(out),"Possible E%u: %s (raw %u; encoding unverified)",unsigned(raw),label,unsigned(raw));
  else snprintf(out,sizeof(out),"Unknown fault code (raw %u / 0x%04X)",unsigned(raw),unsigned(raw));
  return std::string(out);
};

inline constexpr auto thermia_inline_calendar_formatter = [](unsigned configured,unsigned mode,
    unsigned sm,unsigned sh,unsigned sd,unsigned smo,unsigned sy,
    unsigned em,unsigned eh,unsigned ed,unsigned emo,unsigned ey,unsigned days) -> std::string {
  const bool empty=mode==0u && sh==0u && sm==0u && sd==31u && smo==12u && sy==0u && eh==0u && em==0u && ed==31u && emo==12u && ey==0u && days==0u;
  if(empty)return configured?"Empty (controller reserved)":"Not set";
  if(!configured)return "Not set";
  if (sm>59u || sh>23u || em>59u || eh>23u) return "Programmed; invalid time in controller data";
  // Assemble directly in a bounded stack buffer. ESPHome's std::string return
  // requires one final allocation at most; there are no intermediary strings.
  char buffer[192];
  int used=snprintf(buffer,sizeof(buffer),"Programmed; %02u:%02u to %02u:%02u",sh,sm,eh,em);
  if (used<0 || unsigned(used)>=sizeof(buffer)) return "Invalid calendar formatting";
  auto append_text=[&](const char *txt) {
    const size_t n=std::strlen(txt);
    if (size_t(used)+n>=sizeof(buffer)) return false;
    std::memcpy(buffer+used,txt,n+1u);
    used+=int(n);
    return true;
  };
  if (mode==1u) {
    if (!append_text("; Repeats: ")) return "Invalid calendar formatting";
    if ((days & ~0x7Fu) != 0u) append_text("Invalid weekday bits");
    else if (days==0x7Fu) append_text("Every day");
    else if (days==0x1Fu) append_text("Every weekday (Monday to Friday)");
    else if (days==0x60u) append_text("Every weekend (Saturday and Sunday)");
    else if (days==0u) append_text("No weekdays selected");
    else {
      static const char *const weekdays[7]={"Monday","Tuesday","Wednesday","Thursday","Friday","Saturday","Sunday"};
      if(!append_text("Every ")) return "Invalid calendar formatting";
      bool first=true;
      for(unsigned k=0;k<7u;++k) if(days & (1u<<k)) {
        if (!first && !append_text(", ")) return "Invalid calendar formatting";
        if (!append_text(weekdays[k])) return "Invalid calendar formatting";
        first=false;
      }
    }
  } else if(mode==0u) {
    auto valid_date=[](unsigned day,unsigned month,unsigned yr)->bool {
      if(yr>99u || month<1u || month>12u || day<1u) return false;
      static const unsigned mdays[12]={31,28,31,30,31,30,31,31,30,31,30,31};
      const unsigned year=2000u+yr;
      const bool leap=((year%4u)==0u && ((year%100u)!=0u || (year%400u)==0u));
      return day<=mdays[month-1u]+((month==2u && leap)?1u:0u);
    };
    if(valid_date(sd,smo,sy) && valid_date(ed,emo,ey)) {
      const int n=snprintf(buffer+used,sizeof(buffer)-size_t(used),
          "; Dates: %04u-%02u-%02u to %04u-%02u-%02u",2000u+sy,smo,sd,2000u+ey,emo,ed);
      if(n<0 || size_t(n)>=sizeof(buffer)-size_t(used)) return "Invalid calendar formatting";
      used+=n;
    } else if(!append_text("; Dates: invalid controller date")) return "Invalid calendar formatting";
  } else if(!append_text("; Schedule type unknown")) return "Invalid calendar formatting";
  return std::string(buffer);
};

inline constexpr auto thermia_inline_history_format = [](const std::array<uint16_t,60> &raw, unsigned index, bool show_raw) -> std::string {
  auto history_layout = [](const std::array<uint16_t,60> &raw) -> unsigned {
  auto valid_history_date = [](unsigned minute,unsigned hour,unsigned day,
                               unsigned month,unsigned year2) -> bool {
  if (year2>99u || month<1u || month>12u || day<1u || hour>23u || minute>59u)
    return false;
  static const unsigned mdays[12]={31,28,31,30,31,30,31,31,30,31,30,31};
  const unsigned year=2000u+year2;
  const bool leap=(year%4u==0u)&&((year%100u!=0u)||(year%400u==0u));
  return day<=mdays[month-1u]+((month==2u && leap)?1u:0u);
};
  unsigned score6=0, score7=0,invalid6=0,invalid7=0;
  // Source-verified 10x6 XTR vs 8x7 Eco variants. A blank record is not
  // evidence against a format; this matters with very little alarm history.
  for(unsigned n=0;n<10u;++n) {
    const unsigned o=n*6u;
    bool nonempty=false;
    for(unsigned k=0;k<6u;++k) nonempty |= raw[o+k]!=0u;
    if (!nonempty) continue;
    if(valid_history_date(raw[o+1u],raw[o+2u],raw[o+3u],raw[o+4u],raw[o+5u])) ++score6;
    else ++invalid6;
  }
  for(unsigned n=0;n<8u;++n) {
    const unsigned o=n*7u;
    bool nonempty=false;
    for(unsigned k=0;k<7u;++k) nonempty |= raw[o+k]!=0u;
    if (!nonempty) continue;
    if(valid_history_date(raw[o+2u],raw[o+3u],raw[o+4u],raw[o+5u],raw[o+6u])) ++score7;
    else ++invalid7;
  }
  // Keep original strong threshold for populated captures even if a few
  // individual records are corrupt/sentinel values.
  if(score6>=6u && score6>score7+2u) return 6u;
  if(score7>=5u && score7>score6+2u) return 7u;
  // Sparse capture: all populated records must be valid and opposing geometry
  // must have *no* valid timestamps. Never guess on empty or ambiguous pages.
  if(score6>=1u && invalid6==0u && score7==0u && invalid7>0u) return 6u;
  if(score7>=1u && invalid7==0u && score6==0u && invalid6>0u) return 7u;
  return 0u;
};
  auto valid_history_date = [](unsigned minute,unsigned hour,unsigned day,
                               unsigned month,unsigned year2) -> bool {
  if (year2>99u || month<1u || month>12u || day<1u || hour>23u || minute>59u)
    return false;
  static const unsigned mdays[12]={31,28,31,30,31,30,31,31,30,31,30,31};
  const unsigned year=2000u+year2;
  const bool leap=(year%4u==0u)&&((year%100u!=0u)||(year%400u==0u));
  return day<=mdays[month-1u]+((month==2u && leap)?1u:0u);
};
  const unsigned stride=history_layout(raw);
  if (show_raw) {
      if(stride!=6u && stride!=7u) return "Unverified 0884/60 record geometry";
      if(index >= (stride==6u?10u:8u)) return "Not applicable to controller history layout";
      const unsigned off=index*stride;
      char buf[120];
      if(stride==6u)
        snprintf(buf,sizeof(buf),"%04X %04X %04X %04X %04X %04X",
          unsigned(raw[off]),unsigned(raw[off+1u]),unsigned(raw[off+2u]),
          unsigned(raw[off+3u]),unsigned(raw[off+4u]),unsigned(raw[off+5u]));
      else
        snprintf(buf,sizeof(buf),"%04X %04X %04X %04X %04X %04X %04X",
          unsigned(raw[off]),unsigned(raw[off+1u]),unsigned(raw[off+2u]),
          unsigned(raw[off+3u]),unsigned(raw[off+4u]),unsigned(raw[off+5u]),unsigned(raw[off+6u]));
      return std::string(buf);
  }
  if(stride!=6u && stride!=7u)
    return "Unverified history layout (controller 0884/60)";
  if(index >= (stride==6u?10u:8u)) return "Not applicable to controller history layout";
  const unsigned off=index*stride;
  const unsigned code=raw[off];
  const unsigned minute=raw[off+(stride==7u?2u:1u)];
  const unsigned hour=raw[off+(stride==7u?3u:2u)];
  const unsigned day=raw[off+(stride==7u?4u:3u)];
  const unsigned month=raw[off+(stride==7u?5u:4u)];
  const unsigned year2=raw[off+(stride==7u?6u:5u)];
  if (!(code|minute|hour|day|month|year2)) return "No record data (all words zero)";
  if (!valid_history_date(minute,hour,day,month,year2))
    return "Unverified history entry | invalid timestamp";
  const unsigned year=2000u+year2;
  char buf[185];
  // The sixth 7-word field changes despite an unchanged timestamp in the
  // RC01 live log; do not publish a changing, unverified event ID as fact.
  if(stride==7u && index==5u)
    snprintf(buf,sizeof(buf),"%04u-%02u-%02u %02u:%02u | Event field unverified (controller data varies)",
      year,month,day,hour,minute);
  else if(code)
    snprintf(buf,sizeof(buf),"%04u-%02u-%02u %02u:%02u | History code %u (0x%04X)",
      year,month,day,hour,minute,code,code);
  else
    snprintf(buf,sizeof(buf),"%04u-%02u-%02u %02u:%02u | Event code not identified (0x0000)",
      year,month,day,hour,minute);
  return std::string(buf);
};

inline constexpr auto thermia_inline_history_layout = [](const std::array<uint16_t,60> &raw) -> unsigned {
  auto valid_history_date = [](unsigned minute,unsigned hour,unsigned day,
                               unsigned month,unsigned year2) -> bool {
  if (year2>99u || month<1u || month>12u || day<1u || hour>23u || minute>59u)
    return false;
  static const unsigned mdays[12]={31,28,31,30,31,30,31,31,30,31,30,31};
  const unsigned year=2000u+year2;
  const bool leap=(year%4u==0u)&&((year%100u!=0u)||(year%400u==0u));
  return day<=mdays[month-1u]+((month==2u && leap)?1u:0u);
};
  unsigned score6=0, score7=0,invalid6=0,invalid7=0;
  // Source-verified 10x6 XTR vs 8x7 Eco variants. A blank record is not
  // evidence against a format; this matters with very little alarm history.
  for(unsigned n=0;n<10u;++n) {
    const unsigned o=n*6u;
    bool nonempty=false;
    for(unsigned k=0;k<6u;++k) nonempty |= raw[o+k]!=0u;
    if (!nonempty) continue;
    if(valid_history_date(raw[o+1u],raw[o+2u],raw[o+3u],raw[o+4u],raw[o+5u])) ++score6;
    else ++invalid6;
  }
  for(unsigned n=0;n<8u;++n) {
    const unsigned o=n*7u;
    bool nonempty=false;
    for(unsigned k=0;k<7u;++k) nonempty |= raw[o+k]!=0u;
    if (!nonempty) continue;
    if(valid_history_date(raw[o+2u],raw[o+3u],raw[o+4u],raw[o+5u],raw[o+6u])) ++score7;
    else ++invalid7;
  }
  // Keep original strong threshold for populated captures even if a few
  // individual records are corrupt/sentinel values.
  if(score6>=6u && score6>score7+2u) return 6u;
  if(score7>=5u && score7>score6+2u) return 7u;
  // Sparse capture: all populated records must be valid and opposing geometry
  // must have *no* valid timestamps. Never guess on empty or ambiguous pages.
  if(score6>=1u && invalid6==0u && score7==0u && invalid7>0u) return 6u;
  if(score7>=1u && invalid7==0u && score6==0u && invalid6>0u) return 7u;
  return 0u;
};

inline constexpr auto thermia_inline_history_source = [](uint32_t receipt_ms,uint32_t now,uint32_t bus,uint32_t controller,bool profile)->uint8_t {
  if(!receipt_ms) return 0u;
  if(uint32_t(now-receipt_ms)>=300000u) return 1u;
  if(!profile) return 2u;
  if(!bus || uint32_t(now-bus)>10000u || (controller && uint32_t(now-controller)>10000u)) return 3u;
  return 4u;
};

template<bool ServiceDeferral>
inline constexpr auto native_app_transition = [](uint8_t event,uint64_t scope,uint32_t epoch,uint32_t stamp,std::array<uint64_t,3>& mask,std::array<uint32_t,4>& t,std::array<uint8_t,2>& phase,std::array<bool,2>& flags,AppPageTimestamps& page_ms) {
  auto& requested=mask[0]; auto& received=mask[1]; auto& pending=mask[2];
  auto& app_epoch=t[0]; auto& arm=t[1]; auto& started=t[2]; auto& sync_epoch=t[3];
  auto& receipt=phase[0]; auto& polls=phase[1]; auto& active=flags[0]; auto& defer_logged=flags[1];
  switch(event) {
    case 0: // PREPARE: only selected receipt credits are cleared.
      receipt=0u; started=0u; read_transaction::ReceiptLedger::revoke(received,scope); requested=scope; pending=scope;
      if(page_ms.size()!=39u)page_ms.fill(0u);
      else for(unsigned i=0;i<39u;++i)if(scope&(uint64_t(1)<<i))page_ms[i]=0u;
      polls=0u; defer_logged=false; break;
    case 1: sync_epoch=epoch; arm=stamp; break; // ARM (no TX)
    case 2: active=true; started=stamp; receipt=1u; break; // SENT only after owner send succeeds
    case 3: active=false; arm=0u; break; // STOP_TX, not a read result
    case 4: requested=0u; pending=0u; active=false; arm=0u; started=0u; polls=0u; receipt=0u; break; // RX_HANDOFF
    case 5: app_epoch=0u; requested=0u; received=0u; pending=0u; page_ms.fill(0u); active=false; arm=0u; started=0u; sync_epoch=0u; break; // RESET_SCOPE
    case 6: polls=0u; receipt=0u; defer_logged=false; break; // RESET_RECEIPT after paged status notification
    case 7: sync_epoch=epoch; polls=0u; started=0u; receipt=0u; defer_logged=false; arm=stamp; break; // REARM_ACCEPTED
    case 8: if constexpr (ServiceDeferral) { arm=0u; requested=0u; pending=0u; receipt=3u; defer_logged=false; } break; // Service-only deferral; User unchanged
    case 9: arm=0u; requested=0u; pending=0u; receipt=3u; break; // CANCEL_UNSENT_SERVICE
    case 10: arm=0u; pending=0u; requested=0u; break; // CANCEL_UNSENT_INSTALLATION
    case 11: arm=0u; sync_epoch=0u; break; // REVOKE_ARM_EPOCH
    case 12: requested&=~scope; pending&=~scope; read_transaction::ReceiptLedger::revoke(received,scope); defer_logged=false; break; // REVOKE_CALENDAR_SCOPE
    case 13: app_epoch=epoch; requested=scope; received=0u; pending=scope; page_ms.fill(0); break; // BEGIN_GENERATION
    case 14: read_transaction::ReceiptLedger::credit_requested(received,requested,pending,scope); break; // CREDIT_OWNED_PAGE
    case 15: read_transaction::ReceiptLedger::credit(received,scope); break; // MERGE_COLD_RECEIPT
    case 16: pending=read_transaction::ReceiptLedger::outstanding(requested,received); break; // RECONCILE_PENDING
    case 17: receipt=2u; break; // RECEIPT_COMPLETE
    case 18: active=false; break; // TX_INACTIVE
    case 19: receipt=3u; requested=received&((uint64_t(1)<<24)-1u); pending=0u; break; // PAGED_INCOMPLETE
    case 20: arm=0u; defer_logged=false; break; // CONSUME_ARM
    case 21: defer_logged=true; break; // REQUEST_DEFERRED
    case 22: defer_logged=false; break; // CLEAR_DEFER_NOTICE
    case 23: ++polls; break; // POLL_CREDIT
    case 24: requested|=scope; read_transaction::ReceiptLedger::revoke(received,scope); break; // EXTEND_SCOPE
    case 25: receipt=3u; break; // RECEIPT_EXPIRED
    case 26: arm=0u; break; // REVOKE_ARM
    case 27: receipt=0u; break; // RESET_RECEIPT_PHASE
    case 28: polls=0u; break; // RESET_POLLS
    case 29: requested&=received; pending=0u; break; // RETAIN_COMPLETED_SCOPE
    case 30: requested=0u; pending=0u; break; // CLEAR_REQUESTED_SCOPE
    case 31: app_epoch=0u; requested=0u; received=0u; pending=0u; break; // INVALIDATE_GENERATION
    case 32: started=0u; break; // CLEAR_SENT_TIMESTAMP
    case 33: sync_epoch=0u; break; // REVOKE_SYNC_EPOCH
    case 34: page_ms[size_t(scope)]=stamp; break; // STAMP_OWNED_PAGE
    case 35: page_ms[size_t(scope)]=0u; break; // CLEAR_PAGE_STAMP
    case 36: page_ms.fill(0); break; // CLEAR_PAGE_STAMPS
    default: break;
  }
};
} // namespace thermia_clean::core_helpers

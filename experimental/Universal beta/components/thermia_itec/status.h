#pragma once
#include "common.h"
#include "native_build_policy.h"
#include "publication.h"
#include "initializers.h"
#include "runtime_state.h"
namespace thermia_clean {
using namespace esphome;
// Service-dev085.6 PRIVATE source line 360: switch / 4
template <class Bindings>
inline std::optional<bool> cal32_day_monday_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  return (thermia_ctx.runtime.calendar.cal32_stage[4u]&0x01u)!=0u;
}

// Service-dev085.6 PRIVATE source line 390: switch / 5
template <class Bindings>
inline std::optional<bool> cal32_day_tuesday_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  return (thermia_ctx.runtime.calendar.cal32_stage[4u]&0x02u)!=0u;
}

// Service-dev085.6 PRIVATE source line 420: switch / 6
template <class Bindings>
inline std::optional<bool> cal32_day_wednesday_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  return (thermia_ctx.runtime.calendar.cal32_stage[4u]&0x04u)!=0u;
}

// Service-dev085.6 PRIVATE source line 450: switch / 7
template <class Bindings>
inline std::optional<bool> cal32_day_thursday_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  return (thermia_ctx.runtime.calendar.cal32_stage[4u]&0x08u)!=0u;
}

// Service-dev085.6 PRIVATE source line 480: switch / 8
template <class Bindings>
inline std::optional<bool> cal32_day_friday_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  return (thermia_ctx.runtime.calendar.cal32_stage[4u]&0x10u)!=0u;
}

// Service-dev085.6 PRIVATE source line 510: switch / 9
template <class Bindings>
inline std::optional<bool> cal32_day_saturday_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  return (thermia_ctx.runtime.calendar.cal32_stage[4u]&0x20u)!=0u;
}

// Service-dev085.6 PRIVATE source line 540: switch / 10
template <class Bindings>
inline std::optional<bool> cal32_day_sunday_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  return (thermia_ctx.runtime.calendar.cal32_stage[4u]&0x40u)!=0u;
}

// Service-dev085.6 PRIVATE source line 572: switch / 11
template <class Bindings>
inline std::optional<bool> w2r87_f3_day_monday_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  return (thermia_ctx.runtime.calendar.w2r87_f3_stage[4u] & 0x01u)!=0u;
}

// Service-dev085.6 PRIVATE source line 602: switch / 12
template <class Bindings>
inline std::optional<bool> w2r87_f3_day_tuesday_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  return (thermia_ctx.runtime.calendar.w2r87_f3_stage[4u] & 0x02u)!=0u;
}

// Service-dev085.6 PRIVATE source line 632: switch / 13
template <class Bindings>
inline std::optional<bool> w2r87_f3_day_wednesday_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  return (thermia_ctx.runtime.calendar.w2r87_f3_stage[4u] & 0x04u)!=0u;
}

// Service-dev085.6 PRIVATE source line 662: switch / 14
template <class Bindings>
inline std::optional<bool> w2r87_f3_day_thursday_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  return (thermia_ctx.runtime.calendar.w2r87_f3_stage[4u] & 0x08u)!=0u;
}

// Service-dev085.6 PRIVATE source line 692: switch / 15
template <class Bindings>
inline std::optional<bool> w2r87_f3_day_friday_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  return (thermia_ctx.runtime.calendar.w2r87_f3_stage[4u] & 0x10u)!=0u;
}

// Service-dev085.6 PRIVATE source line 722: switch / 16
template <class Bindings>
inline std::optional<bool> w2r87_f3_day_saturday_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  return (thermia_ctx.runtime.calendar.w2r87_f3_stage[4u] & 0x20u)!=0u;
}

// Service-dev085.6 PRIVATE source line 752: switch / 17
template <class Bindings>
inline std::optional<bool> w2r87_f3_day_sunday_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  return (thermia_ctx.runtime.calendar.w2r87_f3_stage[4u] & 0x40u)!=0u;
}

// Service-dev085.6 PRIVATE source line 800: switch / 19
template <class Bindings>
inline std::optional<bool> w2r77_automatic_validated_writes_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  return thermia_ctx.runtime.transactions.w2r77_auto_requested;
}

// Service-dev085.6 PRIVATE source line 1289: switch / 35
template <class Bindings>
inline std::optional<bool> svc48_cool_room_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  const uint32_t t=millis(),epoch=thermia_ctx.runtime.session.write_arm_ms;
  if(!epoch || thermia_ctx.runtime.session.main01_m6_session_state!=5u || thermia_ctx.runtime.session.main01_native_accepted_epoch!=epoch ||
     thermia_ctx.runtime.cache.native_current_page_epoch[2]!=epoch || !thermia_ctx.runtime.cache.native_current_page_rx_ms[2] || uint32_t(t-thermia_ctx.runtime.cache.native_current_page_rx_ms[2])>300000u ||
     thermia_ctx.runtime.cache.native_current_register_bank[0][2].size()!=13u || !thermia_ctx.thermia_bus_healthy->state || thermia_ctx.runtime.cache.native_current_register_bank[0][2][10]>1u) return {};
  return thermia_ctx.runtime.cache.native_current_register_bank[0][2][10]==1u;
}

// Service-dev085.6 PRIVATE source line 1306: switch / 36
template <class Bindings>
inline std::optional<bool> svc54_compressor_stop_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  const uint32_t t=millis(),epoch=thermia_ctx.runtime.session.write_arm_ms;
  const unsigned base=0x047Eu-0x03E8u;
  if(!epoch || thermia_ctx.runtime.session.main01_m6_session_state!=5u || !::thermia_clean::initializers::native_session_identity(epoch,thermia_ctx.runtime.session.main01_m6_session_epoch,thermia_ctx.runtime.session.main01_native_accepted_epoch,thermia_ctx.runtime.session.main01_cm930_shadow_epoch,thermia_ctx.runtime.session.main01_cm930_shadow_version) || thermia_ctx.runtime.session.main01_cm930_info_product_epoch!=epoch ||
     thermia_ctx.runtime.session.main01_cm930_info_product_code!=23u || !thermia_ctx.thermia_bus_healthy->state ||
     thermia_ctx.runtime.session.w2r36_abort_latched || !thermia_ctx.runtime.session.write_active)return {};
  if(!::thermia_clean::initializers::native_owned_page_fresh(base,19u,epoch,t,thermia_ctx.runtime.cache.native_service_owned_metadata[0][1],thermia_ctx.runtime.cache.native_service_owned_metadata[1][1],(thermia_ctx.runtime.cache.native_service_owned_words.data()+11u),thermia_ctx.runtime.cache.svc1_words,thermia_ctx.runtime.cache.native_register_metadata))return {};
  const uint16_t value=thermia_ctx.runtime.cache.native_service_owned_words[11];
  if(value>1u)return {};
  return value==1u;
}

// Service-dev085.6 PRIVATE source line 1327: switch / 37
template <class Bindings>
inline std::optional<bool> svc54_dhw_priority_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  const uint32_t t=millis(),epoch=thermia_ctx.runtime.session.write_arm_ms;
  const unsigned base=0x047Eu-0x03E8u;
  if(!epoch || thermia_ctx.runtime.session.main01_m6_session_state!=5u || !::thermia_clean::initializers::native_session_identity(epoch,thermia_ctx.runtime.session.main01_m6_session_epoch,thermia_ctx.runtime.session.main01_native_accepted_epoch,thermia_ctx.runtime.session.main01_cm930_shadow_epoch,thermia_ctx.runtime.session.main01_cm930_shadow_version) || thermia_ctx.runtime.session.main01_cm930_info_product_epoch!=epoch ||
     thermia_ctx.runtime.session.main01_cm930_info_product_code!=23u || !thermia_ctx.thermia_bus_healthy->state ||
     thermia_ctx.runtime.session.w2r36_abort_latched || !thermia_ctx.runtime.session.write_active)return {};
  if(!::thermia_clean::initializers::native_owned_page_fresh(base,19u,epoch,t,thermia_ctx.runtime.cache.native_service_owned_metadata[0][1],thermia_ctx.runtime.cache.native_service_owned_metadata[1][1],(thermia_ctx.runtime.cache.native_service_owned_words.data()+11u),thermia_ctx.runtime.cache.svc1_words,thermia_ctx.runtime.cache.native_register_metadata))return {};
  const uint16_t value=thermia_ctx.runtime.cache.native_service_owned_words[12];
  if(value>1u)return {};
  return value==1u;
}

// Service-dev085.6 PRIVATE source line 1348: switch / 38
template <class Bindings>
inline std::optional<bool> svc55_freeze_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  const uint32_t t=millis(),epoch=thermia_ctx.runtime.session.write_arm_ms;
  const unsigned base=0x0456u-0x03E8u;
  if(!epoch || thermia_ctx.runtime.session.main01_m6_session_state!=5u || !::thermia_clean::initializers::native_session_identity(epoch,thermia_ctx.runtime.session.main01_m6_session_epoch,thermia_ctx.runtime.session.main01_native_accepted_epoch,thermia_ctx.runtime.session.main01_cm930_shadow_epoch,thermia_ctx.runtime.session.main01_cm930_shadow_version) || thermia_ctx.runtime.session.main01_cm930_info_product_epoch!=epoch ||
     thermia_ctx.runtime.session.main01_cm930_info_product_code!=23u || !thermia_ctx.thermia_bus_healthy->state ||
     thermia_ctx.runtime.session.w2r36_abort_latched || !thermia_ctx.runtime.session.write_active)return {};
  if(!::thermia_clean::initializers::native_owned_page_fresh(base,12u,epoch,t,thermia_ctx.runtime.cache.native_service_owned_metadata[0][2],thermia_ctx.runtime.cache.native_service_owned_metadata[1][2],(thermia_ctx.runtime.cache.native_service_owned_words.data()+30u),thermia_ctx.runtime.cache.svc1_words,thermia_ctx.runtime.cache.native_register_metadata))return {};
  const uint16_t value=thermia_ctx.runtime.cache.native_service_owned_words[41];
  if(value>1u)return {};
  return value==1u;
}

// Service-dev085.6 PRIVATE source line 23521: text_sensor / 38
template <class Bindings>
inline std::optional<std::string> dev083_day_quality_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  const auto wall=thermia_ctx.service_ha_time->now();
  const uint32_t day=(thermia_ctx.runtime.clock.service_ha_time_synced && wall.is_valid() && wall.year>=2000u && wall.year<=2099u) ?
    uint32_t(wall.year)*10000u+uint32_t(wall.month)*100u+uint32_t(wall.day_of_month) : 0u;
  if (!day) return {"Unavailable / waiting for valid HA local time"};
  if (day!=thermia_ctx.runtime.telemetry.dev083_cday || !thermia_ctx.runtime.telemetry.dev083_cday_stats[0]) return {"Waiting for same-day compressor sample pair"};
  return {"Observed only / RAM since boot or time sync / local date"};
}

// Service-dev085.6 PRIVATE source line 23533: text_sensor / 39
template <class Bindings>
inline std::optional<std::string> dev083_defrost_quality_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  const uint32_t t=thermia_ctx.runtime.telemetry.dev083_d_prev, epoch=thermia_ctx.runtime.session.write_arm_ms;
  if (!t || !epoch || thermia_ctx.runtime.telemetry.dev083_d_epoch!=epoch || uint32_t(millis()-t)>30000u ||
      !thermia_ctx.dev082_defrost_sample_fresh->state) return {"No fresh qualified OEM defrost sample / no cycle inferred"};
  if (thermia_ctx.runtime.telemetry.dev083_d_active) return {thermia_ctx.runtime.telemetry.dev083_d_start?"Active / observed start":"Active / start not observed"};
  return {"Inactive / observed only; OEM mapping not locally revalidated"};
}

// Service-dev085.6 PRIVATE source line 23544: text_sensor / 40
template <class Bindings>
inline std::optional<std::string> dev082_heating_settings_quality_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  const uint32_t now=millis(), t=thermia_ctx.runtime.telemetry.dev082_settings_receipt_ms, bus=thermia_ctx.runtime.transport.thermia_last_valid_frame_ms;
  if (!thermia_ctx.runtime.cache.thermia_settings_live_since_boot) {
    if (thermia_ctx.thermia_settings_cache_valid) return {"Restored cache / no controller receipt since boot"};
    return {"Waiting for first controller receipt"};
  }
  if (!bus || uint32_t(now-bus)>10000u) return {"Cached controller receipt / bus stale"};
  if (!t || uint32_t(now-t)>300000u) return {"Cached controller receipt / older than 5 min"};
  return {"Recent controller receipt / within 5 min"};
}

// Service-dev085.6 PRIVATE source line 23559: text_sensor / 41
template <class Bindings>
inline std::optional<std::string> svc63_legionella_availability_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  const uint32_t now=millis(), epoch=thermia_ctx.runtime.session.write_arm_ms;
  const bool qualified=epoch && thermia_ctx.runtime.session.write_active && thermia_ctx.runtime.session.write_config_synced && thermia_ctx.runtime.session.write_stage==40u &&
    thermia_ctx.runtime.session.main01_m6_session_state==5u && ::thermia_clean::initializers::native_session_identity(epoch,thermia_ctx.runtime.session.main01_m6_session_epoch,thermia_ctx.runtime.session.main01_native_accepted_epoch,thermia_ctx.runtime.session.main01_cm930_shadow_epoch,thermia_ctx.runtime.session.main01_cm930_shadow_version) &&
    (thermia_ctx.runtime.session.main01_cm930_shadow_state==1u || thermia_ctx.runtime.session.main01_cm930_shadow_state==2u) &&
    !thermia_ctx.runtime.session.w2r36_abort_latched && thermia_ctx.thermia_bus_healthy->state &&
    thermia_ctx.runtime.transport.thermia_last_valid_frame_ms && uint32_t(now-thermia_ctx.runtime.transport.thermia_last_valid_frame_ms)<=10000u;
  const auto fresh=[&](unsigned reg,uint32_t maxAge=300000u)->bool {
    return ::thermia_clean::initializers::native_register_fresh(qualified,reg,epoch,now,maxAge,thermia_ctx.runtime.session.native_session_order_floor,thermia_ctx.runtime.cache.svc1_words,thermia_ctx.runtime.cache.native_register_metadata);
  };
  const auto raw=[&](unsigned reg)->uint16_t {return thermia_ctx.runtime.cache.svc1_words[reg-0x03E8u];};

  if(!fresh(0x0553u))return {"Controller mode unavailable"};
  const unsigned mode=raw(0x0553u);
  if(mode>4u)return {"Controller mode unknown"};
  if(mode==0u)return {"Unavailable in Off mode"};
  if(mode==2u)return {"Unavailable in Compressor Only mode"};
  if(!fresh(0x042Eu) || raw(0x042Eu)>1u)return {"Hot water setting unavailable"};
  if(raw(0x042Eu)==0u)return {"Hot water disabled"};
  if(!fresh(0x0456u) || raw(0x0456u)>6u)return {"Auxiliary heating setting unavailable"};
  if(raw(0x0456u)==0u)return {"Auxiliary heating disabled"};
  if(!fresh(0x041Fu) || raw(0x041Fu)>90u)return {"Legionella interval unavailable"};
  if(raw(0x041Fu)==0u)return {"Disabled by interval setting"};
  if(!fresh(0x0420u) || raw(0x0420u)>10u)return {"Legionella duration unavailable"};
  if(raw(0x0420u)==0u)return {"Disabled by duration setting"};
  if(raw(0x0456u)==6u)return {"External relay configured / heating capability unverified"};
  if(mode==3u)return {"Auxiliary Heater mode / legionella availability unverified"};
  return {"Available by configuration / actual demand not inferred"};
}

// Service-dev085.6 PRIVATE source line 23593: text_sensor / 42
template <class Bindings>
inline std::optional<std::string> svc28_refresh_status_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  const uint32_t now=millis(),epoch=thermia_ctx.runtime.session.write_arm_ms;
  const auto starts=[&](){ std::array<uint16_t,12> v{}; for(unsigned i=0;i<v.size();++i)v[i]=thermia_ctx.runtime.refresh.native_app_page_starts[thermia_ctx.runtime.cache.native_service_page_indices[i]]; return v; }();
  const auto counts=[&](){ std::array<uint8_t,12> v{}; for(unsigned i=0;i<v.size();++i)v[i]=thermia_ctx.runtime.refresh.native_app_page_counts[thermia_ctx.runtime.cache.native_service_page_indices[i]]; return v; }();
  std::string out=thermia_ctx.svc28_refresh_enable->state?"AUTO / ":"OFF / enable extended refresh / ";
  if(!epoch || !thermia_ctx.runtime.session.write_active || thermia_ctx.runtime.session.main01_native_accepted_epoch!=epoch)return {out+"WAIT NATIVE SESSION"};
  for(unsigned k=0;k<12u;k++){
    const unsigned base=starts[k]-0x03E8u;const uint32_t t=thermia_ctx.runtime.cache.native_register_metadata[0][base];
    bool fresh=t && uint32_t(now-t)<300000u;
    for(unsigned j=0;j<counts[k];j++)if(thermia_ctx.runtime.cache.native_register_metadata[0][base+j]!=t || thermia_ctx.runtime.cache.native_register_metadata[1][base+j]!=epoch)fresh=false;
    char b[48];snprintf(b,sizeof(b),"%04X:%s%s ",unsigned(starts[k]),
      thermia_ctx.runtime.refresh.svc28_index==k?"WAIT":(thermia_ctx.runtime.refresh.svc28_failed&(1u<<k))?"HELD":fresh?"FRESH":!thermia_ctx.svc28_refresh_enable->state?"OFF":"STALE",
      (thermia_ctx.runtime.refresh.svc28_confirmed&(1u<<k))?"*":"");out+=b;
  }
  return {out};
}

// Service-dev085.6 PRIVATE source line 23666: text_sensor / 50
template <class Bindings>
inline std::optional<std::string> svc10_stop_rx_order_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  const uint32_t stop=thermia_ctx.runtime.telemetry.svc10_last_stop_ms, epoch=thermia_ctx.runtime.telemetry.svc10_last_stop_epoch;
  if(!stop) return {"NO_STOP_OBSERVED"};
  if(!thermia_ctx.runtime.telemetry.svc10_last_stop_native_timely || !thermia_ctx.runtime.telemetry.svc10_stop_heat_known)
    return {"STOP_CAUSE_UNKNOWN_NATIVE_STALE / no timely 0848+0864 RX at 0008 OFF"};
  if(thermia_ctx.runtime.telemetry.svc10_last_stop_epoch!=thermia_ctx.runtime.session.write_arm_ms)
    return {"STOP_CAUSE_UNKNOWN_SESSION_CHANGED / source epoch changed"};
  const uint32_t hb=thermia_ctx.runtime.telemetry.svc10_stop_heat_change_before_ms;
  if(!thermia_ctx.runtime.telemetry.svc10_stop_heat_bit && hb && int32_t(stop-hb)>=0 && uint32_t(stop-hb)<=10000u)
    return {"HEAT_STATUS_RX_FIRST / 0864 heat-bit OFF received before 0008 OFF (not OEM cause)"};
  const uint32_t hc=thermia_ctx.runtime.telemetry.svc10_heat_change_ms;
  if(thermia_ctx.runtime.telemetry.svc10_stop_heat_bit && thermia_ctx.runtime.telemetry.svc10_heat_seen &&
     thermia_ctx.runtime.telemetry.svc10_heat_epoch==epoch && !thermia_ctx.runtime.telemetry.svc10_heat_bit && hc &&
     int32_t(hc-stop)>=0 && uint32_t(hc-stop)<=10000u)
    return {"COMMAND_RX_FIRST / 0008 OFF before 0864 heat-bit OFF (not OEM cause)"};
  if(uint32_t(millis()-stop)<=10000u) return {"OBSERVING / wait 10s for next genuine 0864"};
  return {"INCONCLUSIVE / no ordered 0864 heat-bit transition inside 10s window"};
}

// Service-dev085.6 PRIVATE source line 23689: text_sensor / 51
template <class Bindings>
inline std::optional<std::string> service_clock_source_status_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  if (!thermia_ctx.runtime.clock.service_ha_time_synced || !thermia_ctx.service_ha_time->now().is_valid())
    return {"WAITING FOR HOME ASSISTANT TIME SYNC / NO TX"};
  return {"HA TIME + TIMEZONE READY / NO TX"};
}

// Service-dev085.6 PRIVATE source line 23699: text_sensor / 52
template <class Bindings>
inline std::optional<std::string> service_clock_local_time_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  if (!thermia_ctx.runtime.clock.service_ha_time_synced || !thermia_ctx.service_ha_time->now().is_valid())
    return {"Unavailable"};
  return {thermia_ctx.service_ha_time->now().strftime("%Y-%m-%d %H:%M:%S %Z")};
}

// Service-dev085.6 PRIVATE source line 23715: text_sensor / 54
template <class Bindings>
inline std::optional<std::string> service_clock_auto_sync_status_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  return {thermia_ctx.svcclk_auto_sync_enable->state ?
    "ENABLED / daily correction if >60s / awaiting native check" :
    "DISABLED / enable Automatic Heat Pump Clock Sync in Configuration"};
}

// Service-dev085.6 PRIVATE source line 23727: text_sensor / 55
template <class Bindings>
inline std::optional<std::string> service_clock_controller_local_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  constexpr unsigned base=unsigned(0x06EAu-0x03E8u);
  const uint32_t now=millis(), epoch=thermia_ctx.runtime.session.write_arm_ms;
  if(epoch==0u || !thermia_ctx.runtime.session.write_active || thermia_ctx.runtime.session.write_stage!=40u ||
     thermia_ctx.runtime.session.main01_m6_session_state!=5u ||
     thermia_ctx.runtime.session.main01_native_accepted_epoch!=epoch ||
     !thermia_ctx.runtime.cache.native_register_metadata[0][base])
    return {"WAITING / native 06EA/7 read"};
  const uint32_t age=uint32_t(now-thermia_ctx.runtime.cache.native_register_metadata[0][base]);
  if(age>600000u) return {"STALE / no recent controller RTC"};
  for(unsigned j=0u;j<7u;++j) {
    if(thermia_ctx.runtime.cache.native_register_metadata[0][base+j]==0u ||
       thermia_ctx.runtime.cache.native_register_metadata[1][base+j]!=epoch ||
       thermia_ctx.runtime.cache.native_register_metadata[0][base+j]!=thermia_ctx.runtime.cache.native_register_metadata[0][base])
      return {"STALE / incomplete clock page"};
  }
  const unsigned sec=thermia_ctx.runtime.cache.svc1_words[base], minute=thermia_ctx.runtime.cache.svc1_words[base+1u],
    hour=thermia_ctx.runtime.cache.svc1_words[base+2u], day=thermia_ctx.runtime.cache.svc1_words[base+3u],
    month=thermia_ctx.runtime.cache.svc1_words[base+4u], year=thermia_ctx.runtime.cache.svc1_words[base+5u],
    weekday=thermia_ctx.runtime.cache.svc1_words[base+6u];
  if(sec>59u || minute>59u || hour>23u || day<1u || day>31u ||
     month<1u || month>12u || year>99u || weekday>6u)
    return {"INVALID / controller RTC fields"};
  const int64_t source=::thermia_clean::initializers::svc27_wall_seconds(2000u+year,month,day,hour,minute,sec);
  if(source<0) return {"INVALID / controller RTC date"};
  const time_t current=time_t(source+age/1000u);
  struct tm display{};
  if(gmtime_r(&current,&display)==nullptr) return {"INVALID / RTC conversion"};
  char buf[32];
  if(strftime(buf,sizeof(buf),"%Y-%m-%d %H:%M:%S",&display)==0u)
    return {"INVALID / clock formatting"};
  return {std::string(buf)};
}

// Service-dev085.6 PRIVATE source line 23765: text_sensor / 56
template <class Bindings>
inline std::optional<std::string> service_clock_difference_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  constexpr unsigned base=unsigned(0x06EAu-0x03E8u);
  const uint32_t now=millis(), epoch=thermia_ctx.runtime.session.write_arm_ms;
  auto ha=thermia_ctx.service_ha_time->now();
  if(!ha.is_valid() || !thermia_ctx.runtime.clock.service_ha_time_synced || epoch==0u ||
     !thermia_ctx.runtime.session.write_active || thermia_ctx.runtime.session.write_stage!=40u ||
     thermia_ctx.runtime.session.main01_native_accepted_epoch!=epoch ||
     !thermia_ctx.runtime.cache.native_register_metadata[0][base] || uint32_t(now-thermia_ctx.runtime.cache.native_register_metadata[0][base])>600000u)
    return {"UNAVAILABLE / HA or native clock not fresh"};
  for(unsigned j=0;j<7u;++j) {
    if(thermia_ctx.runtime.cache.native_register_metadata[0][base+j]!=thermia_ctx.runtime.cache.native_register_metadata[0][base] ||
       thermia_ctx.runtime.cache.native_register_metadata[1][base+j]!=epoch) return {"UNAVAILABLE / incomplete native page"};
  }
  unsigned sec=thermia_ctx.runtime.cache.svc1_words[base], minute=thermia_ctx.runtime.cache.svc1_words[base+1u],
    hour=thermia_ctx.runtime.cache.svc1_words[base+2u], day=thermia_ctx.runtime.cache.svc1_words[base+3u],
    month=thermia_ctx.runtime.cache.svc1_words[base+4u], year=thermia_ctx.runtime.cache.svc1_words[base+5u];
  if(sec>59u || minute>59u || hour>23u || day<1u || day>31u ||
     month<1u || month>12u || year>99u) return {"UNAVAILABLE / invalid clock"};
  const int64_t rtc_epoch=::thermia_clean::initializers::svc27_wall_seconds(2000u+year,month,day,hour,minute,sec);
  const int64_t ha_wall=::thermia_clean::initializers::svc27_wall_seconds(ha.year,ha.month,ha.day_of_month,ha.hour,ha.minute,ha.second);
  if(rtc_epoch<0 || ha_wall<0)return {"UNAVAILABLE / invalid local date"};
  // Controller page is a timestamp at its FC16 receipt. Account for the
  // age of that timestamp; do not mistake slow page refresh for clock drift.
  const int64_t elapsed=int64_t(uint32_t(now-thermia_ctx.runtime.cache.native_register_metadata[0][base]))/1000;
  const int64_t delta=ha_wall-rtc_epoch-elapsed;
  return {std::to_string(delta)+" s (HA minus Thermia; last observed page)"};
}

// Service-dev085.6 PRIVATE source line 23797: text_sensor / 57
template <class Bindings>
inline std::optional<std::string> svc6_hj_status_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  return {"PREPARED / NOT RUN / opt-in one-shot; same S92 owner; cold fallback untouched"};
}

// Service-dev085.6 PRIVATE source line 23818: text_sensor / 60
template <class Bindings>
inline std::optional<std::string> svc8_0410_continuity_status_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  const uint32_t epoch=thermia_ctx.runtime.session.write_arm_ms;
  if(!epoch || !thermia_ctx.runtime.session.write_active || thermia_ctx.runtime.session.write_stage!=40u ||
     thermia_ctx.runtime.session.main01_m6_session_state!=5u)
    return {"UNAVAILABLE / no qualified native session"};
  if(thermia_ctx.runtime.refresh.svc8_0410_continuity_epoch==epoch)
    return {"VERIFIED / physical 0410 FC16 ACK + 2 subsequent 0708 / read-only auto eligible"};
  if(thermia_ctx.runtime.refresh.svc8_0410_owned_ack_epoch==epoch && thermia_ctx.runtime.refresh.svc8_0410_owned_ack_ms)
    return {"AWAITING / controller 0708 after exact 0410/22 ACK"};
  return {"WAITING / automatic 0410 bootstrap when native session is qualified"};
}

// Service-dev085.6 PRIVATE source line 23838: text_sensor / 61
template <class Bindings>
inline std::optional<std::string> svc9_heating_service_source_status_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  const bool cur=thermia_ctx.runtime.session.write_active && thermia_ctx.runtime.session.write_stage==40u &&
    thermia_ctx.runtime.session.main01_m6_session_state==5u &&
    thermia_ctx.runtime.session.main01_native_accepted_epoch==thermia_ctx.runtime.session.write_arm_ms;
  if(!cur) return {"UNAVAILABLE / native controller session unqualified"};
  return {"XTR PANEL MATCH / 0431-0434 mapped / OEM-range Service edits; exact FC16 plus owner ACK required"};
}

// Service-dev085.6 PRIVATE source line 23852: text_sensor / 62
template <class Bindings>
inline std::optional<std::string> svc9_0410_auto_cycle_status_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  // A previous AUTO success never masks a later lockout or lost session.
  if(thermia_ctx.runtime.refresh.svc5_0410_lockout)
    return {"LOCKOUT / automatic 0410 stopped; inspect 0410 Refresh Status; no automatic retry"};
  const uint32_t epoch=thermia_ctx.runtime.session.write_arm_ms;
  const bool native=epoch && thermia_ctx.runtime.session.write_active && thermia_ctx.runtime.session.write_stage==40u &&
    thermia_ctx.runtime.session.main01_m6_session_state==5u && thermia_ctx.runtime.session.main01_native_accepted_epoch==epoch;
  if(!native)
    return {"WAITING / qualified native session required; no 0410 request"};
  if(thermia_ctx.runtime.refresh.svc9_0410_auto_pending)
    return {thermia_ctx.svc5_0410_auto_enabled->state
      ? "RUNNING / automatic 0410 refresh; waiting controller FC16 + owner ACK + 2 later 0708"
      : "STARTUP / automatic 0410/22 qualification; waiting controller FC16 + owner ACK + 2 later 0708"};
  if(thermia_ctx.svc5_0410_auto_enabled->state &&
     thermia_ctx.runtime.refresh.svc9_0410_auto_success_ms &&
     thermia_ctx.runtime.refresh.svc9_0410_auto_success_epoch==epoch)
    return {"AUTO / COMPLETE / POSITIVE / " +
      std::to_string(unsigned(thermia_ctx.runtime.refresh.svc9_0410_auto_success_count)) +
      " controller-confirmed cycles, last success age " +
      std::to_string(unsigned((millis()-thermia_ctx.runtime.refresh.svc9_0410_auto_success_ms)/1000u)) + "s"};
  if(thermia_ctx.svc5_0410_auto_enabled->state)
    return {"ENABLED / read-only controller 0410 refresh >=4min; no HA toggle"};
  return {"WAITING / automatic first 0410 read after qualified native session; no HA action required"};
}

// Service-dev085.6 PRIVATE source line 23883: text_sensor / 63
template <class Bindings>
inline std::optional<std::string> svc3_0449_trial_status_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  const uint32_t now=millis(),epoch=thermia_ctx.runtime.session.write_arm_ms;
  const unsigned ix=unsigned(0x0449u-0x03E8u);
  const bool current=epoch!=0u && thermia_ctx.runtime.session.write_active && thermia_ctx.runtime.session.write_stage==40u &&
    thermia_ctx.runtime.session.main01_m6_session_state==5u && thermia_ctx.runtime.session.main01_m6_session_epoch==epoch &&
    thermia_ctx.runtime.session.main01_native_accepted_epoch==epoch && thermia_ctx.runtime.cache.native_register_metadata[1][ix]==epoch &&
    thermia_ctx.runtime.cache.native_register_metadata[0][ix]!=0u && uint32_t(now-thermia_ctx.runtime.cache.native_register_metadata[0][ix])<=300000u;
  const std::string value=current?std::to_string(unsigned(thermia_ctx.runtime.cache.svc1_words[ix])):"UNKNOWN";
  if(thermia_ctx.runtime.service.svc3_0449_used) {
    std::string evidence="READBACK_PENDING_OR_UNCONFIRMED";
    if(thermia_ctx.runtime.transactions.oemw_descriptor==18u && thermia_ctx.runtime.transactions.oemw_page==0x0442u && thermia_ctx.runtime.transactions.oemw_word==7u) {
      evidence=thermia_ctx.runtime.transactions.oemw_result==1u?"CONTROLLER_CONFIRMED":
        thermia_ctx.runtime.transactions.oemw_result==2u?"CONTROLLER_REJECTED_OR_UNCONFIRMED":
        "AWAITING_CONTROLLER_READBACK";
    }
    return {"ONE TRIAL CONSUMED / "+evidence+" / controller0449="+value+
      " / no automatic retry / ABORT available"};
  }
  const bool armed=thermia_ctx.runtime.service.svc3_0449_arm_ms!=0u &&
    thermia_ctx.runtime.service.svc3_0449_arm_epoch==epoch &&
    uint32_t(now-thermia_ctx.runtime.service.svc3_0449_arm_ms)<=120000u;
  if(armed) return {"ARMED 1 edit / 120s from button / original0449="+
    std::to_string(unsigned(thermia_ctx.runtime.service.svc3_0449_arm_baseline))+
    " / current="+value+" / NO TX until deliberate HA value edit"};
  return {"LOCKED / manual 0449 write trial only / controller0449="+value+
    " / press trial ARM then edit / no new service TX"};
}

// Service-dev085.6 PRIVATE source line 23917: text_sensor / 64
template <class Bindings>
inline std::optional<std::string> svc2_draft_status_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  const uint32_t now=millis();
  const uint16_t regs[] = {0x0446u,0x0448u,0x0449u,0x044Au,0x044Bu,0x044Cu,0x0533u,0x0534u,0x0535u};
  unsigned count=0,stale=0;
  for(unsigned i=0;i<9u;i++) {
    if(!thermia_ctx.runtime.service.svc2_draft_valid[i])continue;
    ++count;
    const unsigned ix=unsigned(regs[i]-0x03E8u);
    const uint32_t rx=thermia_ctx.runtime.cache.native_register_metadata[0][ix];
    if(thermia_ctx.runtime.session.write_arm_ms==0u || !thermia_ctx.runtime.session.write_active || thermia_ctx.runtime.session.write_stage!=40u ||
       thermia_ctx.runtime.session.main01_native_accepted_epoch!=thermia_ctx.runtime.session.write_arm_ms ||
       thermia_ctx.runtime.service.svc2_draft_epoch[i]!=thermia_ctx.runtime.session.write_arm_ms ||
       !rx || thermia_ctx.runtime.cache.native_register_metadata[1][ix]!=thermia_ctx.runtime.session.write_arm_ms ||
       !thermia_ctx.thermia_bus_healthy->state ||
       uint32_t(now-rx)>300000u ||
       uint32_t(now-thermia_ctx.runtime.service.svc2_draft_ms[i])>300000u ||
       thermia_ctx.runtime.cache.svc1_words[ix]!=thermia_ctx.runtime.service.svc2_draft_base[i]) ++stale;
  }
  if(!count)return {"0 prepared proposals / NO TX / service writes unavailable"};
  return {std::to_string(count)+" proposals, "+std::to_string(stale)+
    " invalid/stale; offline draft only / NO TX / not applied"};
}

// Service-dev085.6 PRIVATE source line 23955: text_sensor / 66
template <class Bindings>
inline std::optional<std::string> rc09f1_topup_one_shot_result_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  const uint8_t status=thermia_ctx.runtime.telemetry.w2r65_topup_observation;
  if(status==0u) return {"NOT RUN / no local D25 pulse since boot"};
  if(status==3u) return {"INCONCLUSIVE / no fresh inactive 0864 baseline at TX"};
  if(status==4u) return {"INVALIDATED / session or one-shot owner changed / NO RETRY"};
  if(status==5u) return {"INCONCLUSIVE / no qualified 0864 activation within 90s"};
  const uint32_t epoch=thermia_ctx.runtime.session.write_arm_ms;
  const bool owner=epoch!=0u && thermia_ctx.runtime.session.write_active && thermia_ctx.runtime.session.write_stage==40u &&
    thermia_ctx.runtime.session.main01_m6_session_state==5u && thermia_ctx.runtime.session.main01_m6_session_epoch==epoch &&
    thermia_ctx.runtime.session.main01_native_accepted_epoch==epoch && thermia_ctx.runtime.transactions.w2r65_topup_tx_epoch==epoch;
  if(!owner) return {"INVALIDATED / native session changed / NO RETRY"};
  if(status==2u) return {"NATIVE ACTIVE OBSERVED / controller 0864 after one D25 TX; heat unproven"};
  if(!thermia_ctx.runtime.transactions.w2r65_topup_tx_ms || uint32_t(millis()-thermia_ctx.runtime.transactions.w2r65_topup_tx_ms)>90000u)
    return {"INCONCLUSIVE / 90s expired without qualified activation / NO RETRY"};
  return {"AWAITING / one D25 TX; controller 0864 native bit within 90s / NO RETRY"};
}

// Service-dev085.6 PRIVATE source line 23977: text_sensor / 67
template <class Bindings>
inline std::optional<std::string> rc09_cooling_active_status_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  if (!thermia_ctx.runtime.transport.thermia_last_valid_frame_ms || uint32_t(millis()-thermia_ctx.runtime.transport.thermia_last_valid_frame_ms)>10000u ||
      !thermia_ctx.runtime.telemetry.w2r65_0864_ms || uint32_t(millis()-thermia_ctx.runtime.telemetry.w2r65_0864_ms)>300000u ||
      !::thermia_clean::initializers::native_stamp_since_floor(thermia_ctx.runtime.telemetry.w2r65_0864_ms,thermia_ctx.runtime.session.native_session_order_floor,millis()) ||
      !thermia_ctx.w65_cooling_active->has_state() || isnan(thermia_ctx.w65_cooling_active->state))
    return {"Unavailable (native 0864 source not qualified)"};
  return {thermia_ctx.w65_cooling_active->state >= 0.5f ? "Active" : "Inactive"};
}

// Service-dev085.6 PRIVATE source line 23989: text_sensor / 68
template <class Bindings>
inline std::optional<std::string> rc09_hw_enabled_status_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  if (!thermia_ctx.runtime.session.write_active || thermia_ctx.runtime.session.write_stage!=40u || thermia_ctx.runtime.session.main01_m6_session_epoch!=thermia_ctx.runtime.session.write_arm_ms ||
      !thermia_ctx.runtime.refresh.m6s_oldest_ms || thermia_ctx.runtime.refresh.m6s_epoch!=thermia_ctx.runtime.session.write_arm_ms ||
      uint32_t(millis()-thermia_ctx.runtime.refresh.m6s_oldest_ms)>=300000u ||
      !thermia_ctx.m6p_native_042e->has_state() || isnan(thermia_ctx.m6p_native_042e->state))
    return {"Unavailable"};
  const int v=int(lroundf(thermia_ctx.m6p_native_042e->state));
  return {v == 1 ? "Enabled" : (v == 0 ? "Disabled" : "Unverified")};
}

// Service-dev085.6 PRIVATE source line 24002: text_sensor / 69
template <class Bindings>
inline std::optional<std::string> rc09_hw_mode_status_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  if (!thermia_ctx.runtime.session.write_active || thermia_ctx.runtime.session.write_stage!=40u || thermia_ctx.runtime.session.main01_m6_session_epoch!=thermia_ctx.runtime.session.write_arm_ms ||
      !thermia_ctx.runtime.refresh.m6s_oldest_ms || thermia_ctx.runtime.refresh.m6s_epoch!=thermia_ctx.runtime.session.write_arm_ms ||
      uint32_t(millis()-thermia_ctx.runtime.refresh.m6s_oldest_ms)>=300000u ||
      !thermia_ctx.m6p_native_042f->has_state() || isnan(thermia_ctx.m6p_native_042f->state))
    return {"Unavailable"};
  const int v=int(lroundf(thermia_ctx.m6p_native_042f->state));
  return {v == 0 ? "Comfort" : (v == 1 ? "Eco" : (v == 2 ? "Away" : "Unverified"))};
}

// Service-dev085.6 PRIVATE source line 24015: text_sensor / 70
template <class Bindings>
inline std::optional<std::string> rc09_compressor_run_status_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  const uint32_t ts=thermia_ctx.runtime.service.user_c8_compressor_sample_ms;
  if (!thermia_ctx.runtime.telemetry.thermia_compressor_state_initialized || ts==0u)
    return {"No current valid compressor frequency sample"};
  if (uint32_t(millis()-ts)>30000u)
    return {"Stale compressor frequency; no cycles inferred"};
  if (thermia_ctx.runtime.telemetry.thermia_compressor_last_running) {
    if (thermia_ctx.runtime.telemetry.thermia_compressor_run_start_ms==0u)
      return {"Running; start not observed since boot/rejoin"};
    return {"Running; full start observed"};
  }
  return {thermia_ctx.runtime.service.user_c8_compressor_completed_count>0u ?
            "Stopped; completed runs available" : "Stopped; awaiting observed start and stop"};
}

// Service-dev085.6 PRIVATE source line 24034: text_sensor / 71
template <class Bindings>
inline std::optional<std::string> w2r97_alarm_read_status_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  const uint32_t epoch=thermia_ctx.runtime.session.write_arm_ms, now=millis();
  switch(thermia_ctx.runtime.alarms_and_optional.w2r97_alarm_read_state) {
    case 0: return {"PENDING / automatic read when native session qualifies"};
    case 1:
      if(thermia_ctx.runtime.alarms_and_optional.w2r97_alarm_read_epoch!=epoch) return {"CANCELLED / native session changed; NO TX"};
      return {"ARMED / one existing controller 0708 poll; read-only W4bit7; NO TX YET"};
    case 2:
      if(thermia_ctx.runtime.alarms_and_optional.w2r97_alarm_read_epoch!=epoch) return {"CANCELLED / native session changed; no further TX"};
      return {"RUNNING / read-only 085F request sent once; awaiting exact controller FC16 and ACK"};
    case 3: {
      const uint32_t rx=thermia_ctx.runtime.alarms_and_optional.c5do_alarms_rx_ms;
      if(!epoch || thermia_ctx.runtime.alarms_and_optional.w2r97_alarm_read_epoch!=epoch || !rx || !::thermia_clean::initializers::native_stamp_since_floor(rx,thermia_ctx.runtime.session.native_session_order_floor,millis()) || uint32_t(now-rx)>=300000u)
        return {"STALE / waiting qualified periodic alarm read"};
      if(uint32_t(now-rx)>=240000u)return {"FRESH / periodic alarm refresh due"};
      return {"FRESH / qualified controller alarm snapshot received and ACKed; periodic refresh enabled"};
    }
    case 4: return {"UNAVAILABLE / last alarm read inconclusive; next refresh after cooldown"};
    case 5: return {"CANCELLED / native ABORT; no further alarm TX"};
    default: return {"UNKNOWN / no qualified alarm refresh yet"};
  }
}

// Service-dev085.6 PRIVATE source line 24061: text_sensor / 72
template <class Bindings>
inline std::optional<std::string> user_oem_alarm_source_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  const uint32_t now=millis();
  const bool profile=::thermia_clean::initializers::passive_alarm_profile(thermia_ctx.runtime.alarms_and_optional.passive_alarm_identity);
  auto fresh=[&](unsigned i,uint32_t ttl=300000u){return ::thermia_clean::initializers::passive_alarm_fresh(thermia_ctx.runtime.alarms_and_optional.passive_alarm_ms[i],now,thermia_ctx.runtime.transport.thermia_last_valid_frame_ms,thermia_ctx.runtime.transport.thermia_last_s02_ms,ttl);};
  if (!thermia_ctx.runtime.alarms_and_optional.passive_alarm_ms[0]) return {"Waiting / no passive 085F/5 received"};
  if (!fresh(0u)) return {"Stale / 085F or controller bus not recent"};
  if (!profile) return {"Fresh raw 085F / XTR 2.4.2 M 3N identity not observed"};
  for(auto w:thermia_ctx.runtime.alarms_and_optional.passive_alarm_flags) if(w==0xFFFFu) return {"Invalid / 085F sentinel"};
  char buf[100];
  snprintf(buf,sizeof(buf),"Fresh | passive 085F/5, age %lus; XTR profile observed",static_cast<unsigned long>((now-thermia_ctx.runtime.alarms_and_optional.passive_alarm_ms[0])/1000u));
  return {std::string(buf)};
}

// Service-dev085.6 PRIVATE source line 24079: text_sensor / 73
template <class Bindings>
inline std::optional<std::string> user_oem_page_source_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  const uint32_t now=millis(), epoch=thermia_ctx.runtime.session.write_arm_ms;
  if (!thermia_ctx.runtime.transport.thermia_last_valid_frame_ms ||
      uint32_t(now-thermia_ctx.runtime.transport.thermia_last_valid_frame_ms)>10000u)
    return {"Bus stale / operation values unavailable"};
  if (!epoch || !thermia_ctx.runtime.session.write_active || thermia_ctx.runtime.session.write_stage!=40u ||
      thermia_ctx.runtime.session.main01_m6_session_epoch!=epoch || thermia_ctx.runtime.session.main01_native_accepted_epoch!=epoch ||
      (thermia_ctx.runtime.session.main01_m6_session_state!=4u && thermia_ctx.runtime.session.main01_m6_session_state!=5u))
    return {"Session unqualified / operation values unavailable"};
  if (thermia_ctx.runtime.session.main01_cm930_shadow_epoch!=epoch ||
      thermia_ctx.runtime.session.main01_cm930_shadow_version!=242u ||
      (thermia_ctx.runtime.session.main01_cm930_shadow_state!=1u && thermia_ctx.runtime.session.main01_cm930_shadow_state!=2u))
    return {"OEM 2.4.2 profile unverified / operation values unavailable"};
  const auto state=[&](uint32_t t)->const char* {
    if (!t) return "missing";
    if (!::thermia_clean::initializers::native_stamp_since_floor(t,thermia_ctx.runtime.session.native_session_order_floor,millis())) return "old-session";
    if (uint32_t(now-t)>=300000u) return "stale";
    return "fresh";
  };
  char buf[200];
  snprintf(buf,sizeof(buf),"Hydraulic %s | Targets %s | Optional %s | Outdoor %s | State %s | Lifetime %s",
    state(thermia_ctx.runtime.cache.c5dn_hydraulic_rx_ms),state(thermia_ctx.runtime.cache.c5dn_targets_rx_ms),
    state(thermia_ctx.runtime.cache.c5dn_optional_actual_rx_ms),state(thermia_ctx.runtime.telemetry.w2r65_0820_ms),
    state(thermia_ctx.runtime.telemetry.w2r65_0864_ms),state(thermia_ctx.runtime.telemetry.w2r65_0870_ms));
  return {std::string(buf)};
}

// Service-dev085.6 PRIVATE source line 24110: text_sensor / 74
template <class Bindings>
inline std::optional<std::string> user_oem_data_quality_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  const uint32_t now=millis();
  const uint32_t last_rx=thermia_ctx.runtime.transport.thermia_last_valid_frame_ms;
  if (!last_rx) return {"No data / waiting for CRC-valid bus frames"};
  if (uint32_t(now-last_rx)>10000u) return {"Bus data stale / no recent CRC-valid frames"};
  const uint8_t m6=thermia_ctx.runtime.session.main01_m6_session_state;
  if (m6==7u) return {"Session lost or aborted / cached values not live"};
  if (m6==6u) return {"Session recovery / waiting for validated controller restart"};
  if (m6!=4u && m6!=5u) return {"Session not established / RX data is not native-synchronized"};
  const uint32_t epoch=thermia_ctx.runtime.session.write_arm_ms;
  if (!epoch || !thermia_ctx.runtime.session.write_active || thermia_ctx.runtime.session.write_stage!=40u ||
      thermia_ctx.runtime.session.main01_m6_session_epoch!=epoch || thermia_ctx.runtime.session.main01_native_accepted_epoch!=epoch)
    return {"Session unqualified / native owner evidence missing"};
  if (thermia_ctx.runtime.session.main01_cm930_shadow_epoch!=epoch ||
      thermia_ctx.runtime.session.main01_cm930_shadow_version!=242u ||
      (thermia_ctx.runtime.session.main01_cm930_shadow_state!=1u && thermia_ctx.runtime.session.main01_cm930_shadow_state!=2u))
    return {"OEM profile unverified / 2.4.2 interpretation held"};
  const uint32_t current=thermia_ctx.runtime.refresh.m6s_oldest_ms;
  if (!current || thermia_ctx.runtime.refresh.m6s_epoch!=epoch || !thermia_ctx.runtime.refresh.m6s_generation)
    return {"Current missing / no complete controller-confirmed 4-page snapshot"};
  if (uint32_t(now-current)>=300000u)
    return {"Current stale / last confirmed snapshot older than 5 min"};
  if (!::thermia_clean::initializers::native_stamp_since_floor(current,thermia_ctx.runtime.session.native_session_order_floor,millis()))
    return {"Current unqualified / snapshot belongs to previous session"};
  // Page receipts may be recently cached but from an older native session.
  // Report source freshness without interpreting cache age as semantic proof.
  const uint32_t hours=thermia_ctx.runtime.telemetry.w2r65_0870_ms;
  const uint32_t alarms=thermia_ctx.runtime.alarms_and_optional.c5do_alarms_rx_ms;
  const uint32_t outdoor=thermia_ctx.runtime.telemetry.w2r65_0820_ms;
  const uint32_t state_page=thermia_ctx.runtime.telemetry.w2r65_0864_ms;
  const bool hours_fresh=hours && ::thermia_clean::initializers::native_stamp_since_floor(hours,thermia_ctx.runtime.session.native_session_order_floor,millis()) && uint32_t(now-hours)<300000u;
  const bool alarms_fresh=alarms && ::thermia_clean::initializers::native_stamp_since_floor(alarms,thermia_ctx.runtime.session.native_session_order_floor,millis()) && uint32_t(now-alarms)<300000u;
  const uint32_t hydraulic=thermia_ctx.runtime.cache.c5dn_hydraulic_rx_ms, targets=thermia_ctx.runtime.cache.c5dn_targets_rx_ms;
  const bool hydraulic_fresh=hydraulic && ::thermia_clean::initializers::native_stamp_since_floor(hydraulic,thermia_ctx.runtime.session.native_session_order_floor,millis()) && uint32_t(now-hydraulic)<300000u;
  const bool targets_fresh=targets && ::thermia_clean::initializers::native_stamp_since_floor(targets,thermia_ctx.runtime.session.native_session_order_floor,millis()) && uint32_t(now-targets)<300000u;
  const bool outdoor_fresh=outdoor && ::thermia_clean::initializers::native_stamp_since_floor(outdoor,thermia_ctx.runtime.session.native_session_order_floor,millis()) && uint32_t(now-outdoor)<300000u;
  const bool state_fresh=state_page && ::thermia_clean::initializers::native_stamp_since_floor(state_page,thermia_ctx.runtime.session.native_session_order_floor,millis()) && uint32_t(now-state_page)<300000u;
  if (!hydraulic_fresh || !targets_fresh || !outdoor_fresh || !state_fresh)
    return {"Current fresh / one or more operation-data pages missing, stale or from old session"};
  if (!hours_fresh && !alarms_fresh)
    return {"Current and operation data fresh / lifetime and alarm pages missing, stale or old-session"};
  if (!hours_fresh) return {"Current and operation data fresh / lifetime page missing, stale or old-session"};
  if (!alarms_fresh) return {"Current and operation data fresh / alarm page missing, stale or old-session"};
  return {"Native session qualified / current, operation, lifetime and alarm pages fresh"};
}

// Service-dev085.6 PRIVATE source line 24160: text_sensor / 75
template <class Bindings>
inline std::optional<std::string> user_oem_profile_status_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  const uint32_t epoch=thermia_ctx.runtime.session.write_arm_ms;
  if (!epoch || !thermia_ctx.runtime.session.write_active || thermia_ctx.runtime.session.write_stage!=40u ||
      thermia_ctx.runtime.session.main01_m6_session_epoch!=epoch || thermia_ctx.runtime.session.main01_native_accepted_epoch!=epoch)
    return {"Unverified / no qualified native session"};
  if (thermia_ctx.runtime.session.main01_cm930_shadow_epoch!=epoch ||
      (thermia_ctx.runtime.session.main01_cm930_shadow_state!=1u && thermia_ctx.runtime.session.main01_cm930_shadow_state!=2u))
    return {"Unverified / no same-session OEM controller profile"};
  if (thermia_ctx.runtime.session.main01_cm930_shadow_version!=242u)
    return {"Unsupported controller profile / 2.4.2 register map held"};
  if (thermia_ctx.runtime.session.main01_cm930_info_product_epoch!=epoch)
    return {"CM930 2.4.2 verified / XTR M product not yet confirmed"};
  const unsigned model=thermia_ctx.runtime.session.main01_cm930_info_product_code;
  if (model==22u) return {"CM930 2.4.2 / iTec XTR M 1N / OEM map qualified"};
  if (model==23u) return {"CM930 2.4.2 / iTec XTR M 3N / OEM map qualified"};
  return {"CM930 2.4.2 / product not XTR M / OEM map unverified"};
}

// Service-dev085.6 PRIVATE source line 24195: text_sensor / 78
template <class Bindings>
inline std::optional<std::string> w2r65_oem_times_provenance_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  const uint32_t t=thermia_ctx.runtime.telemetry.w2r65_0870_ms, n=millis();
  if (!t) return {"NO CONTROLLER FC16 0870/17 YET / lifetime counters unavailable"};
  if (uint32_t(n-t)>=300000u) return {"STALE 0870/17 / no synthetic lifetime values"};
  const uint32_t epoch=thermia_ctx.runtime.session.write_arm_ms;
  if (!epoch || !thermia_ctx.runtime.session.write_active || thermia_ctx.runtime.session.write_stage!=40u ||
      thermia_ctx.runtime.session.main01_m6_session_epoch!=epoch || thermia_ctx.runtime.session.main01_native_accepted_epoch!=epoch)
    return {"RAW 0870/17 PRESENT / NATIVE SESSION NOT QUALIFIED"};
  if (thermia_ctx.runtime.session.main01_cm930_shadow_epoch!=epoch ||
      thermia_ctx.runtime.session.main01_cm930_shadow_version!=242u ||
      (thermia_ctx.runtime.session.main01_cm930_shadow_state!=1u && thermia_ctx.runtime.session.main01_cm930_shadow_state!=2u))
    return {"RAW 0870/17 PRESENT / OEM PROFILE NOT VERIFIED"};
  if (!::thermia_clean::initializers::native_stamp_since_floor(t,thermia_ctx.runtime.session.native_session_order_floor,millis())) return {"RAW 0870/17 FROM PREVIOUS SESSION / NOT LIVE"};
  if (!thermia_ctx.runtime.transport.thermia_last_valid_frame_ms ||
      uint32_t(n-thermia_ctx.runtime.transport.thermia_last_valid_frame_ms)>10000u)
    return {"BUS STALE / 0870/17 NOT CONFIRMED LIVE"};
  return {"CURRENT CONTROLLER FC16 0870/17 / VERIFIED OEM 2.4.2 PROFILE"};
}

// Service-dev085.6 PRIVATE source line 24218: text_sensor / 79
template <class Bindings>
inline std::optional<std::string> w2r65_cooling_hysteresis_mapping_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  return {"OPEN / standalone user Cooling Hysteresis has no proven XTR 2.4.2 write register / NO TX"};
}

// Service-dev085.6 PRIVATE source line 24226: text_sensor / 80
template <class Bindings>
inline std::optional<std::string> w2r09f3_operation_trial_status_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  const bool qualified=thermia_ctx.runtime.session.write_active && thermia_ctx.runtime.session.write_stage==40u &&
    thermia_ctx.runtime.session.main01_m6_session_state==5u && thermia_ctx.runtime.session.write_arm_ms!=0u &&
    thermia_ctx.runtime.session.main01_m6_session_epoch==thermia_ctx.runtime.session.write_arm_ms &&
    thermia_ctx.runtime.session.main01_native_accepted_epoch==thermia_ctx.runtime.session.write_arm_ms &&
    thermia_ctx.runtime.transactions.w2r25_heating_session_active &&
    thermia_ctx.runtime.transactions.w2r25_heating_session_epoch==thermia_ctx.runtime.session.write_arm_ms;
  if(!qualified) return {"NO GO / native owner or Write User not enabled"};
  return {"ENABLED / press Hot Water Start Top-Up directly; NO ARM / one-shot S92 guards apply"};
}

// Service-dev085.6 PRIVATE source line 24242: text_sensor / 81
template <class Bindings>
inline std::optional<std::string> w2r61hw_preflight_status_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  const uint32_t now=millis();
  const bool owner=thermia_ctx.runtime.session.write_active && thermia_ctx.runtime.session.write_stage==40u &&
    thermia_ctx.runtime.session.main01_m6_session_state==5u &&
    thermia_ctx.runtime.session.main01_m6_session_epoch==thermia_ctx.runtime.session.write_arm_ms &&
    thermia_ctx.runtime.session.main01_native_accepted_epoch==thermia_ctx.runtime.session.write_arm_ms &&
    thermia_ctx.runtime.refresh.m6s_epoch==thermia_ctx.runtime.session.write_arm_ms &&
    thermia_ctx.runtime.refresh.m6s_generation!=0u && thermia_ctx.runtime.refresh.m6s_oldest_ms!=0u &&
    (now-thermia_ctx.runtime.refresh.m6s_oldest_ms)<300000UL;
  const bool page=thermia_ctx.runtime.cache.native_current_register_bank[1][1].size()==15u &&
    thermia_ctx.runtime.cache.native_rx_page_valid[1] && thermia_ctx.runtime.cache.native_rx_page_ms[1]!=0u &&
    (now-thermia_ctx.runtime.cache.native_rx_page_ms[1])<300000UL &&
    thermia_ctx.runtime.transactions.native_legacy_lifecycle_sync_valid[0];
  const bool same=page &&
    thermia_ctx.runtime.cache.native_current_register_bank[1][1][0]==thermia_ctx.runtime.cache.exp444_cache_042e[0] &&
    thermia_ctx.runtime.cache.native_current_register_bank[1][1][1]==thermia_ctx.runtime.cache.exp444_cache_042e[1] &&
    thermia_ctx.runtime.cache.native_current_register_bank[1][1][2]==thermia_ctx.runtime.cache.exp444_cache_042e[2];
  const bool clean=thermia_ctx.runtime.transport.thermia_last_valid_frame_ms!=0u &&
    (now-thermia_ctx.runtime.transport.thermia_last_valid_frame_ms)<=1500UL &&
    thermia_ctx.runtime.transport.thermia_parser_resync_count==thermia_ctx.runtime.session.write_resync_baseline &&
    thermia_ctx.runtime.transport.thermia_rx_buffer_drop_count==thermia_ctx.runtime.session.write_drop_baseline &&
    thermia_ctx.runtime.transport.s92_v5_ambiguous_count==0u &&
    thermia_ctx.runtime.transport.write_peer_fc17_count==0u &&
    thermia_ctx.runtime.transport.write_peer_fc16_ack_count==0u;
  const bool idle=::thermia_clean::initializers::native_physical_ledger_idle(thermia_ctx.runtime.transactions.native_transaction_state[1],thermia_ctx.runtime.transactions.oemw_alert_pending,thermia_ctx.runtime.transactions.oemw_read_pending) && !thermia_ctx.runtime.transactions.write_pending_valid &&
    thermia_ctx.runtime.transactions.write_write_state==0u && thermia_ctx.runtime.transactions.write_dirty_mask==0u &&
    0u==0u;
  if (!owner) return {"NO-GO / native session ownership missing / no new TX"};
  if (!page || !same) return {"NO-GO / HOT WATER 042E snapshot missing or not coherent / no new TX"};
  if (!clean || !idle) return {"NO-GO / bus or native write ledger not idle / no new TX"};
  if (thermia_ctx.runtime.cache.native_current_register_bank[1][1][0]>1u) return {"NO-GO / HOT WATER enabled enum not known / no new TX"};
  if (!thermia_ctx.runtime.transactions.w2r25_heating_session_active ||
      thermia_ctx.runtime.transactions.w2r25_heating_session_epoch!=thermia_ctx.runtime.session.write_arm_ms)
    return {"SOURCE QUALIFIED / Hot Water read valid / enable Write User before manual changes"};
  return {"READY / validated Hot Water Enabled + Comfort/Eco/Away / exact FC16 readback required; TOP-UP direct one-shot (no ARM)"};
}

// Service-dev085.6 PRIVATE source line 24281: text_sensor / 82 / filters / 0
template <class Bindings, class Arg0>
inline std::optional<std::string> c5dq_hw_summary_filters_0(Bindings& bindings, Arg0& x) {
  static Bindings& thermia_ctx = bindings;
  if (x == thermia_ctx.c5dq_hw_summary->state) return {};
  return x;
}

// Service-dev085.6 PRIVATE source line 24289: text_sensor / 82
template <class Bindings>
inline std::optional<std::string> c5dq_hw_summary_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  const uint32_t now=millis(),epoch=thermia_ctx.runtime.session.write_arm_ms;
  if(!epoch || !thermia_ctx.runtime.session.write_active || thermia_ctx.runtime.session.main01_native_accepted_epoch!=epoch || thermia_ctx.runtime.session.main01_m6_session_state!=5u)return {"Unavailable - native calendar session"};
  const uint32_t ts[12]={thermia_ctx.runtime.calendar.native_cal_f1_rx_ms[0],thermia_ctx.runtime.calendar.native_cal_f1_rx_ms[1],thermia_ctx.runtime.calendar.native_cal_f1_rx_ms[2],thermia_ctx.runtime.alarms_and_optional.c5do_evu1_rx_ms,thermia_ctx.runtime.alarms_and_optional.c5do_evu2_rx_ms,thermia_ctx.runtime.alarms_and_optional.c5do_evu3_rx_ms,thermia_ctx.runtime.alarms_and_optional.c5do_silent1_rx_ms,thermia_ctx.runtime.alarms_and_optional.c5do_silent2_rx_ms,thermia_ctx.runtime.alarms_and_optional.c5do_silent3_rx_ms,thermia_ctx.runtime.alarms_and_optional.c5do_reduct1_rx_ms,thermia_ctx.runtime.alarms_and_optional.c5do_reduct2_rx_ms,thermia_ctx.runtime.alarms_and_optional.c5do_reduct3_rx_ms};
  const unsigned base=98u*0u;
  for(unsigned q=base/33u;q<=(base+97u)/33u;q++)if(!::thermia_clean::initializers::native_stamp_since_floor(ts[q],thermia_ctx.runtime.session.native_session_order_floor,now) || uint32_t(now-ts[q])>300000u)return {"Loading..."};
  const auto raw=[&](unsigned ix)->uint16_t {
    const unsigned q=ix/33u,w=ix%33u;
    switch(q){case 0:case 1:case 2:return thermia_ctx.runtime.calendar.native_cal_f1_words[ix];case 3:return thermia_ctx.runtime.alarms_and_optional.c5do_evu1_words[w];case 4:return thermia_ctx.runtime.alarms_and_optional.c5do_evu2_words[w];case 5:return thermia_ctx.runtime.alarms_and_optional.c5do_evu3_words[w];case 6:return thermia_ctx.runtime.alarms_and_optional.c5do_silent1_words[w];case 7:return thermia_ctx.runtime.alarms_and_optional.c5do_silent2_words[w];case 8:return thermia_ctx.runtime.alarms_and_optional.c5do_silent3_words[w];case 9:return thermia_ctx.runtime.alarms_and_optional.c5do_reduct1_words[w];case 10:return thermia_ctx.runtime.alarms_and_optional.c5do_reduct2_words[w];case 11:return thermia_ctx.runtime.alarms_and_optional.c5do_reduct3_words[w];}return 0xFFFFu;
  };
  const unsigned programmed=raw(base+96u),active=raw(base+97u);
  if(programmed>255u || active>255u)return {"Invalid controller calendar metadata"};
  static constexpr uint16_t empty[12]={0,0,0,31,12,0,0,0,31,12,0,0};
  unsigned used=0u,reserved=0u;
  for(unsigned k=0;k<8u;k++){
    if(!(programmed&(1u<<k)))continue;
    bool blank=true;for(unsigned w=0;w<12u;w++)if(raw(base+12u*k+w)!=empty[w])blank=false;
    if(blank)reserved|=1u<<k;else used|=1u<<k;
  }
  auto slots=[](unsigned bits)->std::string{std::string v;for(unsigned k=0;k<8u;k++)if(bits&(1u<<k)){if(!v.empty())v+=", ";v+=std::to_string(k+1u);}return v.empty()?"none":v;};
  char buf[190];snprintf(buf,sizeof(buf),"programmed=%u/8 (%s); reserved empty=%u (%s); active=0x%02X (%s)",unsigned(__builtin_popcount(used)),slots(used).c_str(),unsigned(__builtin_popcount(reserved)),slots(reserved).c_str(),active,slots(active).c_str());
  return {std::string(buf)};
}

// Service-dev085.6 PRIVATE source line 24315: text_sensor / 83 / filters / 0
template <class Bindings, class Arg0>
inline std::optional<std::string> c5dq_hw_slot_1_filters_0(Bindings& bindings, Arg0& x) {
  static Bindings& thermia_ctx = bindings;
  if (x == thermia_ctx.c5dq_hw_slot_1->state) return {};
  return x;
}

// Service-dev085.6 PRIVATE source line 24323: text_sensor / 83
template <class Bindings>
inline std::optional<std::string> c5dq_hw_slot_1_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  if (!thermia_ctx.runtime.calendar.native_cal_f1_rx_ms[0u] || millis()-thermia_ctx.runtime.calendar.native_cal_f1_rx_ms[0u]>300000UL ||
      !thermia_ctx.runtime.calendar.native_cal_f1_rx_ms[1u] || millis()-thermia_ctx.runtime.calendar.native_cal_f1_rx_ms[1u]>300000UL ||
      !thermia_ctx.runtime.calendar.native_cal_f1_rx_ms[2u] || millis()-thermia_ctx.runtime.calendar.native_cal_f1_rx_ms[2u]>300000UL)
    return {"Loading..."};
  const uint32_t rc05_epoch=thermia_ctx.runtime.session.write_arm_ms;
  const uint32_t rc05_a=thermia_ctx.runtime.calendar.native_cal_f1_rx_ms[0u],rc05_b=thermia_ctx.runtime.calendar.native_cal_f1_rx_ms[1u],rc05_c=thermia_ctx.runtime.calendar.native_cal_f1_rx_ms[2u],rc05_d=0u;
  if (!rc05_epoch || !thermia_ctx.runtime.session.write_active || thermia_ctx.runtime.session.write_stage!=40u ||
      thermia_ctx.runtime.session.main01_m6_session_epoch!=rc05_epoch ||
      thermia_ctx.runtime.session.main01_native_accepted_epoch!=rc05_epoch ||
      (thermia_ctx.runtime.session.main01_m6_session_state!=4u && thermia_ctx.runtime.session.main01_m6_session_state!=5u) ||
      !::thermia_clean::initializers::native_stamp_since_floor(rc05_a,thermia_ctx.runtime.session.native_session_order_floor,millis()) || !::thermia_clean::initializers::native_stamp_since_floor(rc05_b,thermia_ctx.runtime.session.native_session_order_floor,millis()) ||
      !::thermia_clean::initializers::native_stamp_since_floor(rc05_c,thermia_ctx.runtime.session.native_session_order_floor,millis()) || (rc05_d && !::thermia_clean::initializers::native_stamp_since_floor(rc05_d,thermia_ctx.runtime.session.native_session_order_floor,millis())))
    return {"Unavailable - calendar source from previous session"};
  // Avoid all string/date formatting unless source receipt or epoch changed.
  static uint32_t previous_epoch=0u,previous_a=0u,previous_b=0u,previous_c=0u,previous_d=0u;
  if (thermia_ctx.c5dq_hw_slot_1->has_state() && thermia_ctx.c5dq_hw_slot_1->state.rfind("Unavailable",0u)!=0u &&
      thermia_ctx.c5dq_hw_slot_1->state.rfind("Loading",0u)!=0u &&
      previous_epoch==rc05_epoch && previous_a==rc05_a &&
      previous_b==rc05_b && previous_c==rc05_c && previous_d==rc05_d)
    return {};
  previous_epoch=rc05_epoch; previous_a=rc05_a; previous_b=rc05_b;
  previous_c=rc05_c; previous_d=rc05_d;
  auto word = [&](int index) -> uint16_t { return thermia_ctx.runtime.calendar.native_cal_f1_words[index]; };
  const unsigned configured = (thermia_ctx.runtime.calendar.native_cal_f1_words[96u] >> 0) & 1u;
  const int o = 0 + 0;
  const unsigned mode=word(o), sm=word(o+1), sh=word(o+2), sd=word(o+3), smo=word(o+4), sy=word(o+5);
  const unsigned em=word(o+6), eh=word(o+7), ed=word(o+8), emo=word(o+9), ey=word(o+10), days=word(o+11);
  return {::thermia_clean::initializers::thermia_inline_calendar_formatter(
    configured,mode,sm,sh,sd,smo,sy,em,eh,ed,emo,ey,days)};
}

// Service-dev085.6 PRIVATE source line 24357: text_sensor / 84 / filters / 0
template <class Bindings, class Arg0>
inline std::optional<std::string> c5dq_hw_slot_2_filters_0(Bindings& bindings, Arg0& x) {
  static Bindings& thermia_ctx = bindings;
  if (x == thermia_ctx.c5dq_hw_slot_2->state) return {};
  return x;
}

// Service-dev085.6 PRIVATE source line 24365: text_sensor / 84
template <class Bindings>
inline std::optional<std::string> c5dq_hw_slot_2_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  if (!thermia_ctx.runtime.calendar.native_cal_f1_rx_ms[0u] || millis()-thermia_ctx.runtime.calendar.native_cal_f1_rx_ms[0u]>300000UL ||
      !thermia_ctx.runtime.calendar.native_cal_f1_rx_ms[1u] || millis()-thermia_ctx.runtime.calendar.native_cal_f1_rx_ms[1u]>300000UL ||
      !thermia_ctx.runtime.calendar.native_cal_f1_rx_ms[2u] || millis()-thermia_ctx.runtime.calendar.native_cal_f1_rx_ms[2u]>300000UL)
    return {"Loading..."};
  const uint32_t rc05_epoch=thermia_ctx.runtime.session.write_arm_ms;
  const uint32_t rc05_a=thermia_ctx.runtime.calendar.native_cal_f1_rx_ms[0u],rc05_b=thermia_ctx.runtime.calendar.native_cal_f1_rx_ms[1u],rc05_c=thermia_ctx.runtime.calendar.native_cal_f1_rx_ms[2u],rc05_d=0u;
  if (!rc05_epoch || !thermia_ctx.runtime.session.write_active || thermia_ctx.runtime.session.write_stage!=40u ||
      thermia_ctx.runtime.session.main01_m6_session_epoch!=rc05_epoch ||
      thermia_ctx.runtime.session.main01_native_accepted_epoch!=rc05_epoch ||
      (thermia_ctx.runtime.session.main01_m6_session_state!=4u && thermia_ctx.runtime.session.main01_m6_session_state!=5u) ||
      !::thermia_clean::initializers::native_stamp_since_floor(rc05_a,thermia_ctx.runtime.session.native_session_order_floor,millis()) || !::thermia_clean::initializers::native_stamp_since_floor(rc05_b,thermia_ctx.runtime.session.native_session_order_floor,millis()) ||
      !::thermia_clean::initializers::native_stamp_since_floor(rc05_c,thermia_ctx.runtime.session.native_session_order_floor,millis()) || (rc05_d && !::thermia_clean::initializers::native_stamp_since_floor(rc05_d,thermia_ctx.runtime.session.native_session_order_floor,millis())))
    return {"Unavailable - calendar source from previous session"};
  // Avoid all string/date formatting unless source receipt or epoch changed.
  static uint32_t previous_epoch=0u,previous_a=0u,previous_b=0u,previous_c=0u,previous_d=0u;
  if (thermia_ctx.c5dq_hw_slot_2->has_state() && thermia_ctx.c5dq_hw_slot_2->state.rfind("Unavailable",0u)!=0u &&
      thermia_ctx.c5dq_hw_slot_2->state.rfind("Loading",0u)!=0u &&
      previous_epoch==rc05_epoch && previous_a==rc05_a &&
      previous_b==rc05_b && previous_c==rc05_c && previous_d==rc05_d)
    return {};
  previous_epoch=rc05_epoch; previous_a=rc05_a; previous_b=rc05_b;
  previous_c=rc05_c; previous_d=rc05_d;
  auto word = [&](int index) -> uint16_t { return thermia_ctx.runtime.calendar.native_cal_f1_words[index]; };
  const unsigned configured = (thermia_ctx.runtime.calendar.native_cal_f1_words[96u] >> 1) & 1u;
  const int o = 0 + 12;
  const unsigned mode=word(o), sm=word(o+1), sh=word(o+2), sd=word(o+3), smo=word(o+4), sy=word(o+5);
  const unsigned em=word(o+6), eh=word(o+7), ed=word(o+8), emo=word(o+9), ey=word(o+10), days=word(o+11);
  return {::thermia_clean::initializers::thermia_inline_calendar_formatter(
    configured,mode,sm,sh,sd,smo,sy,em,eh,ed,emo,ey,days)};
}

// Service-dev085.6 PRIVATE source line 24399: text_sensor / 85 / filters / 0
template <class Bindings, class Arg0>
inline std::optional<std::string> c5dq_hw_slot_3_filters_0(Bindings& bindings, Arg0& x) {
  static Bindings& thermia_ctx = bindings;
  if (x == thermia_ctx.c5dq_hw_slot_3->state) return {};
  return x;
}

// Service-dev085.6 PRIVATE source line 24407: text_sensor / 85
template <class Bindings>
inline std::optional<std::string> c5dq_hw_slot_3_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  if (!thermia_ctx.runtime.calendar.native_cal_f1_rx_ms[0u] || millis()-thermia_ctx.runtime.calendar.native_cal_f1_rx_ms[0u]>300000UL ||
      !thermia_ctx.runtime.calendar.native_cal_f1_rx_ms[1u] || millis()-thermia_ctx.runtime.calendar.native_cal_f1_rx_ms[1u]>300000UL ||
      !thermia_ctx.runtime.calendar.native_cal_f1_rx_ms[2u] || millis()-thermia_ctx.runtime.calendar.native_cal_f1_rx_ms[2u]>300000UL)
    return {"Loading..."};
  const uint32_t rc05_epoch=thermia_ctx.runtime.session.write_arm_ms;
  const uint32_t rc05_a=thermia_ctx.runtime.calendar.native_cal_f1_rx_ms[0u],rc05_b=thermia_ctx.runtime.calendar.native_cal_f1_rx_ms[1u],rc05_c=thermia_ctx.runtime.calendar.native_cal_f1_rx_ms[2u],rc05_d=0u;
  if (!rc05_epoch || !thermia_ctx.runtime.session.write_active || thermia_ctx.runtime.session.write_stage!=40u ||
      thermia_ctx.runtime.session.main01_m6_session_epoch!=rc05_epoch ||
      thermia_ctx.runtime.session.main01_native_accepted_epoch!=rc05_epoch ||
      (thermia_ctx.runtime.session.main01_m6_session_state!=4u && thermia_ctx.runtime.session.main01_m6_session_state!=5u) ||
      !::thermia_clean::initializers::native_stamp_since_floor(rc05_a,thermia_ctx.runtime.session.native_session_order_floor,millis()) || !::thermia_clean::initializers::native_stamp_since_floor(rc05_b,thermia_ctx.runtime.session.native_session_order_floor,millis()) ||
      !::thermia_clean::initializers::native_stamp_since_floor(rc05_c,thermia_ctx.runtime.session.native_session_order_floor,millis()) || (rc05_d && !::thermia_clean::initializers::native_stamp_since_floor(rc05_d,thermia_ctx.runtime.session.native_session_order_floor,millis())))
    return {"Unavailable - calendar source from previous session"};
  // Avoid all string/date formatting unless source receipt or epoch changed.
  static uint32_t previous_epoch=0u,previous_a=0u,previous_b=0u,previous_c=0u,previous_d=0u;
  if (thermia_ctx.c5dq_hw_slot_3->has_state() && thermia_ctx.c5dq_hw_slot_3->state.rfind("Unavailable",0u)!=0u &&
      thermia_ctx.c5dq_hw_slot_3->state.rfind("Loading",0u)!=0u &&
      previous_epoch==rc05_epoch && previous_a==rc05_a &&
      previous_b==rc05_b && previous_c==rc05_c && previous_d==rc05_d)
    return {};
  previous_epoch=rc05_epoch; previous_a=rc05_a; previous_b=rc05_b;
  previous_c=rc05_c; previous_d=rc05_d;
  auto word = [&](int index) -> uint16_t { return thermia_ctx.runtime.calendar.native_cal_f1_words[index]; };
  const unsigned configured = (thermia_ctx.runtime.calendar.native_cal_f1_words[96u] >> 2) & 1u;
  const int o = 0 + 24;
  const unsigned mode=word(o), sm=word(o+1), sh=word(o+2), sd=word(o+3), smo=word(o+4), sy=word(o+5);
  const unsigned em=word(o+6), eh=word(o+7), ed=word(o+8), emo=word(o+9), ey=word(o+10), days=word(o+11);
  return {::thermia_clean::initializers::thermia_inline_calendar_formatter(
    configured,mode,sm,sh,sd,smo,sy,em,eh,ed,emo,ey,days)};
}

// Service-dev085.6 PRIVATE source line 24441: text_sensor / 86 / filters / 0
template <class Bindings, class Arg0>
inline std::optional<std::string> c5dq_hw_slot_4_filters_0(Bindings& bindings, Arg0& x) {
  static Bindings& thermia_ctx = bindings;
  if (x == thermia_ctx.c5dq_hw_slot_4->state) return {};
  return x;
}

// Service-dev085.6 PRIVATE source line 24449: text_sensor / 86
template <class Bindings>
inline std::optional<std::string> c5dq_hw_slot_4_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  if (!thermia_ctx.runtime.calendar.native_cal_f1_rx_ms[0u] || millis()-thermia_ctx.runtime.calendar.native_cal_f1_rx_ms[0u]>300000UL ||
      !thermia_ctx.runtime.calendar.native_cal_f1_rx_ms[1u] || millis()-thermia_ctx.runtime.calendar.native_cal_f1_rx_ms[1u]>300000UL ||
      !thermia_ctx.runtime.calendar.native_cal_f1_rx_ms[2u] || millis()-thermia_ctx.runtime.calendar.native_cal_f1_rx_ms[2u]>300000UL)
    return {"Loading..."};
  const uint32_t rc05_epoch=thermia_ctx.runtime.session.write_arm_ms;
  const uint32_t rc05_a=thermia_ctx.runtime.calendar.native_cal_f1_rx_ms[0u],rc05_b=thermia_ctx.runtime.calendar.native_cal_f1_rx_ms[1u],rc05_c=thermia_ctx.runtime.calendar.native_cal_f1_rx_ms[2u],rc05_d=0u;
  if (!rc05_epoch || !thermia_ctx.runtime.session.write_active || thermia_ctx.runtime.session.write_stage!=40u ||
      thermia_ctx.runtime.session.main01_m6_session_epoch!=rc05_epoch ||
      thermia_ctx.runtime.session.main01_native_accepted_epoch!=rc05_epoch ||
      (thermia_ctx.runtime.session.main01_m6_session_state!=4u && thermia_ctx.runtime.session.main01_m6_session_state!=5u) ||
      !::thermia_clean::initializers::native_stamp_since_floor(rc05_a,thermia_ctx.runtime.session.native_session_order_floor,millis()) || !::thermia_clean::initializers::native_stamp_since_floor(rc05_b,thermia_ctx.runtime.session.native_session_order_floor,millis()) ||
      !::thermia_clean::initializers::native_stamp_since_floor(rc05_c,thermia_ctx.runtime.session.native_session_order_floor,millis()) || (rc05_d && !::thermia_clean::initializers::native_stamp_since_floor(rc05_d,thermia_ctx.runtime.session.native_session_order_floor,millis())))
    return {"Unavailable - calendar source from previous session"};
  // Avoid all string/date formatting unless source receipt or epoch changed.
  static uint32_t previous_epoch=0u,previous_a=0u,previous_b=0u,previous_c=0u,previous_d=0u;
  if (thermia_ctx.c5dq_hw_slot_4->has_state() && thermia_ctx.c5dq_hw_slot_4->state.rfind("Unavailable",0u)!=0u &&
      thermia_ctx.c5dq_hw_slot_4->state.rfind("Loading",0u)!=0u &&
      previous_epoch==rc05_epoch && previous_a==rc05_a &&
      previous_b==rc05_b && previous_c==rc05_c && previous_d==rc05_d)
    return {};
  previous_epoch=rc05_epoch; previous_a=rc05_a; previous_b=rc05_b;
  previous_c=rc05_c; previous_d=rc05_d;
  auto word = [&](int index) -> uint16_t { return thermia_ctx.runtime.calendar.native_cal_f1_words[index]; };
  const unsigned configured = (thermia_ctx.runtime.calendar.native_cal_f1_words[96u] >> 3) & 1u;
  const int o = 0 + 36;
  const unsigned mode=word(o), sm=word(o+1), sh=word(o+2), sd=word(o+3), smo=word(o+4), sy=word(o+5);
  const unsigned em=word(o+6), eh=word(o+7), ed=word(o+8), emo=word(o+9), ey=word(o+10), days=word(o+11);
  return {::thermia_clean::initializers::thermia_inline_calendar_formatter(
    configured,mode,sm,sh,sd,smo,sy,em,eh,ed,emo,ey,days)};
}

// Service-dev085.6 PRIVATE source line 24483: text_sensor / 87 / filters / 0
template <class Bindings, class Arg0>
inline std::optional<std::string> c5dq_hw_slot_5_filters_0(Bindings& bindings, Arg0& x) {
  static Bindings& thermia_ctx = bindings;
  if (x == thermia_ctx.c5dq_hw_slot_5->state) return {};
  return x;
}

// Service-dev085.6 PRIVATE source line 24491: text_sensor / 87
template <class Bindings>
inline std::optional<std::string> c5dq_hw_slot_5_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  if (!thermia_ctx.runtime.calendar.native_cal_f1_rx_ms[0u] || millis()-thermia_ctx.runtime.calendar.native_cal_f1_rx_ms[0u]>300000UL ||
      !thermia_ctx.runtime.calendar.native_cal_f1_rx_ms[1u] || millis()-thermia_ctx.runtime.calendar.native_cal_f1_rx_ms[1u]>300000UL ||
      !thermia_ctx.runtime.calendar.native_cal_f1_rx_ms[2u] || millis()-thermia_ctx.runtime.calendar.native_cal_f1_rx_ms[2u]>300000UL)
    return {"Loading..."};
  const uint32_t rc05_epoch=thermia_ctx.runtime.session.write_arm_ms;
  const uint32_t rc05_a=thermia_ctx.runtime.calendar.native_cal_f1_rx_ms[0u],rc05_b=thermia_ctx.runtime.calendar.native_cal_f1_rx_ms[1u],rc05_c=thermia_ctx.runtime.calendar.native_cal_f1_rx_ms[2u],rc05_d=0u;
  if (!rc05_epoch || !thermia_ctx.runtime.session.write_active || thermia_ctx.runtime.session.write_stage!=40u ||
      thermia_ctx.runtime.session.main01_m6_session_epoch!=rc05_epoch ||
      thermia_ctx.runtime.session.main01_native_accepted_epoch!=rc05_epoch ||
      (thermia_ctx.runtime.session.main01_m6_session_state!=4u && thermia_ctx.runtime.session.main01_m6_session_state!=5u) ||
      !::thermia_clean::initializers::native_stamp_since_floor(rc05_a,thermia_ctx.runtime.session.native_session_order_floor,millis()) || !::thermia_clean::initializers::native_stamp_since_floor(rc05_b,thermia_ctx.runtime.session.native_session_order_floor,millis()) ||
      !::thermia_clean::initializers::native_stamp_since_floor(rc05_c,thermia_ctx.runtime.session.native_session_order_floor,millis()) || (rc05_d && !::thermia_clean::initializers::native_stamp_since_floor(rc05_d,thermia_ctx.runtime.session.native_session_order_floor,millis())))
    return {"Unavailable - calendar source from previous session"};
  // Avoid all string/date formatting unless source receipt or epoch changed.
  static uint32_t previous_epoch=0u,previous_a=0u,previous_b=0u,previous_c=0u,previous_d=0u;
  if (thermia_ctx.c5dq_hw_slot_5->has_state() && thermia_ctx.c5dq_hw_slot_5->state.rfind("Unavailable",0u)!=0u &&
      thermia_ctx.c5dq_hw_slot_5->state.rfind("Loading",0u)!=0u &&
      previous_epoch==rc05_epoch && previous_a==rc05_a &&
      previous_b==rc05_b && previous_c==rc05_c && previous_d==rc05_d)
    return {};
  previous_epoch=rc05_epoch; previous_a=rc05_a; previous_b=rc05_b;
  previous_c=rc05_c; previous_d=rc05_d;
  auto word = [&](int index) -> uint16_t { return thermia_ctx.runtime.calendar.native_cal_f1_words[index]; };
  const unsigned configured = (thermia_ctx.runtime.calendar.native_cal_f1_words[96u] >> 4) & 1u;
  const int o = 0 + 48;
  const unsigned mode=word(o), sm=word(o+1), sh=word(o+2), sd=word(o+3), smo=word(o+4), sy=word(o+5);
  const unsigned em=word(o+6), eh=word(o+7), ed=word(o+8), emo=word(o+9), ey=word(o+10), days=word(o+11);
  return {::thermia_clean::initializers::thermia_inline_calendar_formatter(
    configured,mode,sm,sh,sd,smo,sy,em,eh,ed,emo,ey,days)};
}

// Service-dev085.6 PRIVATE source line 24525: text_sensor / 88 / filters / 0
template <class Bindings, class Arg0>
inline std::optional<std::string> c5dq_hw_slot_6_filters_0(Bindings& bindings, Arg0& x) {
  static Bindings& thermia_ctx = bindings;
  if (x == thermia_ctx.c5dq_hw_slot_6->state) return {};
  return x;
}

// Service-dev085.6 PRIVATE source line 24533: text_sensor / 88
template <class Bindings>
inline std::optional<std::string> c5dq_hw_slot_6_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  if (!thermia_ctx.runtime.calendar.native_cal_f1_rx_ms[0u] || millis()-thermia_ctx.runtime.calendar.native_cal_f1_rx_ms[0u]>300000UL ||
      !thermia_ctx.runtime.calendar.native_cal_f1_rx_ms[1u] || millis()-thermia_ctx.runtime.calendar.native_cal_f1_rx_ms[1u]>300000UL ||
      !thermia_ctx.runtime.calendar.native_cal_f1_rx_ms[2u] || millis()-thermia_ctx.runtime.calendar.native_cal_f1_rx_ms[2u]>300000UL)
    return {"Loading..."};
  const uint32_t rc05_epoch=thermia_ctx.runtime.session.write_arm_ms;
  const uint32_t rc05_a=thermia_ctx.runtime.calendar.native_cal_f1_rx_ms[0u],rc05_b=thermia_ctx.runtime.calendar.native_cal_f1_rx_ms[1u],rc05_c=thermia_ctx.runtime.calendar.native_cal_f1_rx_ms[2u],rc05_d=0u;
  if (!rc05_epoch || !thermia_ctx.runtime.session.write_active || thermia_ctx.runtime.session.write_stage!=40u ||
      thermia_ctx.runtime.session.main01_m6_session_epoch!=rc05_epoch ||
      thermia_ctx.runtime.session.main01_native_accepted_epoch!=rc05_epoch ||
      (thermia_ctx.runtime.session.main01_m6_session_state!=4u && thermia_ctx.runtime.session.main01_m6_session_state!=5u) ||
      !::thermia_clean::initializers::native_stamp_since_floor(rc05_a,thermia_ctx.runtime.session.native_session_order_floor,millis()) || !::thermia_clean::initializers::native_stamp_since_floor(rc05_b,thermia_ctx.runtime.session.native_session_order_floor,millis()) ||
      !::thermia_clean::initializers::native_stamp_since_floor(rc05_c,thermia_ctx.runtime.session.native_session_order_floor,millis()) || (rc05_d && !::thermia_clean::initializers::native_stamp_since_floor(rc05_d,thermia_ctx.runtime.session.native_session_order_floor,millis())))
    return {"Unavailable - calendar source from previous session"};
  // Avoid all string/date formatting unless source receipt or epoch changed.
  static uint32_t previous_epoch=0u,previous_a=0u,previous_b=0u,previous_c=0u,previous_d=0u;
  if (thermia_ctx.c5dq_hw_slot_6->has_state() && thermia_ctx.c5dq_hw_slot_6->state.rfind("Unavailable",0u)!=0u &&
      thermia_ctx.c5dq_hw_slot_6->state.rfind("Loading",0u)!=0u &&
      previous_epoch==rc05_epoch && previous_a==rc05_a &&
      previous_b==rc05_b && previous_c==rc05_c && previous_d==rc05_d)
    return {};
  previous_epoch=rc05_epoch; previous_a=rc05_a; previous_b=rc05_b;
  previous_c=rc05_c; previous_d=rc05_d;
  auto word = [&](int index) -> uint16_t { return thermia_ctx.runtime.calendar.native_cal_f1_words[index]; };
  const unsigned configured = (thermia_ctx.runtime.calendar.native_cal_f1_words[96u] >> 5) & 1u;
  const int o = 0 + 60;
  const unsigned mode=word(o), sm=word(o+1), sh=word(o+2), sd=word(o+3), smo=word(o+4), sy=word(o+5);
  const unsigned em=word(o+6), eh=word(o+7), ed=word(o+8), emo=word(o+9), ey=word(o+10), days=word(o+11);
  return {::thermia_clean::initializers::thermia_inline_calendar_formatter(
    configured,mode,sm,sh,sd,smo,sy,em,eh,ed,emo,ey,days)};
}

// Service-dev085.6 PRIVATE source line 24567: text_sensor / 89 / filters / 0
template <class Bindings, class Arg0>
inline std::optional<std::string> c5dq_hw_slot_7_filters_0(Bindings& bindings, Arg0& x) {
  static Bindings& thermia_ctx = bindings;
  if (x == thermia_ctx.c5dq_hw_slot_7->state) return {};
  return x;
}

// Service-dev085.6 PRIVATE source line 24575: text_sensor / 89
template <class Bindings>
inline std::optional<std::string> c5dq_hw_slot_7_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  if (!thermia_ctx.runtime.calendar.native_cal_f1_rx_ms[0u] || millis()-thermia_ctx.runtime.calendar.native_cal_f1_rx_ms[0u]>300000UL ||
      !thermia_ctx.runtime.calendar.native_cal_f1_rx_ms[1u] || millis()-thermia_ctx.runtime.calendar.native_cal_f1_rx_ms[1u]>300000UL ||
      !thermia_ctx.runtime.calendar.native_cal_f1_rx_ms[2u] || millis()-thermia_ctx.runtime.calendar.native_cal_f1_rx_ms[2u]>300000UL)
    return {"Loading..."};
  const uint32_t rc05_epoch=thermia_ctx.runtime.session.write_arm_ms;
  const uint32_t rc05_a=thermia_ctx.runtime.calendar.native_cal_f1_rx_ms[0u],rc05_b=thermia_ctx.runtime.calendar.native_cal_f1_rx_ms[1u],rc05_c=thermia_ctx.runtime.calendar.native_cal_f1_rx_ms[2u],rc05_d=0u;
  if (!rc05_epoch || !thermia_ctx.runtime.session.write_active || thermia_ctx.runtime.session.write_stage!=40u ||
      thermia_ctx.runtime.session.main01_m6_session_epoch!=rc05_epoch ||
      thermia_ctx.runtime.session.main01_native_accepted_epoch!=rc05_epoch ||
      (thermia_ctx.runtime.session.main01_m6_session_state!=4u && thermia_ctx.runtime.session.main01_m6_session_state!=5u) ||
      !::thermia_clean::initializers::native_stamp_since_floor(rc05_a,thermia_ctx.runtime.session.native_session_order_floor,millis()) || !::thermia_clean::initializers::native_stamp_since_floor(rc05_b,thermia_ctx.runtime.session.native_session_order_floor,millis()) ||
      !::thermia_clean::initializers::native_stamp_since_floor(rc05_c,thermia_ctx.runtime.session.native_session_order_floor,millis()) || (rc05_d && !::thermia_clean::initializers::native_stamp_since_floor(rc05_d,thermia_ctx.runtime.session.native_session_order_floor,millis())))
    return {"Unavailable - calendar source from previous session"};
  // Avoid all string/date formatting unless source receipt or epoch changed.
  static uint32_t previous_epoch=0u,previous_a=0u,previous_b=0u,previous_c=0u,previous_d=0u;
  if (thermia_ctx.c5dq_hw_slot_7->has_state() && thermia_ctx.c5dq_hw_slot_7->state.rfind("Unavailable",0u)!=0u &&
      thermia_ctx.c5dq_hw_slot_7->state.rfind("Loading",0u)!=0u &&
      previous_epoch==rc05_epoch && previous_a==rc05_a &&
      previous_b==rc05_b && previous_c==rc05_c && previous_d==rc05_d)
    return {};
  previous_epoch=rc05_epoch; previous_a=rc05_a; previous_b=rc05_b;
  previous_c=rc05_c; previous_d=rc05_d;
  auto word = [&](int index) -> uint16_t { return thermia_ctx.runtime.calendar.native_cal_f1_words[index]; };
  const unsigned configured = (thermia_ctx.runtime.calendar.native_cal_f1_words[96u] >> 6) & 1u;
  const int o = 0 + 72;
  const unsigned mode=word(o), sm=word(o+1), sh=word(o+2), sd=word(o+3), smo=word(o+4), sy=word(o+5);
  const unsigned em=word(o+6), eh=word(o+7), ed=word(o+8), emo=word(o+9), ey=word(o+10), days=word(o+11);
  return {::thermia_clean::initializers::thermia_inline_calendar_formatter(
    configured,mode,sm,sh,sd,smo,sy,em,eh,ed,emo,ey,days)};
}

// Service-dev085.6 PRIVATE source line 24609: text_sensor / 90 / filters / 0
template <class Bindings, class Arg0>
inline std::optional<std::string> c5dq_hw_slot_8_filters_0(Bindings& bindings, Arg0& x) {
  static Bindings& thermia_ctx = bindings;
  if (x == thermia_ctx.c5dq_hw_slot_8->state) return {};
  return x;
}

// Service-dev085.6 PRIVATE source line 24617: text_sensor / 90
template <class Bindings>
inline std::optional<std::string> c5dq_hw_slot_8_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  if (!thermia_ctx.runtime.calendar.native_cal_f1_rx_ms[0u] || millis()-thermia_ctx.runtime.calendar.native_cal_f1_rx_ms[0u]>300000UL ||
      !thermia_ctx.runtime.calendar.native_cal_f1_rx_ms[1u] || millis()-thermia_ctx.runtime.calendar.native_cal_f1_rx_ms[1u]>300000UL ||
      !thermia_ctx.runtime.calendar.native_cal_f1_rx_ms[2u] || millis()-thermia_ctx.runtime.calendar.native_cal_f1_rx_ms[2u]>300000UL)
    return {"Loading..."};
  const uint32_t rc05_epoch=thermia_ctx.runtime.session.write_arm_ms;
  const uint32_t rc05_a=thermia_ctx.runtime.calendar.native_cal_f1_rx_ms[0u],rc05_b=thermia_ctx.runtime.calendar.native_cal_f1_rx_ms[1u],rc05_c=thermia_ctx.runtime.calendar.native_cal_f1_rx_ms[2u],rc05_d=0u;
  if (!rc05_epoch || !thermia_ctx.runtime.session.write_active || thermia_ctx.runtime.session.write_stage!=40u ||
      thermia_ctx.runtime.session.main01_m6_session_epoch!=rc05_epoch ||
      thermia_ctx.runtime.session.main01_native_accepted_epoch!=rc05_epoch ||
      (thermia_ctx.runtime.session.main01_m6_session_state!=4u && thermia_ctx.runtime.session.main01_m6_session_state!=5u) ||
      !::thermia_clean::initializers::native_stamp_since_floor(rc05_a,thermia_ctx.runtime.session.native_session_order_floor,millis()) || !::thermia_clean::initializers::native_stamp_since_floor(rc05_b,thermia_ctx.runtime.session.native_session_order_floor,millis()) ||
      !::thermia_clean::initializers::native_stamp_since_floor(rc05_c,thermia_ctx.runtime.session.native_session_order_floor,millis()) || (rc05_d && !::thermia_clean::initializers::native_stamp_since_floor(rc05_d,thermia_ctx.runtime.session.native_session_order_floor,millis())))
    return {"Unavailable - calendar source from previous session"};
  // Avoid all string/date formatting unless source receipt or epoch changed.
  static uint32_t previous_epoch=0u,previous_a=0u,previous_b=0u,previous_c=0u,previous_d=0u;
  if (thermia_ctx.c5dq_hw_slot_8->has_state() && thermia_ctx.c5dq_hw_slot_8->state.rfind("Unavailable",0u)!=0u &&
      thermia_ctx.c5dq_hw_slot_8->state.rfind("Loading",0u)!=0u &&
      previous_epoch==rc05_epoch && previous_a==rc05_a &&
      previous_b==rc05_b && previous_c==rc05_c && previous_d==rc05_d)
    return {};
  previous_epoch=rc05_epoch; previous_a=rc05_a; previous_b=rc05_b;
  previous_c=rc05_c; previous_d=rc05_d;
  auto word = [&](int index) -> uint16_t { return thermia_ctx.runtime.calendar.native_cal_f1_words[index]; };
  const unsigned configured = (thermia_ctx.runtime.calendar.native_cal_f1_words[96u] >> 7) & 1u;
  const int o = 0 + 84;
  const unsigned mode=word(o), sm=word(o+1), sh=word(o+2), sd=word(o+3), smo=word(o+4), sy=word(o+5);
  const unsigned em=word(o+6), eh=word(o+7), ed=word(o+8), emo=word(o+9), ey=word(o+10), days=word(o+11);
  return {::thermia_clean::initializers::thermia_inline_calendar_formatter(
    configured,mode,sm,sh,sd,smo,sy,em,eh,ed,emo,ey,days)};
}

// Service-dev085.6 PRIVATE source line 24651: text_sensor / 91 / filters / 0
template <class Bindings, class Arg0>
inline std::optional<std::string> c5dq_evu_summary_filters_0(Bindings& bindings, Arg0& x) {
  static Bindings& thermia_ctx = bindings;
  if (x == thermia_ctx.c5dq_evu_summary->state) return {};
  return x;
}

// Service-dev085.6 PRIVATE source line 24659: text_sensor / 91
template <class Bindings>
inline std::optional<std::string> c5dq_evu_summary_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  const uint32_t now=millis(),epoch=thermia_ctx.runtime.session.write_arm_ms;
  if(!epoch || !thermia_ctx.runtime.session.write_active || thermia_ctx.runtime.session.main01_native_accepted_epoch!=epoch || thermia_ctx.runtime.session.main01_m6_session_state!=5u)return {"Unavailable - native calendar session"};
  const uint32_t ts[12]={thermia_ctx.runtime.calendar.native_cal_f1_rx_ms[0],thermia_ctx.runtime.calendar.native_cal_f1_rx_ms[1],thermia_ctx.runtime.calendar.native_cal_f1_rx_ms[2],thermia_ctx.runtime.alarms_and_optional.c5do_evu1_rx_ms,thermia_ctx.runtime.alarms_and_optional.c5do_evu2_rx_ms,thermia_ctx.runtime.alarms_and_optional.c5do_evu3_rx_ms,thermia_ctx.runtime.alarms_and_optional.c5do_silent1_rx_ms,thermia_ctx.runtime.alarms_and_optional.c5do_silent2_rx_ms,thermia_ctx.runtime.alarms_and_optional.c5do_silent3_rx_ms,thermia_ctx.runtime.alarms_and_optional.c5do_reduct1_rx_ms,thermia_ctx.runtime.alarms_and_optional.c5do_reduct2_rx_ms,thermia_ctx.runtime.alarms_and_optional.c5do_reduct3_rx_ms};
  const unsigned base=98u*1u;
  for(unsigned q=base/33u;q<=(base+97u)/33u;q++)if(!::thermia_clean::initializers::native_stamp_since_floor(ts[q],thermia_ctx.runtime.session.native_session_order_floor,now) || uint32_t(now-ts[q])>300000u)return {"Loading..."};
  const auto raw=[&](unsigned ix)->uint16_t {
    const unsigned q=ix/33u,w=ix%33u;
    switch(q){case 0:case 1:case 2:return thermia_ctx.runtime.calendar.native_cal_f1_words[ix];case 3:return thermia_ctx.runtime.alarms_and_optional.c5do_evu1_words[w];case 4:return thermia_ctx.runtime.alarms_and_optional.c5do_evu2_words[w];case 5:return thermia_ctx.runtime.alarms_and_optional.c5do_evu3_words[w];case 6:return thermia_ctx.runtime.alarms_and_optional.c5do_silent1_words[w];case 7:return thermia_ctx.runtime.alarms_and_optional.c5do_silent2_words[w];case 8:return thermia_ctx.runtime.alarms_and_optional.c5do_silent3_words[w];case 9:return thermia_ctx.runtime.alarms_and_optional.c5do_reduct1_words[w];case 10:return thermia_ctx.runtime.alarms_and_optional.c5do_reduct2_words[w];case 11:return thermia_ctx.runtime.alarms_and_optional.c5do_reduct3_words[w];}return 0xFFFFu;
  };
  const unsigned programmed=raw(base+96u),active=raw(base+97u);
  if(programmed>255u || active>255u)return {"Invalid controller calendar metadata"};
  static constexpr uint16_t empty[12]={0,0,0,31,12,0,0,0,31,12,0,0};
  unsigned used=0u,reserved=0u;
  for(unsigned k=0;k<8u;k++){
    if(!(programmed&(1u<<k)))continue;
    bool blank=true;for(unsigned w=0;w<12u;w++)if(raw(base+12u*k+w)!=empty[w])blank=false;
    if(blank)reserved|=1u<<k;else used|=1u<<k;
  }
  auto slots=[](unsigned bits)->std::string{std::string v;for(unsigned k=0;k<8u;k++)if(bits&(1u<<k)){if(!v.empty())v+=", ";v+=std::to_string(k+1u);}return v.empty()?"none":v;};
  char buf[190];snprintf(buf,sizeof(buf),"programmed=%u/8 (%s); reserved empty=%u (%s); active=0x%02X (%s)",unsigned(__builtin_popcount(used)),slots(used).c_str(),unsigned(__builtin_popcount(reserved)),slots(reserved).c_str(),active,slots(active).c_str());
  return {std::string(buf)};
}

// Service-dev085.6 PRIVATE source line 24685: text_sensor / 92 / filters / 0
template <class Bindings, class Arg0>
inline std::optional<std::string> c5dq_silent_summary_filters_0(Bindings& bindings, Arg0& x) {
  static Bindings& thermia_ctx = bindings;
  if (x == thermia_ctx.c5dq_silent_summary->state) return {};
  return x;
}

// Service-dev085.6 PRIVATE source line 24693: text_sensor / 92
template <class Bindings>
inline std::optional<std::string> c5dq_silent_summary_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  const uint32_t now=millis(),epoch=thermia_ctx.runtime.session.write_arm_ms;
  if(!epoch || !thermia_ctx.runtime.session.write_active || thermia_ctx.runtime.session.main01_native_accepted_epoch!=epoch || thermia_ctx.runtime.session.main01_m6_session_state!=5u)return {"Unavailable - native calendar session"};
  const uint32_t ts[12]={thermia_ctx.runtime.calendar.native_cal_f1_rx_ms[0],thermia_ctx.runtime.calendar.native_cal_f1_rx_ms[1],thermia_ctx.runtime.calendar.native_cal_f1_rx_ms[2],thermia_ctx.runtime.alarms_and_optional.c5do_evu1_rx_ms,thermia_ctx.runtime.alarms_and_optional.c5do_evu2_rx_ms,thermia_ctx.runtime.alarms_and_optional.c5do_evu3_rx_ms,thermia_ctx.runtime.alarms_and_optional.c5do_silent1_rx_ms,thermia_ctx.runtime.alarms_and_optional.c5do_silent2_rx_ms,thermia_ctx.runtime.alarms_and_optional.c5do_silent3_rx_ms,thermia_ctx.runtime.alarms_and_optional.c5do_reduct1_rx_ms,thermia_ctx.runtime.alarms_and_optional.c5do_reduct2_rx_ms,thermia_ctx.runtime.alarms_and_optional.c5do_reduct3_rx_ms};
  const unsigned base=98u*2u;
  for(unsigned q=base/33u;q<=(base+97u)/33u;q++)if(!::thermia_clean::initializers::native_stamp_since_floor(ts[q],thermia_ctx.runtime.session.native_session_order_floor,now) || uint32_t(now-ts[q])>300000u)return {"Loading..."};
  const auto raw=[&](unsigned ix)->uint16_t {
    const unsigned q=ix/33u,w=ix%33u;
    switch(q){case 0:case 1:case 2:return thermia_ctx.runtime.calendar.native_cal_f1_words[ix];case 3:return thermia_ctx.runtime.alarms_and_optional.c5do_evu1_words[w];case 4:return thermia_ctx.runtime.alarms_and_optional.c5do_evu2_words[w];case 5:return thermia_ctx.runtime.alarms_and_optional.c5do_evu3_words[w];case 6:return thermia_ctx.runtime.alarms_and_optional.c5do_silent1_words[w];case 7:return thermia_ctx.runtime.alarms_and_optional.c5do_silent2_words[w];case 8:return thermia_ctx.runtime.alarms_and_optional.c5do_silent3_words[w];case 9:return thermia_ctx.runtime.alarms_and_optional.c5do_reduct1_words[w];case 10:return thermia_ctx.runtime.alarms_and_optional.c5do_reduct2_words[w];case 11:return thermia_ctx.runtime.alarms_and_optional.c5do_reduct3_words[w];}return 0xFFFFu;
  };
  const unsigned programmed=raw(base+96u),active=raw(base+97u);
  if(programmed>255u || active>255u)return {"Invalid controller calendar metadata"};
  static constexpr uint16_t empty[12]={0,0,0,31,12,0,0,0,31,12,0,0};
  unsigned used=0u,reserved=0u;
  for(unsigned k=0;k<8u;k++){
    if(!(programmed&(1u<<k)))continue;
    bool blank=true;for(unsigned w=0;w<12u;w++)if(raw(base+12u*k+w)!=empty[w])blank=false;
    if(blank)reserved|=1u<<k;else used|=1u<<k;
  }
  auto slots=[](unsigned bits)->std::string{std::string v;for(unsigned k=0;k<8u;k++)if(bits&(1u<<k)){if(!v.empty())v+=", ";v+=std::to_string(k+1u);}return v.empty()?"none":v;};
  char buf[190];snprintf(buf,sizeof(buf),"programmed=%u/8 (%s); reserved empty=%u (%s); active=0x%02X (%s)",unsigned(__builtin_popcount(used)),slots(used).c_str(),unsigned(__builtin_popcount(reserved)),slots(reserved).c_str(),active,slots(active).c_str());
  return {std::string(buf)};
}

// Service-dev085.6 PRIVATE source line 24719: text_sensor / 93 / filters / 0
template <class Bindings, class Arg0>
inline std::optional<std::string> c5dq_reduct_summary_filters_0(Bindings& bindings, Arg0& x) {
  static Bindings& thermia_ctx = bindings;
  if (x == thermia_ctx.c5dq_reduct_summary->state) return {};
  return x;
}

// Service-dev085.6 PRIVATE source line 24727: text_sensor / 93
template <class Bindings>
inline std::optional<std::string> c5dq_reduct_summary_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  const uint32_t now=millis(),epoch=thermia_ctx.runtime.session.write_arm_ms;
  if(!epoch || !thermia_ctx.runtime.session.write_active || thermia_ctx.runtime.session.main01_native_accepted_epoch!=epoch || thermia_ctx.runtime.session.main01_m6_session_state!=5u)return {"Unavailable - native calendar session"};
  const uint32_t ts[12]={thermia_ctx.runtime.calendar.native_cal_f1_rx_ms[0],thermia_ctx.runtime.calendar.native_cal_f1_rx_ms[1],thermia_ctx.runtime.calendar.native_cal_f1_rx_ms[2],thermia_ctx.runtime.alarms_and_optional.c5do_evu1_rx_ms,thermia_ctx.runtime.alarms_and_optional.c5do_evu2_rx_ms,thermia_ctx.runtime.alarms_and_optional.c5do_evu3_rx_ms,thermia_ctx.runtime.alarms_and_optional.c5do_silent1_rx_ms,thermia_ctx.runtime.alarms_and_optional.c5do_silent2_rx_ms,thermia_ctx.runtime.alarms_and_optional.c5do_silent3_rx_ms,thermia_ctx.runtime.alarms_and_optional.c5do_reduct1_rx_ms,thermia_ctx.runtime.alarms_and_optional.c5do_reduct2_rx_ms,thermia_ctx.runtime.alarms_and_optional.c5do_reduct3_rx_ms};
  const unsigned base=98u*3u;
  for(unsigned q=base/33u;q<=(base+97u)/33u;q++)if(!::thermia_clean::initializers::native_stamp_since_floor(ts[q],thermia_ctx.runtime.session.native_session_order_floor,now) || uint32_t(now-ts[q])>300000u)return {"Loading..."};
  const auto raw=[&](unsigned ix)->uint16_t {
    const unsigned q=ix/33u,w=ix%33u;
    switch(q){case 0:case 1:case 2:return thermia_ctx.runtime.calendar.native_cal_f1_words[ix];case 3:return thermia_ctx.runtime.alarms_and_optional.c5do_evu1_words[w];case 4:return thermia_ctx.runtime.alarms_and_optional.c5do_evu2_words[w];case 5:return thermia_ctx.runtime.alarms_and_optional.c5do_evu3_words[w];case 6:return thermia_ctx.runtime.alarms_and_optional.c5do_silent1_words[w];case 7:return thermia_ctx.runtime.alarms_and_optional.c5do_silent2_words[w];case 8:return thermia_ctx.runtime.alarms_and_optional.c5do_silent3_words[w];case 9:return thermia_ctx.runtime.alarms_and_optional.c5do_reduct1_words[w];case 10:return thermia_ctx.runtime.alarms_and_optional.c5do_reduct2_words[w];case 11:return thermia_ctx.runtime.alarms_and_optional.c5do_reduct3_words[w];}return 0xFFFFu;
  };
  const unsigned programmed=raw(base+96u),active=raw(base+97u);
  if(programmed>255u || active>255u)return {"Invalid controller calendar metadata"};
  static constexpr uint16_t empty[12]={0,0,0,31,12,0,0,0,31,12,0,0};
  unsigned used=0u,reserved=0u;
  for(unsigned k=0;k<8u;k++){
    if(!(programmed&(1u<<k)))continue;
    bool blank=true;for(unsigned w=0;w<12u;w++)if(raw(base+12u*k+w)!=empty[w])blank=false;
    if(blank)reserved|=1u<<k;else used|=1u<<k;
  }
  auto slots=[](unsigned bits)->std::string{std::string v;for(unsigned k=0;k<8u;k++)if(bits&(1u<<k)){if(!v.empty())v+=", ";v+=std::to_string(k+1u);}return v.empty()?"none":v;};
  char buf[190];snprintf(buf,sizeof(buf),"programmed=%u/8 (%s); reserved empty=%u (%s); active=0x%02X (%s)",unsigned(__builtin_popcount(used)),slots(used).c_str(),unsigned(__builtin_popcount(reserved)),slots(reserved).c_str(),active,slots(active).c_str());
  return {std::string(buf)};
}

// Service-dev085.6 PRIVATE source line 24753: text_sensor / 94 / filters / 0
template <class Bindings, class Arg0>
inline std::optional<std::string> c8_evu_slot_1_filters_0(Bindings& bindings, Arg0& x) {
  static Bindings& thermia_ctx = bindings;
  if (x == thermia_ctx.c8_evu_slot_1->state) return {};
  return x;
}

// Service-dev085.6 PRIVATE source line 24760: text_sensor / 94
template <class Bindings>
inline std::optional<std::string> c8_evu_slot_1_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  if (!thermia_ctx.runtime.alarms_and_optional.c5do_evu1_rx_ms || millis()-thermia_ctx.runtime.alarms_and_optional.c5do_evu1_rx_ms>300000UL ||
      !thermia_ctx.runtime.alarms_and_optional.c5do_evu2_rx_ms || millis()-thermia_ctx.runtime.alarms_and_optional.c5do_evu2_rx_ms>300000UL ||
      !thermia_ctx.runtime.alarms_and_optional.c5do_evu3_rx_ms || millis()-thermia_ctx.runtime.alarms_and_optional.c5do_evu3_rx_ms>300000UL ||
      !thermia_ctx.runtime.calendar.native_cal_f1_rx_ms[2u] || millis()-thermia_ctx.runtime.calendar.native_cal_f1_rx_ms[2u]>300000UL)
    return {"Loading..."};
  const uint32_t rc05_epoch=thermia_ctx.runtime.session.write_arm_ms;
  const uint32_t rc05_a=thermia_ctx.runtime.alarms_and_optional.c5do_evu1_rx_ms,rc05_b=thermia_ctx.runtime.alarms_and_optional.c5do_evu2_rx_ms,rc05_c=thermia_ctx.runtime.alarms_and_optional.c5do_evu3_rx_ms,rc05_d=thermia_ctx.runtime.calendar.native_cal_f1_rx_ms[2u];
  if (!rc05_epoch || !thermia_ctx.runtime.session.write_active || thermia_ctx.runtime.session.write_stage!=40u ||
      thermia_ctx.runtime.session.main01_m6_session_epoch!=rc05_epoch ||
      thermia_ctx.runtime.session.main01_native_accepted_epoch!=rc05_epoch ||
      (thermia_ctx.runtime.session.main01_m6_session_state!=4u && thermia_ctx.runtime.session.main01_m6_session_state!=5u) ||
      !::thermia_clean::initializers::native_stamp_since_floor(rc05_a,thermia_ctx.runtime.session.native_session_order_floor,millis()) || !::thermia_clean::initializers::native_stamp_since_floor(rc05_b,thermia_ctx.runtime.session.native_session_order_floor,millis()) ||
      !::thermia_clean::initializers::native_stamp_since_floor(rc05_c,thermia_ctx.runtime.session.native_session_order_floor,millis()) || (rc05_d && !::thermia_clean::initializers::native_stamp_since_floor(rc05_d,thermia_ctx.runtime.session.native_session_order_floor,millis())))
    return {"Unavailable - calendar source from previous session"};
  // Avoid all string/date formatting unless source receipt or epoch changed.
  static uint32_t previous_epoch=0u,previous_a=0u,previous_b=0u,previous_c=0u,previous_d=0u;
  if (thermia_ctx.c8_evu_slot_1->has_state() && thermia_ctx.c8_evu_slot_1->state.rfind("Unavailable",0u)!=0u &&
      thermia_ctx.c8_evu_slot_1->state.rfind("Loading",0u)!=0u &&
      previous_epoch==rc05_epoch && previous_a==rc05_a &&
      previous_b==rc05_b && previous_c==rc05_c && previous_d==rc05_d)
    return {};
  previous_epoch=rc05_epoch; previous_a=rc05_a; previous_b=rc05_b;
  previous_c=rc05_c; previous_d=rc05_d;
  auto word = [&](int index) -> uint16_t {
    if (index < 0) return thermia_ctx.runtime.calendar.native_cal_f1_words[99 + index];
    if (index < 33) return thermia_ctx.runtime.alarms_and_optional.c5do_evu1_words[index];
    if (index < 66) return thermia_ctx.runtime.alarms_and_optional.c5do_evu2_words[index - 33];
    return thermia_ctx.runtime.alarms_and_optional.c5do_evu3_words[index - 66];
  };
  const unsigned configured = (thermia_ctx.runtime.alarms_and_optional.c5do_evu3_words[29] >> 0) & 1u;
  const int o = -1 + 0;
  const unsigned mode=word(o), sm=word(o+1), sh=word(o+2), sd=word(o+3), smo=word(o+4), sy=word(o+5);
  const unsigned em=word(o+6), eh=word(o+7), ed=word(o+8), emo=word(o+9), ey=word(o+10), days=word(o+11);
  return {::thermia_clean::initializers::thermia_inline_calendar_formatter(
    configured,mode,sm,sh,sd,smo,sy,em,eh,ed,emo,ey,days)};
}

// Service-dev085.6 PRIVATE source line 24800: text_sensor / 95 / filters / 0
template <class Bindings, class Arg0>
inline std::optional<std::string> c8_evu_slot_2_filters_0(Bindings& bindings, Arg0& x) {
  static Bindings& thermia_ctx = bindings;
  if (x == thermia_ctx.c8_evu_slot_2->state) return {};
  return x;
}

// Service-dev085.6 PRIVATE source line 24807: text_sensor / 95
template <class Bindings>
inline std::optional<std::string> c8_evu_slot_2_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  if (!thermia_ctx.runtime.alarms_and_optional.c5do_evu1_rx_ms || millis()-thermia_ctx.runtime.alarms_and_optional.c5do_evu1_rx_ms>300000UL ||
      !thermia_ctx.runtime.alarms_and_optional.c5do_evu2_rx_ms || millis()-thermia_ctx.runtime.alarms_and_optional.c5do_evu2_rx_ms>300000UL ||
      !thermia_ctx.runtime.alarms_and_optional.c5do_evu3_rx_ms || millis()-thermia_ctx.runtime.alarms_and_optional.c5do_evu3_rx_ms>300000UL)
    return {"Loading..."};
  const uint32_t rc05_epoch=thermia_ctx.runtime.session.write_arm_ms;
  const uint32_t rc05_a=thermia_ctx.runtime.alarms_and_optional.c5do_evu1_rx_ms,rc05_b=thermia_ctx.runtime.alarms_and_optional.c5do_evu2_rx_ms,rc05_c=thermia_ctx.runtime.alarms_and_optional.c5do_evu3_rx_ms,rc05_d=0u;
  if (!rc05_epoch || !thermia_ctx.runtime.session.write_active || thermia_ctx.runtime.session.write_stage!=40u ||
      thermia_ctx.runtime.session.main01_m6_session_epoch!=rc05_epoch ||
      thermia_ctx.runtime.session.main01_native_accepted_epoch!=rc05_epoch ||
      (thermia_ctx.runtime.session.main01_m6_session_state!=4u && thermia_ctx.runtime.session.main01_m6_session_state!=5u) ||
      !::thermia_clean::initializers::native_stamp_since_floor(rc05_a,thermia_ctx.runtime.session.native_session_order_floor,millis()) || !::thermia_clean::initializers::native_stamp_since_floor(rc05_b,thermia_ctx.runtime.session.native_session_order_floor,millis()) ||
      !::thermia_clean::initializers::native_stamp_since_floor(rc05_c,thermia_ctx.runtime.session.native_session_order_floor,millis()) || (rc05_d && !::thermia_clean::initializers::native_stamp_since_floor(rc05_d,thermia_ctx.runtime.session.native_session_order_floor,millis())))
    return {"Unavailable - calendar source from previous session"};
  // Avoid all string/date formatting unless source receipt or epoch changed.
  static uint32_t previous_epoch=0u,previous_a=0u,previous_b=0u,previous_c=0u,previous_d=0u;
  if (thermia_ctx.c8_evu_slot_2->has_state() && thermia_ctx.c8_evu_slot_2->state.rfind("Unavailable",0u)!=0u &&
      thermia_ctx.c8_evu_slot_2->state.rfind("Loading",0u)!=0u &&
      previous_epoch==rc05_epoch && previous_a==rc05_a &&
      previous_b==rc05_b && previous_c==rc05_c && previous_d==rc05_d)
    return {};
  previous_epoch=rc05_epoch; previous_a=rc05_a; previous_b=rc05_b;
  previous_c=rc05_c; previous_d=rc05_d;
  auto word = [&](int index) -> uint16_t {
    if (index < 0) return thermia_ctx.runtime.calendar.native_cal_f1_words[99 + index];
    if (index < 33) return thermia_ctx.runtime.alarms_and_optional.c5do_evu1_words[index];
    if (index < 66) return thermia_ctx.runtime.alarms_and_optional.c5do_evu2_words[index - 33];
    return thermia_ctx.runtime.alarms_and_optional.c5do_evu3_words[index - 66];
  };
  const unsigned configured = (thermia_ctx.runtime.alarms_and_optional.c5do_evu3_words[29] >> 1) & 1u;
  const int o = -1 + 12;
  const unsigned mode=word(o), sm=word(o+1), sh=word(o+2), sd=word(o+3), smo=word(o+4), sy=word(o+5);
  const unsigned em=word(o+6), eh=word(o+7), ed=word(o+8), emo=word(o+9), ey=word(o+10), days=word(o+11);
  return {::thermia_clean::initializers::thermia_inline_calendar_formatter(
    configured,mode,sm,sh,sd,smo,sy,em,eh,ed,emo,ey,days)};
}

// Service-dev085.6 PRIVATE source line 24846: text_sensor / 96 / filters / 0
template <class Bindings, class Arg0>
inline std::optional<std::string> c8_evu_slot_3_filters_0(Bindings& bindings, Arg0& x) {
  static Bindings& thermia_ctx = bindings;
  if (x == thermia_ctx.c8_evu_slot_3->state) return {};
  return x;
}

// Service-dev085.6 PRIVATE source line 24853: text_sensor / 96
template <class Bindings>
inline std::optional<std::string> c8_evu_slot_3_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  if (!thermia_ctx.runtime.alarms_and_optional.c5do_evu1_rx_ms || millis()-thermia_ctx.runtime.alarms_and_optional.c5do_evu1_rx_ms>300000UL ||
      !thermia_ctx.runtime.alarms_and_optional.c5do_evu2_rx_ms || millis()-thermia_ctx.runtime.alarms_and_optional.c5do_evu2_rx_ms>300000UL ||
      !thermia_ctx.runtime.alarms_and_optional.c5do_evu3_rx_ms || millis()-thermia_ctx.runtime.alarms_and_optional.c5do_evu3_rx_ms>300000UL)
    return {"Loading..."};
  const uint32_t rc05_epoch=thermia_ctx.runtime.session.write_arm_ms;
  const uint32_t rc05_a=thermia_ctx.runtime.alarms_and_optional.c5do_evu1_rx_ms,rc05_b=thermia_ctx.runtime.alarms_and_optional.c5do_evu2_rx_ms,rc05_c=thermia_ctx.runtime.alarms_and_optional.c5do_evu3_rx_ms,rc05_d=0u;
  if (!rc05_epoch || !thermia_ctx.runtime.session.write_active || thermia_ctx.runtime.session.write_stage!=40u ||
      thermia_ctx.runtime.session.main01_m6_session_epoch!=rc05_epoch ||
      thermia_ctx.runtime.session.main01_native_accepted_epoch!=rc05_epoch ||
      (thermia_ctx.runtime.session.main01_m6_session_state!=4u && thermia_ctx.runtime.session.main01_m6_session_state!=5u) ||
      !::thermia_clean::initializers::native_stamp_since_floor(rc05_a,thermia_ctx.runtime.session.native_session_order_floor,millis()) || !::thermia_clean::initializers::native_stamp_since_floor(rc05_b,thermia_ctx.runtime.session.native_session_order_floor,millis()) ||
      !::thermia_clean::initializers::native_stamp_since_floor(rc05_c,thermia_ctx.runtime.session.native_session_order_floor,millis()) || (rc05_d && !::thermia_clean::initializers::native_stamp_since_floor(rc05_d,thermia_ctx.runtime.session.native_session_order_floor,millis())))
    return {"Unavailable - calendar source from previous session"};
  // Avoid all string/date formatting unless source receipt or epoch changed.
  static uint32_t previous_epoch=0u,previous_a=0u,previous_b=0u,previous_c=0u,previous_d=0u;
  if (thermia_ctx.c8_evu_slot_3->has_state() && thermia_ctx.c8_evu_slot_3->state.rfind("Unavailable",0u)!=0u &&
      thermia_ctx.c8_evu_slot_3->state.rfind("Loading",0u)!=0u &&
      previous_epoch==rc05_epoch && previous_a==rc05_a &&
      previous_b==rc05_b && previous_c==rc05_c && previous_d==rc05_d)
    return {};
  previous_epoch=rc05_epoch; previous_a=rc05_a; previous_b=rc05_b;
  previous_c=rc05_c; previous_d=rc05_d;
  auto word = [&](int index) -> uint16_t {
    if (index < 0) return thermia_ctx.runtime.calendar.native_cal_f1_words[99 + index];
    if (index < 33) return thermia_ctx.runtime.alarms_and_optional.c5do_evu1_words[index];
    if (index < 66) return thermia_ctx.runtime.alarms_and_optional.c5do_evu2_words[index - 33];
    return thermia_ctx.runtime.alarms_and_optional.c5do_evu3_words[index - 66];
  };
  const unsigned configured = (thermia_ctx.runtime.alarms_and_optional.c5do_evu3_words[29] >> 2) & 1u;
  const int o = -1 + 24;
  const unsigned mode=word(o), sm=word(o+1), sh=word(o+2), sd=word(o+3), smo=word(o+4), sy=word(o+5);
  const unsigned em=word(o+6), eh=word(o+7), ed=word(o+8), emo=word(o+9), ey=word(o+10), days=word(o+11);
  return {::thermia_clean::initializers::thermia_inline_calendar_formatter(
    configured,mode,sm,sh,sd,smo,sy,em,eh,ed,emo,ey,days)};
}

// Service-dev085.6 PRIVATE source line 24892: text_sensor / 97 / filters / 0
template <class Bindings, class Arg0>
inline std::optional<std::string> c8_evu_slot_4_filters_0(Bindings& bindings, Arg0& x) {
  static Bindings& thermia_ctx = bindings;
  if (x == thermia_ctx.c8_evu_slot_4->state) return {};
  return x;
}

// Service-dev085.6 PRIVATE source line 24899: text_sensor / 97
template <class Bindings>
inline std::optional<std::string> c8_evu_slot_4_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  if (!thermia_ctx.runtime.alarms_and_optional.c5do_evu1_rx_ms || millis()-thermia_ctx.runtime.alarms_and_optional.c5do_evu1_rx_ms>300000UL ||
      !thermia_ctx.runtime.alarms_and_optional.c5do_evu2_rx_ms || millis()-thermia_ctx.runtime.alarms_and_optional.c5do_evu2_rx_ms>300000UL ||
      !thermia_ctx.runtime.alarms_and_optional.c5do_evu3_rx_ms || millis()-thermia_ctx.runtime.alarms_and_optional.c5do_evu3_rx_ms>300000UL)
    return {"Loading..."};
  const uint32_t rc05_epoch=thermia_ctx.runtime.session.write_arm_ms;
  const uint32_t rc05_a=thermia_ctx.runtime.alarms_and_optional.c5do_evu1_rx_ms,rc05_b=thermia_ctx.runtime.alarms_and_optional.c5do_evu2_rx_ms,rc05_c=thermia_ctx.runtime.alarms_and_optional.c5do_evu3_rx_ms,rc05_d=0u;
  if (!rc05_epoch || !thermia_ctx.runtime.session.write_active || thermia_ctx.runtime.session.write_stage!=40u ||
      thermia_ctx.runtime.session.main01_m6_session_epoch!=rc05_epoch ||
      thermia_ctx.runtime.session.main01_native_accepted_epoch!=rc05_epoch ||
      (thermia_ctx.runtime.session.main01_m6_session_state!=4u && thermia_ctx.runtime.session.main01_m6_session_state!=5u) ||
      !::thermia_clean::initializers::native_stamp_since_floor(rc05_a,thermia_ctx.runtime.session.native_session_order_floor,millis()) || !::thermia_clean::initializers::native_stamp_since_floor(rc05_b,thermia_ctx.runtime.session.native_session_order_floor,millis()) ||
      !::thermia_clean::initializers::native_stamp_since_floor(rc05_c,thermia_ctx.runtime.session.native_session_order_floor,millis()) || (rc05_d && !::thermia_clean::initializers::native_stamp_since_floor(rc05_d,thermia_ctx.runtime.session.native_session_order_floor,millis())))
    return {"Unavailable - calendar source from previous session"};
  // Avoid all string/date formatting unless source receipt or epoch changed.
  static uint32_t previous_epoch=0u,previous_a=0u,previous_b=0u,previous_c=0u,previous_d=0u;
  if (thermia_ctx.c8_evu_slot_4->has_state() && thermia_ctx.c8_evu_slot_4->state.rfind("Unavailable",0u)!=0u &&
      thermia_ctx.c8_evu_slot_4->state.rfind("Loading",0u)!=0u &&
      previous_epoch==rc05_epoch && previous_a==rc05_a &&
      previous_b==rc05_b && previous_c==rc05_c && previous_d==rc05_d)
    return {};
  previous_epoch=rc05_epoch; previous_a=rc05_a; previous_b=rc05_b;
  previous_c=rc05_c; previous_d=rc05_d;
  auto word = [&](int index) -> uint16_t {
    if (index < 0) return thermia_ctx.runtime.calendar.native_cal_f1_words[99 + index];
    if (index < 33) return thermia_ctx.runtime.alarms_and_optional.c5do_evu1_words[index];
    if (index < 66) return thermia_ctx.runtime.alarms_and_optional.c5do_evu2_words[index - 33];
    return thermia_ctx.runtime.alarms_and_optional.c5do_evu3_words[index - 66];
  };
  const unsigned configured = (thermia_ctx.runtime.alarms_and_optional.c5do_evu3_words[29] >> 3) & 1u;
  const int o = -1 + 36;
  const unsigned mode=word(o), sm=word(o+1), sh=word(o+2), sd=word(o+3), smo=word(o+4), sy=word(o+5);
  const unsigned em=word(o+6), eh=word(o+7), ed=word(o+8), emo=word(o+9), ey=word(o+10), days=word(o+11);
  return {::thermia_clean::initializers::thermia_inline_calendar_formatter(
    configured,mode,sm,sh,sd,smo,sy,em,eh,ed,emo,ey,days)};
}

// Service-dev085.6 PRIVATE source line 24938: text_sensor / 98 / filters / 0
template <class Bindings, class Arg0>
inline std::optional<std::string> c8_evu_slot_5_filters_0(Bindings& bindings, Arg0& x) {
  static Bindings& thermia_ctx = bindings;
  if (x == thermia_ctx.c8_evu_slot_5->state) return {};
  return x;
}

// Service-dev085.6 PRIVATE source line 24945: text_sensor / 98
template <class Bindings>
inline std::optional<std::string> c8_evu_slot_5_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  if (!thermia_ctx.runtime.alarms_and_optional.c5do_evu1_rx_ms || millis()-thermia_ctx.runtime.alarms_and_optional.c5do_evu1_rx_ms>300000UL ||
      !thermia_ctx.runtime.alarms_and_optional.c5do_evu2_rx_ms || millis()-thermia_ctx.runtime.alarms_and_optional.c5do_evu2_rx_ms>300000UL ||
      !thermia_ctx.runtime.alarms_and_optional.c5do_evu3_rx_ms || millis()-thermia_ctx.runtime.alarms_and_optional.c5do_evu3_rx_ms>300000UL)
    return {"Loading..."};
  const uint32_t rc05_epoch=thermia_ctx.runtime.session.write_arm_ms;
  const uint32_t rc05_a=thermia_ctx.runtime.alarms_and_optional.c5do_evu1_rx_ms,rc05_b=thermia_ctx.runtime.alarms_and_optional.c5do_evu2_rx_ms,rc05_c=thermia_ctx.runtime.alarms_and_optional.c5do_evu3_rx_ms,rc05_d=0u;
  if (!rc05_epoch || !thermia_ctx.runtime.session.write_active || thermia_ctx.runtime.session.write_stage!=40u ||
      thermia_ctx.runtime.session.main01_m6_session_epoch!=rc05_epoch ||
      thermia_ctx.runtime.session.main01_native_accepted_epoch!=rc05_epoch ||
      (thermia_ctx.runtime.session.main01_m6_session_state!=4u && thermia_ctx.runtime.session.main01_m6_session_state!=5u) ||
      !::thermia_clean::initializers::native_stamp_since_floor(rc05_a,thermia_ctx.runtime.session.native_session_order_floor,millis()) || !::thermia_clean::initializers::native_stamp_since_floor(rc05_b,thermia_ctx.runtime.session.native_session_order_floor,millis()) ||
      !::thermia_clean::initializers::native_stamp_since_floor(rc05_c,thermia_ctx.runtime.session.native_session_order_floor,millis()) || (rc05_d && !::thermia_clean::initializers::native_stamp_since_floor(rc05_d,thermia_ctx.runtime.session.native_session_order_floor,millis())))
    return {"Unavailable - calendar source from previous session"};
  // Avoid all string/date formatting unless source receipt or epoch changed.
  static uint32_t previous_epoch=0u,previous_a=0u,previous_b=0u,previous_c=0u,previous_d=0u;
  if (thermia_ctx.c8_evu_slot_5->has_state() && thermia_ctx.c8_evu_slot_5->state.rfind("Unavailable",0u)!=0u &&
      thermia_ctx.c8_evu_slot_5->state.rfind("Loading",0u)!=0u &&
      previous_epoch==rc05_epoch && previous_a==rc05_a &&
      previous_b==rc05_b && previous_c==rc05_c && previous_d==rc05_d)
    return {};
  previous_epoch=rc05_epoch; previous_a=rc05_a; previous_b=rc05_b;
  previous_c=rc05_c; previous_d=rc05_d;
  auto word = [&](int index) -> uint16_t {
    if (index < 0) return thermia_ctx.runtime.calendar.native_cal_f1_words[99 + index];
    if (index < 33) return thermia_ctx.runtime.alarms_and_optional.c5do_evu1_words[index];
    if (index < 66) return thermia_ctx.runtime.alarms_and_optional.c5do_evu2_words[index - 33];
    return thermia_ctx.runtime.alarms_and_optional.c5do_evu3_words[index - 66];
  };
  const unsigned configured = (thermia_ctx.runtime.alarms_and_optional.c5do_evu3_words[29] >> 4) & 1u;
  const int o = -1 + 48;
  const unsigned mode=word(o), sm=word(o+1), sh=word(o+2), sd=word(o+3), smo=word(o+4), sy=word(o+5);
  const unsigned em=word(o+6), eh=word(o+7), ed=word(o+8), emo=word(o+9), ey=word(o+10), days=word(o+11);
  return {::thermia_clean::initializers::thermia_inline_calendar_formatter(
    configured,mode,sm,sh,sd,smo,sy,em,eh,ed,emo,ey,days)};
}

// Service-dev085.6 PRIVATE source line 24984: text_sensor / 99 / filters / 0
template <class Bindings, class Arg0>
inline std::optional<std::string> c8_evu_slot_6_filters_0(Bindings& bindings, Arg0& x) {
  static Bindings& thermia_ctx = bindings;
  if (x == thermia_ctx.c8_evu_slot_6->state) return {};
  return x;
}

// Service-dev085.6 PRIVATE source line 24991: text_sensor / 99
template <class Bindings>
inline std::optional<std::string> c8_evu_slot_6_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  if (!thermia_ctx.runtime.alarms_and_optional.c5do_evu1_rx_ms || millis()-thermia_ctx.runtime.alarms_and_optional.c5do_evu1_rx_ms>300000UL ||
      !thermia_ctx.runtime.alarms_and_optional.c5do_evu2_rx_ms || millis()-thermia_ctx.runtime.alarms_and_optional.c5do_evu2_rx_ms>300000UL ||
      !thermia_ctx.runtime.alarms_and_optional.c5do_evu3_rx_ms || millis()-thermia_ctx.runtime.alarms_and_optional.c5do_evu3_rx_ms>300000UL)
    return {"Loading..."};
  const uint32_t rc05_epoch=thermia_ctx.runtime.session.write_arm_ms;
  const uint32_t rc05_a=thermia_ctx.runtime.alarms_and_optional.c5do_evu1_rx_ms,rc05_b=thermia_ctx.runtime.alarms_and_optional.c5do_evu2_rx_ms,rc05_c=thermia_ctx.runtime.alarms_and_optional.c5do_evu3_rx_ms,rc05_d=0u;
  if (!rc05_epoch || !thermia_ctx.runtime.session.write_active || thermia_ctx.runtime.session.write_stage!=40u ||
      thermia_ctx.runtime.session.main01_m6_session_epoch!=rc05_epoch ||
      thermia_ctx.runtime.session.main01_native_accepted_epoch!=rc05_epoch ||
      (thermia_ctx.runtime.session.main01_m6_session_state!=4u && thermia_ctx.runtime.session.main01_m6_session_state!=5u) ||
      !::thermia_clean::initializers::native_stamp_since_floor(rc05_a,thermia_ctx.runtime.session.native_session_order_floor,millis()) || !::thermia_clean::initializers::native_stamp_since_floor(rc05_b,thermia_ctx.runtime.session.native_session_order_floor,millis()) ||
      !::thermia_clean::initializers::native_stamp_since_floor(rc05_c,thermia_ctx.runtime.session.native_session_order_floor,millis()) || (rc05_d && !::thermia_clean::initializers::native_stamp_since_floor(rc05_d,thermia_ctx.runtime.session.native_session_order_floor,millis())))
    return {"Unavailable - calendar source from previous session"};
  // Avoid all string/date formatting unless source receipt or epoch changed.
  static uint32_t previous_epoch=0u,previous_a=0u,previous_b=0u,previous_c=0u,previous_d=0u;
  if (thermia_ctx.c8_evu_slot_6->has_state() && thermia_ctx.c8_evu_slot_6->state.rfind("Unavailable",0u)!=0u &&
      thermia_ctx.c8_evu_slot_6->state.rfind("Loading",0u)!=0u &&
      previous_epoch==rc05_epoch && previous_a==rc05_a &&
      previous_b==rc05_b && previous_c==rc05_c && previous_d==rc05_d)
    return {};
  previous_epoch=rc05_epoch; previous_a=rc05_a; previous_b=rc05_b;
  previous_c=rc05_c; previous_d=rc05_d;
  auto word = [&](int index) -> uint16_t {
    if (index < 0) return thermia_ctx.runtime.calendar.native_cal_f1_words[99 + index];
    if (index < 33) return thermia_ctx.runtime.alarms_and_optional.c5do_evu1_words[index];
    if (index < 66) return thermia_ctx.runtime.alarms_and_optional.c5do_evu2_words[index - 33];
    return thermia_ctx.runtime.alarms_and_optional.c5do_evu3_words[index - 66];
  };
  const unsigned configured = (thermia_ctx.runtime.alarms_and_optional.c5do_evu3_words[29] >> 5) & 1u;
  const int o = -1 + 60;
  const unsigned mode=word(o), sm=word(o+1), sh=word(o+2), sd=word(o+3), smo=word(o+4), sy=word(o+5);
  const unsigned em=word(o+6), eh=word(o+7), ed=word(o+8), emo=word(o+9), ey=word(o+10), days=word(o+11);
  return {::thermia_clean::initializers::thermia_inline_calendar_formatter(
    configured,mode,sm,sh,sd,smo,sy,em,eh,ed,emo,ey,days)};
}

// Service-dev085.6 PRIVATE source line 25030: text_sensor / 100 / filters / 0
template <class Bindings, class Arg0>
inline std::optional<std::string> c8_evu_slot_7_filters_0(Bindings& bindings, Arg0& x) {
  static Bindings& thermia_ctx = bindings;
  if (x == thermia_ctx.c8_evu_slot_7->state) return {};
  return x;
}

// Service-dev085.6 PRIVATE source line 25037: text_sensor / 100
template <class Bindings>
inline std::optional<std::string> c8_evu_slot_7_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  if (!thermia_ctx.runtime.alarms_and_optional.c5do_evu1_rx_ms || millis()-thermia_ctx.runtime.alarms_and_optional.c5do_evu1_rx_ms>300000UL ||
      !thermia_ctx.runtime.alarms_and_optional.c5do_evu2_rx_ms || millis()-thermia_ctx.runtime.alarms_and_optional.c5do_evu2_rx_ms>300000UL ||
      !thermia_ctx.runtime.alarms_and_optional.c5do_evu3_rx_ms || millis()-thermia_ctx.runtime.alarms_and_optional.c5do_evu3_rx_ms>300000UL)
    return {"Loading..."};
  const uint32_t rc05_epoch=thermia_ctx.runtime.session.write_arm_ms;
  const uint32_t rc05_a=thermia_ctx.runtime.alarms_and_optional.c5do_evu1_rx_ms,rc05_b=thermia_ctx.runtime.alarms_and_optional.c5do_evu2_rx_ms,rc05_c=thermia_ctx.runtime.alarms_and_optional.c5do_evu3_rx_ms,rc05_d=0u;
  if (!rc05_epoch || !thermia_ctx.runtime.session.write_active || thermia_ctx.runtime.session.write_stage!=40u ||
      thermia_ctx.runtime.session.main01_m6_session_epoch!=rc05_epoch ||
      thermia_ctx.runtime.session.main01_native_accepted_epoch!=rc05_epoch ||
      (thermia_ctx.runtime.session.main01_m6_session_state!=4u && thermia_ctx.runtime.session.main01_m6_session_state!=5u) ||
      !::thermia_clean::initializers::native_stamp_since_floor(rc05_a,thermia_ctx.runtime.session.native_session_order_floor,millis()) || !::thermia_clean::initializers::native_stamp_since_floor(rc05_b,thermia_ctx.runtime.session.native_session_order_floor,millis()) ||
      !::thermia_clean::initializers::native_stamp_since_floor(rc05_c,thermia_ctx.runtime.session.native_session_order_floor,millis()) || (rc05_d && !::thermia_clean::initializers::native_stamp_since_floor(rc05_d,thermia_ctx.runtime.session.native_session_order_floor,millis())))
    return {"Unavailable - calendar source from previous session"};
  // Avoid all string/date formatting unless source receipt or epoch changed.
  static uint32_t previous_epoch=0u,previous_a=0u,previous_b=0u,previous_c=0u,previous_d=0u;
  if (thermia_ctx.c8_evu_slot_7->has_state() && thermia_ctx.c8_evu_slot_7->state.rfind("Unavailable",0u)!=0u &&
      thermia_ctx.c8_evu_slot_7->state.rfind("Loading",0u)!=0u &&
      previous_epoch==rc05_epoch && previous_a==rc05_a &&
      previous_b==rc05_b && previous_c==rc05_c && previous_d==rc05_d)
    return {};
  previous_epoch=rc05_epoch; previous_a=rc05_a; previous_b=rc05_b;
  previous_c=rc05_c; previous_d=rc05_d;
  auto word = [&](int index) -> uint16_t {
    if (index < 0) return thermia_ctx.runtime.calendar.native_cal_f1_words[99 + index];
    if (index < 33) return thermia_ctx.runtime.alarms_and_optional.c5do_evu1_words[index];
    if (index < 66) return thermia_ctx.runtime.alarms_and_optional.c5do_evu2_words[index - 33];
    return thermia_ctx.runtime.alarms_and_optional.c5do_evu3_words[index - 66];
  };
  const unsigned configured = (thermia_ctx.runtime.alarms_and_optional.c5do_evu3_words[29] >> 6) & 1u;
  const int o = -1 + 72;
  const unsigned mode=word(o), sm=word(o+1), sh=word(o+2), sd=word(o+3), smo=word(o+4), sy=word(o+5);
  const unsigned em=word(o+6), eh=word(o+7), ed=word(o+8), emo=word(o+9), ey=word(o+10), days=word(o+11);
  return {::thermia_clean::initializers::thermia_inline_calendar_formatter(
    configured,mode,sm,sh,sd,smo,sy,em,eh,ed,emo,ey,days)};
}

// Service-dev085.6 PRIVATE source line 25076: text_sensor / 101 / filters / 0
template <class Bindings, class Arg0>
inline std::optional<std::string> c8_evu_slot_8_filters_0(Bindings& bindings, Arg0& x) {
  static Bindings& thermia_ctx = bindings;
  if (x == thermia_ctx.c8_evu_slot_8->state) return {};
  return x;
}

// Service-dev085.6 PRIVATE source line 25083: text_sensor / 101
template <class Bindings>
inline std::optional<std::string> c8_evu_slot_8_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  if (!thermia_ctx.runtime.alarms_and_optional.c5do_evu1_rx_ms || millis()-thermia_ctx.runtime.alarms_and_optional.c5do_evu1_rx_ms>300000UL ||
      !thermia_ctx.runtime.alarms_and_optional.c5do_evu2_rx_ms || millis()-thermia_ctx.runtime.alarms_and_optional.c5do_evu2_rx_ms>300000UL ||
      !thermia_ctx.runtime.alarms_and_optional.c5do_evu3_rx_ms || millis()-thermia_ctx.runtime.alarms_and_optional.c5do_evu3_rx_ms>300000UL)
    return {"Loading..."};
  const uint32_t rc05_epoch=thermia_ctx.runtime.session.write_arm_ms;
  const uint32_t rc05_a=thermia_ctx.runtime.alarms_and_optional.c5do_evu1_rx_ms,rc05_b=thermia_ctx.runtime.alarms_and_optional.c5do_evu2_rx_ms,rc05_c=thermia_ctx.runtime.alarms_and_optional.c5do_evu3_rx_ms,rc05_d=0u;
  if (!rc05_epoch || !thermia_ctx.runtime.session.write_active || thermia_ctx.runtime.session.write_stage!=40u ||
      thermia_ctx.runtime.session.main01_m6_session_epoch!=rc05_epoch ||
      thermia_ctx.runtime.session.main01_native_accepted_epoch!=rc05_epoch ||
      (thermia_ctx.runtime.session.main01_m6_session_state!=4u && thermia_ctx.runtime.session.main01_m6_session_state!=5u) ||
      !::thermia_clean::initializers::native_stamp_since_floor(rc05_a,thermia_ctx.runtime.session.native_session_order_floor,millis()) || !::thermia_clean::initializers::native_stamp_since_floor(rc05_b,thermia_ctx.runtime.session.native_session_order_floor,millis()) ||
      !::thermia_clean::initializers::native_stamp_since_floor(rc05_c,thermia_ctx.runtime.session.native_session_order_floor,millis()) || (rc05_d && !::thermia_clean::initializers::native_stamp_since_floor(rc05_d,thermia_ctx.runtime.session.native_session_order_floor,millis())))
    return {"Unavailable - calendar source from previous session"};
  // Avoid all string/date formatting unless source receipt or epoch changed.
  static uint32_t previous_epoch=0u,previous_a=0u,previous_b=0u,previous_c=0u,previous_d=0u;
  if (thermia_ctx.c8_evu_slot_8->has_state() && thermia_ctx.c8_evu_slot_8->state.rfind("Unavailable",0u)!=0u &&
      thermia_ctx.c8_evu_slot_8->state.rfind("Loading",0u)!=0u &&
      previous_epoch==rc05_epoch && previous_a==rc05_a &&
      previous_b==rc05_b && previous_c==rc05_c && previous_d==rc05_d)
    return {};
  previous_epoch=rc05_epoch; previous_a=rc05_a; previous_b=rc05_b;
  previous_c=rc05_c; previous_d=rc05_d;
  auto word = [&](int index) -> uint16_t {
    if (index < 0) return thermia_ctx.runtime.calendar.native_cal_f1_words[99 + index];
    if (index < 33) return thermia_ctx.runtime.alarms_and_optional.c5do_evu1_words[index];
    if (index < 66) return thermia_ctx.runtime.alarms_and_optional.c5do_evu2_words[index - 33];
    return thermia_ctx.runtime.alarms_and_optional.c5do_evu3_words[index - 66];
  };
  const unsigned configured = (thermia_ctx.runtime.alarms_and_optional.c5do_evu3_words[29] >> 7) & 1u;
  const int o = -1 + 84;
  const unsigned mode=word(o), sm=word(o+1), sh=word(o+2), sd=word(o+3), smo=word(o+4), sy=word(o+5);
  const unsigned em=word(o+6), eh=word(o+7), ed=word(o+8), emo=word(o+9), ey=word(o+10), days=word(o+11);
  return {::thermia_clean::initializers::thermia_inline_calendar_formatter(
    configured,mode,sm,sh,sd,smo,sy,em,eh,ed,emo,ey,days)};
}

// Service-dev085.6 PRIVATE source line 25122: text_sensor / 102 / filters / 0
template <class Bindings, class Arg0>
inline std::optional<std::string> c8_silent_slot_1_filters_0(Bindings& bindings, Arg0& x) {
  static Bindings& thermia_ctx = bindings;
  if (x == thermia_ctx.c8_silent_slot_1->state) return {};
  return x;
}

// Service-dev085.6 PRIVATE source line 25129: text_sensor / 102
template <class Bindings>
inline std::optional<std::string> c8_silent_slot_1_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  if (!thermia_ctx.runtime.alarms_and_optional.c5do_silent1_rx_ms || millis()-thermia_ctx.runtime.alarms_and_optional.c5do_silent1_rx_ms>300000UL ||
      !thermia_ctx.runtime.alarms_and_optional.c5do_silent2_rx_ms || millis()-thermia_ctx.runtime.alarms_and_optional.c5do_silent2_rx_ms>300000UL ||
      !thermia_ctx.runtime.alarms_and_optional.c5do_silent3_rx_ms || millis()-thermia_ctx.runtime.alarms_and_optional.c5do_silent3_rx_ms>300000UL ||
      !thermia_ctx.runtime.alarms_and_optional.c5do_evu3_rx_ms || millis()-thermia_ctx.runtime.alarms_and_optional.c5do_evu3_rx_ms>300000UL)
    return {"Loading..."};
  const uint32_t rc05_epoch=thermia_ctx.runtime.session.write_arm_ms;
  const uint32_t rc05_a=thermia_ctx.runtime.alarms_and_optional.c5do_silent1_rx_ms,rc05_b=thermia_ctx.runtime.alarms_and_optional.c5do_silent2_rx_ms,rc05_c=thermia_ctx.runtime.alarms_and_optional.c5do_silent3_rx_ms,rc05_d=thermia_ctx.runtime.alarms_and_optional.c5do_evu3_rx_ms;
  if (!rc05_epoch || !thermia_ctx.runtime.session.write_active || thermia_ctx.runtime.session.write_stage!=40u ||
      thermia_ctx.runtime.session.main01_m6_session_epoch!=rc05_epoch ||
      thermia_ctx.runtime.session.main01_native_accepted_epoch!=rc05_epoch ||
      (thermia_ctx.runtime.session.main01_m6_session_state!=4u && thermia_ctx.runtime.session.main01_m6_session_state!=5u) ||
      !::thermia_clean::initializers::native_stamp_since_floor(rc05_a,thermia_ctx.runtime.session.native_session_order_floor,millis()) || !::thermia_clean::initializers::native_stamp_since_floor(rc05_b,thermia_ctx.runtime.session.native_session_order_floor,millis()) ||
      !::thermia_clean::initializers::native_stamp_since_floor(rc05_c,thermia_ctx.runtime.session.native_session_order_floor,millis()) || (rc05_d && !::thermia_clean::initializers::native_stamp_since_floor(rc05_d,thermia_ctx.runtime.session.native_session_order_floor,millis())))
    return {"Unavailable - calendar source from previous session"};
  // Avoid all string/date formatting unless source receipt or epoch changed.
  static uint32_t previous_epoch=0u,previous_a=0u,previous_b=0u,previous_c=0u,previous_d=0u;
  if (thermia_ctx.c8_silent_slot_1->has_state() && thermia_ctx.c8_silent_slot_1->state.rfind("Unavailable",0u)!=0u &&
      thermia_ctx.c8_silent_slot_1->state.rfind("Loading",0u)!=0u &&
      previous_epoch==rc05_epoch && previous_a==rc05_a &&
      previous_b==rc05_b && previous_c==rc05_c && previous_d==rc05_d)
    return {};
  previous_epoch=rc05_epoch; previous_a=rc05_a; previous_b=rc05_b;
  previous_c=rc05_c; previous_d=rc05_d;
  auto word = [&](int index) -> uint16_t {
    if (index < 0) return thermia_ctx.runtime.alarms_and_optional.c5do_evu3_words[33 + index];
    if (index < 33) return thermia_ctx.runtime.alarms_and_optional.c5do_silent1_words[index];
    if (index < 66) return thermia_ctx.runtime.alarms_and_optional.c5do_silent2_words[index - 33];
    return thermia_ctx.runtime.alarms_and_optional.c5do_silent3_words[index - 66];
  };
  const unsigned configured = (thermia_ctx.runtime.alarms_and_optional.c5do_silent3_words[28] >> 0) & 1u;
  const int o = -2 + 0;
  const unsigned mode=word(o), sm=word(o+1), sh=word(o+2), sd=word(o+3), smo=word(o+4), sy=word(o+5);
  const unsigned em=word(o+6), eh=word(o+7), ed=word(o+8), emo=word(o+9), ey=word(o+10), days=word(o+11);
  return {::thermia_clean::initializers::thermia_inline_calendar_formatter(
    configured,mode,sm,sh,sd,smo,sy,em,eh,ed,emo,ey,days)};
}

// Service-dev085.6 PRIVATE source line 25169: text_sensor / 103 / filters / 0
template <class Bindings, class Arg0>
inline std::optional<std::string> c8_silent_slot_2_filters_0(Bindings& bindings, Arg0& x) {
  static Bindings& thermia_ctx = bindings;
  if (x == thermia_ctx.c8_silent_slot_2->state) return {};
  return x;
}

// Service-dev085.6 PRIVATE source line 25176: text_sensor / 103
template <class Bindings>
inline std::optional<std::string> c8_silent_slot_2_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  if (!thermia_ctx.runtime.alarms_and_optional.c5do_silent1_rx_ms || millis()-thermia_ctx.runtime.alarms_and_optional.c5do_silent1_rx_ms>300000UL ||
      !thermia_ctx.runtime.alarms_and_optional.c5do_silent2_rx_ms || millis()-thermia_ctx.runtime.alarms_and_optional.c5do_silent2_rx_ms>300000UL ||
      !thermia_ctx.runtime.alarms_and_optional.c5do_silent3_rx_ms || millis()-thermia_ctx.runtime.alarms_and_optional.c5do_silent3_rx_ms>300000UL)
    return {"Loading..."};
  const uint32_t rc05_epoch=thermia_ctx.runtime.session.write_arm_ms;
  const uint32_t rc05_a=thermia_ctx.runtime.alarms_and_optional.c5do_silent1_rx_ms,rc05_b=thermia_ctx.runtime.alarms_and_optional.c5do_silent2_rx_ms,rc05_c=thermia_ctx.runtime.alarms_and_optional.c5do_silent3_rx_ms,rc05_d=0u;
  if (!rc05_epoch || !thermia_ctx.runtime.session.write_active || thermia_ctx.runtime.session.write_stage!=40u ||
      thermia_ctx.runtime.session.main01_m6_session_epoch!=rc05_epoch ||
      thermia_ctx.runtime.session.main01_native_accepted_epoch!=rc05_epoch ||
      (thermia_ctx.runtime.session.main01_m6_session_state!=4u && thermia_ctx.runtime.session.main01_m6_session_state!=5u) ||
      !::thermia_clean::initializers::native_stamp_since_floor(rc05_a,thermia_ctx.runtime.session.native_session_order_floor,millis()) || !::thermia_clean::initializers::native_stamp_since_floor(rc05_b,thermia_ctx.runtime.session.native_session_order_floor,millis()) ||
      !::thermia_clean::initializers::native_stamp_since_floor(rc05_c,thermia_ctx.runtime.session.native_session_order_floor,millis()) || (rc05_d && !::thermia_clean::initializers::native_stamp_since_floor(rc05_d,thermia_ctx.runtime.session.native_session_order_floor,millis())))
    return {"Unavailable - calendar source from previous session"};
  // Avoid all string/date formatting unless source receipt or epoch changed.
  static uint32_t previous_epoch=0u,previous_a=0u,previous_b=0u,previous_c=0u,previous_d=0u;
  if (thermia_ctx.c8_silent_slot_2->has_state() && thermia_ctx.c8_silent_slot_2->state.rfind("Unavailable",0u)!=0u &&
      thermia_ctx.c8_silent_slot_2->state.rfind("Loading",0u)!=0u &&
      previous_epoch==rc05_epoch && previous_a==rc05_a &&
      previous_b==rc05_b && previous_c==rc05_c && previous_d==rc05_d)
    return {};
  previous_epoch=rc05_epoch; previous_a=rc05_a; previous_b=rc05_b;
  previous_c=rc05_c; previous_d=rc05_d;
  auto word = [&](int index) -> uint16_t {
    if (index < 0) return thermia_ctx.runtime.alarms_and_optional.c5do_evu3_words[33 + index];
    if (index < 33) return thermia_ctx.runtime.alarms_and_optional.c5do_silent1_words[index];
    if (index < 66) return thermia_ctx.runtime.alarms_and_optional.c5do_silent2_words[index - 33];
    return thermia_ctx.runtime.alarms_and_optional.c5do_silent3_words[index - 66];
  };
  const unsigned configured = (thermia_ctx.runtime.alarms_and_optional.c5do_silent3_words[28] >> 1) & 1u;
  const int o = -2 + 12;
  const unsigned mode=word(o), sm=word(o+1), sh=word(o+2), sd=word(o+3), smo=word(o+4), sy=word(o+5);
  const unsigned em=word(o+6), eh=word(o+7), ed=word(o+8), emo=word(o+9), ey=word(o+10), days=word(o+11);
  return {::thermia_clean::initializers::thermia_inline_calendar_formatter(
    configured,mode,sm,sh,sd,smo,sy,em,eh,ed,emo,ey,days)};
}

// Service-dev085.6 PRIVATE source line 25215: text_sensor / 104 / filters / 0
template <class Bindings, class Arg0>
inline std::optional<std::string> c8_silent_slot_3_filters_0(Bindings& bindings, Arg0& x) {
  static Bindings& thermia_ctx = bindings;
  if (x == thermia_ctx.c8_silent_slot_3->state) return {};
  return x;
}

// Service-dev085.6 PRIVATE source line 25222: text_sensor / 104
template <class Bindings>
inline std::optional<std::string> c8_silent_slot_3_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  if (!thermia_ctx.runtime.alarms_and_optional.c5do_silent1_rx_ms || millis()-thermia_ctx.runtime.alarms_and_optional.c5do_silent1_rx_ms>300000UL ||
      !thermia_ctx.runtime.alarms_and_optional.c5do_silent2_rx_ms || millis()-thermia_ctx.runtime.alarms_and_optional.c5do_silent2_rx_ms>300000UL ||
      !thermia_ctx.runtime.alarms_and_optional.c5do_silent3_rx_ms || millis()-thermia_ctx.runtime.alarms_and_optional.c5do_silent3_rx_ms>300000UL)
    return {"Loading..."};
  const uint32_t rc05_epoch=thermia_ctx.runtime.session.write_arm_ms;
  const uint32_t rc05_a=thermia_ctx.runtime.alarms_and_optional.c5do_silent1_rx_ms,rc05_b=thermia_ctx.runtime.alarms_and_optional.c5do_silent2_rx_ms,rc05_c=thermia_ctx.runtime.alarms_and_optional.c5do_silent3_rx_ms,rc05_d=0u;
  if (!rc05_epoch || !thermia_ctx.runtime.session.write_active || thermia_ctx.runtime.session.write_stage!=40u ||
      thermia_ctx.runtime.session.main01_m6_session_epoch!=rc05_epoch ||
      thermia_ctx.runtime.session.main01_native_accepted_epoch!=rc05_epoch ||
      (thermia_ctx.runtime.session.main01_m6_session_state!=4u && thermia_ctx.runtime.session.main01_m6_session_state!=5u) ||
      !::thermia_clean::initializers::native_stamp_since_floor(rc05_a,thermia_ctx.runtime.session.native_session_order_floor,millis()) || !::thermia_clean::initializers::native_stamp_since_floor(rc05_b,thermia_ctx.runtime.session.native_session_order_floor,millis()) ||
      !::thermia_clean::initializers::native_stamp_since_floor(rc05_c,thermia_ctx.runtime.session.native_session_order_floor,millis()) || (rc05_d && !::thermia_clean::initializers::native_stamp_since_floor(rc05_d,thermia_ctx.runtime.session.native_session_order_floor,millis())))
    return {"Unavailable - calendar source from previous session"};
  // Avoid all string/date formatting unless source receipt or epoch changed.
  static uint32_t previous_epoch=0u,previous_a=0u,previous_b=0u,previous_c=0u,previous_d=0u;
  if (thermia_ctx.c8_silent_slot_3->has_state() && thermia_ctx.c8_silent_slot_3->state.rfind("Unavailable",0u)!=0u &&
      thermia_ctx.c8_silent_slot_3->state.rfind("Loading",0u)!=0u &&
      previous_epoch==rc05_epoch && previous_a==rc05_a &&
      previous_b==rc05_b && previous_c==rc05_c && previous_d==rc05_d)
    return {};
  previous_epoch=rc05_epoch; previous_a=rc05_a; previous_b=rc05_b;
  previous_c=rc05_c; previous_d=rc05_d;
  auto word = [&](int index) -> uint16_t {
    if (index < 0) return thermia_ctx.runtime.alarms_and_optional.c5do_evu3_words[33 + index];
    if (index < 33) return thermia_ctx.runtime.alarms_and_optional.c5do_silent1_words[index];
    if (index < 66) return thermia_ctx.runtime.alarms_and_optional.c5do_silent2_words[index - 33];
    return thermia_ctx.runtime.alarms_and_optional.c5do_silent3_words[index - 66];
  };
  const unsigned configured = (thermia_ctx.runtime.alarms_and_optional.c5do_silent3_words[28] >> 2) & 1u;
  const int o = -2 + 24;
  const unsigned mode=word(o), sm=word(o+1), sh=word(o+2), sd=word(o+3), smo=word(o+4), sy=word(o+5);
  const unsigned em=word(o+6), eh=word(o+7), ed=word(o+8), emo=word(o+9), ey=word(o+10), days=word(o+11);
  return {::thermia_clean::initializers::thermia_inline_calendar_formatter(
    configured,mode,sm,sh,sd,smo,sy,em,eh,ed,emo,ey,days)};
}

// Service-dev085.6 PRIVATE source line 25261: text_sensor / 105 / filters / 0
template <class Bindings, class Arg0>
inline std::optional<std::string> c8_silent_slot_4_filters_0(Bindings& bindings, Arg0& x) {
  static Bindings& thermia_ctx = bindings;
  if (x == thermia_ctx.c8_silent_slot_4->state) return {};
  return x;
}

// Service-dev085.6 PRIVATE source line 25268: text_sensor / 105
template <class Bindings>
inline std::optional<std::string> c8_silent_slot_4_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  if (!thermia_ctx.runtime.alarms_and_optional.c5do_silent1_rx_ms || millis()-thermia_ctx.runtime.alarms_and_optional.c5do_silent1_rx_ms>300000UL ||
      !thermia_ctx.runtime.alarms_and_optional.c5do_silent2_rx_ms || millis()-thermia_ctx.runtime.alarms_and_optional.c5do_silent2_rx_ms>300000UL ||
      !thermia_ctx.runtime.alarms_and_optional.c5do_silent3_rx_ms || millis()-thermia_ctx.runtime.alarms_and_optional.c5do_silent3_rx_ms>300000UL)
    return {"Loading..."};
  const uint32_t rc05_epoch=thermia_ctx.runtime.session.write_arm_ms;
  const uint32_t rc05_a=thermia_ctx.runtime.alarms_and_optional.c5do_silent1_rx_ms,rc05_b=thermia_ctx.runtime.alarms_and_optional.c5do_silent2_rx_ms,rc05_c=thermia_ctx.runtime.alarms_and_optional.c5do_silent3_rx_ms,rc05_d=0u;
  if (!rc05_epoch || !thermia_ctx.runtime.session.write_active || thermia_ctx.runtime.session.write_stage!=40u ||
      thermia_ctx.runtime.session.main01_m6_session_epoch!=rc05_epoch ||
      thermia_ctx.runtime.session.main01_native_accepted_epoch!=rc05_epoch ||
      (thermia_ctx.runtime.session.main01_m6_session_state!=4u && thermia_ctx.runtime.session.main01_m6_session_state!=5u) ||
      !::thermia_clean::initializers::native_stamp_since_floor(rc05_a,thermia_ctx.runtime.session.native_session_order_floor,millis()) || !::thermia_clean::initializers::native_stamp_since_floor(rc05_b,thermia_ctx.runtime.session.native_session_order_floor,millis()) ||
      !::thermia_clean::initializers::native_stamp_since_floor(rc05_c,thermia_ctx.runtime.session.native_session_order_floor,millis()) || (rc05_d && !::thermia_clean::initializers::native_stamp_since_floor(rc05_d,thermia_ctx.runtime.session.native_session_order_floor,millis())))
    return {"Unavailable - calendar source from previous session"};
  // Avoid all string/date formatting unless source receipt or epoch changed.
  static uint32_t previous_epoch=0u,previous_a=0u,previous_b=0u,previous_c=0u,previous_d=0u;
  if (thermia_ctx.c8_silent_slot_4->has_state() && thermia_ctx.c8_silent_slot_4->state.rfind("Unavailable",0u)!=0u &&
      thermia_ctx.c8_silent_slot_4->state.rfind("Loading",0u)!=0u &&
      previous_epoch==rc05_epoch && previous_a==rc05_a &&
      previous_b==rc05_b && previous_c==rc05_c && previous_d==rc05_d)
    return {};
  previous_epoch=rc05_epoch; previous_a=rc05_a; previous_b=rc05_b;
  previous_c=rc05_c; previous_d=rc05_d;
  auto word = [&](int index) -> uint16_t {
    if (index < 0) return thermia_ctx.runtime.alarms_and_optional.c5do_evu3_words[33 + index];
    if (index < 33) return thermia_ctx.runtime.alarms_and_optional.c5do_silent1_words[index];
    if (index < 66) return thermia_ctx.runtime.alarms_and_optional.c5do_silent2_words[index - 33];
    return thermia_ctx.runtime.alarms_and_optional.c5do_silent3_words[index - 66];
  };
  const unsigned configured = (thermia_ctx.runtime.alarms_and_optional.c5do_silent3_words[28] >> 3) & 1u;
  const int o = -2 + 36;
  const unsigned mode=word(o), sm=word(o+1), sh=word(o+2), sd=word(o+3), smo=word(o+4), sy=word(o+5);
  const unsigned em=word(o+6), eh=word(o+7), ed=word(o+8), emo=word(o+9), ey=word(o+10), days=word(o+11);
  return {::thermia_clean::initializers::thermia_inline_calendar_formatter(
    configured,mode,sm,sh,sd,smo,sy,em,eh,ed,emo,ey,days)};
}

// Service-dev085.6 PRIVATE source line 25307: text_sensor / 106 / filters / 0
template <class Bindings, class Arg0>
inline std::optional<std::string> c8_silent_slot_5_filters_0(Bindings& bindings, Arg0& x) {
  static Bindings& thermia_ctx = bindings;
  if (x == thermia_ctx.c8_silent_slot_5->state) return {};
  return x;
}

// Service-dev085.6 PRIVATE source line 25314: text_sensor / 106
template <class Bindings>
inline std::optional<std::string> c8_silent_slot_5_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  if (!thermia_ctx.runtime.alarms_and_optional.c5do_silent1_rx_ms || millis()-thermia_ctx.runtime.alarms_and_optional.c5do_silent1_rx_ms>300000UL ||
      !thermia_ctx.runtime.alarms_and_optional.c5do_silent2_rx_ms || millis()-thermia_ctx.runtime.alarms_and_optional.c5do_silent2_rx_ms>300000UL ||
      !thermia_ctx.runtime.alarms_and_optional.c5do_silent3_rx_ms || millis()-thermia_ctx.runtime.alarms_and_optional.c5do_silent3_rx_ms>300000UL)
    return {"Loading..."};
  const uint32_t rc05_epoch=thermia_ctx.runtime.session.write_arm_ms;
  const uint32_t rc05_a=thermia_ctx.runtime.alarms_and_optional.c5do_silent1_rx_ms,rc05_b=thermia_ctx.runtime.alarms_and_optional.c5do_silent2_rx_ms,rc05_c=thermia_ctx.runtime.alarms_and_optional.c5do_silent3_rx_ms,rc05_d=0u;
  if (!rc05_epoch || !thermia_ctx.runtime.session.write_active || thermia_ctx.runtime.session.write_stage!=40u ||
      thermia_ctx.runtime.session.main01_m6_session_epoch!=rc05_epoch ||
      thermia_ctx.runtime.session.main01_native_accepted_epoch!=rc05_epoch ||
      (thermia_ctx.runtime.session.main01_m6_session_state!=4u && thermia_ctx.runtime.session.main01_m6_session_state!=5u) ||
      !::thermia_clean::initializers::native_stamp_since_floor(rc05_a,thermia_ctx.runtime.session.native_session_order_floor,millis()) || !::thermia_clean::initializers::native_stamp_since_floor(rc05_b,thermia_ctx.runtime.session.native_session_order_floor,millis()) ||
      !::thermia_clean::initializers::native_stamp_since_floor(rc05_c,thermia_ctx.runtime.session.native_session_order_floor,millis()) || (rc05_d && !::thermia_clean::initializers::native_stamp_since_floor(rc05_d,thermia_ctx.runtime.session.native_session_order_floor,millis())))
    return {"Unavailable - calendar source from previous session"};
  // Avoid all string/date formatting unless source receipt or epoch changed.
  static uint32_t previous_epoch=0u,previous_a=0u,previous_b=0u,previous_c=0u,previous_d=0u;
  if (thermia_ctx.c8_silent_slot_5->has_state() && thermia_ctx.c8_silent_slot_5->state.rfind("Unavailable",0u)!=0u &&
      thermia_ctx.c8_silent_slot_5->state.rfind("Loading",0u)!=0u &&
      previous_epoch==rc05_epoch && previous_a==rc05_a &&
      previous_b==rc05_b && previous_c==rc05_c && previous_d==rc05_d)
    return {};
  previous_epoch=rc05_epoch; previous_a=rc05_a; previous_b=rc05_b;
  previous_c=rc05_c; previous_d=rc05_d;
  auto word = [&](int index) -> uint16_t {
    if (index < 0) return thermia_ctx.runtime.alarms_and_optional.c5do_evu3_words[33 + index];
    if (index < 33) return thermia_ctx.runtime.alarms_and_optional.c5do_silent1_words[index];
    if (index < 66) return thermia_ctx.runtime.alarms_and_optional.c5do_silent2_words[index - 33];
    return thermia_ctx.runtime.alarms_and_optional.c5do_silent3_words[index - 66];
  };
  const unsigned configured = (thermia_ctx.runtime.alarms_and_optional.c5do_silent3_words[28] >> 4) & 1u;
  const int o = -2 + 48;
  const unsigned mode=word(o), sm=word(o+1), sh=word(o+2), sd=word(o+3), smo=word(o+4), sy=word(o+5);
  const unsigned em=word(o+6), eh=word(o+7), ed=word(o+8), emo=word(o+9), ey=word(o+10), days=word(o+11);
  return {::thermia_clean::initializers::thermia_inline_calendar_formatter(
    configured,mode,sm,sh,sd,smo,sy,em,eh,ed,emo,ey,days)};
}

// Service-dev085.6 PRIVATE source line 25353: text_sensor / 107 / filters / 0
template <class Bindings, class Arg0>
inline std::optional<std::string> c8_silent_slot_6_filters_0(Bindings& bindings, Arg0& x) {
  static Bindings& thermia_ctx = bindings;
  if (x == thermia_ctx.c8_silent_slot_6->state) return {};
  return x;
}

// Service-dev085.6 PRIVATE source line 25360: text_sensor / 107
template <class Bindings>
inline std::optional<std::string> c8_silent_slot_6_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  if (!thermia_ctx.runtime.alarms_and_optional.c5do_silent1_rx_ms || millis()-thermia_ctx.runtime.alarms_and_optional.c5do_silent1_rx_ms>300000UL ||
      !thermia_ctx.runtime.alarms_and_optional.c5do_silent2_rx_ms || millis()-thermia_ctx.runtime.alarms_and_optional.c5do_silent2_rx_ms>300000UL ||
      !thermia_ctx.runtime.alarms_and_optional.c5do_silent3_rx_ms || millis()-thermia_ctx.runtime.alarms_and_optional.c5do_silent3_rx_ms>300000UL)
    return {"Loading..."};
  const uint32_t rc05_epoch=thermia_ctx.runtime.session.write_arm_ms;
  const uint32_t rc05_a=thermia_ctx.runtime.alarms_and_optional.c5do_silent1_rx_ms,rc05_b=thermia_ctx.runtime.alarms_and_optional.c5do_silent2_rx_ms,rc05_c=thermia_ctx.runtime.alarms_and_optional.c5do_silent3_rx_ms,rc05_d=0u;
  if (!rc05_epoch || !thermia_ctx.runtime.session.write_active || thermia_ctx.runtime.session.write_stage!=40u ||
      thermia_ctx.runtime.session.main01_m6_session_epoch!=rc05_epoch ||
      thermia_ctx.runtime.session.main01_native_accepted_epoch!=rc05_epoch ||
      (thermia_ctx.runtime.session.main01_m6_session_state!=4u && thermia_ctx.runtime.session.main01_m6_session_state!=5u) ||
      !::thermia_clean::initializers::native_stamp_since_floor(rc05_a,thermia_ctx.runtime.session.native_session_order_floor,millis()) || !::thermia_clean::initializers::native_stamp_since_floor(rc05_b,thermia_ctx.runtime.session.native_session_order_floor,millis()) ||
      !::thermia_clean::initializers::native_stamp_since_floor(rc05_c,thermia_ctx.runtime.session.native_session_order_floor,millis()) || (rc05_d && !::thermia_clean::initializers::native_stamp_since_floor(rc05_d,thermia_ctx.runtime.session.native_session_order_floor,millis())))
    return {"Unavailable - calendar source from previous session"};
  // Avoid all string/date formatting unless source receipt or epoch changed.
  static uint32_t previous_epoch=0u,previous_a=0u,previous_b=0u,previous_c=0u,previous_d=0u;
  if (thermia_ctx.c8_silent_slot_6->has_state() && thermia_ctx.c8_silent_slot_6->state.rfind("Unavailable",0u)!=0u &&
      thermia_ctx.c8_silent_slot_6->state.rfind("Loading",0u)!=0u &&
      previous_epoch==rc05_epoch && previous_a==rc05_a &&
      previous_b==rc05_b && previous_c==rc05_c && previous_d==rc05_d)
    return {};
  previous_epoch=rc05_epoch; previous_a=rc05_a; previous_b=rc05_b;
  previous_c=rc05_c; previous_d=rc05_d;
  auto word = [&](int index) -> uint16_t {
    if (index < 0) return thermia_ctx.runtime.alarms_and_optional.c5do_evu3_words[33 + index];
    if (index < 33) return thermia_ctx.runtime.alarms_and_optional.c5do_silent1_words[index];
    if (index < 66) return thermia_ctx.runtime.alarms_and_optional.c5do_silent2_words[index - 33];
    return thermia_ctx.runtime.alarms_and_optional.c5do_silent3_words[index - 66];
  };
  const unsigned configured = (thermia_ctx.runtime.alarms_and_optional.c5do_silent3_words[28] >> 5) & 1u;
  const int o = -2 + 60;
  const unsigned mode=word(o), sm=word(o+1), sh=word(o+2), sd=word(o+3), smo=word(o+4), sy=word(o+5);
  const unsigned em=word(o+6), eh=word(o+7), ed=word(o+8), emo=word(o+9), ey=word(o+10), days=word(o+11);
  return {::thermia_clean::initializers::thermia_inline_calendar_formatter(
    configured,mode,sm,sh,sd,smo,sy,em,eh,ed,emo,ey,days)};
}

// Service-dev085.6 PRIVATE source line 25399: text_sensor / 108 / filters / 0
template <class Bindings, class Arg0>
inline std::optional<std::string> c8_silent_slot_7_filters_0(Bindings& bindings, Arg0& x) {
  static Bindings& thermia_ctx = bindings;
  if (x == thermia_ctx.c8_silent_slot_7->state) return {};
  return x;
}

// Service-dev085.6 PRIVATE source line 25406: text_sensor / 108
template <class Bindings>
inline std::optional<std::string> c8_silent_slot_7_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  if (!thermia_ctx.runtime.alarms_and_optional.c5do_silent1_rx_ms || millis()-thermia_ctx.runtime.alarms_and_optional.c5do_silent1_rx_ms>300000UL ||
      !thermia_ctx.runtime.alarms_and_optional.c5do_silent2_rx_ms || millis()-thermia_ctx.runtime.alarms_and_optional.c5do_silent2_rx_ms>300000UL ||
      !thermia_ctx.runtime.alarms_and_optional.c5do_silent3_rx_ms || millis()-thermia_ctx.runtime.alarms_and_optional.c5do_silent3_rx_ms>300000UL)
    return {"Loading..."};
  const uint32_t rc05_epoch=thermia_ctx.runtime.session.write_arm_ms;
  const uint32_t rc05_a=thermia_ctx.runtime.alarms_and_optional.c5do_silent1_rx_ms,rc05_b=thermia_ctx.runtime.alarms_and_optional.c5do_silent2_rx_ms,rc05_c=thermia_ctx.runtime.alarms_and_optional.c5do_silent3_rx_ms,rc05_d=0u;
  if (!rc05_epoch || !thermia_ctx.runtime.session.write_active || thermia_ctx.runtime.session.write_stage!=40u ||
      thermia_ctx.runtime.session.main01_m6_session_epoch!=rc05_epoch ||
      thermia_ctx.runtime.session.main01_native_accepted_epoch!=rc05_epoch ||
      (thermia_ctx.runtime.session.main01_m6_session_state!=4u && thermia_ctx.runtime.session.main01_m6_session_state!=5u) ||
      !::thermia_clean::initializers::native_stamp_since_floor(rc05_a,thermia_ctx.runtime.session.native_session_order_floor,millis()) || !::thermia_clean::initializers::native_stamp_since_floor(rc05_b,thermia_ctx.runtime.session.native_session_order_floor,millis()) ||
      !::thermia_clean::initializers::native_stamp_since_floor(rc05_c,thermia_ctx.runtime.session.native_session_order_floor,millis()) || (rc05_d && !::thermia_clean::initializers::native_stamp_since_floor(rc05_d,thermia_ctx.runtime.session.native_session_order_floor,millis())))
    return {"Unavailable - calendar source from previous session"};
  // Avoid all string/date formatting unless source receipt or epoch changed.
  static uint32_t previous_epoch=0u,previous_a=0u,previous_b=0u,previous_c=0u,previous_d=0u;
  if (thermia_ctx.c8_silent_slot_7->has_state() && thermia_ctx.c8_silent_slot_7->state.rfind("Unavailable",0u)!=0u &&
      thermia_ctx.c8_silent_slot_7->state.rfind("Loading",0u)!=0u &&
      previous_epoch==rc05_epoch && previous_a==rc05_a &&
      previous_b==rc05_b && previous_c==rc05_c && previous_d==rc05_d)
    return {};
  previous_epoch=rc05_epoch; previous_a=rc05_a; previous_b=rc05_b;
  previous_c=rc05_c; previous_d=rc05_d;
  auto word = [&](int index) -> uint16_t {
    if (index < 0) return thermia_ctx.runtime.alarms_and_optional.c5do_evu3_words[33 + index];
    if (index < 33) return thermia_ctx.runtime.alarms_and_optional.c5do_silent1_words[index];
    if (index < 66) return thermia_ctx.runtime.alarms_and_optional.c5do_silent2_words[index - 33];
    return thermia_ctx.runtime.alarms_and_optional.c5do_silent3_words[index - 66];
  };
  const unsigned configured = (thermia_ctx.runtime.alarms_and_optional.c5do_silent3_words[28] >> 6) & 1u;
  const int o = -2 + 72;
  const unsigned mode=word(o), sm=word(o+1), sh=word(o+2), sd=word(o+3), smo=word(o+4), sy=word(o+5);
  const unsigned em=word(o+6), eh=word(o+7), ed=word(o+8), emo=word(o+9), ey=word(o+10), days=word(o+11);
  return {::thermia_clean::initializers::thermia_inline_calendar_formatter(
    configured,mode,sm,sh,sd,smo,sy,em,eh,ed,emo,ey,days)};
}

// Service-dev085.6 PRIVATE source line 25445: text_sensor / 109 / filters / 0
template <class Bindings, class Arg0>
inline std::optional<std::string> c8_silent_slot_8_filters_0(Bindings& bindings, Arg0& x) {
  static Bindings& thermia_ctx = bindings;
  if (x == thermia_ctx.c8_silent_slot_8->state) return {};
  return x;
}

// Service-dev085.6 PRIVATE source line 25452: text_sensor / 109
template <class Bindings>
inline std::optional<std::string> c8_silent_slot_8_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  if (!thermia_ctx.runtime.alarms_and_optional.c5do_silent1_rx_ms || millis()-thermia_ctx.runtime.alarms_and_optional.c5do_silent1_rx_ms>300000UL ||
      !thermia_ctx.runtime.alarms_and_optional.c5do_silent2_rx_ms || millis()-thermia_ctx.runtime.alarms_and_optional.c5do_silent2_rx_ms>300000UL ||
      !thermia_ctx.runtime.alarms_and_optional.c5do_silent3_rx_ms || millis()-thermia_ctx.runtime.alarms_and_optional.c5do_silent3_rx_ms>300000UL)
    return {"Loading..."};
  const uint32_t rc05_epoch=thermia_ctx.runtime.session.write_arm_ms;
  const uint32_t rc05_a=thermia_ctx.runtime.alarms_and_optional.c5do_silent1_rx_ms,rc05_b=thermia_ctx.runtime.alarms_and_optional.c5do_silent2_rx_ms,rc05_c=thermia_ctx.runtime.alarms_and_optional.c5do_silent3_rx_ms,rc05_d=0u;
  if (!rc05_epoch || !thermia_ctx.runtime.session.write_active || thermia_ctx.runtime.session.write_stage!=40u ||
      thermia_ctx.runtime.session.main01_m6_session_epoch!=rc05_epoch ||
      thermia_ctx.runtime.session.main01_native_accepted_epoch!=rc05_epoch ||
      (thermia_ctx.runtime.session.main01_m6_session_state!=4u && thermia_ctx.runtime.session.main01_m6_session_state!=5u) ||
      !::thermia_clean::initializers::native_stamp_since_floor(rc05_a,thermia_ctx.runtime.session.native_session_order_floor,millis()) || !::thermia_clean::initializers::native_stamp_since_floor(rc05_b,thermia_ctx.runtime.session.native_session_order_floor,millis()) ||
      !::thermia_clean::initializers::native_stamp_since_floor(rc05_c,thermia_ctx.runtime.session.native_session_order_floor,millis()) || (rc05_d && !::thermia_clean::initializers::native_stamp_since_floor(rc05_d,thermia_ctx.runtime.session.native_session_order_floor,millis())))
    return {"Unavailable - calendar source from previous session"};
  // Avoid all string/date formatting unless source receipt or epoch changed.
  static uint32_t previous_epoch=0u,previous_a=0u,previous_b=0u,previous_c=0u,previous_d=0u;
  if (thermia_ctx.c8_silent_slot_8->has_state() && thermia_ctx.c8_silent_slot_8->state.rfind("Unavailable",0u)!=0u &&
      thermia_ctx.c8_silent_slot_8->state.rfind("Loading",0u)!=0u &&
      previous_epoch==rc05_epoch && previous_a==rc05_a &&
      previous_b==rc05_b && previous_c==rc05_c && previous_d==rc05_d)
    return {};
  previous_epoch=rc05_epoch; previous_a=rc05_a; previous_b=rc05_b;
  previous_c=rc05_c; previous_d=rc05_d;
  auto word = [&](int index) -> uint16_t {
    if (index < 0) return thermia_ctx.runtime.alarms_and_optional.c5do_evu3_words[33 + index];
    if (index < 33) return thermia_ctx.runtime.alarms_and_optional.c5do_silent1_words[index];
    if (index < 66) return thermia_ctx.runtime.alarms_and_optional.c5do_silent2_words[index - 33];
    return thermia_ctx.runtime.alarms_and_optional.c5do_silent3_words[index - 66];
  };
  const unsigned configured = (thermia_ctx.runtime.alarms_and_optional.c5do_silent3_words[28] >> 7) & 1u;
  const int o = -2 + 84;
  const unsigned mode=word(o), sm=word(o+1), sh=word(o+2), sd=word(o+3), smo=word(o+4), sy=word(o+5);
  const unsigned em=word(o+6), eh=word(o+7), ed=word(o+8), emo=word(o+9), ey=word(o+10), days=word(o+11);
  return {::thermia_clean::initializers::thermia_inline_calendar_formatter(
    configured,mode,sm,sh,sd,smo,sy,em,eh,ed,emo,ey,days)};
}

// Service-dev085.6 PRIVATE source line 25491: text_sensor / 110 / filters / 0
template <class Bindings, class Arg0>
inline std::optional<std::string> c8_reduct_slot_1_filters_0(Bindings& bindings, Arg0& x) {
  static Bindings& thermia_ctx = bindings;
  if (x == thermia_ctx.c8_reduct_slot_1->state) return {};
  return x;
}

// Service-dev085.6 PRIVATE source line 25498: text_sensor / 110
template <class Bindings>
inline std::optional<std::string> c8_reduct_slot_1_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  if (!thermia_ctx.runtime.alarms_and_optional.c5do_reduct1_rx_ms || millis()-thermia_ctx.runtime.alarms_and_optional.c5do_reduct1_rx_ms>300000UL ||
      !thermia_ctx.runtime.alarms_and_optional.c5do_reduct2_rx_ms || millis()-thermia_ctx.runtime.alarms_and_optional.c5do_reduct2_rx_ms>300000UL ||
      !thermia_ctx.runtime.alarms_and_optional.c5do_reduct3_rx_ms || millis()-thermia_ctx.runtime.alarms_and_optional.c5do_reduct3_rx_ms>300000UL ||
      !thermia_ctx.runtime.alarms_and_optional.c5do_silent3_rx_ms || millis()-thermia_ctx.runtime.alarms_and_optional.c5do_silent3_rx_ms>300000UL)
    return {"Loading..."};
  const uint32_t rc05_epoch=thermia_ctx.runtime.session.write_arm_ms;
  const uint32_t rc05_a=thermia_ctx.runtime.alarms_and_optional.c5do_reduct1_rx_ms,rc05_b=thermia_ctx.runtime.alarms_and_optional.c5do_reduct2_rx_ms,rc05_c=thermia_ctx.runtime.alarms_and_optional.c5do_reduct3_rx_ms,rc05_d=thermia_ctx.runtime.alarms_and_optional.c5do_silent3_rx_ms;
  if (!rc05_epoch || !thermia_ctx.runtime.session.write_active || thermia_ctx.runtime.session.write_stage!=40u ||
      thermia_ctx.runtime.session.main01_m6_session_epoch!=rc05_epoch ||
      thermia_ctx.runtime.session.main01_native_accepted_epoch!=rc05_epoch ||
      (thermia_ctx.runtime.session.main01_m6_session_state!=4u && thermia_ctx.runtime.session.main01_m6_session_state!=5u) ||
      !::thermia_clean::initializers::native_stamp_since_floor(rc05_a,thermia_ctx.runtime.session.native_session_order_floor,millis()) || !::thermia_clean::initializers::native_stamp_since_floor(rc05_b,thermia_ctx.runtime.session.native_session_order_floor,millis()) ||
      !::thermia_clean::initializers::native_stamp_since_floor(rc05_c,thermia_ctx.runtime.session.native_session_order_floor,millis()) || (rc05_d && !::thermia_clean::initializers::native_stamp_since_floor(rc05_d,thermia_ctx.runtime.session.native_session_order_floor,millis())))
    return {"Unavailable - calendar source from previous session"};
  // Avoid all string/date formatting unless source receipt or epoch changed.
  static uint32_t previous_epoch=0u,previous_a=0u,previous_b=0u,previous_c=0u,previous_d=0u;
  if (thermia_ctx.c8_reduct_slot_1->has_state() && thermia_ctx.c8_reduct_slot_1->state.rfind("Unavailable",0u)!=0u &&
      thermia_ctx.c8_reduct_slot_1->state.rfind("Loading",0u)!=0u &&
      previous_epoch==rc05_epoch && previous_a==rc05_a &&
      previous_b==rc05_b && previous_c==rc05_c && previous_d==rc05_d)
    return {};
  previous_epoch=rc05_epoch; previous_a=rc05_a; previous_b=rc05_b;
  previous_c=rc05_c; previous_d=rc05_d;
  auto word = [&](int index) -> uint16_t {
    if (index < 0) return thermia_ctx.runtime.alarms_and_optional.c5do_silent3_words[33 + index];
    if (index < 33) return thermia_ctx.runtime.alarms_and_optional.c5do_reduct1_words[index];
    if (index < 66) return thermia_ctx.runtime.alarms_and_optional.c5do_reduct2_words[index - 33];
    return thermia_ctx.runtime.alarms_and_optional.c5do_reduct3_words[index - 66];
  };
  const unsigned configured = (thermia_ctx.runtime.alarms_and_optional.c5do_reduct3_words[27] >> 0) & 1u;
  const int o = -3 + 0;
  const unsigned mode=word(o), sm=word(o+1), sh=word(o+2), sd=word(o+3), smo=word(o+4), sy=word(o+5);
  const unsigned em=word(o+6), eh=word(o+7), ed=word(o+8), emo=word(o+9), ey=word(o+10), days=word(o+11);
  return {::thermia_clean::initializers::thermia_inline_calendar_formatter(
    configured,mode,sm,sh,sd,smo,sy,em,eh,ed,emo,ey,days)};
}

// Service-dev085.6 PRIVATE source line 25538: text_sensor / 111 / filters / 0
template <class Bindings, class Arg0>
inline std::optional<std::string> c8_reduct_slot_2_filters_0(Bindings& bindings, Arg0& x) {
  static Bindings& thermia_ctx = bindings;
  if (x == thermia_ctx.c8_reduct_slot_2->state) return {};
  return x;
}

// Service-dev085.6 PRIVATE source line 25545: text_sensor / 111
template <class Bindings>
inline std::optional<std::string> c8_reduct_slot_2_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  if (!thermia_ctx.runtime.alarms_and_optional.c5do_reduct1_rx_ms || millis()-thermia_ctx.runtime.alarms_and_optional.c5do_reduct1_rx_ms>300000UL ||
      !thermia_ctx.runtime.alarms_and_optional.c5do_reduct2_rx_ms || millis()-thermia_ctx.runtime.alarms_and_optional.c5do_reduct2_rx_ms>300000UL ||
      !thermia_ctx.runtime.alarms_and_optional.c5do_reduct3_rx_ms || millis()-thermia_ctx.runtime.alarms_and_optional.c5do_reduct3_rx_ms>300000UL)
    return {"Loading..."};
  const uint32_t rc05_epoch=thermia_ctx.runtime.session.write_arm_ms;
  const uint32_t rc05_a=thermia_ctx.runtime.alarms_and_optional.c5do_reduct1_rx_ms,rc05_b=thermia_ctx.runtime.alarms_and_optional.c5do_reduct2_rx_ms,rc05_c=thermia_ctx.runtime.alarms_and_optional.c5do_reduct3_rx_ms,rc05_d=0u;
  if (!rc05_epoch || !thermia_ctx.runtime.session.write_active || thermia_ctx.runtime.session.write_stage!=40u ||
      thermia_ctx.runtime.session.main01_m6_session_epoch!=rc05_epoch ||
      thermia_ctx.runtime.session.main01_native_accepted_epoch!=rc05_epoch ||
      (thermia_ctx.runtime.session.main01_m6_session_state!=4u && thermia_ctx.runtime.session.main01_m6_session_state!=5u) ||
      !::thermia_clean::initializers::native_stamp_since_floor(rc05_a,thermia_ctx.runtime.session.native_session_order_floor,millis()) || !::thermia_clean::initializers::native_stamp_since_floor(rc05_b,thermia_ctx.runtime.session.native_session_order_floor,millis()) ||
      !::thermia_clean::initializers::native_stamp_since_floor(rc05_c,thermia_ctx.runtime.session.native_session_order_floor,millis()) || (rc05_d && !::thermia_clean::initializers::native_stamp_since_floor(rc05_d,thermia_ctx.runtime.session.native_session_order_floor,millis())))
    return {"Unavailable - calendar source from previous session"};
  // Avoid all string/date formatting unless source receipt or epoch changed.
  static uint32_t previous_epoch=0u,previous_a=0u,previous_b=0u,previous_c=0u,previous_d=0u;
  if (thermia_ctx.c8_reduct_slot_2->has_state() && thermia_ctx.c8_reduct_slot_2->state.rfind("Unavailable",0u)!=0u &&
      thermia_ctx.c8_reduct_slot_2->state.rfind("Loading",0u)!=0u &&
      previous_epoch==rc05_epoch && previous_a==rc05_a &&
      previous_b==rc05_b && previous_c==rc05_c && previous_d==rc05_d)
    return {};
  previous_epoch=rc05_epoch; previous_a=rc05_a; previous_b=rc05_b;
  previous_c=rc05_c; previous_d=rc05_d;
  auto word = [&](int index) -> uint16_t {
    if (index < 0) return thermia_ctx.runtime.alarms_and_optional.c5do_silent3_words[33 + index];
    if (index < 33) return thermia_ctx.runtime.alarms_and_optional.c5do_reduct1_words[index];
    if (index < 66) return thermia_ctx.runtime.alarms_and_optional.c5do_reduct2_words[index - 33];
    return thermia_ctx.runtime.alarms_and_optional.c5do_reduct3_words[index - 66];
  };
  const unsigned configured = (thermia_ctx.runtime.alarms_and_optional.c5do_reduct3_words[27] >> 1) & 1u;
  const int o = -3 + 12;
  const unsigned mode=word(o), sm=word(o+1), sh=word(o+2), sd=word(o+3), smo=word(o+4), sy=word(o+5);
  const unsigned em=word(o+6), eh=word(o+7), ed=word(o+8), emo=word(o+9), ey=word(o+10), days=word(o+11);
  return {::thermia_clean::initializers::thermia_inline_calendar_formatter(
    configured,mode,sm,sh,sd,smo,sy,em,eh,ed,emo,ey,days)};
}

// Service-dev085.6 PRIVATE source line 25584: text_sensor / 112 / filters / 0
template <class Bindings, class Arg0>
inline std::optional<std::string> c8_reduct_slot_3_filters_0(Bindings& bindings, Arg0& x) {
  static Bindings& thermia_ctx = bindings;
  if (x == thermia_ctx.c8_reduct_slot_3->state) return {};
  return x;
}

// Service-dev085.6 PRIVATE source line 25591: text_sensor / 112
template <class Bindings>
inline std::optional<std::string> c8_reduct_slot_3_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  if (!thermia_ctx.runtime.alarms_and_optional.c5do_reduct1_rx_ms || millis()-thermia_ctx.runtime.alarms_and_optional.c5do_reduct1_rx_ms>300000UL ||
      !thermia_ctx.runtime.alarms_and_optional.c5do_reduct2_rx_ms || millis()-thermia_ctx.runtime.alarms_and_optional.c5do_reduct2_rx_ms>300000UL ||
      !thermia_ctx.runtime.alarms_and_optional.c5do_reduct3_rx_ms || millis()-thermia_ctx.runtime.alarms_and_optional.c5do_reduct3_rx_ms>300000UL)
    return {"Loading..."};
  const uint32_t rc05_epoch=thermia_ctx.runtime.session.write_arm_ms;
  const uint32_t rc05_a=thermia_ctx.runtime.alarms_and_optional.c5do_reduct1_rx_ms,rc05_b=thermia_ctx.runtime.alarms_and_optional.c5do_reduct2_rx_ms,rc05_c=thermia_ctx.runtime.alarms_and_optional.c5do_reduct3_rx_ms,rc05_d=0u;
  if (!rc05_epoch || !thermia_ctx.runtime.session.write_active || thermia_ctx.runtime.session.write_stage!=40u ||
      thermia_ctx.runtime.session.main01_m6_session_epoch!=rc05_epoch ||
      thermia_ctx.runtime.session.main01_native_accepted_epoch!=rc05_epoch ||
      (thermia_ctx.runtime.session.main01_m6_session_state!=4u && thermia_ctx.runtime.session.main01_m6_session_state!=5u) ||
      !::thermia_clean::initializers::native_stamp_since_floor(rc05_a,thermia_ctx.runtime.session.native_session_order_floor,millis()) || !::thermia_clean::initializers::native_stamp_since_floor(rc05_b,thermia_ctx.runtime.session.native_session_order_floor,millis()) ||
      !::thermia_clean::initializers::native_stamp_since_floor(rc05_c,thermia_ctx.runtime.session.native_session_order_floor,millis()) || (rc05_d && !::thermia_clean::initializers::native_stamp_since_floor(rc05_d,thermia_ctx.runtime.session.native_session_order_floor,millis())))
    return {"Unavailable - calendar source from previous session"};
  // Avoid all string/date formatting unless source receipt or epoch changed.
  static uint32_t previous_epoch=0u,previous_a=0u,previous_b=0u,previous_c=0u,previous_d=0u;
  if (thermia_ctx.c8_reduct_slot_3->has_state() && thermia_ctx.c8_reduct_slot_3->state.rfind("Unavailable",0u)!=0u &&
      thermia_ctx.c8_reduct_slot_3->state.rfind("Loading",0u)!=0u &&
      previous_epoch==rc05_epoch && previous_a==rc05_a &&
      previous_b==rc05_b && previous_c==rc05_c && previous_d==rc05_d)
    return {};
  previous_epoch=rc05_epoch; previous_a=rc05_a; previous_b=rc05_b;
  previous_c=rc05_c; previous_d=rc05_d;
  auto word = [&](int index) -> uint16_t {
    if (index < 0) return thermia_ctx.runtime.alarms_and_optional.c5do_silent3_words[33 + index];
    if (index < 33) return thermia_ctx.runtime.alarms_and_optional.c5do_reduct1_words[index];
    if (index < 66) return thermia_ctx.runtime.alarms_and_optional.c5do_reduct2_words[index - 33];
    return thermia_ctx.runtime.alarms_and_optional.c5do_reduct3_words[index - 66];
  };
  const unsigned configured = (thermia_ctx.runtime.alarms_and_optional.c5do_reduct3_words[27] >> 2) & 1u;
  const int o = -3 + 24;
  const unsigned mode=word(o), sm=word(o+1), sh=word(o+2), sd=word(o+3), smo=word(o+4), sy=word(o+5);
  const unsigned em=word(o+6), eh=word(o+7), ed=word(o+8), emo=word(o+9), ey=word(o+10), days=word(o+11);
  return {::thermia_clean::initializers::thermia_inline_calendar_formatter(
    configured,mode,sm,sh,sd,smo,sy,em,eh,ed,emo,ey,days)};
}

// Service-dev085.6 PRIVATE source line 25630: text_sensor / 113 / filters / 0
template <class Bindings, class Arg0>
inline std::optional<std::string> c8_reduct_slot_4_filters_0(Bindings& bindings, Arg0& x) {
  static Bindings& thermia_ctx = bindings;
  if (x == thermia_ctx.c8_reduct_slot_4->state) return {};
  return x;
}

// Service-dev085.6 PRIVATE source line 25637: text_sensor / 113
template <class Bindings>
inline std::optional<std::string> c8_reduct_slot_4_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  if (!thermia_ctx.runtime.alarms_and_optional.c5do_reduct1_rx_ms || millis()-thermia_ctx.runtime.alarms_and_optional.c5do_reduct1_rx_ms>300000UL ||
      !thermia_ctx.runtime.alarms_and_optional.c5do_reduct2_rx_ms || millis()-thermia_ctx.runtime.alarms_and_optional.c5do_reduct2_rx_ms>300000UL ||
      !thermia_ctx.runtime.alarms_and_optional.c5do_reduct3_rx_ms || millis()-thermia_ctx.runtime.alarms_and_optional.c5do_reduct3_rx_ms>300000UL)
    return {"Loading..."};
  const uint32_t rc05_epoch=thermia_ctx.runtime.session.write_arm_ms;
  const uint32_t rc05_a=thermia_ctx.runtime.alarms_and_optional.c5do_reduct1_rx_ms,rc05_b=thermia_ctx.runtime.alarms_and_optional.c5do_reduct2_rx_ms,rc05_c=thermia_ctx.runtime.alarms_and_optional.c5do_reduct3_rx_ms,rc05_d=0u;
  if (!rc05_epoch || !thermia_ctx.runtime.session.write_active || thermia_ctx.runtime.session.write_stage!=40u ||
      thermia_ctx.runtime.session.main01_m6_session_epoch!=rc05_epoch ||
      thermia_ctx.runtime.session.main01_native_accepted_epoch!=rc05_epoch ||
      (thermia_ctx.runtime.session.main01_m6_session_state!=4u && thermia_ctx.runtime.session.main01_m6_session_state!=5u) ||
      !::thermia_clean::initializers::native_stamp_since_floor(rc05_a,thermia_ctx.runtime.session.native_session_order_floor,millis()) || !::thermia_clean::initializers::native_stamp_since_floor(rc05_b,thermia_ctx.runtime.session.native_session_order_floor,millis()) ||
      !::thermia_clean::initializers::native_stamp_since_floor(rc05_c,thermia_ctx.runtime.session.native_session_order_floor,millis()) || (rc05_d && !::thermia_clean::initializers::native_stamp_since_floor(rc05_d,thermia_ctx.runtime.session.native_session_order_floor,millis())))
    return {"Unavailable - calendar source from previous session"};
  // Avoid all string/date formatting unless source receipt or epoch changed.
  static uint32_t previous_epoch=0u,previous_a=0u,previous_b=0u,previous_c=0u,previous_d=0u;
  if (thermia_ctx.c8_reduct_slot_4->has_state() && thermia_ctx.c8_reduct_slot_4->state.rfind("Unavailable",0u)!=0u &&
      thermia_ctx.c8_reduct_slot_4->state.rfind("Loading",0u)!=0u &&
      previous_epoch==rc05_epoch && previous_a==rc05_a &&
      previous_b==rc05_b && previous_c==rc05_c && previous_d==rc05_d)
    return {};
  previous_epoch=rc05_epoch; previous_a=rc05_a; previous_b=rc05_b;
  previous_c=rc05_c; previous_d=rc05_d;
  auto word = [&](int index) -> uint16_t {
    if (index < 0) return thermia_ctx.runtime.alarms_and_optional.c5do_silent3_words[33 + index];
    if (index < 33) return thermia_ctx.runtime.alarms_and_optional.c5do_reduct1_words[index];
    if (index < 66) return thermia_ctx.runtime.alarms_and_optional.c5do_reduct2_words[index - 33];
    return thermia_ctx.runtime.alarms_and_optional.c5do_reduct3_words[index - 66];
  };
  const unsigned configured = (thermia_ctx.runtime.alarms_and_optional.c5do_reduct3_words[27] >> 3) & 1u;
  const int o = -3 + 36;
  const unsigned mode=word(o), sm=word(o+1), sh=word(o+2), sd=word(o+3), smo=word(o+4), sy=word(o+5);
  const unsigned em=word(o+6), eh=word(o+7), ed=word(o+8), emo=word(o+9), ey=word(o+10), days=word(o+11);
  return {::thermia_clean::initializers::thermia_inline_calendar_formatter(
    configured,mode,sm,sh,sd,smo,sy,em,eh,ed,emo,ey,days)};
}

// Service-dev085.6 PRIVATE source line 25676: text_sensor / 114 / filters / 0
template <class Bindings, class Arg0>
inline std::optional<std::string> c8_reduct_slot_5_filters_0(Bindings& bindings, Arg0& x) {
  static Bindings& thermia_ctx = bindings;
  if (x == thermia_ctx.c8_reduct_slot_5->state) return {};
  return x;
}

// Service-dev085.6 PRIVATE source line 25683: text_sensor / 114
template <class Bindings>
inline std::optional<std::string> c8_reduct_slot_5_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  if (!thermia_ctx.runtime.alarms_and_optional.c5do_reduct1_rx_ms || millis()-thermia_ctx.runtime.alarms_and_optional.c5do_reduct1_rx_ms>300000UL ||
      !thermia_ctx.runtime.alarms_and_optional.c5do_reduct2_rx_ms || millis()-thermia_ctx.runtime.alarms_and_optional.c5do_reduct2_rx_ms>300000UL ||
      !thermia_ctx.runtime.alarms_and_optional.c5do_reduct3_rx_ms || millis()-thermia_ctx.runtime.alarms_and_optional.c5do_reduct3_rx_ms>300000UL)
    return {"Loading..."};
  const uint32_t rc05_epoch=thermia_ctx.runtime.session.write_arm_ms;
  const uint32_t rc05_a=thermia_ctx.runtime.alarms_and_optional.c5do_reduct1_rx_ms,rc05_b=thermia_ctx.runtime.alarms_and_optional.c5do_reduct2_rx_ms,rc05_c=thermia_ctx.runtime.alarms_and_optional.c5do_reduct3_rx_ms,rc05_d=0u;
  if (!rc05_epoch || !thermia_ctx.runtime.session.write_active || thermia_ctx.runtime.session.write_stage!=40u ||
      thermia_ctx.runtime.session.main01_m6_session_epoch!=rc05_epoch ||
      thermia_ctx.runtime.session.main01_native_accepted_epoch!=rc05_epoch ||
      (thermia_ctx.runtime.session.main01_m6_session_state!=4u && thermia_ctx.runtime.session.main01_m6_session_state!=5u) ||
      !::thermia_clean::initializers::native_stamp_since_floor(rc05_a,thermia_ctx.runtime.session.native_session_order_floor,millis()) || !::thermia_clean::initializers::native_stamp_since_floor(rc05_b,thermia_ctx.runtime.session.native_session_order_floor,millis()) ||
      !::thermia_clean::initializers::native_stamp_since_floor(rc05_c,thermia_ctx.runtime.session.native_session_order_floor,millis()) || (rc05_d && !::thermia_clean::initializers::native_stamp_since_floor(rc05_d,thermia_ctx.runtime.session.native_session_order_floor,millis())))
    return {"Unavailable - calendar source from previous session"};
  // Avoid all string/date formatting unless source receipt or epoch changed.
  static uint32_t previous_epoch=0u,previous_a=0u,previous_b=0u,previous_c=0u,previous_d=0u;
  if (thermia_ctx.c8_reduct_slot_5->has_state() && thermia_ctx.c8_reduct_slot_5->state.rfind("Unavailable",0u)!=0u &&
      thermia_ctx.c8_reduct_slot_5->state.rfind("Loading",0u)!=0u &&
      previous_epoch==rc05_epoch && previous_a==rc05_a &&
      previous_b==rc05_b && previous_c==rc05_c && previous_d==rc05_d)
    return {};
  previous_epoch=rc05_epoch; previous_a=rc05_a; previous_b=rc05_b;
  previous_c=rc05_c; previous_d=rc05_d;
  auto word = [&](int index) -> uint16_t {
    if (index < 0) return thermia_ctx.runtime.alarms_and_optional.c5do_silent3_words[33 + index];
    if (index < 33) return thermia_ctx.runtime.alarms_and_optional.c5do_reduct1_words[index];
    if (index < 66) return thermia_ctx.runtime.alarms_and_optional.c5do_reduct2_words[index - 33];
    return thermia_ctx.runtime.alarms_and_optional.c5do_reduct3_words[index - 66];
  };
  const unsigned configured = (thermia_ctx.runtime.alarms_and_optional.c5do_reduct3_words[27] >> 4) & 1u;
  const int o = -3 + 48;
  const unsigned mode=word(o), sm=word(o+1), sh=word(o+2), sd=word(o+3), smo=word(o+4), sy=word(o+5);
  const unsigned em=word(o+6), eh=word(o+7), ed=word(o+8), emo=word(o+9), ey=word(o+10), days=word(o+11);
  return {::thermia_clean::initializers::thermia_inline_calendar_formatter(
    configured,mode,sm,sh,sd,smo,sy,em,eh,ed,emo,ey,days)};
}

// Service-dev085.6 PRIVATE source line 25722: text_sensor / 115 / filters / 0
template <class Bindings, class Arg0>
inline std::optional<std::string> c8_reduct_slot_6_filters_0(Bindings& bindings, Arg0& x) {
  static Bindings& thermia_ctx = bindings;
  if (x == thermia_ctx.c8_reduct_slot_6->state) return {};
  return x;
}

// Service-dev085.6 PRIVATE source line 25729: text_sensor / 115
template <class Bindings>
inline std::optional<std::string> c8_reduct_slot_6_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  if (!thermia_ctx.runtime.alarms_and_optional.c5do_reduct1_rx_ms || millis()-thermia_ctx.runtime.alarms_and_optional.c5do_reduct1_rx_ms>300000UL ||
      !thermia_ctx.runtime.alarms_and_optional.c5do_reduct2_rx_ms || millis()-thermia_ctx.runtime.alarms_and_optional.c5do_reduct2_rx_ms>300000UL ||
      !thermia_ctx.runtime.alarms_and_optional.c5do_reduct3_rx_ms || millis()-thermia_ctx.runtime.alarms_and_optional.c5do_reduct3_rx_ms>300000UL)
    return {"Loading..."};
  const uint32_t rc05_epoch=thermia_ctx.runtime.session.write_arm_ms;
  const uint32_t rc05_a=thermia_ctx.runtime.alarms_and_optional.c5do_reduct1_rx_ms,rc05_b=thermia_ctx.runtime.alarms_and_optional.c5do_reduct2_rx_ms,rc05_c=thermia_ctx.runtime.alarms_and_optional.c5do_reduct3_rx_ms,rc05_d=0u;
  if (!rc05_epoch || !thermia_ctx.runtime.session.write_active || thermia_ctx.runtime.session.write_stage!=40u ||
      thermia_ctx.runtime.session.main01_m6_session_epoch!=rc05_epoch ||
      thermia_ctx.runtime.session.main01_native_accepted_epoch!=rc05_epoch ||
      (thermia_ctx.runtime.session.main01_m6_session_state!=4u && thermia_ctx.runtime.session.main01_m6_session_state!=5u) ||
      !::thermia_clean::initializers::native_stamp_since_floor(rc05_a,thermia_ctx.runtime.session.native_session_order_floor,millis()) || !::thermia_clean::initializers::native_stamp_since_floor(rc05_b,thermia_ctx.runtime.session.native_session_order_floor,millis()) ||
      !::thermia_clean::initializers::native_stamp_since_floor(rc05_c,thermia_ctx.runtime.session.native_session_order_floor,millis()) || (rc05_d && !::thermia_clean::initializers::native_stamp_since_floor(rc05_d,thermia_ctx.runtime.session.native_session_order_floor,millis())))
    return {"Unavailable - calendar source from previous session"};
  // Avoid all string/date formatting unless source receipt or epoch changed.
  static uint32_t previous_epoch=0u,previous_a=0u,previous_b=0u,previous_c=0u,previous_d=0u;
  if (thermia_ctx.c8_reduct_slot_6->has_state() && thermia_ctx.c8_reduct_slot_6->state.rfind("Unavailable",0u)!=0u &&
      thermia_ctx.c8_reduct_slot_6->state.rfind("Loading",0u)!=0u &&
      previous_epoch==rc05_epoch && previous_a==rc05_a &&
      previous_b==rc05_b && previous_c==rc05_c && previous_d==rc05_d)
    return {};
  previous_epoch=rc05_epoch; previous_a=rc05_a; previous_b=rc05_b;
  previous_c=rc05_c; previous_d=rc05_d;
  auto word = [&](int index) -> uint16_t {
    if (index < 0) return thermia_ctx.runtime.alarms_and_optional.c5do_silent3_words[33 + index];
    if (index < 33) return thermia_ctx.runtime.alarms_and_optional.c5do_reduct1_words[index];
    if (index < 66) return thermia_ctx.runtime.alarms_and_optional.c5do_reduct2_words[index - 33];
    return thermia_ctx.runtime.alarms_and_optional.c5do_reduct3_words[index - 66];
  };
  const unsigned configured = (thermia_ctx.runtime.alarms_and_optional.c5do_reduct3_words[27] >> 5) & 1u;
  const int o = -3 + 60;
  const unsigned mode=word(o), sm=word(o+1), sh=word(o+2), sd=word(o+3), smo=word(o+4), sy=word(o+5);
  const unsigned em=word(o+6), eh=word(o+7), ed=word(o+8), emo=word(o+9), ey=word(o+10), days=word(o+11);
  return {::thermia_clean::initializers::thermia_inline_calendar_formatter(
    configured,mode,sm,sh,sd,smo,sy,em,eh,ed,emo,ey,days)};
}

// Service-dev085.6 PRIVATE source line 25768: text_sensor / 116 / filters / 0
template <class Bindings, class Arg0>
inline std::optional<std::string> c8_reduct_slot_7_filters_0(Bindings& bindings, Arg0& x) {
  static Bindings& thermia_ctx = bindings;
  if (x == thermia_ctx.c8_reduct_slot_7->state) return {};
  return x;
}

// Service-dev085.6 PRIVATE source line 25775: text_sensor / 116
template <class Bindings>
inline std::optional<std::string> c8_reduct_slot_7_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  if (!thermia_ctx.runtime.alarms_and_optional.c5do_reduct1_rx_ms || millis()-thermia_ctx.runtime.alarms_and_optional.c5do_reduct1_rx_ms>300000UL ||
      !thermia_ctx.runtime.alarms_and_optional.c5do_reduct2_rx_ms || millis()-thermia_ctx.runtime.alarms_and_optional.c5do_reduct2_rx_ms>300000UL ||
      !thermia_ctx.runtime.alarms_and_optional.c5do_reduct3_rx_ms || millis()-thermia_ctx.runtime.alarms_and_optional.c5do_reduct3_rx_ms>300000UL)
    return {"Loading..."};
  const uint32_t rc05_epoch=thermia_ctx.runtime.session.write_arm_ms;
  const uint32_t rc05_a=thermia_ctx.runtime.alarms_and_optional.c5do_reduct1_rx_ms,rc05_b=thermia_ctx.runtime.alarms_and_optional.c5do_reduct2_rx_ms,rc05_c=thermia_ctx.runtime.alarms_and_optional.c5do_reduct3_rx_ms,rc05_d=0u;
  if (!rc05_epoch || !thermia_ctx.runtime.session.write_active || thermia_ctx.runtime.session.write_stage!=40u ||
      thermia_ctx.runtime.session.main01_m6_session_epoch!=rc05_epoch ||
      thermia_ctx.runtime.session.main01_native_accepted_epoch!=rc05_epoch ||
      (thermia_ctx.runtime.session.main01_m6_session_state!=4u && thermia_ctx.runtime.session.main01_m6_session_state!=5u) ||
      !::thermia_clean::initializers::native_stamp_since_floor(rc05_a,thermia_ctx.runtime.session.native_session_order_floor,millis()) || !::thermia_clean::initializers::native_stamp_since_floor(rc05_b,thermia_ctx.runtime.session.native_session_order_floor,millis()) ||
      !::thermia_clean::initializers::native_stamp_since_floor(rc05_c,thermia_ctx.runtime.session.native_session_order_floor,millis()) || (rc05_d && !::thermia_clean::initializers::native_stamp_since_floor(rc05_d,thermia_ctx.runtime.session.native_session_order_floor,millis())))
    return {"Unavailable - calendar source from previous session"};
  // Avoid all string/date formatting unless source receipt or epoch changed.
  static uint32_t previous_epoch=0u,previous_a=0u,previous_b=0u,previous_c=0u,previous_d=0u;
  if (thermia_ctx.c8_reduct_slot_7->has_state() && thermia_ctx.c8_reduct_slot_7->state.rfind("Unavailable",0u)!=0u &&
      thermia_ctx.c8_reduct_slot_7->state.rfind("Loading",0u)!=0u &&
      previous_epoch==rc05_epoch && previous_a==rc05_a &&
      previous_b==rc05_b && previous_c==rc05_c && previous_d==rc05_d)
    return {};
  previous_epoch=rc05_epoch; previous_a=rc05_a; previous_b=rc05_b;
  previous_c=rc05_c; previous_d=rc05_d;
  auto word = [&](int index) -> uint16_t {
    if (index < 0) return thermia_ctx.runtime.alarms_and_optional.c5do_silent3_words[33 + index];
    if (index < 33) return thermia_ctx.runtime.alarms_and_optional.c5do_reduct1_words[index];
    if (index < 66) return thermia_ctx.runtime.alarms_and_optional.c5do_reduct2_words[index - 33];
    return thermia_ctx.runtime.alarms_and_optional.c5do_reduct3_words[index - 66];
  };
  const unsigned configured = (thermia_ctx.runtime.alarms_and_optional.c5do_reduct3_words[27] >> 6) & 1u;
  const int o = -3 + 72;
  const unsigned mode=word(o), sm=word(o+1), sh=word(o+2), sd=word(o+3), smo=word(o+4), sy=word(o+5);
  const unsigned em=word(o+6), eh=word(o+7), ed=word(o+8), emo=word(o+9), ey=word(o+10), days=word(o+11);
  return {::thermia_clean::initializers::thermia_inline_calendar_formatter(
    configured,mode,sm,sh,sd,smo,sy,em,eh,ed,emo,ey,days)};
}

// Service-dev085.6 PRIVATE source line 25814: text_sensor / 117 / filters / 0
template <class Bindings, class Arg0>
inline std::optional<std::string> c8_reduct_slot_8_filters_0(Bindings& bindings, Arg0& x) {
  static Bindings& thermia_ctx = bindings;
  if (x == thermia_ctx.c8_reduct_slot_8->state) return {};
  return x;
}

// Service-dev085.6 PRIVATE source line 25821: text_sensor / 117
template <class Bindings>
inline std::optional<std::string> c8_reduct_slot_8_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  if (!thermia_ctx.runtime.alarms_and_optional.c5do_reduct1_rx_ms || millis()-thermia_ctx.runtime.alarms_and_optional.c5do_reduct1_rx_ms>300000UL ||
      !thermia_ctx.runtime.alarms_and_optional.c5do_reduct2_rx_ms || millis()-thermia_ctx.runtime.alarms_and_optional.c5do_reduct2_rx_ms>300000UL ||
      !thermia_ctx.runtime.alarms_and_optional.c5do_reduct3_rx_ms || millis()-thermia_ctx.runtime.alarms_and_optional.c5do_reduct3_rx_ms>300000UL)
    return {"Loading..."};
  const uint32_t rc05_epoch=thermia_ctx.runtime.session.write_arm_ms;
  const uint32_t rc05_a=thermia_ctx.runtime.alarms_and_optional.c5do_reduct1_rx_ms,rc05_b=thermia_ctx.runtime.alarms_and_optional.c5do_reduct2_rx_ms,rc05_c=thermia_ctx.runtime.alarms_and_optional.c5do_reduct3_rx_ms,rc05_d=0u;
  if (!rc05_epoch || !thermia_ctx.runtime.session.write_active || thermia_ctx.runtime.session.write_stage!=40u ||
      thermia_ctx.runtime.session.main01_m6_session_epoch!=rc05_epoch ||
      thermia_ctx.runtime.session.main01_native_accepted_epoch!=rc05_epoch ||
      (thermia_ctx.runtime.session.main01_m6_session_state!=4u && thermia_ctx.runtime.session.main01_m6_session_state!=5u) ||
      !::thermia_clean::initializers::native_stamp_since_floor(rc05_a,thermia_ctx.runtime.session.native_session_order_floor,millis()) || !::thermia_clean::initializers::native_stamp_since_floor(rc05_b,thermia_ctx.runtime.session.native_session_order_floor,millis()) ||
      !::thermia_clean::initializers::native_stamp_since_floor(rc05_c,thermia_ctx.runtime.session.native_session_order_floor,millis()) || (rc05_d && !::thermia_clean::initializers::native_stamp_since_floor(rc05_d,thermia_ctx.runtime.session.native_session_order_floor,millis())))
    return {"Unavailable - calendar source from previous session"};
  // Avoid all string/date formatting unless source receipt or epoch changed.
  static uint32_t previous_epoch=0u,previous_a=0u,previous_b=0u,previous_c=0u,previous_d=0u;
  if (thermia_ctx.c8_reduct_slot_8->has_state() && thermia_ctx.c8_reduct_slot_8->state.rfind("Unavailable",0u)!=0u &&
      thermia_ctx.c8_reduct_slot_8->state.rfind("Loading",0u)!=0u &&
      previous_epoch==rc05_epoch && previous_a==rc05_a &&
      previous_b==rc05_b && previous_c==rc05_c && previous_d==rc05_d)
    return {};
  previous_epoch=rc05_epoch; previous_a=rc05_a; previous_b=rc05_b;
  previous_c=rc05_c; previous_d=rc05_d;
  auto word = [&](int index) -> uint16_t {
    if (index < 0) return thermia_ctx.runtime.alarms_and_optional.c5do_silent3_words[33 + index];
    if (index < 33) return thermia_ctx.runtime.alarms_and_optional.c5do_reduct1_words[index];
    if (index < 66) return thermia_ctx.runtime.alarms_and_optional.c5do_reduct2_words[index - 33];
    return thermia_ctx.runtime.alarms_and_optional.c5do_reduct3_words[index - 66];
  };
  const unsigned configured = (thermia_ctx.runtime.alarms_and_optional.c5do_reduct3_words[27] >> 7) & 1u;
  const int o = -3 + 84;
  const unsigned mode=word(o), sm=word(o+1), sh=word(o+2), sd=word(o+3), smo=word(o+4), sy=word(o+5);
  const unsigned em=word(o+6), eh=word(o+7), ed=word(o+8), emo=word(o+9), ey=word(o+10), days=word(o+11);
  return {::thermia_clean::initializers::thermia_inline_calendar_formatter(
    configured,mode,sm,sh,sd,smo,sy,em,eh,ed,emo,ey,days)};
}

// Service-dev085.6 PRIVATE source line 25864: text_sensor / 118 / filters / 0
template <class Bindings, class Arg0>
inline std::optional<std::string> c5do_alarm_active_summary_filters_0(Bindings& bindings, Arg0& x) {
  static Bindings& thermia_ctx = bindings;
  if (x == thermia_ctx.c5do_alarm_active_summary->state) return {};
  return x;
}

// Service-dev085.6 PRIVATE source line 25868: text_sensor / 118
template <class Bindings>
inline std::optional<std::string> c5do_alarm_active_summary_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  const uint32_t now=millis(), received=thermia_ctx.runtime.alarms_and_optional.passive_alarm_ms[0];
  if(!received) return {"WAITING / no passive controller 085F received"};
  if(!::thermia_clean::initializers::passive_alarm_fresh(received,now,thermia_ctx.runtime.transport.thermia_last_valid_frame_ms,thermia_ctx.runtime.transport.thermia_last_s02_ms,300000u))
    return {"STALE / last passive 085F or controller bus expired"};
  char buf[144];
  snprintf(buf,sizeof(buf),"RAW 085F=%04X 0860=%04X 0861=%04X 0862=%04X 0863=%04X",
    unsigned(thermia_ctx.runtime.alarms_and_optional.passive_alarm_flags[0]),unsigned(thermia_ctx.runtime.alarms_and_optional.passive_alarm_flags[1]),unsigned(thermia_ctx.runtime.alarms_and_optional.passive_alarm_flags[2]),unsigned(thermia_ctx.runtime.alarms_and_optional.passive_alarm_flags[3]),unsigned(thermia_ctx.runtime.alarms_and_optional.passive_alarm_flags[4]));
  return {std::string(buf)};
}

// Service-dev085.6 PRIVATE source line 25886: text_sensor / 119 / filters / 0
template <class Bindings, class Arg0>
inline std::optional<std::string> c5do_history_record_1_filters_0(Bindings& bindings, Arg0& x) {
  static Bindings& thermia_ctx = bindings;
  if (x == thermia_ctx.c5do_history_record_1->state) return {};
  return x;
}

// Service-dev085.6 PRIVATE source line 25890: text_sensor / 119
template <class Bindings>
inline std::optional<std::string> c5do_history_record_1_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  const auto src=::thermia_clean::initializers::thermia_inline_history_source(
    thermia_ctx.runtime.alarms_and_optional.passive_alarm_ms[1],millis(),thermia_ctx.runtime.transport.thermia_last_valid_frame_ms,thermia_ctx.runtime.transport.thermia_last_s02_ms,
    ::thermia_clean::initializers::passive_alarm_profile(thermia_ctx.runtime.alarms_and_optional.passive_alarm_identity));
  if (src!=uint8_t(4))
    return {src==uint8_t(0) ||
            src==uint8_t(1) ?
            "Unavailable / history page stale" :
            src==uint8_t(3) ?
            "Unavailable / controller bus stale" :
            "Unavailable / XTR profile not observed"};
  return {::thermia_clean::initializers::thermia_inline_history_format(thermia_ctx.runtime.alarms_and_optional.passive_alarm_history,0u,true)};
}

// Service-dev085.6 PRIVATE source line 25911: text_sensor / 120 / filters / 0
template <class Bindings, class Arg0>
inline std::optional<std::string> c5do_history_record_2_filters_0(Bindings& bindings, Arg0& x) {
  static Bindings& thermia_ctx = bindings;
  if (x == thermia_ctx.c5do_history_record_2->state) return {};
  return x;
}

// Service-dev085.6 PRIVATE source line 25915: text_sensor / 120
template <class Bindings>
inline std::optional<std::string> c5do_history_record_2_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  const auto src=::thermia_clean::initializers::thermia_inline_history_source(
    thermia_ctx.runtime.alarms_and_optional.passive_alarm_ms[1],millis(),thermia_ctx.runtime.transport.thermia_last_valid_frame_ms,thermia_ctx.runtime.transport.thermia_last_s02_ms,
    ::thermia_clean::initializers::passive_alarm_profile(thermia_ctx.runtime.alarms_and_optional.passive_alarm_identity));
  if (src!=uint8_t(4))
    return {src==uint8_t(0) ||
            src==uint8_t(1) ?
            "Unavailable / history page stale" :
            src==uint8_t(3) ?
            "Unavailable / controller bus stale" :
            "Unavailable / XTR profile not observed"};
  return {::thermia_clean::initializers::thermia_inline_history_format(thermia_ctx.runtime.alarms_and_optional.passive_alarm_history,1u,true)};
}

// Service-dev085.6 PRIVATE source line 25936: text_sensor / 121 / filters / 0
template <class Bindings, class Arg0>
inline std::optional<std::string> c5do_history_record_3_filters_0(Bindings& bindings, Arg0& x) {
  static Bindings& thermia_ctx = bindings;
  if (x == thermia_ctx.c5do_history_record_3->state) return {};
  return x;
}

// Service-dev085.6 PRIVATE source line 25940: text_sensor / 121
template <class Bindings>
inline std::optional<std::string> c5do_history_record_3_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  const auto src=::thermia_clean::initializers::thermia_inline_history_source(
    thermia_ctx.runtime.alarms_and_optional.passive_alarm_ms[1],millis(),thermia_ctx.runtime.transport.thermia_last_valid_frame_ms,thermia_ctx.runtime.transport.thermia_last_s02_ms,
    ::thermia_clean::initializers::passive_alarm_profile(thermia_ctx.runtime.alarms_and_optional.passive_alarm_identity));
  if (src!=uint8_t(4))
    return {src==uint8_t(0) ||
            src==uint8_t(1) ?
            "Unavailable / history page stale" :
            src==uint8_t(3) ?
            "Unavailable / controller bus stale" :
            "Unavailable / XTR profile not observed"};
  return {::thermia_clean::initializers::thermia_inline_history_format(thermia_ctx.runtime.alarms_and_optional.passive_alarm_history,2u,true)};
}

// Service-dev085.6 PRIVATE source line 25961: text_sensor / 122 / filters / 0
template <class Bindings, class Arg0>
inline std::optional<std::string> c5do_history_record_4_filters_0(Bindings& bindings, Arg0& x) {
  static Bindings& thermia_ctx = bindings;
  if (x == thermia_ctx.c5do_history_record_4->state) return {};
  return x;
}

// Service-dev085.6 PRIVATE source line 25965: text_sensor / 122
template <class Bindings>
inline std::optional<std::string> c5do_history_record_4_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  const auto src=::thermia_clean::initializers::thermia_inline_history_source(
    thermia_ctx.runtime.alarms_and_optional.passive_alarm_ms[1],millis(),thermia_ctx.runtime.transport.thermia_last_valid_frame_ms,thermia_ctx.runtime.transport.thermia_last_s02_ms,
    ::thermia_clean::initializers::passive_alarm_profile(thermia_ctx.runtime.alarms_and_optional.passive_alarm_identity));
  if (src!=uint8_t(4))
    return {src==uint8_t(0) ||
            src==uint8_t(1) ?
            "Unavailable / history page stale" :
            src==uint8_t(3) ?
            "Unavailable / controller bus stale" :
            "Unavailable / XTR profile not observed"};
  return {::thermia_clean::initializers::thermia_inline_history_format(thermia_ctx.runtime.alarms_and_optional.passive_alarm_history,3u,true)};
}

// Service-dev085.6 PRIVATE source line 25986: text_sensor / 123 / filters / 0
template <class Bindings, class Arg0>
inline std::optional<std::string> c5do_history_record_5_filters_0(Bindings& bindings, Arg0& x) {
  static Bindings& thermia_ctx = bindings;
  if (x == thermia_ctx.c5do_history_record_5->state) return {};
  return x;
}

// Service-dev085.6 PRIVATE source line 25990: text_sensor / 123
template <class Bindings>
inline std::optional<std::string> c5do_history_record_5_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  const auto src=::thermia_clean::initializers::thermia_inline_history_source(
    thermia_ctx.runtime.alarms_and_optional.passive_alarm_ms[1],millis(),thermia_ctx.runtime.transport.thermia_last_valid_frame_ms,thermia_ctx.runtime.transport.thermia_last_s02_ms,
    ::thermia_clean::initializers::passive_alarm_profile(thermia_ctx.runtime.alarms_and_optional.passive_alarm_identity));
  if (src!=uint8_t(4))
    return {src==uint8_t(0) ||
            src==uint8_t(1) ?
            "Unavailable / history page stale" :
            src==uint8_t(3) ?
            "Unavailable / controller bus stale" :
            "Unavailable / XTR profile not observed"};
  return {::thermia_clean::initializers::thermia_inline_history_format(thermia_ctx.runtime.alarms_and_optional.passive_alarm_history,4u,true)};
}

// Service-dev085.6 PRIVATE source line 26011: text_sensor / 124 / filters / 0
template <class Bindings, class Arg0>
inline std::optional<std::string> c5do_history_record_6_filters_0(Bindings& bindings, Arg0& x) {
  static Bindings& thermia_ctx = bindings;
  if (x == thermia_ctx.c5do_history_record_6->state) return {};
  return x;
}

// Service-dev085.6 PRIVATE source line 26015: text_sensor / 124
template <class Bindings>
inline std::optional<std::string> c5do_history_record_6_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  const auto src=::thermia_clean::initializers::thermia_inline_history_source(
    thermia_ctx.runtime.alarms_and_optional.passive_alarm_ms[1],millis(),thermia_ctx.runtime.transport.thermia_last_valid_frame_ms,thermia_ctx.runtime.transport.thermia_last_s02_ms,
    ::thermia_clean::initializers::passive_alarm_profile(thermia_ctx.runtime.alarms_and_optional.passive_alarm_identity));
  if (src!=uint8_t(4))
    return {src==uint8_t(0) ||
            src==uint8_t(1) ?
            "Unavailable / history page stale" :
            src==uint8_t(3) ?
            "Unavailable / controller bus stale" :
            "Unavailable / XTR profile not observed"};
  return {::thermia_clean::initializers::thermia_inline_history_format(thermia_ctx.runtime.alarms_and_optional.passive_alarm_history,5u,true)};
}

// Service-dev085.6 PRIVATE source line 26036: text_sensor / 125 / filters / 0
template <class Bindings, class Arg0>
inline std::optional<std::string> c5do_history_record_7_filters_0(Bindings& bindings, Arg0& x) {
  static Bindings& thermia_ctx = bindings;
  if (x == thermia_ctx.c5do_history_record_7->state) return {};
  return x;
}

// Service-dev085.6 PRIVATE source line 26040: text_sensor / 125
template <class Bindings>
inline std::optional<std::string> c5do_history_record_7_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  const auto src=::thermia_clean::initializers::thermia_inline_history_source(
    thermia_ctx.runtime.alarms_and_optional.passive_alarm_ms[1],millis(),thermia_ctx.runtime.transport.thermia_last_valid_frame_ms,thermia_ctx.runtime.transport.thermia_last_s02_ms,
    ::thermia_clean::initializers::passive_alarm_profile(thermia_ctx.runtime.alarms_and_optional.passive_alarm_identity));
  if (src!=uint8_t(4))
    return {src==uint8_t(0) ||
            src==uint8_t(1) ?
            "Unavailable / history page stale" :
            src==uint8_t(3) ?
            "Unavailable / controller bus stale" :
            "Unavailable / XTR profile not observed"};
  return {::thermia_clean::initializers::thermia_inline_history_format(thermia_ctx.runtime.alarms_and_optional.passive_alarm_history,6u,true)};
}

// Service-dev085.6 PRIVATE source line 26061: text_sensor / 126 / filters / 0
template <class Bindings, class Arg0>
inline std::optional<std::string> c5do_history_record_8_filters_0(Bindings& bindings, Arg0& x) {
  static Bindings& thermia_ctx = bindings;
  if (x == thermia_ctx.c5do_history_record_8->state) return {};
  return x;
}

// Service-dev085.6 PRIVATE source line 26065: text_sensor / 126
template <class Bindings>
inline std::optional<std::string> c5do_history_record_8_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  const auto src=::thermia_clean::initializers::thermia_inline_history_source(
    thermia_ctx.runtime.alarms_and_optional.passive_alarm_ms[1],millis(),thermia_ctx.runtime.transport.thermia_last_valid_frame_ms,thermia_ctx.runtime.transport.thermia_last_s02_ms,
    ::thermia_clean::initializers::passive_alarm_profile(thermia_ctx.runtime.alarms_and_optional.passive_alarm_identity));
  if (src!=uint8_t(4))
    return {src==uint8_t(0) ||
            src==uint8_t(1) ?
            "Unavailable / history page stale" :
            src==uint8_t(3) ?
            "Unavailable / controller bus stale" :
            "Unavailable / XTR profile not observed"};
  return {::thermia_clean::initializers::thermia_inline_history_format(thermia_ctx.runtime.alarms_and_optional.passive_alarm_history,7u,true)};
}

// Service-dev085.6 PRIVATE source line 26086: text_sensor / 127 / filters / 0
template <class Bindings, class Arg0>
inline std::optional<std::string> c5do_history_record_9_filters_0(Bindings& bindings, Arg0& x) {
  static Bindings& thermia_ctx = bindings;
  if (x == thermia_ctx.c5do_history_record_9->state) return {};
  return x;
}

// Service-dev085.6 PRIVATE source line 26090: text_sensor / 127
template <class Bindings>
inline std::optional<std::string> c5do_history_record_9_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  const auto src=::thermia_clean::initializers::thermia_inline_history_source(
    thermia_ctx.runtime.alarms_and_optional.passive_alarm_ms[1],millis(),thermia_ctx.runtime.transport.thermia_last_valid_frame_ms,thermia_ctx.runtime.transport.thermia_last_s02_ms,
    ::thermia_clean::initializers::passive_alarm_profile(thermia_ctx.runtime.alarms_and_optional.passive_alarm_identity));
  if (src!=uint8_t(4))
    return {src==uint8_t(0) ||
            src==uint8_t(1) ?
            "Unavailable / history page stale" :
            src==uint8_t(3) ?
            "Unavailable / controller bus stale" :
            "Unavailable / XTR profile not observed"};
  return {::thermia_clean::initializers::thermia_inline_history_format(thermia_ctx.runtime.alarms_and_optional.passive_alarm_history,8u,true)};
}

// Service-dev085.6 PRIVATE source line 26111: text_sensor / 128 / filters / 0
template <class Bindings, class Arg0>
inline std::optional<std::string> c5do_history_record_10_filters_0(Bindings& bindings, Arg0& x) {
  static Bindings& thermia_ctx = bindings;
  if (x == thermia_ctx.c5do_history_record_10->state) return {};
  return x;
}

// Service-dev085.6 PRIVATE source line 26115: text_sensor / 128
template <class Bindings>
inline std::optional<std::string> c5do_history_record_10_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  const auto src=::thermia_clean::initializers::thermia_inline_history_source(
    thermia_ctx.runtime.alarms_and_optional.passive_alarm_ms[1],millis(),thermia_ctx.runtime.transport.thermia_last_valid_frame_ms,thermia_ctx.runtime.transport.thermia_last_s02_ms,
    ::thermia_clean::initializers::passive_alarm_profile(thermia_ctx.runtime.alarms_and_optional.passive_alarm_identity));
  if (src!=uint8_t(4))
    return {src==uint8_t(0) ||
            src==uint8_t(1) ?
            "Unavailable / history page stale" :
            src==uint8_t(3) ?
            "Unavailable / controller bus stale" :
            "Unavailable / XTR profile not observed"};
  return {::thermia_clean::initializers::thermia_inline_history_format(thermia_ctx.runtime.alarms_and_optional.passive_alarm_history,9u,true)};
}

// Service-dev085.6 PRIVATE source line 26134: text_sensor / 129 / filters / 0
template <class Bindings, class Arg0>
inline std::optional<std::string> c5do_alarm_active_decoded_filters_0(Bindings& bindings, Arg0& x) {
  static Bindings& thermia_ctx = bindings;
  if (x == thermia_ctx.c5do_alarm_active_decoded->state) return {};
  return x;
}

// Service-dev085.6 PRIVATE source line 26138: text_sensor / 129
template <class Bindings>
inline std::optional<std::string> c5do_alarm_active_decoded_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  const uint32_t now=millis();
  const bool profile=::thermia_clean::initializers::passive_alarm_profile(thermia_ctx.runtime.alarms_and_optional.passive_alarm_identity);
  auto fresh=[&](unsigned i,uint32_t ttl=300000u){return ::thermia_clean::initializers::passive_alarm_fresh(thermia_ctx.runtime.alarms_and_optional.passive_alarm_ms[i],now,thermia_ctx.runtime.transport.thermia_last_valid_frame_ms,thermia_ctx.runtime.transport.thermia_last_s02_ms,ttl);};
  bool flags_ok=profile && fresh(0u);
  for(auto w:thermia_ctx.runtime.alarms_and_optional.passive_alarm_flags) if(w==0xFFFFu) flags_ok=false;
  const bool odu_known=profile && fresh(2u) && thermia_ctx.runtime.alarms_and_optional.passive_alarm_odu!=0xFFFFu;
  const bool odu_down=odu_known && (thermia_ctx.runtime.alarms_and_optional.passive_alarm_odu&0x0400u)!=0u;
  if(!flags_ok) {
    if(odu_down) return {"Outdoor compressor down / 085F unavailable"};
    if(!profile) return {"Alarm status unknown / XTR profile not observed"};
    return {"Alarm status unknown / 085F missing, stale or invalid"};
  }
  const uint16_t words[5]={thermia_ctx.runtime.alarms_and_optional.passive_alarm_flags[0],thermia_ctx.runtime.alarms_and_optional.passive_alarm_flags[1],thermia_ctx.runtime.alarms_and_optional.passive_alarm_flags[2],thermia_ctx.runtime.alarms_and_optional.passive_alarm_flags[3],thermia_ctx.runtime.alarms_and_optional.passive_alarm_flags[4]};
  const auto format_alarms=[](const uint16_t (&words)[5], bool odu_known, bool odu_down) -> std::string {
    struct NamedBit {uint16_t reg; uint8_t bit; const char *description;};
    // Each known flag/name is source-backed. OEM additional configuration
    // conditions (1353, 1333, 1331 and 2151) are NOT in this live page.
    static const NamedBit known[] = {
      {2143u,2u,"Auxiliary heater fault"},
      {2143u,10u,"Condenser circulation pump fault"},
      {2143u,11u,"Heating system circulation pump fault"},
      {2143u,12u,"Circulation pump fault"},
      {2143u,13u,"Outdoor temperature sensor fault"},
      {2143u,14u,"Tank temperature sensor fault (EQ only)"},
      {2143u,15u,"Supply line temperature sensor fault"},
      {2144u,0u,"System supply temperature sensor fault"},
      {2144u,1u,"Return line temperature sensor fault"},
      {2144u,2u,"Four-way valve issue"},
      {2144u,3u,"Buffer tank sensor fault"},
      {2144u,5u,"Hot water temperature sensor fault"},
      {2144u,6u,"Hot water tank top sensor fault"},
      {2144u,9u,"Condenser inlet sensor flag (SPLIT condition unverified)"},
      {2144u,10u,"Condenser outlet sensor flag (SPLIT condition unverified)"},
      {2144u,11u,"REF1 sensor flag (SPLIT condition unverified)"},
      {2144u,13u,"Outdoor compressor alarm"},
      {2144u,14u,"Outdoor unit alarm"},
      {2144u,15u,"Outdoor communication kit alarm"},
      {2145u,1u,"Room temperature sensor fault"},
      {2145u,2u,"Unsupported old HUB card version"},
      {2145u,3u,"Distribution circuit 1 sensor fault"},
      {2145u,4u,"Distribution circuit 2 sensor flag (config unverified)"},
      {2145u,5u,"Pool sensor flag (config unverified)"},
      {2145u,7u,"Outdoor unit compatibility flag (condition unverified)"},
      {2145u,8u,"Indoor I/O HUB communication fault"},
      {2145u,9u,"Communication kit communication fault"},
      {2145u,10u,"Expansion card communication fault"},
      {2145u,11u,"Internet gateway communication issue"},
    };
    // OEM formula 2143.10 requires NOT 2143.9;
    // OEM formula 2143.12 requires NOT 2144.4.
    const bool condenser_condition=(words[0]&0x0200u)==0u;
    const bool circulation_condition=(words[1]&0x0010u)==0u;
    unsigned total=0u, hidden=0u;
    std::string display="";
    for (unsigned i=0u;i<5u;i++) for (unsigned bit=0u;bit<16u;bit++) {
      if ((words[i] & (uint16_t(1u)<<bit))==0u) continue;
      const unsigned reg=2143u+i;
      // 2143.9 and 2144.4 are OEM alarm-condition inputs, not alarm
      // definitions: never present them as independent unknown faults.
      if (reg==2143u && bit==9u) continue;
      if (reg==2144u && bit==4u) continue;
      if (reg==2143u && bit==10u && !condenser_condition) continue;
      if (reg==2143u && bit==12u && !circulation_condition) continue;
      const char *label=nullptr;
      for (const auto &entry : known)
        if (entry.reg==reg && entry.bit==bit) {label=entry.description;break;}
      char unmapped[40];
      if (!label) {
        snprintf(unmapped,sizeof(unmapped),"Unmapped OEM flag %u.%u",reg,bit);
        label=unmapped;
      }
      const std::string piece=(total==0u?"":"; ")+std::string(label);
      ++total;
      if (display.size()+piece.size()<=196u && hidden==0u) display+=piece;
      else ++hidden;
    }
    if (odu_down) {
      const std::string piece=(total==0u?"":"; ")+std::string("Outdoor compressor down");
      ++total;
      if (display.size()+piece.size()<=196u && hidden==0u) display+=piece;
      else ++hidden;
    }
    if (total==0u) return odu_known ? "No active alarm" : "No active 085F alarm / outdoor compressor status unknown";
    // A locally observed 2145.11 connectivity bit does not prove a
    // heat-pump operating fault; show exactly what OEM reports.
    if (!odu_down && total==1u && (words[2]&0x0800u)!=0u &&
        words[0]==0u && words[1]==0u && words[2]==0x0800u &&
        words[3]==0u && words[4]==0u)
      return "Internet gateway communication issue (only 085F flag; heat pump status unverified)";
    if (hidden) {
      char tail[48];
      snprintf(tail,sizeof(tail)," (+%u more; see raw 085F)",hidden);
      display+=tail;
    }
    return display;
  };
  return {format_alarms(words,odu_known,odu_down)};
}

// Service-dev085.6 PRIVATE source line 26243: text_sensor / 130 / filters / 0
template <class Bindings, class Arg0>
inline std::optional<std::string> svc62_fault_display_0_filters_0(Bindings& bindings, Arg0& x) {
  static Bindings& thermia_ctx = bindings;
  if (x == thermia_ctx.svc62_fault_display_0->state) return {};
  return x;
}

// Service-dev085.6 PRIVATE source line 26246: text_sensor / 130
template <class Bindings>
inline std::optional<std::string> svc62_fault_display_0_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  const uint32_t now=millis();
  const bool profile=::thermia_clean::initializers::passive_alarm_profile(thermia_ctx.runtime.alarms_and_optional.passive_alarm_identity);
  auto fresh=[&](unsigned i,uint32_t ttl=300000u){return ::thermia_clean::initializers::passive_alarm_fresh(thermia_ctx.runtime.alarms_and_optional.passive_alarm_ms[i],now,thermia_ctx.runtime.transport.thermia_last_valid_frame_ms,thermia_ctx.runtime.transport.thermia_last_s02_ms,ttl);};
  bool flags_ok=profile && fresh(0u);
  for(auto w:thermia_ctx.runtime.alarms_and_optional.passive_alarm_flags) if(w==0xFFFFu) flags_ok=false;
  if(!flags_ok) return {"Alarm status unavailable / no fresh mapped 085F snapshot"};
  if((thermia_ctx.runtime.alarms_and_optional.passive_alarm_flags[1] & (1u<<15u))==0u) return {"No active outdoor communication kit fault flag (085F)"};
  if(!fresh(3u,60000u) || !fresh(0u,60000u) || thermia_ctx.runtime.alarms_and_optional.passive_alarm_codes[0u]==0xFFFFu)
    return {"Outdoor Communication Kit Fault / fault code unavailable or stale"};
  return {::thermia_clean::initializers::svc62_fault_text(thermia_ctx.runtime.alarms_and_optional.passive_alarm_codes[0u])};
}

// Service-dev085.6 PRIVATE source line 26264: text_sensor / 131 / filters / 0
template <class Bindings, class Arg0>
inline std::optional<std::string> svc62_fault_display_1_filters_0(Bindings& bindings, Arg0& x) {
  static Bindings& thermia_ctx = bindings;
  if (x == thermia_ctx.svc62_fault_display_1->state) return {};
  return x;
}

// Service-dev085.6 PRIVATE source line 26267: text_sensor / 131
template <class Bindings>
inline std::optional<std::string> svc62_fault_display_1_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  const uint32_t now=millis();
  const bool profile=::thermia_clean::initializers::passive_alarm_profile(thermia_ctx.runtime.alarms_and_optional.passive_alarm_identity);
  auto fresh=[&](unsigned i,uint32_t ttl=300000u){return ::thermia_clean::initializers::passive_alarm_fresh(thermia_ctx.runtime.alarms_and_optional.passive_alarm_ms[i],now,thermia_ctx.runtime.transport.thermia_last_valid_frame_ms,thermia_ctx.runtime.transport.thermia_last_s02_ms,ttl);};
  bool flags_ok=profile && fresh(0u);
  for(auto w:thermia_ctx.runtime.alarms_and_optional.passive_alarm_flags) if(w==0xFFFFu) flags_ok=false;
  if(!flags_ok) return {"Alarm status unavailable / no fresh mapped 085F snapshot"};
  if((thermia_ctx.runtime.alarms_and_optional.passive_alarm_flags[1] & (1u<<14u))==0u) return {"No active outdoor unit fault flag (085F)"};
  if(!fresh(3u,60000u) || !fresh(0u,60000u) || thermia_ctx.runtime.alarms_and_optional.passive_alarm_codes[1u]==0xFFFFu)
    return {"Outdoor Unit Fault / fault code unavailable or stale"};
  return {::thermia_clean::initializers::svc62_fault_text(thermia_ctx.runtime.alarms_and_optional.passive_alarm_codes[1u])};
}

// Service-dev085.6 PRIVATE source line 26285: text_sensor / 132 / filters / 0
template <class Bindings, class Arg0>
inline std::optional<std::string> c5do_history_display_1_filters_0(Bindings& bindings, Arg0& x) {
  static Bindings& thermia_ctx = bindings;
  if (x == thermia_ctx.c5do_history_display_1->state) return {};
  return x;
}

// Service-dev085.6 PRIVATE source line 26289: text_sensor / 132
template <class Bindings>
inline std::optional<std::string> c5do_history_display_1_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  const auto src=::thermia_clean::initializers::thermia_inline_history_source(
    thermia_ctx.runtime.alarms_and_optional.passive_alarm_ms[1],millis(),thermia_ctx.runtime.transport.thermia_last_valid_frame_ms,thermia_ctx.runtime.transport.thermia_last_s02_ms,
    ::thermia_clean::initializers::passive_alarm_profile(thermia_ctx.runtime.alarms_and_optional.passive_alarm_identity));
  if (src==uint8_t(0))
    return {"History unavailable / no controller history received"};
  if (src==uint8_t(1))
    return {"History unavailable / last controller history expired"};
  if (src==uint8_t(2))
    return {"History unavailable / XTR profile not observed"};
  if (src==uint8_t(3))
    return {"History unavailable / controller bus stale"};
  return {::thermia_clean::initializers::thermia_inline_history_format(thermia_ctx.runtime.alarms_and_optional.passive_alarm_history,0u,false)};
}

// Service-dev085.6 PRIVATE source line 26309: text_sensor / 133 / filters / 0
template <class Bindings, class Arg0>
inline std::optional<std::string> c5do_history_display_2_filters_0(Bindings& bindings, Arg0& x) {
  static Bindings& thermia_ctx = bindings;
  if (x == thermia_ctx.c5do_history_display_2->state) return {};
  return x;
}

// Service-dev085.6 PRIVATE source line 26313: text_sensor / 133
template <class Bindings>
inline std::optional<std::string> c5do_history_display_2_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  const auto src=::thermia_clean::initializers::thermia_inline_history_source(
    thermia_ctx.runtime.alarms_and_optional.passive_alarm_ms[1],millis(),thermia_ctx.runtime.transport.thermia_last_valid_frame_ms,thermia_ctx.runtime.transport.thermia_last_s02_ms,
    ::thermia_clean::initializers::passive_alarm_profile(thermia_ctx.runtime.alarms_and_optional.passive_alarm_identity));
  if (src==uint8_t(0))
    return {"History unavailable / no controller history received"};
  if (src==uint8_t(1))
    return {"History unavailable / last controller history expired"};
  if (src==uint8_t(2))
    return {"History unavailable / XTR profile not observed"};
  if (src==uint8_t(3))
    return {"History unavailable / controller bus stale"};
  return {::thermia_clean::initializers::thermia_inline_history_format(thermia_ctx.runtime.alarms_and_optional.passive_alarm_history,1u,false)};
}

// Service-dev085.6 PRIVATE source line 26333: text_sensor / 134 / filters / 0
template <class Bindings, class Arg0>
inline std::optional<std::string> c5do_history_display_3_filters_0(Bindings& bindings, Arg0& x) {
  static Bindings& thermia_ctx = bindings;
  if (x == thermia_ctx.c5do_history_display_3->state) return {};
  return x;
}

// Service-dev085.6 PRIVATE source line 26337: text_sensor / 134
template <class Bindings>
inline std::optional<std::string> c5do_history_display_3_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  const auto src=::thermia_clean::initializers::thermia_inline_history_source(
    thermia_ctx.runtime.alarms_and_optional.passive_alarm_ms[1],millis(),thermia_ctx.runtime.transport.thermia_last_valid_frame_ms,thermia_ctx.runtime.transport.thermia_last_s02_ms,
    ::thermia_clean::initializers::passive_alarm_profile(thermia_ctx.runtime.alarms_and_optional.passive_alarm_identity));
  if (src==uint8_t(0))
    return {"History unavailable / no controller history received"};
  if (src==uint8_t(1))
    return {"History unavailable / last controller history expired"};
  if (src==uint8_t(2))
    return {"History unavailable / XTR profile not observed"};
  if (src==uint8_t(3))
    return {"History unavailable / controller bus stale"};
  return {::thermia_clean::initializers::thermia_inline_history_format(thermia_ctx.runtime.alarms_and_optional.passive_alarm_history,2u,false)};
}

// Service-dev085.6 PRIVATE source line 26357: text_sensor / 135 / filters / 0
template <class Bindings, class Arg0>
inline std::optional<std::string> c5do_history_display_4_filters_0(Bindings& bindings, Arg0& x) {
  static Bindings& thermia_ctx = bindings;
  if (x == thermia_ctx.c5do_history_display_4->state) return {};
  return x;
}

// Service-dev085.6 PRIVATE source line 26361: text_sensor / 135
template <class Bindings>
inline std::optional<std::string> c5do_history_display_4_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  const auto src=::thermia_clean::initializers::thermia_inline_history_source(
    thermia_ctx.runtime.alarms_and_optional.passive_alarm_ms[1],millis(),thermia_ctx.runtime.transport.thermia_last_valid_frame_ms,thermia_ctx.runtime.transport.thermia_last_s02_ms,
    ::thermia_clean::initializers::passive_alarm_profile(thermia_ctx.runtime.alarms_and_optional.passive_alarm_identity));
  if (src==uint8_t(0))
    return {"History unavailable / no controller history received"};
  if (src==uint8_t(1))
    return {"History unavailable / last controller history expired"};
  if (src==uint8_t(2))
    return {"History unavailable / XTR profile not observed"};
  if (src==uint8_t(3))
    return {"History unavailable / controller bus stale"};
  return {::thermia_clean::initializers::thermia_inline_history_format(thermia_ctx.runtime.alarms_and_optional.passive_alarm_history,3u,false)};
}

// Service-dev085.6 PRIVATE source line 26381: text_sensor / 136 / filters / 0
template <class Bindings, class Arg0>
inline std::optional<std::string> c5do_history_display_5_filters_0(Bindings& bindings, Arg0& x) {
  static Bindings& thermia_ctx = bindings;
  if (x == thermia_ctx.c5do_history_display_5->state) return {};
  return x;
}

// Service-dev085.6 PRIVATE source line 26385: text_sensor / 136
template <class Bindings>
inline std::optional<std::string> c5do_history_display_5_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  const auto src=::thermia_clean::initializers::thermia_inline_history_source(
    thermia_ctx.runtime.alarms_and_optional.passive_alarm_ms[1],millis(),thermia_ctx.runtime.transport.thermia_last_valid_frame_ms,thermia_ctx.runtime.transport.thermia_last_s02_ms,
    ::thermia_clean::initializers::passive_alarm_profile(thermia_ctx.runtime.alarms_and_optional.passive_alarm_identity));
  if (src==uint8_t(0))
    return {"History unavailable / no controller history received"};
  if (src==uint8_t(1))
    return {"History unavailable / last controller history expired"};
  if (src==uint8_t(2))
    return {"History unavailable / XTR profile not observed"};
  if (src==uint8_t(3))
    return {"History unavailable / controller bus stale"};
  return {::thermia_clean::initializers::thermia_inline_history_format(thermia_ctx.runtime.alarms_and_optional.passive_alarm_history,4u,false)};
}

// Service-dev085.6 PRIVATE source line 26405: text_sensor / 137 / filters / 0
template <class Bindings, class Arg0>
inline std::optional<std::string> c5do_history_display_6_filters_0(Bindings& bindings, Arg0& x) {
  static Bindings& thermia_ctx = bindings;
  if (x == thermia_ctx.c5do_history_display_6->state) return {};
  return x;
}

// Service-dev085.6 PRIVATE source line 26409: text_sensor / 137
template <class Bindings>
inline std::optional<std::string> c5do_history_display_6_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  const auto src=::thermia_clean::initializers::thermia_inline_history_source(
    thermia_ctx.runtime.alarms_and_optional.passive_alarm_ms[1],millis(),thermia_ctx.runtime.transport.thermia_last_valid_frame_ms,thermia_ctx.runtime.transport.thermia_last_s02_ms,
    ::thermia_clean::initializers::passive_alarm_profile(thermia_ctx.runtime.alarms_and_optional.passive_alarm_identity));
  if (src==uint8_t(0))
    return {"History unavailable / no controller history received"};
  if (src==uint8_t(1))
    return {"History unavailable / last controller history expired"};
  if (src==uint8_t(2))
    return {"History unavailable / XTR profile not observed"};
  if (src==uint8_t(3))
    return {"History unavailable / controller bus stale"};
  return {::thermia_clean::initializers::thermia_inline_history_format(thermia_ctx.runtime.alarms_and_optional.passive_alarm_history,5u,false)};
}

// Service-dev085.6 PRIVATE source line 26429: text_sensor / 138 / filters / 0
template <class Bindings, class Arg0>
inline std::optional<std::string> c5do_history_display_7_filters_0(Bindings& bindings, Arg0& x) {
  static Bindings& thermia_ctx = bindings;
  if (x == thermia_ctx.c5do_history_display_7->state) return {};
  return x;
}

// Service-dev085.6 PRIVATE source line 26433: text_sensor / 138
template <class Bindings>
inline std::optional<std::string> c5do_history_display_7_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  const auto src=::thermia_clean::initializers::thermia_inline_history_source(
    thermia_ctx.runtime.alarms_and_optional.passive_alarm_ms[1],millis(),thermia_ctx.runtime.transport.thermia_last_valid_frame_ms,thermia_ctx.runtime.transport.thermia_last_s02_ms,
    ::thermia_clean::initializers::passive_alarm_profile(thermia_ctx.runtime.alarms_and_optional.passive_alarm_identity));
  if (src==uint8_t(0))
    return {"History unavailable / no controller history received"};
  if (src==uint8_t(1))
    return {"History unavailable / last controller history expired"};
  if (src==uint8_t(2))
    return {"History unavailable / XTR profile not observed"};
  if (src==uint8_t(3))
    return {"History unavailable / controller bus stale"};
  return {::thermia_clean::initializers::thermia_inline_history_format(thermia_ctx.runtime.alarms_and_optional.passive_alarm_history,6u,false)};
}

// Service-dev085.6 PRIVATE source line 26453: text_sensor / 139 / filters / 0
template <class Bindings, class Arg0>
inline std::optional<std::string> c5do_history_display_8_filters_0(Bindings& bindings, Arg0& x) {
  static Bindings& thermia_ctx = bindings;
  if (x == thermia_ctx.c5do_history_display_8->state) return {};
  return x;
}

// Service-dev085.6 PRIVATE source line 26457: text_sensor / 139
template <class Bindings>
inline std::optional<std::string> c5do_history_display_8_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  const auto src=::thermia_clean::initializers::thermia_inline_history_source(
    thermia_ctx.runtime.alarms_and_optional.passive_alarm_ms[1],millis(),thermia_ctx.runtime.transport.thermia_last_valid_frame_ms,thermia_ctx.runtime.transport.thermia_last_s02_ms,
    ::thermia_clean::initializers::passive_alarm_profile(thermia_ctx.runtime.alarms_and_optional.passive_alarm_identity));
  if (src==uint8_t(0))
    return {"History unavailable / no controller history received"};
  if (src==uint8_t(1))
    return {"History unavailable / last controller history expired"};
  if (src==uint8_t(2))
    return {"History unavailable / XTR profile not observed"};
  if (src==uint8_t(3))
    return {"History unavailable / controller bus stale"};
  return {::thermia_clean::initializers::thermia_inline_history_format(thermia_ctx.runtime.alarms_and_optional.passive_alarm_history,7u,false)};
}

// Service-dev085.6 PRIVATE source line 26477: text_sensor / 140 / filters / 0
template <class Bindings, class Arg0>
inline std::optional<std::string> c5do_history_display_9_filters_0(Bindings& bindings, Arg0& x) {
  static Bindings& thermia_ctx = bindings;
  if (x == thermia_ctx.c5do_history_display_9->state) return {};
  return x;
}

// Service-dev085.6 PRIVATE source line 26481: text_sensor / 140
template <class Bindings>
inline std::optional<std::string> c5do_history_display_9_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  const auto src=::thermia_clean::initializers::thermia_inline_history_source(
    thermia_ctx.runtime.alarms_and_optional.passive_alarm_ms[1],millis(),thermia_ctx.runtime.transport.thermia_last_valid_frame_ms,thermia_ctx.runtime.transport.thermia_last_s02_ms,
    ::thermia_clean::initializers::passive_alarm_profile(thermia_ctx.runtime.alarms_and_optional.passive_alarm_identity));
  if (src==uint8_t(0))
    return {"History unavailable / no controller history received"};
  if (src==uint8_t(1))
    return {"History unavailable / last controller history expired"};
  if (src==uint8_t(2))
    return {"History unavailable / XTR profile not observed"};
  if (src==uint8_t(3))
    return {"History unavailable / controller bus stale"};
  return {::thermia_clean::initializers::thermia_inline_history_format(thermia_ctx.runtime.alarms_and_optional.passive_alarm_history,8u,false)};
}

// Service-dev085.6 PRIVATE source line 26501: text_sensor / 141 / filters / 0
template <class Bindings, class Arg0>
inline std::optional<std::string> c5do_history_display_10_filters_0(Bindings& bindings, Arg0& x) {
  static Bindings& thermia_ctx = bindings;
  if (x == thermia_ctx.c5do_history_display_10->state) return {};
  return x;
}

// Service-dev085.6 PRIVATE source line 26505: text_sensor / 141
template <class Bindings>
inline std::optional<std::string> c5do_history_display_10_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  const auto src=::thermia_clean::initializers::thermia_inline_history_source(
    thermia_ctx.runtime.alarms_and_optional.passive_alarm_ms[1],millis(),thermia_ctx.runtime.transport.thermia_last_valid_frame_ms,thermia_ctx.runtime.transport.thermia_last_s02_ms,
    ::thermia_clean::initializers::passive_alarm_profile(thermia_ctx.runtime.alarms_and_optional.passive_alarm_identity));
  if (src==uint8_t(0))
    return {"History unavailable / no controller history received"};
  if (src==uint8_t(1))
    return {"History unavailable / last controller history expired"};
  if (src==uint8_t(2))
    return {"History unavailable / XTR profile not observed"};
  if (src==uint8_t(3))
    return {"History unavailable / controller bus stale"};
  return {::thermia_clean::initializers::thermia_inline_history_format(thermia_ctx.runtime.alarms_and_optional.passive_alarm_history,9u,false)};
}

// Service-dev085.6 PRIVATE source line 26526: text_sensor / 142 / filters / 0
template <class Bindings, class Arg0>
inline std::optional<std::string> c5do_history_layout_filters_0(Bindings& bindings, Arg0& x) {
  static Bindings& thermia_ctx = bindings;
  if (x == thermia_ctx.c5do_history_layout->state) return {};
  return x;
}

// Service-dev085.6 PRIVATE source line 26530: text_sensor / 142
template <class Bindings>
inline std::optional<std::string> c5do_history_layout_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  const auto src=::thermia_clean::initializers::thermia_inline_history_source(
    thermia_ctx.runtime.alarms_and_optional.passive_alarm_ms[1],millis(),thermia_ctx.runtime.transport.thermia_last_valid_frame_ms,thermia_ctx.runtime.transport.thermia_last_s02_ms,
    ::thermia_clean::initializers::passive_alarm_profile(thermia_ctx.runtime.alarms_and_optional.passive_alarm_identity));
  if (src!=uint8_t(4))
    return {src==uint8_t(0) ||
            src==uint8_t(1) ?
            "Unavailable / history page stale" :
            src==uint8_t(3) ?
            "Unavailable / controller bus stale" :
            "Unavailable / XTR profile not observed"};
  const unsigned stride=::thermia_clean::initializers::thermia_inline_history_layout(thermia_ctx.runtime.alarms_and_optional.passive_alarm_history);
  if (stride==6u) return {"0884/60: 10 x 6-word historical records; names unknown"};
  if (stride==7u) return {"0884/60: 8 x 7-word historical records plus 4 words; names unknown"};
  return {"0884/60: controller record geometry unverified"};
}

// Service-dev085.6 PRIVATE source line 26552: text_sensor / 143
template <class Bindings>
inline std::optional<std::string> s92_r3_native_refresh_status_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  // MAIN04-D standalone: same pure C++ predicates, local to this ESPHome lambda.
  const auto m04_inline_main04a_clean_bus = [](unsigned drops, unsigned drop_base, unsigned resync, unsigned resync_base, unsigned peer_fc17, unsigned peer_fc16, unsigned unknown_fc16, unsigned unknown_fc03) -> bool {
    return drops==drop_base && resync==resync_base && peer_fc17==0 && peer_fc16==0 && unknown_fc16==0 && unknown_fc03==0;
  };
  const auto m04_inline_main04a_owner_epoch = [](bool active, unsigned stage, unsigned arm, unsigned session_epoch, unsigned accepted_epoch, unsigned state) -> bool {
    return active && stage==40 && arm!=0 && session_epoch==arm && accepted_epoch==arm && (state==4 || state==5);
  };
  const auto m04_inline_main04a_runtime_receipts = [](unsigned fc16, unsigned fc03) -> bool {
    return fc16>0 && fc03>0;
  };

  const uint32_t now=millis();
  // C5CQ: M6 accepted native transport + real 0708 + validated 242 profile
  // qualifies an explicitly user-armed read, NOT cold-export completeness.
  const bool session=m04_inline_main04a_owner_epoch(
      thermia_ctx.runtime.session.write_active,thermia_ctx.runtime.session.write_stage,thermia_ctx.runtime.session.write_arm_ms,
      thermia_ctx.runtime.session.main01_m6_session_epoch,thermia_ctx.runtime.session.main01_native_accepted_epoch,
      thermia_ctx.runtime.session.main01_m6_session_state) &&
    m04_inline_main04a_clean_bus(
      thermia_ctx.runtime.transport.thermia_rx_buffer_drop_count,thermia_ctx.runtime.session.write_drop_baseline,
      thermia_ctx.runtime.transport.thermia_parser_resync_count,thermia_ctx.runtime.session.write_resync_baseline,
      thermia_ctx.runtime.transport.write_peer_fc17_count,thermia_ctx.runtime.transport.write_peer_fc16_ack_count,
      thermia_ctx.runtime.transport.write_runtime_unknown_fc16_count,thermia_ctx.runtime.transport.write_runtime_unknown_fc03_count) &&
    m04_inline_main04a_runtime_receipts(thermia_ctx.runtime.session.write_runtime_fc16_ack_count,
                              thermia_ctx.runtime.session.write_runtime_0708_reply_count);
  const uint32_t cm=thermia_ctx.runtime.cache.native_rx_page_ms[0];
  // Keep session participation, authoritative controller page, and mere
  // FC03 transport observations separate. A valid 0708 idle is NOT a
  // refreshed register page. Do not promote an aged page to SYNCED.
  // Legacy 03E8 single-page cache is not the authoritative 4-page read.
  // C5BD: this is ONLY the optional 03E8 legacy/config diagnostic;
  // it is not an independent H/D/C/M CURRENT diagnostic snapshot.
  const bool diag_page=thermia_ctx.runtime.cache.native_rx_page_valid[0] && cm &&
    (now-cm)<300000UL;
  const uint32_t arm=thermia_ctx.runtime.refresh.main01_m3_refresh_armed_ms;
  const bool armed=arm && now>=arm && (now-arm)<=60000UL &&
    thermia_ctx.runtime.refresh.main01_m3_refresh_session_epoch==thermia_ctx.runtime.session.write_arm_ms;
  const bool profile_ok=thermia_ctx.runtime.session.main01_cm930_shadow_epoch==thermia_ctx.runtime.session.write_arm_ms &&
    thermia_ctx.runtime.session.main01_cm930_shadow_version==242 &&
    (thermia_ctx.runtime.session.main01_cm930_shadow_state==1 || thermia_ctx.runtime.session.main01_cm930_shadow_state==2);
  // FIX53: use the dedicated exact 0708 receive timestamp, not latest ANY FC03.
  const uint32_t polled_ms=thermia_ctx.runtime.transport.s92_r3_0708_last_ms;
  const bool polled_0708=polled_ms && ::thermia_clean::initializers::native_stamp_since_floor(polled_ms,thermia_ctx.runtime.session.native_session_order_floor,now) &&
    (now-polled_ms)<=30000UL;
  // FIX48: per-page H/D/C/M show staged owned-ACK receipts for
  // diagnostics; overall FRESH requires the atomic accepted snapshot.
  // No mere controller FC03 poll or incomplete ACK sequence qualifies.
  auto page_ok=[&](uint32_t ts,uint32_t epoch)->bool {
    return session && profile_ok && ts!=0 && epoch==thermia_ctx.runtime.session.write_arm_ms &&
      (now-ts)<300000UL;
  };
  const bool ph=page_ok(thermia_ctx.runtime.cache.native_current_page_rx_ms[0],thermia_ctx.runtime.cache.native_current_page_epoch[0]);
  const bool pd=page_ok(thermia_ctx.runtime.cache.native_current_page_rx_ms[1],thermia_ctx.runtime.cache.native_current_page_epoch[1]);
  const bool pc=page_ok(thermia_ctx.runtime.cache.native_current_page_rx_ms[2],thermia_ctx.runtime.cache.native_current_page_epoch[2]);
  const bool pm=page_ok(thermia_ctx.runtime.cache.native_current_page_rx_ms[3],thermia_ctx.runtime.cache.native_current_page_epoch[3]);
  const unsigned fresh_pages=unsigned(ph)+unsigned(pd)+unsigned(pc)+unsigned(pm);
  // MAIN03-C1C3: stable accepted read-only snapshot and in-flight
  // per-page receipts are different evidence. A request may show
  // receiptPages=0/4 while the last GOOD snapshot remains fresh.
  const bool current_4_fresh=session && profile_ok &&
    thermia_ctx.runtime.refresh.m6s_generation!=0 && thermia_ctx.runtime.refresh.m6s_epoch==thermia_ctx.runtime.session.write_arm_ms &&
    thermia_ctx.runtime.refresh.m6s_oldest_ms!=0 && (now-thermia_ctx.runtime.refresh.m6s_oldest_ms)<300000UL;
  // Report the oldest CURRENT age; a 0708 poll cannot refresh this age.
  uint32_t oldest_current_age=0;
  if (thermia_ctx.runtime.cache.native_current_page_rx_ms[0] && thermia_ctx.runtime.cache.native_current_page_epoch[0]==thermia_ctx.runtime.session.write_arm_ms) {
    const uint32_t a=now-thermia_ctx.runtime.cache.native_current_page_rx_ms[0];
    if (a>oldest_current_age) oldest_current_age=a;
  }
  if (thermia_ctx.runtime.cache.native_current_page_rx_ms[1] && thermia_ctx.runtime.cache.native_current_page_epoch[1]==thermia_ctx.runtime.session.write_arm_ms) {
    const uint32_t a=now-thermia_ctx.runtime.cache.native_current_page_rx_ms[1];
    if (a>oldest_current_age) oldest_current_age=a;
  }
  if (thermia_ctx.runtime.cache.native_current_page_rx_ms[2] && thermia_ctx.runtime.cache.native_current_page_epoch[2]==thermia_ctx.runtime.session.write_arm_ms) {
    const uint32_t a=now-thermia_ctx.runtime.cache.native_current_page_rx_ms[2];
    if (a>oldest_current_age) oldest_current_age=a;
  }
  if (thermia_ctx.runtime.cache.native_current_page_rx_ms[3] && thermia_ctx.runtime.cache.native_current_page_epoch[3]==thermia_ctx.runtime.session.write_arm_ms) {
    const uint32_t a=now-thermia_ctx.runtime.cache.native_current_page_rx_ms[3];
    if (a>oldest_current_age) oldest_current_age=a;
  }
  if (thermia_ctx.runtime.refresh.m6s_epoch==thermia_ctx.runtime.session.write_arm_ms && thermia_ctx.runtime.refresh.m6s_oldest_ms)
    oldest_current_age=now-thermia_ctx.runtime.refresh.m6s_oldest_ms;
  const char *phase=!session?"WAIT_SESSION_OWNER":
    thermia_ctx.runtime.refresh.main01_m6_refresh_active?"WAIT_FOUR_CURRENT_PAGES":
    thermia_ctx.runtime.refresh.c5dk_auto_current_pending_kind!=0 &&
      thermia_ctx.runtime.refresh.c5dk_auto_current_pending_epoch==thermia_ctx.runtime.session.write_arm_ms?"AUTO_WAIT_REAL_0708":
    thermia_ctx.runtime.transactions.write_write_state==8?"WAIT_FC16_03E8":
    armed?"ARMED_NEXT_0708":thermia_ctx.runtime.transactions.write_write_state==7?"REFRESH_FAILED":
    !profile_ok?"WAIT_PROFILE_242":!polled_0708?"NO_RECENT_0708":
    !current_4_fresh?"NEEDS_EXPLICIT_REFRESH":"IDLE";
  // C5CT: never label read-only CURRENT as cold-export incomplete.
  // Native transport, exact 242 profile and actual owner-ACKed four-page
  // snapshot determine CURRENT data state; parameter-write authorization
  // remains strictly governed elsewhere by write_config_synced.
  const char *config=!session?"SESSION_UNQUALIFIED":
    !profile_ok?"PROFILE_UNVERIFIED":
    !current_4_fresh?"CURRENT_NOT_SYNCED":"CURRENT_SYNCED";
  const bool refresh_confirmed=thermia_ctx.runtime.refresh.write_refresh_request_count>0 &&
    thermia_ctx.runtime.refresh.write_refresh_confirmed_count>0 && current_4_fresh &&
    thermia_ctx.runtime.refresh.main01_m6_refresh_ack_mask==0x0F &&
    thermia_ctx.runtime.refresh.main01_m6_refresh_epoch==thermia_ctx.runtime.session.write_arm_ms;
  char result[512];
  const uint32_t pressed=thermia_ctx.runtime.refresh.main01_refresh_last_press_ms;
  snprintf(result,sizeof(result),"session=%s config=%s page=%s diag=%s age=%us receiptPages=%u/4 snapGen=%u H=%u D=%u C=%u M=%u ackMask=%02X FC03=%u RX0708=%u rx0708Age=%us last=%04X/%u withheld=%u blocked0708=%u physicalTXthisSession=%u refresh=%s confirmed=%u button=%u denied=%u cycle=%u/12 pressAge=%us result=%s",
    session?"NATIVE_TRANSPORT":"NOT_QUALIFIED",config,
    current_4_fresh?"FRESH":"STALE_OR_MISSING",diag_page?"LEGACY_03E8_FRESH":"LEGACY_03E8_MISSING",
    unsigned(oldest_current_age/1000UL),
    fresh_pages,unsigned(thermia_ctx.runtime.refresh.m6s_generation),unsigned(ph),unsigned(pd),unsigned(pc),unsigned(pm),
    unsigned(thermia_ctx.runtime.refresh.main01_m6_refresh_ack_mask),
    unsigned(thermia_ctx.runtime.transport.s92_r3_fc03_seen), unsigned(thermia_ctx.runtime.transport.s92_r3_0708_seen),
    unsigned(polled_ms?(now-polled_ms)/1000UL:0),
    unsigned(thermia_ctx.runtime.transport.s92_r3_fc03_last_start),unsigned(thermia_ctx.runtime.transport.s92_r3_fc03_last_count),
    unsigned(thermia_ctx.runtime.transport.s92_r3_fc03_no_response+thermia_ctx.runtime.session.main01_m6_0708_no_owner_count),
    unsigned(thermia_ctx.runtime.session.main01_m6_0708_no_owner_count),
    unsigned(thermia_ctx.runtime.session.main01_m6_physical_tx_total-thermia_ctx.runtime.session.main01_m6_physical_tx_at_start),phase,
    unsigned(refresh_confirmed),unsigned(thermia_ctx.runtime.refresh.main01_refresh_press_count),unsigned(thermia_ctx.runtime.refresh.main01_refresh_denied_count),
    unsigned(thermia_ctx.runtime.refresh.main01_m6_refresh_attempts),
    unsigned(pressed?(now-pressed)/1000UL:0),thermia_ctx.runtime.refresh.main01_refresh_last_result.c_str());
  return {result};
}

// Service-dev085.6 PRIVATE source line 26679: text_sensor / 144
template <class Bindings>
inline std::optional<std::string> thermia_cm930_local_identity_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  const uint32_t epoch=thermia_ctx.runtime.session.write_arm_ms;
  const bool owned=epoch!=0 && thermia_ctx.runtime.session.write_active && thermia_ctx.runtime.session.write_stage==40 &&
    thermia_ctx.runtime.session.main01_m6_session_epoch==epoch &&
    thermia_ctx.runtime.session.main01_native_accepted_epoch==epoch &&
    thermia_ctx.runtime.session.main01_cm930_shadow_epoch==epoch &&
    (thermia_ctx.runtime.session.main01_cm930_shadow_state==1 || thermia_ctx.runtime.session.main01_cm930_shadow_state==2) &&
    thermia_ctx.runtime.session.main01_cm930_shadow_version==242u &&
    thermia_ctx.runtime.session.main01_cm930_info_product_epoch==epoch;
  if (!owned) return {"UNAVAILABLE / OWNER OR PROFILE UNPROVEN"};
  const unsigned v=thermia_ctx.runtime.session.main01_cm930_shadow_version;
  const char *product=nullptr;
  switch (thermia_ctx.runtime.session.main01_cm930_info_product_code) {
    case 15u: product="iTec XT 10 1N"; break;
    case 16u: product="iTec XT 10 3N"; break;
    case 17u: product="iTec XT 14 1N"; break;
    case 18u: product="iTec XT 14 3N"; break;
    case 19u: product="iTec XT 16 1N"; break;
    case 20u: product="iTec XT 16 3N"; break;
    case 22u: if(v>=242u) product="iTec XTR M 1N"; break;
    case 23u: if(v>=242u) product="iTec XTR M 3N"; break;
    default: break;
  }
  char result[120];
  if (product)
    snprintf(result,sizeof(result),"%s / Controller %u.%u.%u / OBSERVED",
             product,unsigned(v/100u),unsigned((v/10u)%10u),unsigned(v%10u));
  else
    snprintf(result,sizeof(result),"UNKNOWN PRODUCT CODE %u / Controller %u.%u.%u / OBSERVED",
             unsigned(thermia_ctx.runtime.session.main01_cm930_info_product_code),
             unsigned(v/100u),unsigned((v/10u)%10u),unsigned(v%10u));
  return {std::string(result)};
}

// Service-dev085.6 PRIVATE source line 26718: text_sensor / 145
template <class Bindings>
inline std::optional<std::string> thermia_cm930_local_alarm_evidence_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  const uint32_t now=millis();
  const bool profile=::thermia_clean::initializers::passive_alarm_profile(thermia_ctx.runtime.alarms_and_optional.passive_alarm_identity);
  auto fresh=[&](unsigned i,uint32_t ttl=300000u){return ::thermia_clean::initializers::passive_alarm_fresh(thermia_ctx.runtime.alarms_and_optional.passive_alarm_ms[i],now,thermia_ctx.runtime.transport.thermia_last_valid_frame_ms,thermia_ctx.runtime.transport.thermia_last_s02_ms,ttl);};
  bool flags_ok=profile && fresh(0u);
  for(auto w:thermia_ctx.runtime.alarms_and_optional.passive_alarm_flags) if(w==0xFFFFu) flags_ok=false;
  if(!flags_ok) return {"UNKNOWN / NO FRESH MAPPED PASSIVE 085F"};
  const auto &w=thermia_ctx.runtime.alarms_and_optional.passive_alarm_flags;
  if(w[0]==0u && w[1]==0u && w[2]==0x0800u && w[3]==0u && w[4]==0u)
    return {"OEM 2145.11 GATEWAY COMM FLAG / OBSERVED"};
  for(auto v:w) if(v) return {"OEM 085F NONZERO FLAGS / SEE RAW AND DECODED ALARMS"};
  return {"OEM 085F MAPPED BITS CLEAR / OTHER ALARMS UNKNOWN"};
}

// Service-dev085.6 PRIVATE source line 26737: text_sensor / 146
template <class Bindings>
inline std::optional<std::string> thermia_cm930_oem_operation_summary_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  const uint32_t epoch=thermia_ctx.runtime.session.write_arm_ms;
  const uint32_t now=millis();
  const bool owned=epoch!=0 && thermia_ctx.runtime.session.write_active && thermia_ctx.runtime.session.write_stage==40 &&
    thermia_ctx.runtime.session.main01_m6_session_epoch==epoch &&
    thermia_ctx.runtime.session.main01_native_accepted_epoch==epoch &&
    (thermia_ctx.runtime.session.main01_m6_session_state==4 || thermia_ctx.runtime.session.main01_m6_session_state==5) &&
    thermia_ctx.runtime.session.main01_cm930_shadow_epoch==epoch &&
    thermia_ctx.runtime.session.main01_cm930_shadow_version==242 &&
    (thermia_ctx.runtime.session.main01_cm930_shadow_state==1 || thermia_ctx.runtime.session.main01_cm930_shadow_state==2) &&
    thermia_ctx.runtime.transport.thermia_rx_buffer_drop_count==thermia_ctx.runtime.session.write_drop_baseline &&
    thermia_ctx.runtime.transport.thermia_parser_resync_count==thermia_ctx.runtime.session.write_resync_baseline &&
    thermia_ctx.runtime.transport.write_runtime_unknown_fc16_count==0 &&
    thermia_ctx.runtime.transport.write_runtime_unknown_fc03_count==0 &&
    thermia_ctx.runtime.transport.write_peer_fc17_count==0 && thermia_ctx.runtime.transport.write_peer_fc16_ack_count==0 &&
    thermia_ctx.runtime.refresh.m6s_epoch==epoch && thermia_ctx.runtime.refresh.m6s_generation!=0 &&
    thermia_ctx.runtime.refresh.m6s_oldest_ms!=0 && (now-thermia_ctx.runtime.refresh.m6s_oldest_ms)<300000UL;
  if (!owned) return {"UNAVAILABLE / NO FRESH OWNED CURRENT SNAPSHOT"};
  const uint16_t mode=thermia_ctx.runtime.cache.native_current_register_bank[1][3][13]; // OEM decimal 1363
  const uint16_t boost=thermia_ctx.runtime.cache.native_current_register_bank[1][1][2]; // OEM decimal 1072
  const char *mode_label="UNKNOWN";
  switch (mode) {
    case 0: mode_label="OFF"; break;
    case 1: mode_label="AUTO"; break;
    case 2: mode_label="COMPRESSOR_ONLY"; break;
    case 3: mode_label="AUX_HEATER_ONLY"; break;
    case 4: mode_label="TAPWATER_ONLY"; break;
  }
  // 042E word2 is a one-shot command request, NOT the live boost status.
  const char *request=boost==0?"RESET":boost==1?"PULSE":"UNKNOWN";
  const bool active_fresh=thermia_ctx.runtime.telemetry.w2r65_0864_ms!=0u &&
    thermia_ctx.runtime.telemetry.w2r65_0864_epoch==epoch && uint32_t(now-thermia_ctx.runtime.telemetry.w2r65_0864_ms)<=30000u;
  const char *native_active=!active_fresh?"UNAVAILABLE":
    ((thermia_ctx.runtime.telemetry.w2r65_0864_words[1u]&0x0004u)?"ACTIVE":"INACTIVE");
  char result[160];
  snprintf(result,sizeof(result),"OEM mode=%s (%u) TOPUP request=%s (%u) / native=%s (0864)",
    mode_label,unsigned(mode),request,unsigned(boost),native_active);
  return {result};
}

// Service-dev085.6 PRIVATE source line 26782: text_sensor / 147
template <class Bindings>
inline std::optional<std::string> thermia_cm930_oem_firmware_versions_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  const uint32_t epoch=thermia_ctx.runtime.session.write_arm_ms;
  const bool owned=epoch!=0 && thermia_ctx.runtime.session.write_active && thermia_ctx.runtime.session.write_stage==40 &&
    thermia_ctx.runtime.session.main01_m6_session_epoch==epoch &&
    thermia_ctx.runtime.session.main01_native_accepted_epoch==epoch &&
    (thermia_ctx.runtime.session.main01_m6_session_state==4 || thermia_ctx.runtime.session.main01_m6_session_state==5) &&
    thermia_ctx.runtime.session.main01_cm930_shadow_epoch==epoch &&
    thermia_ctx.runtime.session.main01_cm930_shadow_version==242 &&
    (thermia_ctx.runtime.session.main01_cm930_shadow_state==1 || thermia_ctx.runtime.session.main01_cm930_shadow_state==2) &&
    thermia_ctx.runtime.transport.thermia_rx_buffer_drop_count==thermia_ctx.runtime.session.write_drop_baseline &&
    thermia_ctx.runtime.transport.thermia_parser_resync_count==thermia_ctx.runtime.session.write_resync_baseline &&
    thermia_ctx.runtime.transport.write_runtime_unknown_fc16_count==0 &&
    thermia_ctx.runtime.transport.write_runtime_unknown_fc03_count==0 &&
    thermia_ctx.runtime.transport.write_peer_fc17_count==0 && thermia_ctx.runtime.transport.write_peer_fc16_ack_count==0;
  if (!owned || thermia_ctx.runtime.session.main01_cm930_oem_fw_epoch!=epoch)
    return {"UNAVAILABLE / NO ACCEPTED OEM PROFILE OR EPOCH"};
  if ((thermia_ctx.runtime.session.main01_cm930_oem_fw_mask&0x07)!=0x07)
    return {"INCOMPLETE / OEM FIRMWARE PAGE RECEIPTS"};
  char result[192];
  snprintf(result,sizeof(result),"OEM hub=%u expansion=%u comm=%u micom=%u / OBSERVED",
    unsigned(thermia_ctx.runtime.session.main01_cm930_oem_fw_hub),
    unsigned(thermia_ctx.runtime.session.main01_cm930_oem_fw_exp),
    unsigned(thermia_ctx.runtime.session.main01_cm930_oem_fw_comm),
    unsigned(thermia_ctx.runtime.session.main01_cm930_oem_fw_micom));
  return {result};
}

// Service-dev085.6 PRIVATE source line 26814: text_sensor / 148
template <class Bindings>
inline std::optional<std::string> main01_cm930_original_receipt_shadow_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  if (!thermia_ctx.runtime.session.write_active || thermia_ctx.runtime.session.write_stage==99 ||
      thermia_ctx.runtime.session.main01_cm930_shadow_epoch!=thermia_ctx.runtime.session.write_arm_ms)
    return {"INACTIVE / RX ONLY / NOT AN ACCEPTANCE SIGNAL"};
  const uint8_t state=thermia_ctx.runtime.session.main01_cm930_shadow_state;
  if (state==0) return {"WAIT_VERSION / FC16 RECEIPTS NOT CREDITED"};
  if (state==3) return {"PROFILE_UNKNOWN / NO COMPLETENESS CLAIM"};
  const uint64_t mask=thermia_ctx.runtime.session.main01_cm930_shadow_received;
  unsigned received=0;
  for (unsigned i=0;i<33;i++) if (mask&(uint64_t(1)<<i)) received++;
  // FIX27: logical package requests are session-scoped, not physical
  // 1802-1804 writes. Only CURRENT request-bit placement W2/W3 is
  // original-source grounded; the active native request remains unchanged.
  const bool ledger=thermia_ctx.runtime.refresh.native_app_times[0]==thermia_ctx.runtime.session.write_arm_ms;
  const uint64_t pending=ledger?thermia_ctx.runtime.refresh.native_app_masks[2]:0;
  unsigned left=0;
  for (unsigned i=0;i<39;i++) if (pending&(uint64_t(1)<<i)) left++;
  static constexpr uint8_t source_word[39]={3,3,3,3,3,3,3,3,3,3,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,4,4,4,4,4,4,4,4,3,3,3,3,3,3};
  static constexpr uint8_t source_bit[39]={0,1,2,3,4,5,6,9,10,15,0,1,2,3,4,5,6,7,8,9,10,11,12,13,15,0,1,2,3,4,6,8,9,7,8,11,12,13,14};
  unsigned w2=0,w3=0,w4=0;
  for (unsigned i=0;i<39;i++) {
    if (!(pending&(uint64_t(1)<<i)) || (source_word[i]==4 && source_bit[i]==8)) continue;
    const unsigned flag=1U<<source_bit[i];
    if (source_word[i]==2) w2|=flag;
    else if (source_word[i]==3) w3|=flag;
    else if (source_word[i]==4) w4|=flag;
  }
  char result[220];
  unsigned preversion=0;
  const uint64_t p=thermia_ctx.runtime.session.main01_cm930_cold_preversion_received;
  for (unsigned i=0;i<33;i++) if (p&(uint64_t(1)<<i)) preversion++;
  snprintf(result,sizeof(result),"CM930 APP %u/33 observed pending=%u W2=%04X W3=%04X W4=%04X cold=%u %s NOT_ONLINE manualReadOnly",
    received,left,w2,w3,w4,preversion,state==2?"OBSERVED_ALL":"WAIT_PAGES");
  return {result};
}

// Service-dev085.6 PRIVATE source line 26854: text_sensor / 149
template <class Bindings>
inline std::optional<std::string> s92_native_session_lifecycle_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  // FIX13: read the ONE M6 transition engine. No second inferred state
  // projector: receipt of FC16, an ACK, or a fresh page is not acceptance.
  // Reconciliation and freshness transitions are owned by event 8 below.
  const uint8_t state=thermia_ctx.runtime.session.main01_m6_session_state;
  if (state==7) {
    if (thermia_ctx.runtime.session.c5ag_origin==5u) return {"M6 / RETAINED_IDLE / NO DCM OFFER / RX ONLY / DE LOW"};
    if (thermia_ctx.runtime.session.main01_m6_last_cause==1) return {"M6 / ABORTED / MANUAL / RX ONLY / DE LOW"};
    return {"M6 / SESSION_LOST / GUARD STOP / RX ONLY / DE LOW"};
  }
  if (state==6) return {"M6 / RECOVERY / WAIT VERIFIED COLD START"};
  if (state==5) return {"M6 / TRANSPORT QUALIFIED / CURRENT FRESH (NOT ONLINE PROOF)"};
  if (state==4) return {"M6 / TRANSPORT QUALIFIED / DATA SYNC NEEDED"};
  if (state==3) return {"M6 / RESPONSE_SENT / WAIT ACCEPTANCE EVIDENCE"};
  if (state==2) return {"M6 / RETAINED_UNPROVEN / NO AUTO TX"};
  if (state==1) return {"M6 / COLD_START_WAIT / ORIGINAL GUARDS"};
  return {"M6 / BOOT_RX_ONLY / OWNER NOT INHERITED / TX LOCKED"};
}

// Service-dev085.6 PRIVATE source line 26878: text_sensor / 150
template <class Bindings>
inline std::optional<std::string> c5ag_provenance_status_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  const uint8_t p=thermia_ctx.runtime.session.c5ag_origin;
  const char *label=p==5?"RETAINED_NO_DCM_OFFER":
    p==4?"RETAINED_085F_ACK_ONLY":
    p==3?"CONTROLLER_INIT_OFFERED_NOT_ACCEPTED":
    p==2?"CONTROLLER_RESTART_OBSERVED_C5Y":
    p==1?"RETAINED_CONTEXT": "ESP_BOOT_UNKNOWN";
  char buf[166];
  snprintf(buf,sizeof(buf),"%s / initFC16=%04X / M6=%u / TX_OWNER_SEPARATE / WRITE_USER_EXPLICIT_ONLY",
    label,unsigned(thermia_ctx.runtime.session.c5ag_controller_init_start),unsigned(thermia_ctx.runtime.session.main01_m6_session_state));
  return {std::string(buf)};
}

// Service-dev085.6 PRIVATE source line 26896: text_sensor / 151
template <class Bindings>
inline std::optional<std::string> c5_oem_internal_acceptance_status_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  const uint8_t state=thermia_ctx.runtime.session.c5_oem_internal_acceptance;
  const char *name=(state==2u)?"ACCEPTED":((state==1u)?"RESPONSE_SENT":"NOT_ACCEPTED");
  char msg[140];
  snprintf(msg,sizeof(msg),"OEM_INTERNAL=%s / FC16=%04X / OWNER=%s / TX_GUARDS_UNCHANGED",
    name,unsigned(thermia_ctx.runtime.session.c5_oem_accepted_fc16_start),
    thermia_ctx.runtime.session.write_active?"EXISTING_NATIVE_SESSION":"UNKNOWN");
  return {std::string(msg)};
}

// Service-dev085.6 PRIVATE source line 26910: text_sensor / 152
template <class Bindings>
inline std::optional<std::string> s92_passive_rejoin_status_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  if (thermia_ctx.runtime.session.write_active) {
    // FIX33: show actual native lifecycle, not a synthetic owner claim.
    // This is passive HA reporting and NEVER changes TX eligibility.
    const uint8_t m6=thermia_ctx.runtime.session.main01_m6_session_state;
    const char *owner_phase=(m6==5)?"OPERATION_LOCAL":
      (m6==4)?"OWNED_DATA_SYNC_NEEDED":
      (m6==6)?"CONTROLLER_RECOVERY_WAIT":
      (m6==2)?"RETAINED_UNPROVEN_NO_OWNER":
      (m6==1)?"COLD_BOOTSTRAP_WAIT":
      (m6==3)?"REJOIN_EXPORT_PENDING":
      "NATIVE_NOT_QUALIFIED";
    return std::string(owner_phase) + " / NATIVE SESSION / stage=" + std::to_string(thermia_ctx.runtime.session.write_stage) +
      " FC16_ACK=" + std::to_string(thermia_ctx.runtime.session.write_runtime_fc16_ack_count) +
      " 04A6_SEEN=" + std::to_string(thermia_ctx.runtime.session.write_pre_resume_04a6_seen) +
      " 0708_SERVED=" + std::to_string(thermia_ctx.runtime.session.write_runtime_0708_reply_count) +
      " REJOIN_ARMED=" + (thermia_ctx.runtime.session.write_resume_armed?"1":"0") +
      " / SINGLE TX OWNER";
  }
  if (thermia_ctx.runtime.session.s92_rejoin_candidate) return {"NATIVE FC16 OBSERVED / SESSION OWNER UNKNOWN / TX LOCKED"};
  if (thermia_ctx.runtime.session.s92_rejoin_rejected) return {"PASSIVE RX / WINDOW RESET / OWNER UNKNOWN / TX LOCKED"};
  return {"PASSIVE OBSERVATION / NO TX"};
}

// Service-dev085.6 PRIVATE source line 26936: text_sensor / 153
template <class Bindings>
inline std::optional<std::string> text_sensor_153_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  return std::string("V5_ONLY PARSER / CRC_CHECK=") +
    std::to_string(thermia_ctx.runtime.transport.s92_v5_crc_shadow_checked) +
    " / CRC_DIFF=" + std::to_string(thermia_ctx.runtime.transport.s92_v5_crc_shadow_disagreements) +
    " / SHAPE_OTHER=" + std::to_string(thermia_ctx.runtime.transport.s92_v5_known_fc16_shape_other) +
    " / NO_RAW_B11D / OBSERVE_ONLY";
}

// Service-dev085.6 PRIVATE source line 26962: text_sensor / 155
template <class Bindings>
inline std::optional<std::string> exp420_status_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  char msg[176];
  snprintf(msg,sizeof(msg),
    "PREPARED/RUNNING | ownedACK=%u noOwner=%u autonomous03E8=%u",
    unsigned(thermia_ctx.runtime.session.exp420_config_owned_ack_count),
    unsigned(thermia_ctx.runtime.session.exp420_config_no_owner_count),
    unsigned(thermia_ctx.runtime.session.exp420_config_autonomous_03e8_count));
  return {msg};
}

// Service-dev085.6 PRIVATE source line 26979: text_sensor / 156
template <class Bindings>
inline std::optional<std::string> exp419_status_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  char msg[196];
  snprintf(msg,sizeof(msg),
    "PREPARED/RUNNING | seen zero=%u 0800=%u | contextACK=%u noContext=%u | freshApproval=%u recovery=%u",
    unsigned(thermia_ctx.runtime.session.exp419_085f_zero_seen_count),
    unsigned(thermia_ctx.runtime.session.exp419_085f_0800_seen_count),
    unsigned(thermia_ctx.runtime.session.exp419_085f_context_ack_count),
    unsigned(thermia_ctx.runtime.session.exp419_085f_no_context_count),
    unsigned(thermia_ctx.runtime.session.write_tx_used),
    unsigned(thermia_ctx.runtime.session.write_recovery_in_progress));
  return {msg};
}

// Service-dev085.6 PRIVATE source line 26999: text_sensor / 157
template <class Bindings>
inline std::optional<std::string> exp418_status_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  char msg[160];
  const char *src =
    thermia_ctx.runtime.session.exp418_0870_token_source==1 ? "085F-zero" :
    (thermia_ctx.runtime.session.exp418_0870_token_source==2 ? "0864" : "none");
  snprintf(msg,sizeof(msg),
    "PREPARED/RUNNING | token=%u source=%s set=%u consumed=%u noToken=%u bypass=%u",
    unsigned(thermia_ctx.runtime.session.exp418_0870_token),src,
    unsigned(thermia_ctx.runtime.session.exp418_0870_token_set_count),
    unsigned(thermia_ctx.runtime.session.exp418_0870_token_consume_count),
    unsigned(thermia_ctx.runtime.session.exp418_0870_no_token_count),
    unsigned(thermia_ctx.runtime.session.exp418_0870_recovery_bypass_count));
  return {msg};
}

// Service-dev085.6 PRIVATE source line 27041: text_sensor / 160
template <class Bindings>
inline std::optional<std::string> w2r59_write_user_status_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  const uint32_t now=millis();
  if (!::thermia_clean::native_build_policy::user_parameter_control) return {"DISABLED / build setting"};
  if (!thermia_ctx.runtime.transactions.w2r25_heating_session_active)
    return {"WAITING / automatic Write User grant after CURRENT 4/4"};
  if (!thermia_ctx.runtime.session.write_arm_ms || thermia_ctx.runtime.transactions.w2r25_heating_session_epoch!=thermia_ctx.runtime.session.write_arm_ms ||
      !thermia_ctx.runtime.session.write_active || thermia_ctx.runtime.session.write_stage!=40u ||
      thermia_ctx.runtime.session.main01_m6_session_state!=5u ||
      thermia_ctx.runtime.session.main01_m6_session_epoch!=thermia_ctx.runtime.session.write_arm_ms ||
      thermia_ctx.runtime.session.main01_native_accepted_epoch!=thermia_ctx.runtime.session.write_arm_ms)
    return {"SUSPENDED / native session changed; re-enable when controller synced"};
  if (thermia_ctx.runtime.transport.s92_v5_ambiguous_count!=0u ||
      thermia_ctx.runtime.transport.thermia_parser_resync_count!=thermia_ctx.runtime.session.write_resync_baseline ||
      thermia_ctx.runtime.transport.thermia_rx_buffer_drop_count!=thermia_ctx.runtime.session.write_drop_baseline ||
      thermia_ctx.runtime.transport.write_peer_fc17_count!=0u || thermia_ctx.runtime.transport.write_peer_fc16_ack_count!=0u ||
      thermia_ctx.runtime.transport.write_runtime_unknown_fc16_count!=0u ||
      thermia_ctx.runtime.transport.write_runtime_unknown_fc03_count!=0u)
    return {"BLOCKED / RS485 integrity or unrecognized bus traffic"};
  if (!thermia_ctx.runtime.transport.thermia_last_valid_frame_ms ||
      uint32_t(now-thermia_ctx.runtime.transport.thermia_last_valid_frame_ms)>=1500UL ||
      thermia_ctx.runtime.refresh.m6s_epoch!=thermia_ctx.runtime.session.write_arm_ms || !thermia_ctx.runtime.refresh.m6s_generation ||
      !thermia_ctx.runtime.refresh.m6s_oldest_ms || uint32_t(now-thermia_ctx.runtime.refresh.m6s_oldest_ms)>=300000UL)
    return {"WAIT / fresh controller frame and CURRENT snapshot required"};
  if (thermia_ctx.runtime.transactions.native_transaction_state[1]!=0u || thermia_ctx.runtime.transactions.native_transaction_state[0]!=0u ||
      thermia_ctx.runtime.transactions.w1_curve_armed || thermia_ctx.runtime.transactions.w2_curve_desired_pending)
    return {"BUSY / one existing controller-verified user write in progress"};
  return {"ENABLED / validated Write User scope / deliberate HA edits only"};
}

// Service-dev085.6 PRIVATE source line 27075: text_sensor / 161
template <class Bindings>
inline std::optional<std::string> w2r78_queue_status_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  unsigned queued=0u, manual=0u;
  for(unsigned i=0;i<4u;i++) if(thermia_ctx.runtime.transactions.w2r78_queue_descriptor[i]) {
    queued++; if(thermia_ctx.runtime.transactions.w2r78_queue_kind[i]==2u)manual++;
  }
  const unsigned st=thermia_ctx.runtime.service.svc13_state;
  const char *service=thermia_ctx.runtime.service.svc40_wait_ms?"FRESH READ":st==9u?"WAIT OWNER":
    (st>=1u && st<=6u)?"ACTIVE":st==8u?"FAILED":st==7u?"CONFIRMED":"IDLE";
  char result[250];
  snprintf(result,sizeof(result),
    "User %u/4 (manual %u) | Service %u/%u waiting, %s | rejected=%u last=%04X | user dispatched=%u last=%04X | Service event: %.80s",
    queued,manual,unsigned(thermia_ctx.runtime.service.svc46_count),unsigned(thermia_ctx.runtime.service.svc46_offsets.size()),service,unsigned(thermia_ctx.runtime.service.svc51_queue_rejected),unsigned(thermia_ctx.runtime.service.svc51_last_rejected_reg),unsigned(thermia_ctx.runtime.transactions.w2r78_dispatches),
    unsigned(thermia_ctx.runtime.transactions.w2r78_last_confirmed_page),thermia_ctx.svc46_queue_status->state.empty()?"NONE":thermia_ctx.svc46_queue_status->state.c_str());
  return {result};
}

// Service-dev085.6 PRIVATE source line 27095: text_sensor / 162
template <class Bindings>
inline std::optional<std::string> w2r77_automatic_write_status_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  if (!thermia_ctx.runtime.transactions.w2r77_auto_requested) {
    if (thermia_ctx.runtime.transactions.w2r77_auto_revoke_pending)
      return {"OFF / existing write finishing, automatic grant revocation pending"};
    return {"OFF / manual Write User remains available"};
  }
  if (thermia_ctx.runtime.session.w2r36_abort_latched) return {"ABORT LOCKOUT / NO TX"};
  if (thermia_ctx.runtime.transactions.w2r25_heating_session_active &&
      thermia_ctx.runtime.transactions.w2r25_heating_session_epoch==thermia_ctx.runtime.session.write_arm_ms &&
      thermia_ctx.runtime.transactions.w2r77_auto_lease && thermia_ctx.runtime.session.main01_m6_session_state==5u)
    return {"ENABLED / validated edits only; controller FC16 + fresh readback required"};
  return {"WAITING / native owner, CURRENT 4/4, profile and bus qualification"};
}

// Service-dev085.6 PRIVATE source line 27118: text_sensor / 164
template <class Bindings>
inline std::optional<std::string> text_sensor_164_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  return {"Core-dev085.6 PRIVATE / C++ U03.5 shared native owner | Estimated Energy & COP | CM930 2.4.2"};
}

// Service-dev085.6 PRIVATE source line 27126: text_sensor / 165
template <class Bindings>
inline std::optional<std::string> text_sensor_165_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  if (thermia_ctx.runtime.cache.thermia_settings_live_since_boot) return {"Live"};
  if (thermia_ctx.thermia_settings_cache_valid) return {"Cached"};
  return {"Waiting for live data"};
}

// Service-dev085.6 PRIVATE source line 27221: text_sensor / 178 / filters / 0
template <class Bindings, class Arg0>
inline std::optional<std::string> user_pool_status_filters_0(Bindings& bindings, Arg0& x) {
  static Bindings& thermia_ctx = bindings;
  if (x == thermia_ctx.user_pool_status->state) return {};
  return x;
}

// Service-dev085.6 PRIVATE source line 27224: text_sensor / 178
template <class Bindings>
inline std::optional<std::string> user_pool_status_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  const uint32_t now=millis(), epoch=thermia_ctx.runtime.session.write_arm_ms;
  if (!(thermia_ctx.runtime.session.write_active && thermia_ctx.runtime.session.write_stage==40u && epoch!=0u && thermia_ctx.runtime.session.main01_m6_session_epoch==epoch && thermia_ctx.runtime.session.main01_native_accepted_epoch==epoch && (thermia_ctx.runtime.session.main01_m6_session_state==4u || thermia_ctx.runtime.session.main01_m6_session_state==5u) && thermia_ctx.runtime.session.main01_cm930_shadow_epoch==epoch && thermia_ctx.runtime.session.main01_cm930_shadow_version==242u && (thermia_ctx.runtime.session.main01_cm930_shadow_state==1u || thermia_ctx.runtime.session.main01_cm930_shadow_state==2u) && thermia_ctx.runtime.transport.thermia_last_valid_frame_ms!=0u && uint32_t(now-thermia_ctx.runtime.transport.thermia_last_valid_frame_ms)<10000u)) return {"Unavailable | native controller session/profile not qualified"};
  auto fresh=[&](uint32_t ts)->bool {return ts!=0u && ::thermia_clean::initializers::native_stamp_since_floor(ts,thermia_ctx.runtime.session.native_session_order_floor,millis()) && uint32_t(now-ts)<300000u;};
  if (!fresh(thermia_ctx.runtime.cache.c5dn_capabilities_rx_ms)) return {"Unavailable | installation configuration not fresh"};
  const unsigned mode=thermia_ctx.runtime.cache.c5dn_capabilities_words[1];
  if (mode==0u) return {"Not configured | pool disabled on controller"};
  if (mode!=1u) return {"Configuration unknown | unsupported pool mode"};
  if (!fresh(thermia_ctx.runtime.cache.c5dn_shunt2_dhw_pool_rx_ms)) return {"Configured | pool temperature settings unavailable"};
  const int16_t a=int16_t(thermia_ctx.runtime.cache.c5dn_shunt2_dhw_pool_words[11]), b=int16_t(thermia_ctx.runtime.cache.c5dn_shunt2_dhw_pool_words[12]);
  if (a<3 || a>39 || b<5 || b>40) return {"Configured | pool settings outside verified OEM ranges"};
  char out[124]; snprintf(out,sizeof(out),"Configured | heat start %d °C | stop %d °C",int(a),int(b)); return {std::string(out)};
}

// Service-dev085.6 PRIVATE source line 27243: text_sensor / 179 / filters / 0
template <class Bindings, class Arg0>
inline std::optional<std::string> user_buffer_status_filters_0(Bindings& bindings, Arg0& x) {
  static Bindings& thermia_ctx = bindings;
  if (x == thermia_ctx.user_buffer_status->state) return {};
  return x;
}

// Service-dev085.6 PRIVATE source line 27246: text_sensor / 179
template <class Bindings>
inline std::optional<std::string> user_buffer_status_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  const uint32_t now=millis(), epoch=thermia_ctx.runtime.session.write_arm_ms;
  if (!(thermia_ctx.runtime.session.write_active && thermia_ctx.runtime.session.write_stage==40u && epoch!=0u && thermia_ctx.runtime.session.main01_m6_session_epoch==epoch && thermia_ctx.runtime.session.main01_native_accepted_epoch==epoch && (thermia_ctx.runtime.session.main01_m6_session_state==4u || thermia_ctx.runtime.session.main01_m6_session_state==5u) && thermia_ctx.runtime.session.main01_cm930_shadow_epoch==epoch && thermia_ctx.runtime.session.main01_cm930_shadow_version==242u && (thermia_ctx.runtime.session.main01_cm930_shadow_state==1u || thermia_ctx.runtime.session.main01_cm930_shadow_state==2u) && thermia_ctx.runtime.transport.thermia_last_valid_frame_ms!=0u && uint32_t(now-thermia_ctx.runtime.transport.thermia_last_valid_frame_ms)<10000u)) return {"Unavailable | native controller session/profile not qualified"};
  auto fresh=[&](uint32_t ts)->bool {return ts!=0u && ::thermia_clean::initializers::native_stamp_since_floor(ts,thermia_ctx.runtime.session.native_session_order_floor,millis()) && uint32_t(now-ts)<300000u;};
  if (!fresh(thermia_ctx.runtime.cache.c5dn_capabilities_rx_ms)) return {"Unavailable | installation configuration not fresh"};
  const unsigned mode=thermia_ctx.runtime.cache.c5dn_capabilities_words[4];
  if (mode==0u) return {"Not configured | buffer tank disabled on controller"};
  if (mode!=1u) return {"Configuration unknown | unsupported buffer tank mode"};
  if (!fresh(thermia_ctx.runtime.cache.c5dn_targets_rx_ms)) return {"Configured | buffer tank targets unavailable"};
  const int16_t a=int16_t(thermia_ctx.runtime.cache.c5dn_targets_words[10]),b=int16_t(thermia_ctx.runtime.cache.c5dn_targets_words[11]);
  if (a<-20 || a>90 || b<-20 || b>90) return {"Configured | buffer target data outside expected range"};
  char out[124]; snprintf(out,sizeof(out),"Configured | desired minimum %d °C | reduction %d °C",int(a),int(b)); return {std::string(out)};
}

// Service-dev085.6 PRIVATE source line 27265: text_sensor / 180 / filters / 0
template <class Bindings, class Arg0>
inline std::optional<std::string> user_shunt1_status_filters_0(Bindings& bindings, Arg0& x) {
  static Bindings& thermia_ctx = bindings;
  if (x == thermia_ctx.user_shunt1_status->state) return {};
  return x;
}

// Service-dev085.6 PRIVATE source line 27268: text_sensor / 180
template <class Bindings>
inline std::optional<std::string> user_shunt1_status_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  const uint32_t now=millis(), epoch=thermia_ctx.runtime.session.write_arm_ms;
  const bool qualified=epoch && thermia_ctx.runtime.session.write_active && thermia_ctx.runtime.session.write_config_synced && thermia_ctx.runtime.session.write_stage==40u &&
    thermia_ctx.runtime.session.main01_m6_session_state==5u && ::thermia_clean::initializers::native_session_identity(epoch,thermia_ctx.runtime.session.main01_m6_session_epoch,thermia_ctx.runtime.session.main01_native_accepted_epoch,thermia_ctx.runtime.session.main01_cm930_shadow_epoch,thermia_ctx.runtime.session.main01_cm930_shadow_version) &&
    (thermia_ctx.runtime.session.main01_cm930_shadow_state==1u || thermia_ctx.runtime.session.main01_cm930_shadow_state==2u) &&
    !thermia_ctx.runtime.session.w2r36_abort_latched && thermia_ctx.thermia_bus_healthy->state &&
    thermia_ctx.runtime.transport.thermia_last_valid_frame_ms && uint32_t(now-thermia_ctx.runtime.transport.thermia_last_valid_frame_ms)<=10000u;
  const auto fresh=[&](unsigned reg,uint32_t maxAge=300000u)->bool {
    return ::thermia_clean::initializers::native_register_fresh(qualified,reg,epoch,now,maxAge,thermia_ctx.runtime.session.native_session_order_floor,thermia_ctx.runtime.cache.svc1_words,thermia_ctx.runtime.cache.native_register_metadata);
  };
  const auto raw=[&](unsigned reg)->uint16_t {return thermia_ctx.runtime.cache.svc1_words[reg-0x03E8u];};
  const auto circuit=[&](unsigned group,unsigned kind)->int {
    const unsigned cap=0x0534u+group, legacy=0x053Bu+group, aux=0x04CCu+group;
    if(!fresh(0x0536u))return -1;
    if(raw(0x0536u)==1u){if(!fresh(cap)||raw(cap)>2u)return -1;return raw(cap)==kind?1:0;}
    if(raw(0x0536u)!=0u)return -1;
    const bool a=fresh(legacy),b=fresh(aux);
    if((a && raw(legacy)==kind+1u) || (b && raw(aux)==1u))return 1;
    if(!a || !b)return -1;
    return 0;
  };
  const int curve=circuit(0u,1u), constant=circuit(0u,2u);
  if(curve==0 && constant==0)return {"Not configured | OEM applicability false"};
  if(curve<0 || constant<0)return {"Unavailable | installation source not fresh or invalid"};
  if(curve==1 && constant==1)return {"Configured | OEM curve and constant settings both applicable; active mode not inferred"};
  const unsigned reg=curve==1?0x03FCu:0x0404u;
  if(!fresh(reg))return {"Configured | settings not fresh"};
  const unsigned v=raw(reg);
  if(curve==1?(v<22u || v>56u):(v<10u || v>55u))return {"Configured | setting outside OEM range"};
  return {std::string(curve==1?"Heating curve | ":"Constant temperature | ")+std::to_string(v)+" °C"};
}

// Service-dev085.6 PRIVATE source line 27305: text_sensor / 181 / filters / 0
template <class Bindings, class Arg0>
inline std::optional<std::string> user_shunt2_status_filters_0(Bindings& bindings, Arg0& x) {
  static Bindings& thermia_ctx = bindings;
  if (x == thermia_ctx.user_shunt2_status->state) return {};
  return x;
}

// Service-dev085.6 PRIVATE source line 27308: text_sensor / 181
template <class Bindings>
inline std::optional<std::string> user_shunt2_status_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  const uint32_t now=millis(), epoch=thermia_ctx.runtime.session.write_arm_ms;
  const bool qualified=epoch && thermia_ctx.runtime.session.write_active && thermia_ctx.runtime.session.write_config_synced && thermia_ctx.runtime.session.write_stage==40u &&
    thermia_ctx.runtime.session.main01_m6_session_state==5u && ::thermia_clean::initializers::native_session_identity(epoch,thermia_ctx.runtime.session.main01_m6_session_epoch,thermia_ctx.runtime.session.main01_native_accepted_epoch,thermia_ctx.runtime.session.main01_cm930_shadow_epoch,thermia_ctx.runtime.session.main01_cm930_shadow_version) &&
    (thermia_ctx.runtime.session.main01_cm930_shadow_state==1u || thermia_ctx.runtime.session.main01_cm930_shadow_state==2u) &&
    !thermia_ctx.runtime.session.w2r36_abort_latched && thermia_ctx.thermia_bus_healthy->state &&
    thermia_ctx.runtime.transport.thermia_last_valid_frame_ms && uint32_t(now-thermia_ctx.runtime.transport.thermia_last_valid_frame_ms)<=10000u;
  const auto fresh=[&](unsigned reg,uint32_t maxAge=300000u)->bool {
    return ::thermia_clean::initializers::native_register_fresh(qualified,reg,epoch,now,maxAge,thermia_ctx.runtime.session.native_session_order_floor,thermia_ctx.runtime.cache.svc1_words,thermia_ctx.runtime.cache.native_register_metadata);
  };
  const auto raw=[&](unsigned reg)->uint16_t {return thermia_ctx.runtime.cache.svc1_words[reg-0x03E8u];};
  const auto circuit=[&](unsigned group,unsigned kind)->int {
    const unsigned cap=0x0534u+group, legacy=0x053Bu+group, aux=0x04CCu+group;
    if(!fresh(0x0536u))return -1;
    if(raw(0x0536u)==1u){if(!fresh(cap)||raw(cap)>2u)return -1;return raw(cap)==kind?1:0;}
    if(raw(0x0536u)!=0u)return -1;
    const bool a=fresh(legacy),b=fresh(aux);
    if((a && raw(legacy)==kind+1u) || (b && raw(aux)==1u))return 1;
    if(!a || !b)return -1;
    return 0;
  };
  const int curve=circuit(1u,1u), constant=circuit(1u,2u);
  if(curve==0 && constant==0)return {"Not configured | OEM applicability false"};
  if(curve<0 || constant<0)return {"Unavailable | installation source not fresh or invalid"};
  if(curve==1 && constant==1)return {"Configured | OEM curve and constant settings both applicable; active mode not inferred"};
  const unsigned reg=curve==1?0x0410u:0x0418u;
  if(!fresh(reg))return {"Configured | settings not fresh"};
  const unsigned v=raw(reg);
  if(curve==1?(v<22u || v>56u):(v<10u || v>55u))return {"Configured | setting outside OEM range"};
  return {std::string(curve==1?"Heating curve | ":"Constant temperature | ")+std::to_string(v)+" °C"};
}

// Service-dev085.6 PRIVATE source line 27355: text_sensor / 182
template <class Bindings>
inline std::optional<std::string> svc1_setting_054_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  const unsigned ix=75u;
  const uint32_t t=thermia_ctx.runtime.cache.native_register_metadata[0][ix];
  if(thermia_ctx.runtime.cache.native_register_metadata[1][ix]!=thermia_ctx.runtime.session.write_arm_ms)
    return {"VEROUDERD (nieuwe native sessie)"};
  if (t==0u) return {"Onbekend (nog geen controller-FC16)"};
  if (!thermia_ctx.thermia_bus_healthy->state || uint32_t(millis()-t)>600000u)
    return {"VEROUDERD (geen recente controllerwaarde)"};
  return {std::to_string(unsigned(thermia_ctx.runtime.cache.svc1_words[ix])) + " raw (042E controller; Warmwater D14 context, geen bewezen Service/Verwarming-register)"};
}

// Service-dev085.6 PRIVATE source line 27374: text_sensor / 183
template <class Bindings>
inline std::optional<std::string> svc1_setting_055_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  const unsigned ix=76u;
  const uint32_t t=thermia_ctx.runtime.cache.native_register_metadata[0][ix];
  if(thermia_ctx.runtime.cache.native_register_metadata[1][ix]!=thermia_ctx.runtime.session.write_arm_ms)
    return {"VEROUDERD (nieuwe native sessie)"};
  if (t==0u) return {"Onbekend (nog geen controller-FC16)"};
  if (!thermia_ctx.thermia_bus_healthy->state || uint32_t(millis()-t)>600000u)
    return {"VEROUDERD (geen recente controllerwaarde)"};
  return {std::to_string(unsigned(thermia_ctx.runtime.cache.svc1_words[ix])) + " raw (042E controller; Warmwater Heating Time context, Service/Verwarming register NIET bewezen)"};
}

// Service-dev085.6 PRIVATE source line 27402: text_sensor / 184
template <class Bindings>
inline std::optional<std::string> svc1_setting_067_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  const unsigned ix=110u;
  const uint32_t t=thermia_ctx.runtime.cache.native_register_metadata[0][ix];
  if(thermia_ctx.runtime.cache.native_register_metadata[1][ix]!=thermia_ctx.runtime.session.write_arm_ms)
    return {"VEROUDERD (nieuwe native sessie)"};
  if (t==0u) return {"Onbekend (nog geen controller-FC16)"};
  if (!thermia_ctx.thermia_bus_healthy->state || uint32_t(millis()-t)>600000u)
    return {"VEROUDERD (geen recente controllerwaarde)"};
  return {std::to_string(unsigned(thermia_ctx.runtime.cache.svc1_words[ix])) + " raw (kandidaat)"};
}

// Service-dev085.6 PRIVATE source line 27423: text_sensor / 185
template <class Bindings>
inline std::optional<std::string> svc1_setting_079_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  const unsigned ix=114u;
  const uint32_t t=thermia_ctx.runtime.cache.native_register_metadata[0][ix];
  if(thermia_ctx.runtime.cache.native_register_metadata[1][ix]!=thermia_ctx.runtime.session.write_arm_ms)
    return {"VEROUDERD (nieuwe native sessie)"};
  if (t==0u) return {"Onbekend (nog geen controller-FC16)"};
  if (!thermia_ctx.thermia_bus_healthy->state || uint32_t(millis()-t)>600000u)
    return {"VEROUDERD (geen recente controllerwaarde)"};
  return {std::to_string(unsigned(thermia_ctx.runtime.cache.svc1_words[ix])) + " raw (kandidaat)"};
}

// Service-dev085.6 PRIVATE source line 27441: text_sensor / 186
template <class Bindings>
inline std::optional<std::string> svc1_setting_090_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  const unsigned ix=130u;
  const uint32_t t=thermia_ctx.runtime.cache.native_register_metadata[0][ix];
  if(thermia_ctx.runtime.cache.native_register_metadata[1][ix]!=thermia_ctx.runtime.session.write_arm_ms)
    return {"VEROUDERD (nieuwe native sessie)"};
  if (t==0u) return {"Onbekend (nog geen controller-FC16)"};
  if (!thermia_ctx.thermia_bus_healthy->state || uint32_t(millis()-t)>600000u)
    return {"VEROUDERD (geen recente controllerwaarde)"};
  return {std::to_string(unsigned(thermia_ctx.runtime.cache.svc1_words[ix])) + " raw (kandidaat)"};
}

// Service-dev085.6 PRIVATE source line 27459: text_sensor / 187
template <class Bindings>
inline std::optional<std::string> svc1_setting_091_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  const unsigned ix=131u;
  const uint32_t t=thermia_ctx.runtime.cache.native_register_metadata[0][ix];
  if(thermia_ctx.runtime.cache.native_register_metadata[1][ix]!=thermia_ctx.runtime.session.write_arm_ms)
    return {"VEROUDERD (nieuwe native sessie)"};
  if (t==0u) return {"Onbekend (nog geen controller-FC16)"};
  if (!thermia_ctx.thermia_bus_healthy->state || uint32_t(millis()-t)>600000u)
    return {"VEROUDERD (geen recente controllerwaarde)"};
  return {std::to_string(unsigned(thermia_ctx.runtime.cache.svc1_words[ix])) + " raw (kandidaat)"};
}

// Service-dev085.6 PRIVATE source line 27477: text_sensor / 188
template <class Bindings>
inline std::optional<std::string> svc1_setting_092_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  const unsigned ix=132u;
  const uint32_t t=thermia_ctx.runtime.cache.native_register_metadata[0][ix];
  if(thermia_ctx.runtime.cache.native_register_metadata[1][ix]!=thermia_ctx.runtime.session.write_arm_ms)
    return {"VEROUDERD (nieuwe native sessie)"};
  if (t==0u) return {"Onbekend (nog geen controller-FC16)"};
  if (!thermia_ctx.thermia_bus_healthy->state || uint32_t(millis()-t)>600000u)
    return {"VEROUDERD (geen recente controllerwaarde)"};
  return {std::to_string(unsigned(thermia_ctx.runtime.cache.svc1_words[ix])) + " raw (kandidaat)"};
}

// Service-dev085.6 PRIVATE source line 27495: text_sensor / 189
template <class Bindings>
inline std::optional<std::string> svc1_setting_093_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  const unsigned ix=134u;
  const uint32_t t=thermia_ctx.runtime.cache.native_register_metadata[0][ix];
  if(thermia_ctx.runtime.cache.native_register_metadata[1][ix]!=thermia_ctx.runtime.session.write_arm_ms)
    return {"VEROUDERD (nieuwe native sessie)"};
  if (t==0u) return {"Onbekend (nog geen controller-FC16)"};
  if (!thermia_ctx.thermia_bus_healthy->state || uint32_t(millis()-t)>600000u)
    return {"VEROUDERD (geen recente controllerwaarde)"};
  return {std::to_string(unsigned(thermia_ctx.runtime.cache.svc1_words[ix])) + " raw (kandidaat)"};
}

// Service-dev085.6 PRIVATE source line 27513: text_sensor / 190
template <class Bindings>
inline std::optional<std::string> svc1_setting_094_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  const unsigned ix=135u;
  const uint32_t t=thermia_ctx.runtime.cache.native_register_metadata[0][ix];
  if(thermia_ctx.runtime.cache.native_register_metadata[1][ix]!=thermia_ctx.runtime.session.write_arm_ms)
    return {"VEROUDERD (nieuwe native sessie)"};
  if (t==0u) return {"Onbekend (nog geen controller-FC16)"};
  if (!thermia_ctx.thermia_bus_healthy->state || uint32_t(millis()-t)>600000u)
    return {"VEROUDERD (geen recente controllerwaarde)"};
  return {std::to_string(unsigned(thermia_ctx.runtime.cache.svc1_words[ix])) + " raw (kandidaat)"};
}

// Service-dev085.6 PRIVATE source line 27531: text_sensor / 191
template <class Bindings>
inline std::optional<std::string> svc1_setting_143_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  const unsigned ix=1089u;
  const uint32_t t=thermia_ctx.runtime.cache.native_register_metadata[0][ix];
  if(thermia_ctx.runtime.cache.native_register_metadata[1][ix]!=thermia_ctx.runtime.session.write_arm_ms)
    return {"STALE (new native session)"};
  if(!t) return {"No 0820/18 controller FC16 received"};
  if(!thermia_ctx.thermia_bus_healthy->state || uint32_t(millis()-t)>600000u)
    return {"STALE (no recent 0820/18)"};
  return {std::to_string(unsigned(thermia_ctx.runtime.cache.svc1_words[ix]))+" raw (OEM ratio; scaling unverified)"};
}

// Service-dev085.6 PRIVATE source line 27549: text_sensor / 192
template <class Bindings>
inline std::optional<std::string> svc1_setting_145_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  const unsigned ix=1096u;
  const uint32_t t=thermia_ctx.runtime.cache.native_register_metadata[0][ix];
  if(thermia_ctx.runtime.cache.native_register_metadata[1][ix]!=thermia_ctx.runtime.session.write_arm_ms)
    return {"STALE (new native session)"};
  if(!t) return {"No 0820/18 controller FC16 received"};
  if(!thermia_ctx.thermia_bus_healthy->state || uint32_t(millis()-t)>600000u)
    return {"STALE (no recent 0820/18)"};
  const unsigned raw=unsigned(thermia_ctx.runtime.cache.svc1_words[ix]);
  return {std::to_string(raw/10u)+"."+std::to_string(raw%10u)+" bar (XTR runtime; raw="+std::to_string(raw)+")"};
}

// Service-dev085.6 PRIVATE source line 27568: text_sensor / 193
template <class Bindings>
inline std::optional<std::string> svc1_setting_146_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  const unsigned ix=1090u;
  const uint32_t t=thermia_ctx.runtime.cache.native_register_metadata[0][ix];
  if(thermia_ctx.runtime.cache.native_register_metadata[1][ix]!=thermia_ctx.runtime.session.write_arm_ms)
    return {"STALE (new native session)"};
  if(!t) return {"No 0820/18 controller FC16 received"};
  if(!thermia_ctx.thermia_bus_healthy->state || uint32_t(millis()-t)>600000u)
    return {"STALE (no recent 0820/18)"};
  const unsigned raw=unsigned(thermia_ctx.runtime.cache.svc1_words[ix]);
  return {std::to_string(raw/10u)+"."+std::to_string(raw%10u)+" A (XTR runtime; raw="+std::to_string(raw)+")"};
}

// Service-dev085.6 PRIVATE source line 27587: text_sensor / 194
template <class Bindings>
inline std::optional<std::string> svc1_setting_147_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  const unsigned ix=1091u;
  const uint32_t t=thermia_ctx.runtime.cache.native_register_metadata[0][ix];
  if(thermia_ctx.runtime.cache.native_register_metadata[1][ix]!=thermia_ctx.runtime.session.write_arm_ms)
    return {"STALE (new native session)"};
  if(!t) return {"No 0820/18 controller FC16 received"};
  if(!thermia_ctx.thermia_bus_healthy->state || uint32_t(millis()-t)>600000u)
    return {"STALE (no recent 0820/18)"};
  return {std::to_string(unsigned(thermia_ctx.runtime.cache.svc1_words[ix]))+" rpm (XTR runtime; no TX)"};
}

// Service-dev085.6 PRIVATE source line 27605: text_sensor / 195
template <class Bindings>
inline std::optional<std::string> svc1_setting_148_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  const unsigned ix=1093u;
  const uint32_t t=thermia_ctx.runtime.cache.native_register_metadata[0][ix];
  if(thermia_ctx.runtime.cache.native_register_metadata[1][ix]!=thermia_ctx.runtime.session.write_arm_ms)
    return {"STALE (new native session)"};
  if(!t) return {"No 0820/18 controller FC16 received"};
  if(!thermia_ctx.thermia_bus_healthy->state || uint32_t(millis()-t)>600000u)
    return {"STALE (no recent 0820/18)"};
  return {std::to_string(unsigned(thermia_ctx.runtime.cache.svc1_words[ix]))+" steps (XTR runtime; no TX)"};
}

// Service-dev085.6 PRIVATE source line 27621: text_sensor / 196
template <class Bindings>
inline std::optional<std::string> svc1_catalogue_status_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  const uint32_t now=millis(), epoch=thermia_ctx.runtime.session.write_arm_ms;
  const bool qualified=epoch && thermia_ctx.runtime.session.write_active && thermia_ctx.runtime.session.write_config_synced && thermia_ctx.runtime.session.write_stage==40u &&
    thermia_ctx.runtime.session.main01_m6_session_state==5u && ::thermia_clean::initializers::native_session_identity(epoch,thermia_ctx.runtime.session.main01_m6_session_epoch,thermia_ctx.runtime.session.main01_native_accepted_epoch,thermia_ctx.runtime.session.main01_cm930_shadow_epoch,thermia_ctx.runtime.session.main01_cm930_shadow_version) &&
    (thermia_ctx.runtime.session.main01_cm930_shadow_state==1u || thermia_ctx.runtime.session.main01_cm930_shadow_state==2u) &&
    !thermia_ctx.runtime.session.w2r36_abort_latched && thermia_ctx.thermia_bus_healthy->state &&
    thermia_ctx.runtime.transport.thermia_last_valid_frame_ms && uint32_t(now-thermia_ctx.runtime.transport.thermia_last_valid_frame_ms)<=10000u;
  const auto fresh=[&](unsigned reg,uint32_t maxAge=300000u)->bool {
    return ::thermia_clean::initializers::native_register_fresh(qualified,reg,epoch,now,maxAge,thermia_ctx.runtime.session.native_session_order_floor,thermia_ctx.runtime.cache.svc1_words,thermia_ctx.runtime.cache.native_register_metadata);
  };
  const auto raw=[&](unsigned reg)->uint16_t {return thermia_ctx.runtime.cache.svc1_words[reg-0x03E8u];};
  if(!qualified)return {"UNAVAILABLE / native session not qualified"};
  unsigned words=0;for(unsigned i=0;i<thermia_ctx.runtime.cache.svc1_words.size();i++)if(fresh(0x03E8u+i))++words;
  const uint16_t starts[]={0x03E8,0x03FC,0x0410,0x042E,0x0442,0x0456,0x046A,0x04A6,0x04BA,0x0532,0x0546,0x047E,0x0492,0x04D8,0x04F6,0x050A,0x051E};
  const uint8_t counts[]={14,11,22,15,13,12,18,13,22,18,20,19,11,27,14,19,10};
  unsigned valid=0;std::string missing;
  for(unsigned k=0;k<17u;k++){bool ok=true;const unsigned base=starts[k]-0x03E8u;const uint32_t t=thermia_ctx.runtime.cache.native_register_metadata[0][base];
    for(unsigned j=0;j<counts[k];j++)if(!fresh(starts[k]+j)||thermia_ctx.runtime.cache.native_register_metadata[0][base+j]!=t)ok=false;
    if(ok)++valid;else{char b[10];snprintf(b,sizeof(b)," %04X",unsigned(starts[k]));missing+=b;}}
  return {std::to_string(valid)+"/17 Service configuration pages / "+std::to_string(words)+" fresh words (300s) / "+(missing.empty()?"ALL FRESH":"missing:"+missing)};
}

// Service-dev085.6 PRIVATE source line 27650: text_sensor / 197
template <class Bindings, class TextEntity>
inline std::optional<std::string> svc29_page_0410_read(Bindings& bindings, TextEntity& entity) {
  static Bindings& thermia_ctx = bindings;
  const uint32_t now=millis(), epoch=thermia_ctx.runtime.session.write_arm_ms;
  const bool qualified=epoch && thermia_ctx.runtime.session.write_active && thermia_ctx.runtime.session.write_config_synced && thermia_ctx.runtime.session.write_stage==40u &&
    thermia_ctx.runtime.session.main01_m6_session_state==5u && ::thermia_clean::initializers::native_session_identity(epoch,thermia_ctx.runtime.session.main01_m6_session_epoch,thermia_ctx.runtime.session.main01_native_accepted_epoch,thermia_ctx.runtime.session.main01_cm930_shadow_epoch,thermia_ctx.runtime.session.main01_cm930_shadow_version) &&
    (thermia_ctx.runtime.session.main01_cm930_shadow_state==1u || thermia_ctx.runtime.session.main01_cm930_shadow_state==2u) &&
    !thermia_ctx.runtime.session.w2r36_abort_latched && thermia_ctx.thermia_bus_healthy->state &&
    thermia_ctx.runtime.transport.thermia_last_valid_frame_ms && uint32_t(now-thermia_ctx.runtime.transport.thermia_last_valid_frame_ms)<=10000u;
  const auto fresh=[&](unsigned reg,uint32_t maxAge=300000u)->bool {
    return ::thermia_clean::initializers::native_register_fresh(qualified,reg,epoch,now,maxAge,thermia_ctx.runtime.session.native_session_order_floor,thermia_ctx.runtime.cache.svc1_words,thermia_ctx.runtime.cache.native_register_metadata);
  };
  const unsigned base=0x0410u-0x03E8u;
  const uint32_t t=thermia_ctx.runtime.cache.native_register_metadata[0][base];
  if(!fresh(0x0410u,600000u))return publication::text_if_changed("UNAVAILABLE / no fresh same-session page", entity);
  unsigned count=0;
  for(const unsigned n:std::array<unsigned,2>{22u,21u}){
    bool exact=true;for(unsigned j=0;j<n;j++)if(!fresh(0x0410u+j,600000u)||thermia_ctx.runtime.cache.native_register_metadata[0][base+j]!=t)exact=false;
    if(exact){count=n;break;}
  }
  if(!count)return publication::text_if_changed("UNAVAILABLE / incomplete page", entity);
  return publication::raw_page_if_changed<22>("0410", count, thermia_ctx.runtime.cache.svc1_words.data()+base, entity);
}

// Service-dev085.6 PRIVATE source line 27680: text_sensor / 198
template <class Bindings, class TextEntity>
inline std::optional<std::string> svc29_page_042e_read(Bindings& bindings, TextEntity& entity) {
  static Bindings& thermia_ctx = bindings;
  const uint32_t now=millis(), epoch=thermia_ctx.runtime.session.write_arm_ms;
  const bool qualified=epoch && thermia_ctx.runtime.session.write_active && thermia_ctx.runtime.session.write_config_synced && thermia_ctx.runtime.session.write_stage==40u &&
    thermia_ctx.runtime.session.main01_m6_session_state==5u && ::thermia_clean::initializers::native_session_identity(epoch,thermia_ctx.runtime.session.main01_m6_session_epoch,thermia_ctx.runtime.session.main01_native_accepted_epoch,thermia_ctx.runtime.session.main01_cm930_shadow_epoch,thermia_ctx.runtime.session.main01_cm930_shadow_version) &&
    (thermia_ctx.runtime.session.main01_cm930_shadow_state==1u || thermia_ctx.runtime.session.main01_cm930_shadow_state==2u) &&
    !thermia_ctx.runtime.session.w2r36_abort_latched && thermia_ctx.thermia_bus_healthy->state &&
    thermia_ctx.runtime.transport.thermia_last_valid_frame_ms && uint32_t(now-thermia_ctx.runtime.transport.thermia_last_valid_frame_ms)<=10000u;
  const auto fresh=[&](unsigned reg,uint32_t maxAge=300000u)->bool {
    return ::thermia_clean::initializers::native_register_fresh(qualified,reg,epoch,now,maxAge,thermia_ctx.runtime.session.native_session_order_floor,thermia_ctx.runtime.cache.svc1_words,thermia_ctx.runtime.cache.native_register_metadata);
  };
  const unsigned base=0x042Eu-0x03E8u;
  const uint32_t t=thermia_ctx.runtime.cache.native_register_metadata[0][base];
  if(!fresh(0x042Eu,600000u))return publication::text_if_changed("UNAVAILABLE / no fresh same-session page", entity);
  unsigned count=0;
  for(const unsigned n:std::array<unsigned,1>{15u}){
    bool exact=true;for(unsigned j=0;j<n;j++)if(!fresh(0x042Eu+j,600000u)||thermia_ctx.runtime.cache.native_register_metadata[0][base+j]!=t)exact=false;
    if(exact){count=n;break;}
  }
  if(!count)return publication::text_if_changed("UNAVAILABLE / incomplete page", entity);
  return publication::raw_page_if_changed<15>("042E", count, thermia_ctx.runtime.cache.svc1_words.data()+base, entity);
}

// Service-dev085.6 PRIVATE source line 27710: text_sensor / 199
template <class Bindings, class TextEntity>
inline std::optional<std::string> svc29_page_0442_read(Bindings& bindings, TextEntity& entity) {
  static Bindings& thermia_ctx = bindings;
  const uint32_t now=millis(), epoch=thermia_ctx.runtime.session.write_arm_ms;
  const bool qualified=epoch && thermia_ctx.runtime.session.write_active && thermia_ctx.runtime.session.write_config_synced && thermia_ctx.runtime.session.write_stage==40u &&
    thermia_ctx.runtime.session.main01_m6_session_state==5u && ::thermia_clean::initializers::native_session_identity(epoch,thermia_ctx.runtime.session.main01_m6_session_epoch,thermia_ctx.runtime.session.main01_native_accepted_epoch,thermia_ctx.runtime.session.main01_cm930_shadow_epoch,thermia_ctx.runtime.session.main01_cm930_shadow_version) &&
    (thermia_ctx.runtime.session.main01_cm930_shadow_state==1u || thermia_ctx.runtime.session.main01_cm930_shadow_state==2u) &&
    !thermia_ctx.runtime.session.w2r36_abort_latched && thermia_ctx.thermia_bus_healthy->state &&
    thermia_ctx.runtime.transport.thermia_last_valid_frame_ms && uint32_t(now-thermia_ctx.runtime.transport.thermia_last_valid_frame_ms)<=10000u;
  const auto fresh=[&](unsigned reg,uint32_t maxAge=300000u)->bool {
    return ::thermia_clean::initializers::native_register_fresh(qualified,reg,epoch,now,maxAge,thermia_ctx.runtime.session.native_session_order_floor,thermia_ctx.runtime.cache.svc1_words,thermia_ctx.runtime.cache.native_register_metadata);
  };
  const unsigned base=0x0442u-0x03E8u;
  const uint32_t t=thermia_ctx.runtime.cache.native_register_metadata[0][base];
  if(!fresh(0x0442u,600000u))return publication::text_if_changed("UNAVAILABLE / no fresh same-session page", entity);
  unsigned count=0;
  for(const unsigned n:std::array<unsigned,1>{13u}){
    bool exact=true;for(unsigned j=0;j<n;j++)if(!fresh(0x0442u+j,600000u)||thermia_ctx.runtime.cache.native_register_metadata[0][base+j]!=t)exact=false;
    if(exact){count=n;break;}
  }
  if(!count)return publication::text_if_changed("UNAVAILABLE / incomplete page", entity);
  return publication::raw_page_if_changed<13>("0442", count, thermia_ctx.runtime.cache.svc1_words.data()+base, entity);
}

// Service-dev085.6 PRIVATE source line 27740: text_sensor / 200
template <class Bindings, class TextEntity>
inline std::optional<std::string> svc29_page_0456_read(Bindings& bindings, TextEntity& entity) {
  static Bindings& thermia_ctx = bindings;
  const uint32_t now=millis(), epoch=thermia_ctx.runtime.session.write_arm_ms;
  const bool qualified=epoch && thermia_ctx.runtime.session.write_active && thermia_ctx.runtime.session.write_config_synced && thermia_ctx.runtime.session.write_stage==40u &&
    thermia_ctx.runtime.session.main01_m6_session_state==5u && ::thermia_clean::initializers::native_session_identity(epoch,thermia_ctx.runtime.session.main01_m6_session_epoch,thermia_ctx.runtime.session.main01_native_accepted_epoch,thermia_ctx.runtime.session.main01_cm930_shadow_epoch,thermia_ctx.runtime.session.main01_cm930_shadow_version) &&
    (thermia_ctx.runtime.session.main01_cm930_shadow_state==1u || thermia_ctx.runtime.session.main01_cm930_shadow_state==2u) &&
    !thermia_ctx.runtime.session.w2r36_abort_latched && thermia_ctx.thermia_bus_healthy->state &&
    thermia_ctx.runtime.transport.thermia_last_valid_frame_ms && uint32_t(now-thermia_ctx.runtime.transport.thermia_last_valid_frame_ms)<=10000u;
  const auto fresh=[&](unsigned reg,uint32_t maxAge=300000u)->bool {
    return ::thermia_clean::initializers::native_register_fresh(qualified,reg,epoch,now,maxAge,thermia_ctx.runtime.session.native_session_order_floor,thermia_ctx.runtime.cache.svc1_words,thermia_ctx.runtime.cache.native_register_metadata);
  };
  const unsigned base=0x0456u-0x03E8u;
  const uint32_t t=thermia_ctx.runtime.cache.native_register_metadata[0][base];
  if(!fresh(0x0456u,600000u))return publication::text_if_changed("UNAVAILABLE / no fresh same-session page", entity);
  unsigned count=0;
  for(const unsigned n:std::array<unsigned,1>{12u}){
    bool exact=true;for(unsigned j=0;j<n;j++)if(!fresh(0x0456u+j,600000u)||thermia_ctx.runtime.cache.native_register_metadata[0][base+j]!=t)exact=false;
    if(exact){count=n;break;}
  }
  if(!count)return publication::text_if_changed("UNAVAILABLE / incomplete page", entity);
  return publication::raw_page_if_changed<12>("0456", count, thermia_ctx.runtime.cache.svc1_words.data()+base, entity);
}

// Service-dev085.6 PRIVATE source line 27770: text_sensor / 201
template <class Bindings, class TextEntity>
inline std::optional<std::string> svc29_page_046a_read(Bindings& bindings, TextEntity& entity) {
  static Bindings& thermia_ctx = bindings;
  const uint32_t now=millis(), epoch=thermia_ctx.runtime.session.write_arm_ms;
  const bool qualified=epoch && thermia_ctx.runtime.session.write_active && thermia_ctx.runtime.session.write_config_synced && thermia_ctx.runtime.session.write_stage==40u &&
    thermia_ctx.runtime.session.main01_m6_session_state==5u && ::thermia_clean::initializers::native_session_identity(epoch,thermia_ctx.runtime.session.main01_m6_session_epoch,thermia_ctx.runtime.session.main01_native_accepted_epoch,thermia_ctx.runtime.session.main01_cm930_shadow_epoch,thermia_ctx.runtime.session.main01_cm930_shadow_version) &&
    (thermia_ctx.runtime.session.main01_cm930_shadow_state==1u || thermia_ctx.runtime.session.main01_cm930_shadow_state==2u) &&
    !thermia_ctx.runtime.session.w2r36_abort_latched && thermia_ctx.thermia_bus_healthy->state &&
    thermia_ctx.runtime.transport.thermia_last_valid_frame_ms && uint32_t(now-thermia_ctx.runtime.transport.thermia_last_valid_frame_ms)<=10000u;
  const auto fresh=[&](unsigned reg,uint32_t maxAge=300000u)->bool {
    return ::thermia_clean::initializers::native_register_fresh(qualified,reg,epoch,now,maxAge,thermia_ctx.runtime.session.native_session_order_floor,thermia_ctx.runtime.cache.svc1_words,thermia_ctx.runtime.cache.native_register_metadata);
  };
  const unsigned base=0x046Au-0x03E8u;
  const uint32_t t=thermia_ctx.runtime.cache.native_register_metadata[0][base];
  if(!fresh(0x046Au,600000u))return publication::text_if_changed("UNAVAILABLE / no fresh same-session page", entity);
  unsigned count=0;
  for(const unsigned n:std::array<unsigned,1>{18u}){
    bool exact=true;for(unsigned j=0;j<n;j++)if(!fresh(0x046Au+j,600000u)||thermia_ctx.runtime.cache.native_register_metadata[0][base+j]!=t)exact=false;
    if(exact){count=n;break;}
  }
  if(!count)return publication::text_if_changed("UNAVAILABLE / incomplete page", entity);
  return publication::raw_page_if_changed<18>("046A", count, thermia_ctx.runtime.cache.svc1_words.data()+base, entity);
}

// Service-dev085.6 PRIVATE source line 27800: text_sensor / 202
template <class Bindings, class TextEntity>
inline std::optional<std::string> svc29_page_047e_read(Bindings& bindings, TextEntity& entity) {
  static Bindings& thermia_ctx = bindings;
  const uint32_t now=millis(), epoch=thermia_ctx.runtime.session.write_arm_ms;
  const bool qualified=epoch && thermia_ctx.runtime.session.write_active && thermia_ctx.runtime.session.write_config_synced && thermia_ctx.runtime.session.write_stage==40u &&
    thermia_ctx.runtime.session.main01_m6_session_state==5u && ::thermia_clean::initializers::native_session_identity(epoch,thermia_ctx.runtime.session.main01_m6_session_epoch,thermia_ctx.runtime.session.main01_native_accepted_epoch,thermia_ctx.runtime.session.main01_cm930_shadow_epoch,thermia_ctx.runtime.session.main01_cm930_shadow_version) &&
    (thermia_ctx.runtime.session.main01_cm930_shadow_state==1u || thermia_ctx.runtime.session.main01_cm930_shadow_state==2u) &&
    !thermia_ctx.runtime.session.w2r36_abort_latched && thermia_ctx.thermia_bus_healthy->state &&
    thermia_ctx.runtime.transport.thermia_last_valid_frame_ms && uint32_t(now-thermia_ctx.runtime.transport.thermia_last_valid_frame_ms)<=10000u;
  const auto fresh=[&](unsigned reg,uint32_t maxAge=300000u)->bool {
    return ::thermia_clean::initializers::native_register_fresh(qualified,reg,epoch,now,maxAge,thermia_ctx.runtime.session.native_session_order_floor,thermia_ctx.runtime.cache.svc1_words,thermia_ctx.runtime.cache.native_register_metadata);
  };
  const unsigned base=0x047Eu-0x03E8u;
  const uint32_t t=thermia_ctx.runtime.cache.native_register_metadata[0][base];
  if(!fresh(0x047Eu,600000u))return publication::text_if_changed("UNAVAILABLE / no fresh same-session page", entity);
  unsigned count=0;
  for(const unsigned n:std::array<unsigned,1>{19u}){
    bool exact=true;for(unsigned j=0;j<n;j++)if(!fresh(0x047Eu+j,600000u)||thermia_ctx.runtime.cache.native_register_metadata[0][base+j]!=t)exact=false;
    if(exact){count=n;break;}
  }
  if(!count)return publication::text_if_changed("UNAVAILABLE / incomplete page", entity);
  return publication::raw_page_if_changed<19>("047E", count, thermia_ctx.runtime.cache.svc1_words.data()+base, entity);
}

// Service-dev085.6 PRIVATE source line 27830: text_sensor / 203
template <class Bindings, class TextEntity>
inline std::optional<std::string> svc29_page_0492_read(Bindings& bindings, TextEntity& entity) {
  static Bindings& thermia_ctx = bindings;
  const uint32_t now=millis(), epoch=thermia_ctx.runtime.session.write_arm_ms;
  const bool qualified=epoch && thermia_ctx.runtime.session.write_active && thermia_ctx.runtime.session.write_config_synced && thermia_ctx.runtime.session.write_stage==40u &&
    thermia_ctx.runtime.session.main01_m6_session_state==5u && ::thermia_clean::initializers::native_session_identity(epoch,thermia_ctx.runtime.session.main01_m6_session_epoch,thermia_ctx.runtime.session.main01_native_accepted_epoch,thermia_ctx.runtime.session.main01_cm930_shadow_epoch,thermia_ctx.runtime.session.main01_cm930_shadow_version) &&
    (thermia_ctx.runtime.session.main01_cm930_shadow_state==1u || thermia_ctx.runtime.session.main01_cm930_shadow_state==2u) &&
    !thermia_ctx.runtime.session.w2r36_abort_latched && thermia_ctx.thermia_bus_healthy->state &&
    thermia_ctx.runtime.transport.thermia_last_valid_frame_ms && uint32_t(now-thermia_ctx.runtime.transport.thermia_last_valid_frame_ms)<=10000u;
  const auto fresh=[&](unsigned reg,uint32_t maxAge=300000u)->bool {
    return ::thermia_clean::initializers::native_register_fresh(qualified,reg,epoch,now,maxAge,thermia_ctx.runtime.session.native_session_order_floor,thermia_ctx.runtime.cache.svc1_words,thermia_ctx.runtime.cache.native_register_metadata);
  };
  const unsigned base=0x0492u-0x03E8u;
  const uint32_t t=thermia_ctx.runtime.cache.native_register_metadata[0][base];
  if(!fresh(0x0492u,600000u))return publication::text_if_changed("UNAVAILABLE / no fresh same-session page", entity);
  unsigned count=0;
  for(const unsigned n:std::array<unsigned,2>{11u,9u}){
    bool exact=true;for(unsigned j=0;j<n;j++)if(!fresh(0x0492u+j,600000u)||thermia_ctx.runtime.cache.native_register_metadata[0][base+j]!=t)exact=false;
    if(exact){count=n;break;}
  }
  if(!count)return publication::text_if_changed("UNAVAILABLE / incomplete page", entity);
  return publication::raw_page_if_changed<11>("0492", count, thermia_ctx.runtime.cache.svc1_words.data()+base, entity);
}

// Service-dev085.6 PRIVATE source line 27860: text_sensor / 204
template <class Bindings, class TextEntity>
inline std::optional<std::string> svc29_page_04a6_read(Bindings& bindings, TextEntity& entity) {
  static Bindings& thermia_ctx = bindings;
  const uint32_t now=millis(), epoch=thermia_ctx.runtime.session.write_arm_ms;
  const bool qualified=epoch && thermia_ctx.runtime.session.write_active && thermia_ctx.runtime.session.write_config_synced && thermia_ctx.runtime.session.write_stage==40u &&
    thermia_ctx.runtime.session.main01_m6_session_state==5u && ::thermia_clean::initializers::native_session_identity(epoch,thermia_ctx.runtime.session.main01_m6_session_epoch,thermia_ctx.runtime.session.main01_native_accepted_epoch,thermia_ctx.runtime.session.main01_cm930_shadow_epoch,thermia_ctx.runtime.session.main01_cm930_shadow_version) &&
    (thermia_ctx.runtime.session.main01_cm930_shadow_state==1u || thermia_ctx.runtime.session.main01_cm930_shadow_state==2u) &&
    !thermia_ctx.runtime.session.w2r36_abort_latched && thermia_ctx.thermia_bus_healthy->state &&
    thermia_ctx.runtime.transport.thermia_last_valid_frame_ms && uint32_t(now-thermia_ctx.runtime.transport.thermia_last_valid_frame_ms)<=10000u;
  const auto fresh=[&](unsigned reg,uint32_t maxAge=300000u)->bool {
    return ::thermia_clean::initializers::native_register_fresh(qualified,reg,epoch,now,maxAge,thermia_ctx.runtime.session.native_session_order_floor,thermia_ctx.runtime.cache.svc1_words,thermia_ctx.runtime.cache.native_register_metadata);
  };
  const unsigned base=0x04A6u-0x03E8u;
  const uint32_t t=thermia_ctx.runtime.cache.native_register_metadata[0][base];
  if(!fresh(0x04A6u,600000u))return publication::text_if_changed("UNAVAILABLE / no fresh same-session page", entity);
  unsigned count=0;
  for(const unsigned n:std::array<unsigned,1>{13u}){
    bool exact=true;for(unsigned j=0;j<n;j++)if(!fresh(0x04A6u+j,600000u)||thermia_ctx.runtime.cache.native_register_metadata[0][base+j]!=t)exact=false;
    if(exact){count=n;break;}
  }
  if(!count)return publication::text_if_changed("UNAVAILABLE / incomplete page", entity);
  return publication::raw_page_if_changed<13>("04A6", count, thermia_ctx.runtime.cache.svc1_words.data()+base, entity);
}

// Service-dev085.6 PRIVATE source line 27890: text_sensor / 205
template <class Bindings, class TextEntity>
inline std::optional<std::string> svc29_page_04ba_read(Bindings& bindings, TextEntity& entity) {
  static Bindings& thermia_ctx = bindings;
  const uint32_t now=millis(), epoch=thermia_ctx.runtime.session.write_arm_ms;
  const bool qualified=epoch && thermia_ctx.runtime.session.write_active && thermia_ctx.runtime.session.write_config_synced && thermia_ctx.runtime.session.write_stage==40u &&
    thermia_ctx.runtime.session.main01_m6_session_state==5u && ::thermia_clean::initializers::native_session_identity(epoch,thermia_ctx.runtime.session.main01_m6_session_epoch,thermia_ctx.runtime.session.main01_native_accepted_epoch,thermia_ctx.runtime.session.main01_cm930_shadow_epoch,thermia_ctx.runtime.session.main01_cm930_shadow_version) &&
    (thermia_ctx.runtime.session.main01_cm930_shadow_state==1u || thermia_ctx.runtime.session.main01_cm930_shadow_state==2u) &&
    !thermia_ctx.runtime.session.w2r36_abort_latched && thermia_ctx.thermia_bus_healthy->state &&
    thermia_ctx.runtime.transport.thermia_last_valid_frame_ms && uint32_t(now-thermia_ctx.runtime.transport.thermia_last_valid_frame_ms)<=10000u;
  const auto fresh=[&](unsigned reg,uint32_t maxAge=300000u)->bool {
    return ::thermia_clean::initializers::native_register_fresh(qualified,reg,epoch,now,maxAge,thermia_ctx.runtime.session.native_session_order_floor,thermia_ctx.runtime.cache.svc1_words,thermia_ctx.runtime.cache.native_register_metadata);
  };
  const unsigned base=0x04BAu-0x03E8u;
  const uint32_t t=thermia_ctx.runtime.cache.native_register_metadata[0][base];
  if(!fresh(0x04BAu,600000u))return publication::text_if_changed("UNAVAILABLE / no fresh same-session page", entity);
  unsigned count=0;
  for(const unsigned n:std::array<unsigned,1>{22u}){
    bool exact=true;for(unsigned j=0;j<n;j++)if(!fresh(0x04BAu+j,600000u)||thermia_ctx.runtime.cache.native_register_metadata[0][base+j]!=t)exact=false;
    if(exact){count=n;break;}
  }
  if(!count)return publication::text_if_changed("UNAVAILABLE / incomplete page", entity);
  return publication::raw_page_if_changed<22>("04BA", count, thermia_ctx.runtime.cache.svc1_words.data()+base, entity);
}

// Service-dev085.6 PRIVATE source line 27920: text_sensor / 206
template <class Bindings, class TextEntity>
inline std::optional<std::string> svc29_page_04d8_read(Bindings& bindings, TextEntity& entity) {
  static Bindings& thermia_ctx = bindings;
  const uint32_t now=millis(), epoch=thermia_ctx.runtime.session.write_arm_ms;
  const bool qualified=epoch && thermia_ctx.runtime.session.write_active && thermia_ctx.runtime.session.write_config_synced && thermia_ctx.runtime.session.write_stage==40u &&
    thermia_ctx.runtime.session.main01_m6_session_state==5u && ::thermia_clean::initializers::native_session_identity(epoch,thermia_ctx.runtime.session.main01_m6_session_epoch,thermia_ctx.runtime.session.main01_native_accepted_epoch,thermia_ctx.runtime.session.main01_cm930_shadow_epoch,thermia_ctx.runtime.session.main01_cm930_shadow_version) &&
    (thermia_ctx.runtime.session.main01_cm930_shadow_state==1u || thermia_ctx.runtime.session.main01_cm930_shadow_state==2u) &&
    !thermia_ctx.runtime.session.w2r36_abort_latched && thermia_ctx.thermia_bus_healthy->state &&
    thermia_ctx.runtime.transport.thermia_last_valid_frame_ms && uint32_t(now-thermia_ctx.runtime.transport.thermia_last_valid_frame_ms)<=10000u;
  const auto fresh=[&](unsigned reg,uint32_t maxAge=300000u)->bool {
    return ::thermia_clean::initializers::native_register_fresh(qualified,reg,epoch,now,maxAge,thermia_ctx.runtime.session.native_session_order_floor,thermia_ctx.runtime.cache.svc1_words,thermia_ctx.runtime.cache.native_register_metadata);
  };
  const unsigned base=0x04D8u-0x03E8u;
  const uint32_t t=thermia_ctx.runtime.cache.native_register_metadata[0][base];
  if(!fresh(0x04D8u,600000u))return publication::text_if_changed("UNAVAILABLE / no fresh same-session page", entity);
  unsigned count=0;
  for(const unsigned n:std::array<unsigned,1>{27u}){
    bool exact=true;for(unsigned j=0;j<n;j++)if(!fresh(0x04D8u+j,600000u)||thermia_ctx.runtime.cache.native_register_metadata[0][base+j]!=t)exact=false;
    if(exact){count=n;break;}
  }
  if(!count)return publication::text_if_changed("UNAVAILABLE / incomplete page", entity);
  return publication::raw_page_if_changed<27>("04D8", count, thermia_ctx.runtime.cache.svc1_words.data()+base, entity);
}

// Service-dev085.6 PRIVATE source line 27950: text_sensor / 207
template <class Bindings, class TextEntity>
inline std::optional<std::string> svc29_page_04f6_read(Bindings& bindings, TextEntity& entity) {
  static Bindings& thermia_ctx = bindings;
  const uint32_t now=millis(), epoch=thermia_ctx.runtime.session.write_arm_ms;
  const bool qualified=epoch && thermia_ctx.runtime.session.write_active && thermia_ctx.runtime.session.write_config_synced && thermia_ctx.runtime.session.write_stage==40u &&
    thermia_ctx.runtime.session.main01_m6_session_state==5u && ::thermia_clean::initializers::native_session_identity(epoch,thermia_ctx.runtime.session.main01_m6_session_epoch,thermia_ctx.runtime.session.main01_native_accepted_epoch,thermia_ctx.runtime.session.main01_cm930_shadow_epoch,thermia_ctx.runtime.session.main01_cm930_shadow_version) &&
    (thermia_ctx.runtime.session.main01_cm930_shadow_state==1u || thermia_ctx.runtime.session.main01_cm930_shadow_state==2u) &&
    !thermia_ctx.runtime.session.w2r36_abort_latched && thermia_ctx.thermia_bus_healthy->state &&
    thermia_ctx.runtime.transport.thermia_last_valid_frame_ms && uint32_t(now-thermia_ctx.runtime.transport.thermia_last_valid_frame_ms)<=10000u;
  const auto fresh=[&](unsigned reg,uint32_t maxAge=300000u)->bool {
    return ::thermia_clean::initializers::native_register_fresh(qualified,reg,epoch,now,maxAge,thermia_ctx.runtime.session.native_session_order_floor,thermia_ctx.runtime.cache.svc1_words,thermia_ctx.runtime.cache.native_register_metadata);
  };
  const unsigned base=0x04F6u-0x03E8u;
  const uint32_t t=thermia_ctx.runtime.cache.native_register_metadata[0][base];
  if(!fresh(0x04F6u,600000u))return publication::text_if_changed("UNAVAILABLE / no fresh same-session page", entity);
  unsigned count=0;
  for(const unsigned n:std::array<unsigned,1>{14u}){
    bool exact=true;for(unsigned j=0;j<n;j++)if(!fresh(0x04F6u+j,600000u)||thermia_ctx.runtime.cache.native_register_metadata[0][base+j]!=t)exact=false;
    if(exact){count=n;break;}
  }
  if(!count)return publication::text_if_changed("UNAVAILABLE / incomplete page", entity);
  return publication::raw_page_if_changed<14>("04F6", count, thermia_ctx.runtime.cache.svc1_words.data()+base, entity);
}

// Service-dev085.6 PRIVATE source line 27980: text_sensor / 208
template <class Bindings, class TextEntity>
inline std::optional<std::string> svc29_page_050a_read(Bindings& bindings, TextEntity& entity) {
  static Bindings& thermia_ctx = bindings;
  const uint32_t now=millis(), epoch=thermia_ctx.runtime.session.write_arm_ms;
  const bool qualified=epoch && thermia_ctx.runtime.session.write_active && thermia_ctx.runtime.session.write_config_synced && thermia_ctx.runtime.session.write_stage==40u &&
    thermia_ctx.runtime.session.main01_m6_session_state==5u && ::thermia_clean::initializers::native_session_identity(epoch,thermia_ctx.runtime.session.main01_m6_session_epoch,thermia_ctx.runtime.session.main01_native_accepted_epoch,thermia_ctx.runtime.session.main01_cm930_shadow_epoch,thermia_ctx.runtime.session.main01_cm930_shadow_version) &&
    (thermia_ctx.runtime.session.main01_cm930_shadow_state==1u || thermia_ctx.runtime.session.main01_cm930_shadow_state==2u) &&
    !thermia_ctx.runtime.session.w2r36_abort_latched && thermia_ctx.thermia_bus_healthy->state &&
    thermia_ctx.runtime.transport.thermia_last_valid_frame_ms && uint32_t(now-thermia_ctx.runtime.transport.thermia_last_valid_frame_ms)<=10000u;
  const auto fresh=[&](unsigned reg,uint32_t maxAge=300000u)->bool {
    return ::thermia_clean::initializers::native_register_fresh(qualified,reg,epoch,now,maxAge,thermia_ctx.runtime.session.native_session_order_floor,thermia_ctx.runtime.cache.svc1_words,thermia_ctx.runtime.cache.native_register_metadata);
  };
  const unsigned base=0x050Au-0x03E8u;
  const uint32_t t=thermia_ctx.runtime.cache.native_register_metadata[0][base];
  if(!fresh(0x050Au,600000u))return publication::text_if_changed("UNAVAILABLE / no fresh same-session page", entity);
  unsigned count=0;
  for(const unsigned n:std::array<unsigned,1>{19u}){
    bool exact=true;for(unsigned j=0;j<n;j++)if(!fresh(0x050Au+j,600000u)||thermia_ctx.runtime.cache.native_register_metadata[0][base+j]!=t)exact=false;
    if(exact){count=n;break;}
  }
  if(!count)return publication::text_if_changed("UNAVAILABLE / incomplete page", entity);
  return publication::raw_page_if_changed<19>("050A", count, thermia_ctx.runtime.cache.svc1_words.data()+base, entity);
}

// Service-dev085.6 PRIVATE source line 28010: text_sensor / 209
template <class Bindings, class TextEntity>
inline std::optional<std::string> svc29_page_051e_read(Bindings& bindings, TextEntity& entity) {
  static Bindings& thermia_ctx = bindings;
  const uint32_t now=millis(), epoch=thermia_ctx.runtime.session.write_arm_ms;
  const bool qualified=epoch && thermia_ctx.runtime.session.write_active && thermia_ctx.runtime.session.write_config_synced && thermia_ctx.runtime.session.write_stage==40u &&
    thermia_ctx.runtime.session.main01_m6_session_state==5u && ::thermia_clean::initializers::native_session_identity(epoch,thermia_ctx.runtime.session.main01_m6_session_epoch,thermia_ctx.runtime.session.main01_native_accepted_epoch,thermia_ctx.runtime.session.main01_cm930_shadow_epoch,thermia_ctx.runtime.session.main01_cm930_shadow_version) &&
    (thermia_ctx.runtime.session.main01_cm930_shadow_state==1u || thermia_ctx.runtime.session.main01_cm930_shadow_state==2u) &&
    !thermia_ctx.runtime.session.w2r36_abort_latched && thermia_ctx.thermia_bus_healthy->state &&
    thermia_ctx.runtime.transport.thermia_last_valid_frame_ms && uint32_t(now-thermia_ctx.runtime.transport.thermia_last_valid_frame_ms)<=10000u;
  const auto fresh=[&](unsigned reg,uint32_t maxAge=300000u)->bool {
    return ::thermia_clean::initializers::native_register_fresh(qualified,reg,epoch,now,maxAge,thermia_ctx.runtime.session.native_session_order_floor,thermia_ctx.runtime.cache.svc1_words,thermia_ctx.runtime.cache.native_register_metadata);
  };
  const unsigned base=0x051Eu-0x03E8u;
  const uint32_t t=thermia_ctx.runtime.cache.native_register_metadata[0][base];
  if(!fresh(0x051Eu,600000u))return publication::text_if_changed("UNAVAILABLE / no fresh same-session page", entity);
  unsigned count=0;
  for(const unsigned n:std::array<unsigned,2>{10u,9u}){
    bool exact=true;for(unsigned j=0;j<n;j++)if(!fresh(0x051Eu+j,600000u)||thermia_ctx.runtime.cache.native_register_metadata[0][base+j]!=t)exact=false;
    if(exact){count=n;break;}
  }
  if(!count)return publication::text_if_changed("UNAVAILABLE / incomplete page", entity);
  return publication::raw_page_if_changed<10>("051E", count, thermia_ctx.runtime.cache.svc1_words.data()+base, entity);
}

// Service-dev085.6 PRIVATE source line 28040: text_sensor / 210
template <class Bindings, class TextEntity>
inline std::optional<std::string> svc29_page_0546_read(Bindings& bindings, TextEntity& entity) {
  static Bindings& thermia_ctx = bindings;
  const uint32_t now=millis(), epoch=thermia_ctx.runtime.session.write_arm_ms;
  const bool qualified=epoch && thermia_ctx.runtime.session.write_active && thermia_ctx.runtime.session.write_config_synced && thermia_ctx.runtime.session.write_stage==40u &&
    thermia_ctx.runtime.session.main01_m6_session_state==5u && ::thermia_clean::initializers::native_session_identity(epoch,thermia_ctx.runtime.session.main01_m6_session_epoch,thermia_ctx.runtime.session.main01_native_accepted_epoch,thermia_ctx.runtime.session.main01_cm930_shadow_epoch,thermia_ctx.runtime.session.main01_cm930_shadow_version) &&
    (thermia_ctx.runtime.session.main01_cm930_shadow_state==1u || thermia_ctx.runtime.session.main01_cm930_shadow_state==2u) &&
    !thermia_ctx.runtime.session.w2r36_abort_latched && thermia_ctx.thermia_bus_healthy->state &&
    thermia_ctx.runtime.transport.thermia_last_valid_frame_ms && uint32_t(now-thermia_ctx.runtime.transport.thermia_last_valid_frame_ms)<=10000u;
  const auto fresh=[&](unsigned reg,uint32_t maxAge=300000u)->bool {
    return ::thermia_clean::initializers::native_register_fresh(qualified,reg,epoch,now,maxAge,thermia_ctx.runtime.session.native_session_order_floor,thermia_ctx.runtime.cache.svc1_words,thermia_ctx.runtime.cache.native_register_metadata);
  };
  const unsigned base=0x0546u-0x03E8u;
  const uint32_t t=thermia_ctx.runtime.cache.native_register_metadata[0][base];
  if(!fresh(0x0546u,600000u))return publication::text_if_changed("UNAVAILABLE / no fresh same-session page", entity);
  unsigned count=0;
  for(const unsigned n:std::array<unsigned,1>{20u}){
    bool exact=true;for(unsigned j=0;j<n;j++)if(!fresh(0x0546u+j,600000u)||thermia_ctx.runtime.cache.native_register_metadata[0][base+j]!=t)exact=false;
    if(exact){count=n;break;}
  }
  if(!count)return publication::text_if_changed("UNAVAILABLE / incomplete page", entity);
  return publication::raw_page_if_changed<20>("0546", count, thermia_ctx.runtime.cache.svc1_words.data()+base, entity);
}

// Service-dev085.6 PRIVATE source line 30359: number / 7
template <class Bindings>
inline std::optional<float> svc58_log_interval_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  const uint32_t t=millis(),epoch=thermia_ctx.runtime.session.write_arm_ms;
  if(!epoch || !thermia_ctx.runtime.session.write_active || thermia_ctx.runtime.session.write_stage!=40u || !thermia_ctx.runtime.session.write_config_synced || thermia_ctx.runtime.session.main01_m6_session_state!=5u || !::thermia_clean::initializers::native_session_identity(epoch,thermia_ctx.runtime.session.main01_m6_session_epoch,thermia_ctx.runtime.session.main01_native_accepted_epoch,thermia_ctx.runtime.session.main01_cm930_shadow_epoch,thermia_ctx.runtime.session.main01_cm930_shadow_version) || thermia_ctx.runtime.session.main01_cm930_info_product_epoch!=epoch || thermia_ctx.runtime.session.main01_cm930_info_product_code!=23u || !thermia_ctx.thermia_bus_healthy->state || thermia_ctx.runtime.session.w2r36_abort_latched)return NAN;
  const unsigned base=0x0546u-0x03E8u;
  if(!([&]()->bool { if(!epoch)return false; if(base==0x0546u-0x03E8u){ if(thermia_ctx.runtime.cache.native_current_register_bank[0][3].size()!=20u)return false; return ::thermia_clean::initializers::native_owned_page_fresh(base,20u,epoch,t,thermia_ctx.runtime.cache.native_current_page_epoch[3],thermia_ctx.runtime.cache.native_current_page_rx_ms[3],thermia_ctx.runtime.cache.native_current_register_bank[0][3].data(),thermia_ctx.runtime.cache.svc1_words,thermia_ctx.runtime.cache.native_register_metadata); } return ::thermia_clean::initializers::native_owned_page_fresh(base,18u,epoch,t,thermia_ctx.runtime.cache.native_service_owned_metadata[0][4],thermia_ctx.runtime.cache.native_service_owned_metadata[1][4],(thermia_ctx.runtime.cache.native_service_owned_words.data()+60u),thermia_ctx.runtime.cache.svc1_words,thermia_ctx.runtime.cache.native_register_metadata); }()))return NAN;
  const uint16_t v=thermia_ctx.runtime.cache.native_current_register_bank[0][3][0];return v>=1u && v<=60u?float(v):NAN;
}

// Service-dev085.6 PRIVATE source line 30379: number / 8
template <class Bindings>
inline std::optional<float> svc57_outdoor_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  const uint32_t t=millis(),epoch=thermia_ctx.runtime.session.write_arm_ms;
  const unsigned base=0x046Au-0x03E8u;
  if(!epoch || thermia_ctx.runtime.session.main01_m6_session_state!=5u || !::thermia_clean::initializers::native_session_identity(epoch,thermia_ctx.runtime.session.main01_m6_session_epoch,thermia_ctx.runtime.session.main01_native_accepted_epoch,thermia_ctx.runtime.session.main01_cm930_shadow_epoch,thermia_ctx.runtime.session.main01_cm930_shadow_version) || thermia_ctx.runtime.session.main01_cm930_info_product_epoch!=epoch ||
     thermia_ctx.runtime.session.main01_cm930_info_product_code!=23u || !thermia_ctx.thermia_bus_healthy->state ||
     thermia_ctx.runtime.session.w2r36_abort_latched || !thermia_ctx.runtime.session.write_active)return NAN;
  if(!::thermia_clean::initializers::native_owned_page_fresh(base,18u,epoch,t,thermia_ctx.runtime.cache.native_service_owned_metadata[0][3],thermia_ctx.runtime.cache.native_service_owned_metadata[1][3],(thermia_ctx.runtime.cache.native_service_owned_words.data()+42u),thermia_ctx.runtime.cache.svc1_words,thermia_ctx.runtime.cache.native_register_metadata))return NAN;
  const int16_t value=thermia_ctx.runtime.cache.native_service_owned_words[42];
  return value>=-5 && value<=5?float(value):NAN;
}

// Service-dev085.6 PRIVATE source line 30403: number / 9
template <class Bindings>
inline std::optional<float> svc57_system_supply_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  const uint32_t t=millis(),epoch=thermia_ctx.runtime.session.write_arm_ms;
  const unsigned base=0x046Au-0x03E8u;
  if(!epoch || thermia_ctx.runtime.session.main01_m6_session_state!=5u || !::thermia_clean::initializers::native_session_identity(epoch,thermia_ctx.runtime.session.main01_m6_session_epoch,thermia_ctx.runtime.session.main01_native_accepted_epoch,thermia_ctx.runtime.session.main01_cm930_shadow_epoch,thermia_ctx.runtime.session.main01_cm930_shadow_version) || thermia_ctx.runtime.session.main01_cm930_info_product_epoch!=epoch ||
     thermia_ctx.runtime.session.main01_cm930_info_product_code!=23u || !thermia_ctx.thermia_bus_healthy->state ||
     thermia_ctx.runtime.session.w2r36_abort_latched || !thermia_ctx.runtime.session.write_active)return NAN;
  if(!::thermia_clean::initializers::native_owned_page_fresh(base,18u,epoch,t,thermia_ctx.runtime.cache.native_service_owned_metadata[0][3],thermia_ctx.runtime.cache.native_service_owned_metadata[1][3],(thermia_ctx.runtime.cache.native_service_owned_words.data()+42u),thermia_ctx.runtime.cache.svc1_words,thermia_ctx.runtime.cache.native_register_metadata))return NAN;
  const int16_t value=thermia_ctx.runtime.cache.native_service_owned_words[43];
  return value>=-5 && value<=5?float(value):NAN;
}

// Service-dev085.6 PRIVATE source line 30426: number / 10
template <class Bindings>
inline std::optional<float> svc57_supply_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  const uint32_t t=millis(),epoch=thermia_ctx.runtime.session.write_arm_ms;
  const unsigned base=0x046Au-0x03E8u;
  if(!epoch || thermia_ctx.runtime.session.main01_m6_session_state!=5u || !::thermia_clean::initializers::native_session_identity(epoch,thermia_ctx.runtime.session.main01_m6_session_epoch,thermia_ctx.runtime.session.main01_native_accepted_epoch,thermia_ctx.runtime.session.main01_cm930_shadow_epoch,thermia_ctx.runtime.session.main01_cm930_shadow_version) || thermia_ctx.runtime.session.main01_cm930_info_product_epoch!=epoch ||
     thermia_ctx.runtime.session.main01_cm930_info_product_code!=23u || !thermia_ctx.thermia_bus_healthy->state ||
     thermia_ctx.runtime.session.w2r36_abort_latched || !thermia_ctx.runtime.session.write_active)return NAN;
  if(!::thermia_clean::initializers::native_owned_page_fresh(base,18u,epoch,t,thermia_ctx.runtime.cache.native_service_owned_metadata[0][3],thermia_ctx.runtime.cache.native_service_owned_metadata[1][3],(thermia_ctx.runtime.cache.native_service_owned_words.data()+42u),thermia_ctx.runtime.cache.svc1_words,thermia_ctx.runtime.cache.native_register_metadata))return NAN;
  const int16_t value=thermia_ctx.runtime.cache.native_service_owned_words[44];
  return value>=-5 && value<=5?float(value):NAN;
}

// Service-dev085.6 PRIVATE source line 30450: number / 11
template <class Bindings>
inline std::optional<float> svc57_return_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  const uint32_t t=millis(),epoch=thermia_ctx.runtime.session.write_arm_ms;
  const unsigned base=0x046Au-0x03E8u;
  if(!epoch || thermia_ctx.runtime.session.main01_m6_session_state!=5u || !::thermia_clean::initializers::native_session_identity(epoch,thermia_ctx.runtime.session.main01_m6_session_epoch,thermia_ctx.runtime.session.main01_native_accepted_epoch,thermia_ctx.runtime.session.main01_cm930_shadow_epoch,thermia_ctx.runtime.session.main01_cm930_shadow_version) || thermia_ctx.runtime.session.main01_cm930_info_product_epoch!=epoch ||
     thermia_ctx.runtime.session.main01_cm930_info_product_code!=23u || !thermia_ctx.thermia_bus_healthy->state ||
     thermia_ctx.runtime.session.w2r36_abort_latched || !thermia_ctx.runtime.session.write_active)return NAN;
  if(!::thermia_clean::initializers::native_owned_page_fresh(base,18u,epoch,t,thermia_ctx.runtime.cache.native_service_owned_metadata[0][3],thermia_ctx.runtime.cache.native_service_owned_metadata[1][3],(thermia_ctx.runtime.cache.native_service_owned_words.data()+42u),thermia_ctx.runtime.cache.svc1_words,thermia_ctx.runtime.cache.native_register_metadata))return NAN;
  const unsigned k=0x0541u-0x03E8u;
  if(thermia_ctx.runtime.cache.svc1_words.size()<=k || thermia_ctx.runtime.cache.native_register_metadata[0].size()<=k || thermia_ctx.runtime.cache.native_register_metadata[1].size()<=k || thermia_ctx.runtime.cache.native_register_metadata[1][k]!=epoch || !thermia_ctx.runtime.cache.native_register_metadata[0][k] || uint32_t(t-thermia_ctx.runtime.cache.native_register_metadata[0][k])>300000u || thermia_ctx.runtime.cache.svc1_words[k]==0u)return NAN;
  const int16_t value=thermia_ctx.runtime.cache.native_service_owned_words[45];
  return value>=-5 && value<=5?float(value):NAN;
}

// Service-dev085.6 PRIVATE source line 30475: number / 12
template <class Bindings>
inline std::optional<float> svc57_dhw_lower_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  const uint32_t t=millis(),epoch=thermia_ctx.runtime.session.write_arm_ms;
  const unsigned base=0x046Au-0x03E8u;
  if(!epoch || thermia_ctx.runtime.session.main01_m6_session_state!=5u || !::thermia_clean::initializers::native_session_identity(epoch,thermia_ctx.runtime.session.main01_m6_session_epoch,thermia_ctx.runtime.session.main01_native_accepted_epoch,thermia_ctx.runtime.session.main01_cm930_shadow_epoch,thermia_ctx.runtime.session.main01_cm930_shadow_version) || thermia_ctx.runtime.session.main01_cm930_info_product_epoch!=epoch ||
     thermia_ctx.runtime.session.main01_cm930_info_product_code!=23u || !thermia_ctx.thermia_bus_healthy->state ||
     thermia_ctx.runtime.session.w2r36_abort_latched || !thermia_ctx.runtime.session.write_active)return NAN;
  if(!::thermia_clean::initializers::native_owned_page_fresh(base,18u,epoch,t,thermia_ctx.runtime.cache.native_service_owned_metadata[0][3],thermia_ctx.runtime.cache.native_service_owned_metadata[1][3],(thermia_ctx.runtime.cache.native_service_owned_words.data()+42u),thermia_ctx.runtime.cache.svc1_words,thermia_ctx.runtime.cache.native_register_metadata))return NAN;
  const int16_t value=thermia_ctx.runtime.cache.native_service_owned_words[46];
  return value>=-5 && value<=5?float(value):NAN;
}

// Service-dev085.6 PRIVATE source line 30498: number / 13
template <class Bindings>
inline std::optional<float> svc57_dhw_upper_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  const uint32_t t=millis(),epoch=thermia_ctx.runtime.session.write_arm_ms;
  const unsigned base=0x046Au-0x03E8u;
  if(!epoch || thermia_ctx.runtime.session.main01_m6_session_state!=5u || !::thermia_clean::initializers::native_session_identity(epoch,thermia_ctx.runtime.session.main01_m6_session_epoch,thermia_ctx.runtime.session.main01_native_accepted_epoch,thermia_ctx.runtime.session.main01_cm930_shadow_epoch,thermia_ctx.runtime.session.main01_cm930_shadow_version) || thermia_ctx.runtime.session.main01_cm930_info_product_epoch!=epoch ||
     thermia_ctx.runtime.session.main01_cm930_info_product_code!=23u || !thermia_ctx.thermia_bus_healthy->state ||
     thermia_ctx.runtime.session.w2r36_abort_latched || !thermia_ctx.runtime.session.write_active)return NAN;
  if(!::thermia_clean::initializers::native_owned_page_fresh(base,18u,epoch,t,thermia_ctx.runtime.cache.native_service_owned_metadata[0][3],thermia_ctx.runtime.cache.native_service_owned_metadata[1][3],(thermia_ctx.runtime.cache.native_service_owned_words.data()+42u),thermia_ctx.runtime.cache.svc1_words,thermia_ctx.runtime.cache.native_register_metadata))return NAN;
  const int16_t value=thermia_ctx.runtime.cache.native_service_owned_words[47];
  return value>=-5 && value<=5?float(value):NAN;
}

// Service-dev085.6 PRIVATE source line 30522: number / 14
template <class Bindings>
inline std::optional<float> svc57_eq_tank_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  const uint32_t t=millis(),epoch=thermia_ctx.runtime.session.write_arm_ms;
  const unsigned base=0x046Au-0x03E8u;
  if(!epoch || thermia_ctx.runtime.session.main01_m6_session_state!=5u || !::thermia_clean::initializers::native_session_identity(epoch,thermia_ctx.runtime.session.main01_m6_session_epoch,thermia_ctx.runtime.session.main01_native_accepted_epoch,thermia_ctx.runtime.session.main01_cm930_shadow_epoch,thermia_ctx.runtime.session.main01_cm930_shadow_version) || thermia_ctx.runtime.session.main01_cm930_info_product_epoch!=epoch ||
     thermia_ctx.runtime.session.main01_cm930_info_product_code!=23u || !thermia_ctx.thermia_bus_healthy->state ||
     thermia_ctx.runtime.session.w2r36_abort_latched || !thermia_ctx.runtime.session.write_active)return NAN;
  if(!::thermia_clean::initializers::native_owned_page_fresh(base,18u,epoch,t,thermia_ctx.runtime.cache.native_service_owned_metadata[0][3],thermia_ctx.runtime.cache.native_service_owned_metadata[1][3],(thermia_ctx.runtime.cache.native_service_owned_words.data()+42u),thermia_ctx.runtime.cache.svc1_words,thermia_ctx.runtime.cache.native_register_metadata))return NAN;
  const unsigned k=0x0541u-0x03E8u;
  if(thermia_ctx.runtime.cache.svc1_words.size()<=k || thermia_ctx.runtime.cache.native_register_metadata[0].size()<=k || thermia_ctx.runtime.cache.native_register_metadata[1].size()<=k || thermia_ctx.runtime.cache.native_register_metadata[1][k]!=epoch || !thermia_ctx.runtime.cache.native_register_metadata[0][k] || uint32_t(t-thermia_ctx.runtime.cache.native_register_metadata[0][k])>300000u || thermia_ctx.runtime.cache.svc1_words[k]==0u)return NAN;
  const int16_t value=thermia_ctx.runtime.cache.native_service_owned_words[52];
  return value>=-5 && value<=5?float(value):NAN;
}

// Service-dev085.6 PRIVATE source line 30548: number / 15
template <class Bindings>
inline std::optional<float> svc57_buffer_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  const uint32_t t=millis(),epoch=thermia_ctx.runtime.session.write_arm_ms;
  const unsigned base=0x046Au-0x03E8u;
  if(!epoch || thermia_ctx.runtime.session.main01_m6_session_state!=5u || !::thermia_clean::initializers::native_session_identity(epoch,thermia_ctx.runtime.session.main01_m6_session_epoch,thermia_ctx.runtime.session.main01_native_accepted_epoch,thermia_ctx.runtime.session.main01_cm930_shadow_epoch,thermia_ctx.runtime.session.main01_cm930_shadow_version) || thermia_ctx.runtime.session.main01_cm930_info_product_epoch!=epoch ||
     thermia_ctx.runtime.session.main01_cm930_info_product_code!=23u || !thermia_ctx.thermia_bus_healthy->state ||
     thermia_ctx.runtime.session.w2r36_abort_latched || !thermia_ctx.runtime.session.write_active)return NAN;
  if(!::thermia_clean::initializers::native_owned_page_fresh(base,18u,epoch,t,thermia_ctx.runtime.cache.native_service_owned_metadata[0][3],thermia_ctx.runtime.cache.native_service_owned_metadata[1][3],(thermia_ctx.runtime.cache.native_service_owned_words.data()+42u),thermia_ctx.runtime.cache.svc1_words,thermia_ctx.runtime.cache.native_register_metadata))return NAN;
  const unsigned k=0x0536u-0x03E8u;
  if(thermia_ctx.runtime.cache.svc1_words.size()<=k || thermia_ctx.runtime.cache.native_register_metadata[0].size()<=k || thermia_ctx.runtime.cache.native_register_metadata[1].size()<=k || thermia_ctx.runtime.cache.native_register_metadata[1][k]!=epoch || !thermia_ctx.runtime.cache.native_register_metadata[0][k] || uint32_t(t-thermia_ctx.runtime.cache.native_register_metadata[0][k])>300000u || thermia_ctx.runtime.cache.svc1_words[k]==0u)return NAN;
  const int16_t value=thermia_ctx.runtime.cache.native_service_owned_words[53];
  return value>=-5 && value<=5?float(value):NAN;
}

// Service-dev085.6 PRIVATE source line 30573: number / 16
template <class Bindings>
inline std::optional<float> svc55_start_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  const uint32_t t=millis(),epoch=thermia_ctx.runtime.session.write_arm_ms;
  const unsigned base=0x0456u-0x03E8u;
  if(!epoch || thermia_ctx.runtime.session.main01_m6_session_state!=5u || !::thermia_clean::initializers::native_session_identity(epoch,thermia_ctx.runtime.session.main01_m6_session_epoch,thermia_ctx.runtime.session.main01_native_accepted_epoch,thermia_ctx.runtime.session.main01_cm930_shadow_epoch,thermia_ctx.runtime.session.main01_cm930_shadow_version) || thermia_ctx.runtime.session.main01_cm930_info_product_epoch!=epoch ||
     thermia_ctx.runtime.session.main01_cm930_info_product_code!=23u || !thermia_ctx.thermia_bus_healthy->state ||
     thermia_ctx.runtime.session.w2r36_abort_latched || !thermia_ctx.runtime.session.write_active)return NAN;
  if(!::thermia_clean::initializers::native_owned_page_fresh(base,12u,epoch,t,thermia_ctx.runtime.cache.native_service_owned_metadata[0][2],thermia_ctx.runtime.cache.native_service_owned_metadata[1][2],(thermia_ctx.runtime.cache.native_service_owned_words.data()+30u),thermia_ctx.runtime.cache.svc1_words,thermia_ctx.runtime.cache.native_register_metadata))return NAN;
  const uint16_t value=thermia_ctx.runtime.cache.native_service_owned_words[31];
  return value>=2u && value<=7u?-15.0f*float(value):NAN;
}

// Service-dev085.6 PRIVATE source line 30597: number / 17
template <class Bindings>
inline std::optional<float> svc55_max_current_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  const uint32_t t=millis(),epoch=thermia_ctx.runtime.session.write_arm_ms;
  const unsigned base=0x0456u-0x03E8u;
  if(!epoch || thermia_ctx.runtime.session.main01_m6_session_state!=5u || !::thermia_clean::initializers::native_session_identity(epoch,thermia_ctx.runtime.session.main01_m6_session_epoch,thermia_ctx.runtime.session.main01_native_accepted_epoch,thermia_ctx.runtime.session.main01_cm930_shadow_epoch,thermia_ctx.runtime.session.main01_cm930_shadow_version) || thermia_ctx.runtime.session.main01_cm930_info_product_epoch!=epoch ||
     thermia_ctx.runtime.session.main01_cm930_info_product_code!=23u || !thermia_ctx.thermia_bus_healthy->state ||
     thermia_ctx.runtime.session.w2r36_abort_latched || !thermia_ctx.runtime.session.write_active)return NAN;
  if(!::thermia_clean::initializers::native_owned_page_fresh(base,12u,epoch,t,thermia_ctx.runtime.cache.native_service_owned_metadata[0][2],thermia_ctx.runtime.cache.native_service_owned_metadata[1][2],(thermia_ctx.runtime.cache.native_service_owned_words.data()+30u),thermia_ctx.runtime.cache.svc1_words,thermia_ctx.runtime.cache.native_register_metadata))return NAN;
  if(!([&]()->bool { const unsigned d=unsigned(82u); const uint16_t target=uint16_t(0u); const uint32_t e=thermia_ctx.runtime.session.write_arm_ms, now=millis(); if(d==82u){const unsigned k=0x0538u-0x03E8u;return e && thermia_ctx.runtime.cache.svc1_words.size()>k && thermia_ctx.runtime.cache.native_register_metadata[0].size()>k && thermia_ctx.runtime.cache.native_register_metadata[1].size()>k && thermia_ctx.runtime.cache.native_register_metadata[1][k]==e && thermia_ctx.runtime.cache.native_register_metadata[0][k] && uint32_t(now-thermia_ctx.runtime.cache.native_register_metadata[0][k])<=300000u && thermia_ctx.runtime.cache.svc1_words[k]==1u;} if(d==91u && target==0u){const uint32_t h=thermia_ctx.runtime.cache.c5dn_hydraulic_rx_ms,o=thermia_ctx.runtime.telemetry.w2r65_0820_ms;return e && h && o && ::thermia_clean::initializers::native_stamp_since_floor(h,thermia_ctx.runtime.session.native_session_order_floor,millis()) && ::thermia_clean::initializers::native_stamp_since_floor(o,thermia_ctx.runtime.session.native_session_order_floor,millis()) && uint32_t(now-h)<=60000u && uint32_t(now-o)<=60000u && int16_t(thermia_ctx.runtime.cache.c5dn_hydraulic_words[0u])>=10 && int16_t(thermia_ctx.runtime.cache.c5dn_hydraulic_words[10u])>=5 && int16_t(thermia_ctx.runtime.telemetry.w2r65_0820_words[5u])>=50;} return true; }()))return NAN;
  const uint16_t value=thermia_ctx.runtime.cache.native_service_owned_words[32];
  return value>=16u && value<=35u?float(value):NAN;
}

// Service-dev085.6 PRIVATE source line 30621: number / 18
template <class Bindings>
inline std::optional<float> svc55_delay_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  const uint32_t t=millis(),epoch=thermia_ctx.runtime.session.write_arm_ms;
  const unsigned base=0x0456u-0x03E8u;
  if(!epoch || thermia_ctx.runtime.session.main01_m6_session_state!=5u || !::thermia_clean::initializers::native_session_identity(epoch,thermia_ctx.runtime.session.main01_m6_session_epoch,thermia_ctx.runtime.session.main01_native_accepted_epoch,thermia_ctx.runtime.session.main01_cm930_shadow_epoch,thermia_ctx.runtime.session.main01_cm930_shadow_version) || thermia_ctx.runtime.session.main01_cm930_info_product_epoch!=epoch ||
     thermia_ctx.runtime.session.main01_cm930_info_product_code!=23u || !thermia_ctx.thermia_bus_healthy->state ||
     thermia_ctx.runtime.session.w2r36_abort_latched || !thermia_ctx.runtime.session.write_active)return NAN;
  if(!::thermia_clean::initializers::native_owned_page_fresh(base,12u,epoch,t,thermia_ctx.runtime.cache.native_service_owned_metadata[0][2],thermia_ctx.runtime.cache.native_service_owned_metadata[1][2],(thermia_ctx.runtime.cache.native_service_owned_words.data()+30u),thermia_ctx.runtime.cache.svc1_words,thermia_ctx.runtime.cache.native_register_metadata))return NAN;
  const uint16_t value=thermia_ctx.runtime.cache.native_service_owned_words[33];
  return value<=120u?float(value):NAN;
}

// Service-dev085.6 PRIVATE source line 30645: number / 19
template <class Bindings>
inline std::optional<float> svc15_041d_start_setting_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  const uint32_t now=millis(), epoch=thermia_ctx.runtime.session.write_arm_ms;
  const unsigned base=unsigned(0x0410u-0x03E8u), ix=base+13u;
  if(epoch==0u || thermia_ctx.runtime.session.main01_m6_session_state!=5u ||
     thermia_ctx.runtime.session.main01_m6_session_epoch!=epoch ||
     thermia_ctx.runtime.session.main01_native_accepted_epoch!=epoch ||
     thermia_ctx.runtime.cache.native_register_metadata[1][ix]!=epoch ||
     thermia_ctx.runtime.refresh.svc5_0410_22_rx_ms==0u ||
     uint32_t(now-thermia_ctx.runtime.refresh.svc5_0410_22_rx_ms)>300000u ||
     thermia_ctx.runtime.cache.native_register_metadata[0][ix]==0u ||
     uint32_t(now-thermia_ctx.runtime.cache.native_register_metadata[0][ix])>300000u) return NAN;
  return float(thermia_ctx.runtime.cache.svc1_words[ix]);
}

// Service-dev085.6 PRIVATE source line 30672: number / 20
template <class Bindings>
inline std::optional<float> svc36_stop_trial_setting_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  const uint32_t now=millis(),epoch=thermia_ctx.runtime.session.write_arm_ms;
  const unsigned base=0x0410u-0x03E8u,ix=base+20u;
  if(!epoch || thermia_ctx.runtime.session.main01_m6_session_state!=5u || thermia_ctx.runtime.session.main01_native_accepted_epoch!=epoch ||
     thermia_ctx.runtime.session.main01_cm930_info_product_epoch!=epoch || thermia_ctx.runtime.session.main01_cm930_info_product_code!=23u ||
     thermia_ctx.runtime.cache.native_register_metadata[1][ix]!=epoch || !thermia_ctx.runtime.cache.native_register_metadata[0][ix] ||
     uint32_t(now-thermia_ctx.runtime.cache.native_register_metadata[0][ix])>300000u)return NAN;
  return float(thermia_ctx.runtime.cache.svc1_words[ix]);
}

// Service-dev085.6 PRIVATE source line 30695: number / 21
template <class Bindings>
inline std::optional<float> svc38_time_trial_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  const uint32_t now=millis(),epoch=thermia_ctx.runtime.session.write_arm_ms;
  const unsigned base=0x0410u-0x03E8u,ix=base+14u;
  if(!epoch || thermia_ctx.runtime.session.main01_m6_session_state!=5u || thermia_ctx.runtime.session.main01_native_accepted_epoch!=epoch ||
     thermia_ctx.runtime.session.main01_cm930_info_product_epoch!=epoch || thermia_ctx.runtime.session.main01_cm930_info_product_code!=23u ||
     thermia_ctx.runtime.cache.native_register_metadata[1][ix]!=epoch || !thermia_ctx.runtime.cache.native_register_metadata[0][ix] ||
     uint32_t(now-thermia_ctx.runtime.cache.native_register_metadata[0][ix])>300000u)return NAN;
  const float value=float(thermia_ctx.runtime.cache.svc1_words[ix])*1.0f;
  return (value>=5.0f && value<=40.0f)?value:NAN;
}

// Service-dev085.6 PRIVATE source line 30719: number / 22
template <class Bindings>
inline std::optional<float> svc38_interval_trial_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  const uint32_t now=millis(),epoch=thermia_ctx.runtime.session.write_arm_ms;
  const unsigned base=0x0410u-0x03E8u,ix=base+15u;
  if(!epoch || thermia_ctx.runtime.session.main01_m6_session_state!=5u || thermia_ctx.runtime.session.main01_native_accepted_epoch!=epoch ||
     thermia_ctx.runtime.session.main01_cm930_info_product_epoch!=epoch || thermia_ctx.runtime.session.main01_cm930_info_product_code!=23u ||
     thermia_ctx.runtime.cache.native_register_metadata[1][ix]!=epoch || !thermia_ctx.runtime.cache.native_register_metadata[0][ix] ||
     uint32_t(now-thermia_ctx.runtime.cache.native_register_metadata[0][ix])>300000u)return NAN;
  if(!(thermia_ctx.runtime.cache.svc1_words.size()>0x6Eu && thermia_ctx.runtime.cache.native_register_metadata[0].size()>0x6Eu && thermia_ctx.runtime.cache.native_register_metadata[1].size()>0x6Eu && thermia_ctx.runtime.cache.native_register_metadata[1][0x6Eu]==thermia_ctx.runtime.session.write_arm_ms && thermia_ctx.runtime.cache.native_register_metadata[0][0x6Eu] && uint32_t(millis()-thermia_ctx.runtime.cache.native_register_metadata[0][0x6Eu])<=210000u && thermia_ctx.runtime.cache.svc1_words[0x6Eu]>=1u && thermia_ctx.runtime.cache.svc1_words[0x6Eu]<=6u))return NAN;
  const float value=float(thermia_ctx.runtime.cache.svc1_words[ix])*1.0f;
  return (value>=0.0f && value<=90.0f)?value:NAN;
}

// Service-dev085.6 PRIVATE source line 30744: number / 23
template <class Bindings>
inline std::optional<float> svc38_influence_trial_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  const uint32_t now=millis(),epoch=thermia_ctx.runtime.session.write_arm_ms;
  const unsigned base=0x0410u-0x03E8u,ix=base+18u;
  if(!epoch || thermia_ctx.runtime.session.main01_m6_session_state!=5u || thermia_ctx.runtime.session.main01_native_accepted_epoch!=epoch ||
     thermia_ctx.runtime.session.main01_cm930_info_product_epoch!=epoch || thermia_ctx.runtime.session.main01_cm930_info_product_code!=23u ||
     thermia_ctx.runtime.cache.native_register_metadata[1][ix]!=epoch || !thermia_ctx.runtime.cache.native_register_metadata[0][ix] ||
     uint32_t(now-thermia_ctx.runtime.cache.native_register_metadata[0][ix])>300000u)return NAN;
  const float value=float(thermia_ctx.runtime.cache.svc1_words[ix])*5.0f;
  return (value>=0.0f && value<=100.0f)?value:NAN;
}

// Service-dev085.6 PRIVATE source line 30768: number / 24
template <class Bindings>
inline std::optional<float> svc38_eco_influence_trial_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  const uint32_t now=millis(),epoch=thermia_ctx.runtime.session.write_arm_ms;
  const unsigned base=0x0410u-0x03E8u,ix=base+19u;
  if(!epoch || thermia_ctx.runtime.session.main01_m6_session_state!=5u || thermia_ctx.runtime.session.main01_native_accepted_epoch!=epoch ||
     thermia_ctx.runtime.session.main01_cm930_info_product_epoch!=epoch || thermia_ctx.runtime.session.main01_cm930_info_product_code!=23u ||
     thermia_ctx.runtime.cache.native_register_metadata[1][ix]!=epoch || !thermia_ctx.runtime.cache.native_register_metadata[0][ix] ||
     uint32_t(now-thermia_ctx.runtime.cache.native_register_metadata[0][ix])>300000u)return NAN;
  const float value=float(thermia_ctx.runtime.cache.svc1_words[ix])*5.0f;
  return (value>=0.0f && value<=30.0f)?value:NAN;
}

// Service-dev085.6 PRIVATE source line 30792: number / 25
template <class Bindings>
inline std::optional<float> svc43_startup_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  const uint32_t now=millis(), epoch=thermia_ctx.runtime.session.write_arm_ms;
  if(!epoch || thermia_ctx.runtime.session.main01_m6_session_state!=5u || !::thermia_clean::initializers::native_session_identity(epoch,thermia_ctx.runtime.session.main01_m6_session_epoch,thermia_ctx.runtime.session.main01_native_accepted_epoch,thermia_ctx.runtime.session.main01_cm930_shadow_epoch,thermia_ctx.runtime.session.main01_cm930_shadow_version) || thermia_ctx.runtime.session.main01_cm930_info_product_epoch!=epoch ||
     thermia_ctx.runtime.session.main01_cm930_info_product_code!=23u || !thermia_ctx.thermia_bus_healthy->state ||
     thermia_ctx.runtime.cache.native_current_page_epoch[1]!=epoch || !thermia_ctx.runtime.cache.native_current_page_rx_ms[1] || uint32_t(now-thermia_ctx.runtime.cache.native_current_page_rx_ms[1])>300000u ||
     thermia_ctx.runtime.cache.native_current_register_bank[0][1].size()!=15u) return NAN;
  const unsigned v=thermia_ctx.runtime.cache.native_current_register_bank[0][1][5];
  return (v>=1u && v<=30u)?float(v):NAN;
}

// Service-dev085.6 PRIVATE source line 30815: number / 26
template <class Bindings>
inline std::optional<float> svc43_heating_time_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  const uint32_t now=millis(), epoch=thermia_ctx.runtime.session.write_arm_ms;
  if(!epoch || thermia_ctx.runtime.session.main01_m6_session_state!=5u || !::thermia_clean::initializers::native_session_identity(epoch,thermia_ctx.runtime.session.main01_m6_session_epoch,thermia_ctx.runtime.session.main01_native_accepted_epoch,thermia_ctx.runtime.session.main01_cm930_shadow_epoch,thermia_ctx.runtime.session.main01_cm930_shadow_version) || thermia_ctx.runtime.session.main01_cm930_info_product_epoch!=epoch ||
     thermia_ctx.runtime.session.main01_cm930_info_product_code!=23u || !thermia_ctx.thermia_bus_healthy->state ||
     thermia_ctx.runtime.cache.native_current_page_epoch[1]!=epoch || !thermia_ctx.runtime.cache.native_current_page_rx_ms[1] || uint32_t(now-thermia_ctx.runtime.cache.native_current_page_rx_ms[1])>300000u ||
     thermia_ctx.runtime.cache.native_current_register_bank[0][1].size()!=15u) return NAN;
  const unsigned v=thermia_ctx.runtime.cache.native_current_register_bank[0][1][6];
  return (v>=5u && v<=40u)?float(v):NAN;
}

// Service-dev085.6 PRIVATE source line 30838: number / 27
template <class Bindings>
inline std::optional<float> svc44_heat_start_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  const uint32_t now=millis(), epoch=thermia_ctx.runtime.session.write_arm_ms;
  if(!epoch || thermia_ctx.runtime.session.main01_m6_session_state!=5u || !::thermia_clean::initializers::native_session_identity(epoch,thermia_ctx.runtime.session.main01_m6_session_epoch,thermia_ctx.runtime.session.main01_native_accepted_epoch,thermia_ctx.runtime.session.main01_cm930_shadow_epoch,thermia_ctx.runtime.session.main01_cm930_shadow_version) || thermia_ctx.runtime.session.main01_cm930_info_product_epoch!=epoch ||
     thermia_ctx.runtime.session.main01_cm930_info_product_code!=23u || !thermia_ctx.thermia_bus_healthy->state ||
     thermia_ctx.runtime.cache.native_current_page_epoch[1]!=epoch || !thermia_ctx.runtime.cache.native_current_page_rx_ms[1] || uint32_t(now-thermia_ctx.runtime.cache.native_current_page_rx_ms[1])>300000u ||
     thermia_ctx.runtime.cache.native_current_register_bank[0][1].size()!=15u) return NAN;
  const int v=-5*int(int16_t(thermia_ctx.runtime.cache.native_current_register_bank[0][1][3]));
  return (v>=-100 && v<=-5)?float(v):NAN;
}

// Service-dev085.6 PRIVATE source line 30861: number / 28
template <class Bindings>
inline std::optional<float> svc44_heat_stop_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  const uint32_t now=millis(), epoch=thermia_ctx.runtime.session.write_arm_ms;
  if(!epoch || thermia_ctx.runtime.session.main01_m6_session_state!=5u || !::thermia_clean::initializers::native_session_identity(epoch,thermia_ctx.runtime.session.main01_m6_session_epoch,thermia_ctx.runtime.session.main01_native_accepted_epoch,thermia_ctx.runtime.session.main01_cm930_shadow_epoch,thermia_ctx.runtime.session.main01_cm930_shadow_version) || thermia_ctx.runtime.session.main01_cm930_info_product_epoch!=epoch ||
     thermia_ctx.runtime.session.main01_cm930_info_product_code!=23u || !thermia_ctx.thermia_bus_healthy->state ||
     thermia_ctx.runtime.cache.native_current_page_epoch[1]!=epoch || !thermia_ctx.runtime.cache.native_current_page_rx_ms[1] || uint32_t(now-thermia_ctx.runtime.cache.native_current_page_rx_ms[1])>300000u ||
     thermia_ctx.runtime.cache.native_current_register_bank[0][1].size()!=15u) return NAN;
  const int v=-5*int(int16_t(thermia_ctx.runtime.cache.native_current_register_bank[0][1][4]));
  return (v>=0 && v<=100)?float(v):NAN;
}

// Service-dev085.6 PRIVATE source line 30884: number / 29
template <class Bindings>
inline std::optional<float> svc44_leg_duration_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  const uint32_t now=millis(),epoch=thermia_ctx.runtime.session.write_arm_ms;
  const unsigned base=0x0410u-0x03E8u,ix=base+16u;
  if(!epoch || thermia_ctx.runtime.session.main01_m6_session_state!=5u || thermia_ctx.runtime.session.main01_native_accepted_epoch!=epoch ||
     thermia_ctx.runtime.session.main01_cm930_info_product_epoch!=epoch || thermia_ctx.runtime.session.main01_cm930_info_product_code!=23u ||
     thermia_ctx.runtime.cache.native_register_metadata[1][ix]!=epoch || !thermia_ctx.runtime.cache.native_register_metadata[0][ix] ||
     uint32_t(now-thermia_ctx.runtime.cache.native_register_metadata[0][ix])>300000u)return NAN;
  if(!((thermia_ctx.runtime.cache.svc1_words.size()>0x6Eu && thermia_ctx.runtime.cache.native_register_metadata[0].size()>0x6Eu && thermia_ctx.runtime.cache.native_register_metadata[1].size()>0x6Eu && thermia_ctx.runtime.cache.native_register_metadata[1][0x6Eu]==thermia_ctx.runtime.session.write_arm_ms && thermia_ctx.runtime.cache.native_register_metadata[0][0x6Eu] && uint32_t(millis()-thermia_ctx.runtime.cache.native_register_metadata[0][0x6Eu])<=210000u && thermia_ctx.runtime.cache.svc1_words[0x6Eu]>=1u && thermia_ctx.runtime.cache.svc1_words[0x6Eu]<=6u) && (thermia_ctx.runtime.cache.native_current_page_epoch[3]==thermia_ctx.runtime.session.write_arm_ms && thermia_ctx.runtime.cache.native_current_page_rx_ms[3] && uint32_t(millis()-thermia_ctx.runtime.cache.native_current_page_rx_ms[3])<=300000u && thermia_ctx.runtime.cache.native_current_register_bank[0][3].size()==20u && (thermia_ctx.runtime.cache.native_current_register_bank[0][3][13u]==1u || thermia_ctx.runtime.cache.native_current_register_bank[0][3][13u]==3u))))return NAN;
  const float value=float(thermia_ctx.runtime.cache.svc1_words[ix])*1.0f;
  return (value>=0.0f && value<=10.0f)?value:NAN;
}

// Service-dev085.6 PRIVATE source line 30909: number / 30
template <class Bindings>
inline std::optional<float> svc44_leg_stop_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  const uint32_t now=millis(),epoch=thermia_ctx.runtime.session.write_arm_ms;
  const unsigned base=0x0410u-0x03E8u,ix=base+17u;
  if(!epoch || thermia_ctx.runtime.session.main01_m6_session_state!=5u || thermia_ctx.runtime.session.main01_native_accepted_epoch!=epoch ||
     thermia_ctx.runtime.session.main01_cm930_info_product_epoch!=epoch || thermia_ctx.runtime.session.main01_cm930_info_product_code!=23u ||
     thermia_ctx.runtime.cache.native_register_metadata[1][ix]!=epoch || !thermia_ctx.runtime.cache.native_register_metadata[0][ix] ||
     uint32_t(now-thermia_ctx.runtime.cache.native_register_metadata[0][ix])>300000u)return NAN;
  if(!((thermia_ctx.runtime.cache.svc1_words.size()>0x6Eu && thermia_ctx.runtime.cache.native_register_metadata[0].size()>0x6Eu && thermia_ctx.runtime.cache.native_register_metadata[1].size()>0x6Eu && thermia_ctx.runtime.cache.native_register_metadata[1][0x6Eu]==thermia_ctx.runtime.session.write_arm_ms && thermia_ctx.runtime.cache.native_register_metadata[0][0x6Eu] && uint32_t(millis()-thermia_ctx.runtime.cache.native_register_metadata[0][0x6Eu])<=210000u && thermia_ctx.runtime.cache.svc1_words[0x6Eu]>=1u && thermia_ctx.runtime.cache.svc1_words[0x6Eu]<=6u) && (thermia_ctx.runtime.cache.native_current_page_epoch[3]==thermia_ctx.runtime.session.write_arm_ms && thermia_ctx.runtime.cache.native_current_page_rx_ms[3] && uint32_t(millis()-thermia_ctx.runtime.cache.native_current_page_rx_ms[3])<=300000u && thermia_ctx.runtime.cache.native_current_register_bank[0][3].size()==20u && (thermia_ctx.runtime.cache.native_current_register_bank[0][3][13u]==1u || thermia_ctx.runtime.cache.native_current_register_bank[0][3][13u]==3u))))return NAN;
  const float value=float(thermia_ctx.runtime.cache.svc1_words[ix])*1.0f;
  return (value>=50.0f && value<=65.0f)?value:NAN;
}

// Service-dev085.6 PRIVATE source line 30934: number / 31
template <class Bindings>
inline std::optional<float> svc48_cool_start_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  const uint32_t now=millis(), epoch=thermia_ctx.runtime.session.write_arm_ms;
  if(!epoch || thermia_ctx.runtime.session.main01_m6_session_state!=5u || !::thermia_clean::initializers::native_session_identity(epoch,thermia_ctx.runtime.session.main01_m6_session_epoch,thermia_ctx.runtime.session.main01_native_accepted_epoch,thermia_ctx.runtime.session.main01_cm930_shadow_epoch,thermia_ctx.runtime.session.main01_cm930_shadow_version) || thermia_ctx.runtime.session.main01_cm930_info_product_epoch!=epoch ||
     thermia_ctx.runtime.session.main01_cm930_info_product_code!=23u || !thermia_ctx.thermia_bus_healthy->state ||
     thermia_ctx.runtime.cache.native_current_page_epoch[2]!=epoch || !thermia_ctx.runtime.cache.native_current_page_rx_ms[2] || uint32_t(now-thermia_ctx.runtime.cache.native_current_page_rx_ms[2])>300000u ||
     thermia_ctx.runtime.cache.native_current_register_bank[0][2].size()!=13u) return NAN;
  const uint16_t v=thermia_ctx.runtime.cache.native_current_register_bank[0][2][5];
  const float value=5.0f*float(int16_t(v));
  return (value>=-100 && value<=-5)?value:NAN;
}

// Service-dev085.6 PRIVATE source line 30958: number / 32
template <class Bindings>
inline std::optional<float> svc48_cool_stop_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  const uint32_t now=millis(), epoch=thermia_ctx.runtime.session.write_arm_ms;
  if(!epoch || thermia_ctx.runtime.session.main01_m6_session_state!=5u || !::thermia_clean::initializers::native_session_identity(epoch,thermia_ctx.runtime.session.main01_m6_session_epoch,thermia_ctx.runtime.session.main01_native_accepted_epoch,thermia_ctx.runtime.session.main01_cm930_shadow_epoch,thermia_ctx.runtime.session.main01_cm930_shadow_version) || thermia_ctx.runtime.session.main01_cm930_info_product_epoch!=epoch ||
     thermia_ctx.runtime.session.main01_cm930_info_product_code!=23u || !thermia_ctx.thermia_bus_healthy->state ||
     thermia_ctx.runtime.cache.native_current_page_epoch[2]!=epoch || !thermia_ctx.runtime.cache.native_current_page_rx_ms[2] || uint32_t(now-thermia_ctx.runtime.cache.native_current_page_rx_ms[2])>300000u ||
     thermia_ctx.runtime.cache.native_current_register_bank[0][2].size()!=13u) return NAN;
  const uint16_t v=thermia_ctx.runtime.cache.native_current_register_bank[0][2][6];
  const float value=5.0f*float(int16_t(v));
  return (value>=0 && value<=100)?value:NAN;
}

// Service-dev085.6 PRIVATE source line 30982: number / 33
template <class Bindings>
inline std::optional<float> svc48_cool_time_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  const uint32_t now=millis(), epoch=thermia_ctx.runtime.session.write_arm_ms;
  if(!epoch || thermia_ctx.runtime.session.main01_m6_session_state!=5u || !::thermia_clean::initializers::native_session_identity(epoch,thermia_ctx.runtime.session.main01_m6_session_epoch,thermia_ctx.runtime.session.main01_native_accepted_epoch,thermia_ctx.runtime.session.main01_cm930_shadow_epoch,thermia_ctx.runtime.session.main01_cm930_shadow_version) || thermia_ctx.runtime.session.main01_cm930_info_product_epoch!=epoch ||
     thermia_ctx.runtime.session.main01_cm930_info_product_code!=23u || !thermia_ctx.thermia_bus_healthy->state ||
     thermia_ctx.runtime.cache.native_current_page_epoch[2]!=epoch || !thermia_ctx.runtime.cache.native_current_page_rx_ms[2] || uint32_t(now-thermia_ctx.runtime.cache.native_current_page_rx_ms[2])>300000u ||
     thermia_ctx.runtime.cache.native_current_register_bank[0][2].size()!=13u) return NAN;
  const uint16_t v=thermia_ctx.runtime.cache.native_current_register_bank[0][2][7];
  const float value=float(v);
  return (value>=5 && value<=40)?value:NAN;
}

// Service-dev085.6 PRIVATE source line 31006: number / 34
template <class Bindings>
inline std::optional<float> svc48_cool_low_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  const uint32_t now=millis(), epoch=thermia_ctx.runtime.session.write_arm_ms;
  if(!epoch || thermia_ctx.runtime.session.main01_m6_session_state!=5u || !::thermia_clean::initializers::native_session_identity(epoch,thermia_ctx.runtime.session.main01_m6_session_epoch,thermia_ctx.runtime.session.main01_native_accepted_epoch,thermia_ctx.runtime.session.main01_cm930_shadow_epoch,thermia_ctx.runtime.session.main01_cm930_shadow_version) || thermia_ctx.runtime.session.main01_cm930_info_product_epoch!=epoch ||
     thermia_ctx.runtime.session.main01_cm930_info_product_code!=23u || !thermia_ctx.thermia_bus_healthy->state ||
     thermia_ctx.runtime.cache.native_current_page_epoch[2]!=epoch || !thermia_ctx.runtime.cache.native_current_page_rx_ms[2] || uint32_t(now-thermia_ctx.runtime.cache.native_current_page_rx_ms[2])>300000u ||
     thermia_ctx.runtime.cache.native_current_register_bank[0][2].size()!=13u) return NAN;
  const uint16_t v=thermia_ctx.runtime.cache.native_current_register_bank[0][2][11];
  const float value=float(v)/10.0f;
  return (value>=0.5 && value<=5)?value:NAN;
}

// Service-dev085.6 PRIVATE source line 31030: number / 35
template <class Bindings>
inline std::optional<float> svc48_cool_high_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  const uint32_t now=millis(), epoch=thermia_ctx.runtime.session.write_arm_ms;
  if(!epoch || thermia_ctx.runtime.session.main01_m6_session_state!=5u || !::thermia_clean::initializers::native_session_identity(epoch,thermia_ctx.runtime.session.main01_m6_session_epoch,thermia_ctx.runtime.session.main01_native_accepted_epoch,thermia_ctx.runtime.session.main01_cm930_shadow_epoch,thermia_ctx.runtime.session.main01_cm930_shadow_version) || thermia_ctx.runtime.session.main01_cm930_info_product_epoch!=epoch ||
     thermia_ctx.runtime.session.main01_cm930_info_product_code!=23u || !thermia_ctx.thermia_bus_healthy->state ||
     thermia_ctx.runtime.cache.native_current_page_epoch[2]!=epoch || !thermia_ctx.runtime.cache.native_current_page_rx_ms[2] || uint32_t(now-thermia_ctx.runtime.cache.native_current_page_rx_ms[2])>300000u ||
     thermia_ctx.runtime.cache.native_current_register_bank[0][2].size()!=13u) return NAN;
  const uint16_t v=thermia_ctx.runtime.cache.native_current_register_bank[0][2][12];
  const float value=float(v)/10.0f;
  return (value>=0.5 && value<=5)?value:NAN;
}

// Service-dev085.6 PRIVATE source line 31054: number / 36
template <class Bindings>
inline std::optional<float> svc52_start_flow_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  const uint32_t t=millis(),epoch=thermia_ctx.runtime.session.write_arm_ms;
  const unsigned base=0x0492u-0x03E8u;
  if(!epoch || thermia_ctx.runtime.session.main01_m6_session_state!=5u || !::thermia_clean::initializers::native_session_identity(epoch,thermia_ctx.runtime.session.main01_m6_session_epoch,thermia_ctx.runtime.session.main01_native_accepted_epoch,thermia_ctx.runtime.session.main01_cm930_shadow_epoch,thermia_ctx.runtime.session.main01_cm930_shadow_version) || thermia_ctx.runtime.session.main01_cm930_info_product_epoch!=epoch ||
     thermia_ctx.runtime.session.main01_cm930_info_product_code!=23u || !thermia_ctx.thermia_bus_healthy->state ||
     thermia_ctx.runtime.session.w2r36_abort_latched || !thermia_ctx.runtime.session.write_active)return NAN;
  if(!::thermia_clean::initializers::native_owned_page_fresh(base,11u,epoch,t,thermia_ctx.runtime.cache.native_service_owned_metadata[0][0],thermia_ctx.runtime.cache.native_service_owned_metadata[1][0],(thermia_ctx.runtime.cache.native_service_owned_words.data()+0u),thermia_ctx.runtime.cache.svc1_words,thermia_ctx.runtime.cache.native_register_metadata))return NAN;
  const uint16_t value=thermia_ctx.runtime.cache.native_service_owned_words[0];
  return value>=30u && value<=100u?float(value):NAN;
}

// Service-dev085.6 PRIVATE source line 31077: number / 37
template <class Bindings>
inline std::optional<float> svc52_idle_flow_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  const uint32_t t=millis(),epoch=thermia_ctx.runtime.session.write_arm_ms;
  const unsigned base=0x0492u-0x03E8u;
  if(!epoch || thermia_ctx.runtime.session.main01_m6_session_state!=5u || !::thermia_clean::initializers::native_session_identity(epoch,thermia_ctx.runtime.session.main01_m6_session_epoch,thermia_ctx.runtime.session.main01_native_accepted_epoch,thermia_ctx.runtime.session.main01_cm930_shadow_epoch,thermia_ctx.runtime.session.main01_cm930_shadow_version) || thermia_ctx.runtime.session.main01_cm930_info_product_epoch!=epoch ||
     thermia_ctx.runtime.session.main01_cm930_info_product_code!=23u || !thermia_ctx.thermia_bus_healthy->state ||
     thermia_ctx.runtime.session.w2r36_abort_latched || !thermia_ctx.runtime.session.write_active)return NAN;
  if(!::thermia_clean::initializers::native_owned_page_fresh(base,11u,epoch,t,thermia_ctx.runtime.cache.native_service_owned_metadata[0][0],thermia_ctx.runtime.cache.native_service_owned_metadata[1][0],(thermia_ctx.runtime.cache.native_service_owned_words.data()+0u),thermia_ctx.runtime.cache.svc1_words,thermia_ctx.runtime.cache.native_register_metadata))return NAN;
  const uint16_t value=thermia_ctx.runtime.cache.native_service_owned_words[1];
  return value>=30u && value<=100u?float(value):NAN;
}

// Service-dev085.6 PRIVATE source line 31100: number / 38
template <class Bindings>
inline std::optional<float> svc52_max_heat_flow_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  const uint32_t t=millis(),epoch=thermia_ctx.runtime.session.write_arm_ms;
  const unsigned base=0x0492u-0x03E8u;
  if(!epoch || thermia_ctx.runtime.session.main01_m6_session_state!=5u || !::thermia_clean::initializers::native_session_identity(epoch,thermia_ctx.runtime.session.main01_m6_session_epoch,thermia_ctx.runtime.session.main01_native_accepted_epoch,thermia_ctx.runtime.session.main01_cm930_shadow_epoch,thermia_ctx.runtime.session.main01_cm930_shadow_version) || thermia_ctx.runtime.session.main01_cm930_info_product_epoch!=epoch ||
     thermia_ctx.runtime.session.main01_cm930_info_product_code!=23u || !thermia_ctx.thermia_bus_healthy->state ||
     thermia_ctx.runtime.session.w2r36_abort_latched || !thermia_ctx.runtime.session.write_active)return NAN;
  if(!::thermia_clean::initializers::native_owned_page_fresh(base,11u,epoch,t,thermia_ctx.runtime.cache.native_service_owned_metadata[0][0],thermia_ctx.runtime.cache.native_service_owned_metadata[1][0],(thermia_ctx.runtime.cache.native_service_owned_words.data()+0u),thermia_ctx.runtime.cache.svc1_words,thermia_ctx.runtime.cache.native_register_metadata))return NAN;
  const uint16_t value=thermia_ctx.runtime.cache.native_service_owned_words[2];
  return value>=30u && value<=100u?float(value):NAN;
}

// Service-dev085.6 PRIVATE source line 31123: number / 39
template <class Bindings>
inline std::optional<float> svc52_min_heat_flow_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  const uint32_t t=millis(),epoch=thermia_ctx.runtime.session.write_arm_ms;
  const unsigned base=0x0492u-0x03E8u;
  if(!epoch || thermia_ctx.runtime.session.main01_m6_session_state!=5u || !::thermia_clean::initializers::native_session_identity(epoch,thermia_ctx.runtime.session.main01_m6_session_epoch,thermia_ctx.runtime.session.main01_native_accepted_epoch,thermia_ctx.runtime.session.main01_cm930_shadow_epoch,thermia_ctx.runtime.session.main01_cm930_shadow_version) || thermia_ctx.runtime.session.main01_cm930_info_product_epoch!=epoch ||
     thermia_ctx.runtime.session.main01_cm930_info_product_code!=23u || !thermia_ctx.thermia_bus_healthy->state ||
     thermia_ctx.runtime.session.w2r36_abort_latched || !thermia_ctx.runtime.session.write_active)return NAN;
  if(!::thermia_clean::initializers::native_owned_page_fresh(base,11u,epoch,t,thermia_ctx.runtime.cache.native_service_owned_metadata[0][0],thermia_ctx.runtime.cache.native_service_owned_metadata[1][0],(thermia_ctx.runtime.cache.native_service_owned_words.data()+0u),thermia_ctx.runtime.cache.svc1_words,thermia_ctx.runtime.cache.native_register_metadata))return NAN;
  const uint16_t value=thermia_ctx.runtime.cache.native_service_owned_words[4];
  return value>=30u && value<=100u?float(value):NAN;
}

// Service-dev085.6 PRIVATE source line 31146: number / 40
template <class Bindings>
inline std::optional<float> svc52_min_dhw_flow_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  const uint32_t t=millis(),epoch=thermia_ctx.runtime.session.write_arm_ms;
  const unsigned base=0x0492u-0x03E8u;
  if(!epoch || thermia_ctx.runtime.session.main01_m6_session_state!=5u || !::thermia_clean::initializers::native_session_identity(epoch,thermia_ctx.runtime.session.main01_m6_session_epoch,thermia_ctx.runtime.session.main01_native_accepted_epoch,thermia_ctx.runtime.session.main01_cm930_shadow_epoch,thermia_ctx.runtime.session.main01_cm930_shadow_version) || thermia_ctx.runtime.session.main01_cm930_info_product_epoch!=epoch ||
     thermia_ctx.runtime.session.main01_cm930_info_product_code!=23u || !thermia_ctx.thermia_bus_healthy->state ||
     thermia_ctx.runtime.session.w2r36_abort_latched || !thermia_ctx.runtime.session.write_active)return NAN;
  if(!::thermia_clean::initializers::native_owned_page_fresh(base,11u,epoch,t,thermia_ctx.runtime.cache.native_service_owned_metadata[0][0],thermia_ctx.runtime.cache.native_service_owned_metadata[1][0],(thermia_ctx.runtime.cache.native_service_owned_words.data()+0u),thermia_ctx.runtime.cache.svc1_words,thermia_ctx.runtime.cache.native_register_metadata))return NAN;
  const uint16_t value=thermia_ctx.runtime.cache.native_service_owned_words[5];
  return value>=30u && value<=100u?float(value):NAN;
}

// Service-dev085.6 PRIVATE source line 31169: number / 41
template <class Bindings>
inline std::optional<float> svc52_min_cool_flow_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  const uint32_t t=millis(),epoch=thermia_ctx.runtime.session.write_arm_ms;
  const unsigned base=0x0492u-0x03E8u;
  if(!epoch || thermia_ctx.runtime.session.main01_m6_session_state!=5u || !::thermia_clean::initializers::native_session_identity(epoch,thermia_ctx.runtime.session.main01_m6_session_epoch,thermia_ctx.runtime.session.main01_native_accepted_epoch,thermia_ctx.runtime.session.main01_cm930_shadow_epoch,thermia_ctx.runtime.session.main01_cm930_shadow_version) || thermia_ctx.runtime.session.main01_cm930_info_product_epoch!=epoch ||
     thermia_ctx.runtime.session.main01_cm930_info_product_code!=23u || !thermia_ctx.thermia_bus_healthy->state ||
     thermia_ctx.runtime.session.w2r36_abort_latched || !thermia_ctx.runtime.session.write_active)return NAN;
  if(!::thermia_clean::initializers::native_owned_page_fresh(base,11u,epoch,t,thermia_ctx.runtime.cache.native_service_owned_metadata[0][0],thermia_ctx.runtime.cache.native_service_owned_metadata[1][0],(thermia_ctx.runtime.cache.native_service_owned_words.data()+0u),thermia_ctx.runtime.cache.svc1_words,thermia_ctx.runtime.cache.native_register_metadata))return NAN;
  const uint16_t value=thermia_ctx.runtime.cache.native_service_owned_words[6];
  return value>=30u && value<=100u?float(value):NAN;
}

// Service-dev085.6 PRIVATE source line 31193: number / 42
template <class Bindings>
inline std::optional<float> svc52_min_pool_flow_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  const uint32_t t=millis(),epoch=thermia_ctx.runtime.session.write_arm_ms;
  const unsigned base=0x0492u-0x03E8u;
  if(!epoch || thermia_ctx.runtime.session.main01_m6_session_state!=5u || !::thermia_clean::initializers::native_session_identity(epoch,thermia_ctx.runtime.session.main01_m6_session_epoch,thermia_ctx.runtime.session.main01_native_accepted_epoch,thermia_ctx.runtime.session.main01_cm930_shadow_epoch,thermia_ctx.runtime.session.main01_cm930_shadow_version) || thermia_ctx.runtime.session.main01_cm930_info_product_epoch!=epoch ||
     thermia_ctx.runtime.session.main01_cm930_info_product_code!=23u || !thermia_ctx.thermia_bus_healthy->state ||
     thermia_ctx.runtime.session.w2r36_abort_latched || !thermia_ctx.runtime.session.write_active)return NAN;
  if(!::thermia_clean::initializers::native_owned_page_fresh(base,11u,epoch,t,thermia_ctx.runtime.cache.native_service_owned_metadata[0][0],thermia_ctx.runtime.cache.native_service_owned_metadata[1][0],(thermia_ctx.runtime.cache.native_service_owned_words.data()+0u),thermia_ctx.runtime.cache.svc1_words,thermia_ctx.runtime.cache.native_register_metadata))return NAN;
  const uint16_t value=thermia_ctx.runtime.cache.native_service_owned_words[7];
  return value>=30u && value<=100u?float(value):NAN;
}

// Service-dev085.6 PRIVATE source line 31216: number / 43
template <class Bindings>
inline std::optional<float> svc52_max_dhw_charge_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  const uint32_t t=millis(),epoch=thermia_ctx.runtime.session.write_arm_ms;
  const unsigned base=0x0492u-0x03E8u;
  if(!epoch || thermia_ctx.runtime.session.main01_m6_session_state!=5u || !::thermia_clean::initializers::native_session_identity(epoch,thermia_ctx.runtime.session.main01_m6_session_epoch,thermia_ctx.runtime.session.main01_native_accepted_epoch,thermia_ctx.runtime.session.main01_cm930_shadow_epoch,thermia_ctx.runtime.session.main01_cm930_shadow_version) || thermia_ctx.runtime.session.main01_cm930_info_product_epoch!=epoch ||
     thermia_ctx.runtime.session.main01_cm930_info_product_code!=23u || !thermia_ctx.thermia_bus_healthy->state ||
     thermia_ctx.runtime.session.w2r36_abort_latched || !thermia_ctx.runtime.session.write_active)return NAN;
  if(!::thermia_clean::initializers::native_owned_page_fresh(base,11u,epoch,t,thermia_ctx.runtime.cache.native_service_owned_metadata[0][0],thermia_ctx.runtime.cache.native_service_owned_metadata[1][0],(thermia_ctx.runtime.cache.native_service_owned_words.data()+0u),thermia_ctx.runtime.cache.svc1_words,thermia_ctx.runtime.cache.native_register_metadata))return NAN;
  const uint16_t value=thermia_ctx.runtime.cache.native_service_owned_words[8];
  return value>=45u && value<=65u?float(value):NAN;
}

// Service-dev085.6 PRIVATE source line 31239: number / 44
template <class Bindings>
inline std::optional<float> svc52_min_dhw_charge_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  const uint32_t t=millis(),epoch=thermia_ctx.runtime.session.write_arm_ms;
  const unsigned base=0x0492u-0x03E8u;
  if(!epoch || thermia_ctx.runtime.session.main01_m6_session_state!=5u || !::thermia_clean::initializers::native_session_identity(epoch,thermia_ctx.runtime.session.main01_m6_session_epoch,thermia_ctx.runtime.session.main01_native_accepted_epoch,thermia_ctx.runtime.session.main01_cm930_shadow_epoch,thermia_ctx.runtime.session.main01_cm930_shadow_version) || thermia_ctx.runtime.session.main01_cm930_info_product_epoch!=epoch ||
     thermia_ctx.runtime.session.main01_cm930_info_product_code!=23u || !thermia_ctx.thermia_bus_healthy->state ||
     thermia_ctx.runtime.session.w2r36_abort_latched || !thermia_ctx.runtime.session.write_active)return NAN;
  if(!::thermia_clean::initializers::native_owned_page_fresh(base,11u,epoch,t,thermia_ctx.runtime.cache.native_service_owned_metadata[0][0],thermia_ctx.runtime.cache.native_service_owned_metadata[1][0],(thermia_ctx.runtime.cache.native_service_owned_words.data()+0u),thermia_ctx.runtime.cache.svc1_words,thermia_ctx.runtime.cache.native_register_metadata))return NAN;
  const uint16_t value=thermia_ctx.runtime.cache.native_service_owned_words[9];
  return value>=30u && value<=65u?float(value):NAN;
}

// Service-dev085.6 PRIVATE source line 32527: datetime / 0
template <class Bindings>
inline std::optional<ESPTime> cal27_start_date_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  if(!(thermia_ctx.runtime.calendar.cal32_loaded && thermia_ctx.runtime.calendar.cal32_source_epoch!=0u && thermia_ctx.runtime.calendar.cal32_source_epoch==thermia_ctx.runtime.session.write_arm_ms && thermia_ctx.runtime.session.main01_m6_session_state==5u) || thermia_ctx.runtime.calendar.cal26_stage_mode!=0u)return {};
  const auto &v=thermia_ctx.runtime.calendar.cal26_dates;
  if(::thermia_clean::initializers::svc27_wall_seconds(2000u+v[2],v[1],v[0],0,0,0)<0)return {};
  ESPTime value{};value.year=2000u+v[2];value.month=v[1];value.day_of_month=v[0];
  if(thermia_ctx.cal27_start_date->has_state()){
    const auto old=thermia_ctx.cal27_start_date->state_as_esptime();
    if(old.year==value.year && old.month==value.month && old.day_of_month==value.day_of_month)return {};
  }
  return value;
}

// Service-dev085.6 PRIVATE source line 32549: datetime / 1
template <class Bindings>
inline std::optional<ESPTime> cal27_end_date_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  if(!(thermia_ctx.runtime.calendar.cal32_loaded && thermia_ctx.runtime.calendar.cal32_source_epoch!=0u && thermia_ctx.runtime.calendar.cal32_source_epoch==thermia_ctx.runtime.session.write_arm_ms && thermia_ctx.runtime.session.main01_m6_session_state==5u) || thermia_ctx.runtime.calendar.cal26_stage_mode!=0u)return {};
  const auto &v=thermia_ctx.runtime.calendar.cal26_dates;
  if(::thermia_clean::initializers::svc27_wall_seconds(2000u+v[5],v[4],v[3],0,0,0)<0)return {};
  ESPTime value{};value.year=2000u+v[5];value.month=v[4];value.day_of_month=v[3];
  if(thermia_ctx.cal27_end_date->has_state()){
    const auto old=thermia_ctx.cal27_end_date->state_as_esptime();
    if(old.year==value.year && old.month==value.month && old.day_of_month==value.day_of_month)return {};
  }
  return value;
}

// Service-dev085.6 PRIVATE source line 32571: datetime / 2
template <class Bindings>
inline std::optional<ESPTime> cal27_start_time_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  if(!(thermia_ctx.runtime.calendar.cal32_loaded && thermia_ctx.runtime.calendar.cal32_source_epoch!=0u && thermia_ctx.runtime.calendar.cal32_source_epoch==thermia_ctx.runtime.session.write_arm_ms && thermia_ctx.runtime.session.main01_m6_session_state==5u))return {};
  const auto &v=thermia_ctx.runtime.calendar.cal32_stage;
  if(v[1]>23u || v[0]>59u)return {};
  ESPTime value{};value.hour=v[1];value.minute=v[0];value.second=0;
  if(thermia_ctx.cal27_start_time->has_state()){
    const auto old=thermia_ctx.cal27_start_time->state_as_esptime();
    if(old.hour==value.hour && old.minute==value.minute && old.second==0)return {};
  }
  return value;
}

// Service-dev085.6 PRIVATE source line 32593: datetime / 3
template <class Bindings>
inline std::optional<ESPTime> cal27_end_time_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  if(!(thermia_ctx.runtime.calendar.cal32_loaded && thermia_ctx.runtime.calendar.cal32_source_epoch!=0u && thermia_ctx.runtime.calendar.cal32_source_epoch==thermia_ctx.runtime.session.write_arm_ms && thermia_ctx.runtime.session.main01_m6_session_state==5u))return {};
  const auto &v=thermia_ctx.runtime.calendar.cal32_stage;
  if(v[3]>23u || v[2]>59u)return {};
  ESPTime value{};value.hour=v[3];value.minute=v[2];value.second=0;
  if(thermia_ctx.cal27_end_time->has_state()){
    const auto old=thermia_ctx.cal27_end_time->state_as_esptime();
    if(old.hour==value.hour && old.minute==value.minute && old.second==0)return {};
  }
  return value;
}

// Service-dev085.6 PRIVATE source line 32633: select / 1
template <class Bindings>
inline std::optional<std::string> svc58_pool_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  const uint32_t t=millis(),epoch=thermia_ctx.runtime.session.write_arm_ms;
  if(!epoch || !thermia_ctx.runtime.session.write_active || thermia_ctx.runtime.session.write_stage!=40u || !thermia_ctx.runtime.session.write_config_synced || thermia_ctx.runtime.session.main01_m6_session_state!=5u || !::thermia_clean::initializers::native_session_identity(epoch,thermia_ctx.runtime.session.main01_m6_session_epoch,thermia_ctx.runtime.session.main01_native_accepted_epoch,thermia_ctx.runtime.session.main01_cm930_shadow_epoch,thermia_ctx.runtime.session.main01_cm930_shadow_version) || thermia_ctx.runtime.session.main01_cm930_info_product_epoch!=epoch || thermia_ctx.runtime.session.main01_cm930_info_product_code!=23u || !thermia_ctx.thermia_bus_healthy->state || thermia_ctx.runtime.session.w2r36_abort_latched)return {};
  const unsigned base=0x0532u-0x03E8u;
  if(!([&]()->bool { if(!epoch)return false; if(base==0x0546u-0x03E8u){ if(thermia_ctx.runtime.cache.native_current_register_bank[0][3].size()!=20u)return false; return ::thermia_clean::initializers::native_owned_page_fresh(base,20u,epoch,t,thermia_ctx.runtime.cache.native_current_page_epoch[3],thermia_ctx.runtime.cache.native_current_page_rx_ms[3],thermia_ctx.runtime.cache.native_current_register_bank[0][3].data(),thermia_ctx.runtime.cache.svc1_words,thermia_ctx.runtime.cache.native_register_metadata); } return ::thermia_clean::initializers::native_owned_page_fresh(base,18u,epoch,t,thermia_ctx.runtime.cache.native_service_owned_metadata[0][4],thermia_ctx.runtime.cache.native_service_owned_metadata[1][4],(thermia_ctx.runtime.cache.native_service_owned_words.data()+60u),thermia_ctx.runtime.cache.svc1_words,thermia_ctx.runtime.cache.native_register_metadata); }()))return {};
  const uint16_t v=thermia_ctx.runtime.cache.native_service_owned_words[61];const char* o[]={"Off", "On"};if(v>=2u)return {};return std::string(o[v]);
}

// Service-dev085.6 PRIVATE source line 32651: select / 2
template <class Bindings>
inline std::optional<std::string> svc58_shunt1_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  const uint32_t t=millis(),epoch=thermia_ctx.runtime.session.write_arm_ms;
  if(!epoch || !thermia_ctx.runtime.session.write_active || thermia_ctx.runtime.session.write_stage!=40u || !thermia_ctx.runtime.session.write_config_synced || thermia_ctx.runtime.session.main01_m6_session_state!=5u || !::thermia_clean::initializers::native_session_identity(epoch,thermia_ctx.runtime.session.main01_m6_session_epoch,thermia_ctx.runtime.session.main01_native_accepted_epoch,thermia_ctx.runtime.session.main01_cm930_shadow_epoch,thermia_ctx.runtime.session.main01_cm930_shadow_version) || thermia_ctx.runtime.session.main01_cm930_info_product_epoch!=epoch || thermia_ctx.runtime.session.main01_cm930_info_product_code!=23u || !thermia_ctx.thermia_bus_healthy->state || thermia_ctx.runtime.session.w2r36_abort_latched)return {};
  const unsigned base=0x0532u-0x03E8u;
  if(!([&]()->bool { if(!epoch)return false; if(base==0x0546u-0x03E8u){ if(thermia_ctx.runtime.cache.native_current_register_bank[0][3].size()!=20u)return false; return ::thermia_clean::initializers::native_owned_page_fresh(base,20u,epoch,t,thermia_ctx.runtime.cache.native_current_page_epoch[3],thermia_ctx.runtime.cache.native_current_page_rx_ms[3],thermia_ctx.runtime.cache.native_current_register_bank[0][3].data(),thermia_ctx.runtime.cache.svc1_words,thermia_ctx.runtime.cache.native_register_metadata); } return ::thermia_clean::initializers::native_owned_page_fresh(base,18u,epoch,t,thermia_ctx.runtime.cache.native_service_owned_metadata[0][4],thermia_ctx.runtime.cache.native_service_owned_metadata[1][4],(thermia_ctx.runtime.cache.native_service_owned_words.data()+60u),thermia_ctx.runtime.cache.svc1_words,thermia_ctx.runtime.cache.native_register_metadata); }()))return {};
  const uint16_t v=thermia_ctx.runtime.cache.native_service_owned_words[62];const char* o[]={"Off", "Heating Curve", "Constant Temperature"};if(v>=3u)return {};return std::string(o[v]);
}

// Service-dev085.6 PRIVATE source line 32669: select / 3
template <class Bindings>
inline std::optional<std::string> svc58_shunt2_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  const uint32_t t=millis(),epoch=thermia_ctx.runtime.session.write_arm_ms;
  if(!epoch || !thermia_ctx.runtime.session.write_active || thermia_ctx.runtime.session.write_stage!=40u || !thermia_ctx.runtime.session.write_config_synced || thermia_ctx.runtime.session.main01_m6_session_state!=5u || !::thermia_clean::initializers::native_session_identity(epoch,thermia_ctx.runtime.session.main01_m6_session_epoch,thermia_ctx.runtime.session.main01_native_accepted_epoch,thermia_ctx.runtime.session.main01_cm930_shadow_epoch,thermia_ctx.runtime.session.main01_cm930_shadow_version) || thermia_ctx.runtime.session.main01_cm930_info_product_epoch!=epoch || thermia_ctx.runtime.session.main01_cm930_info_product_code!=23u || !thermia_ctx.thermia_bus_healthy->state || thermia_ctx.runtime.session.w2r36_abort_latched)return {};
  const unsigned base=0x0532u-0x03E8u;
  if(!([&]()->bool { if(!epoch)return false; if(base==0x0546u-0x03E8u){ if(thermia_ctx.runtime.cache.native_current_register_bank[0][3].size()!=20u)return false; return ::thermia_clean::initializers::native_owned_page_fresh(base,20u,epoch,t,thermia_ctx.runtime.cache.native_current_page_epoch[3],thermia_ctx.runtime.cache.native_current_page_rx_ms[3],thermia_ctx.runtime.cache.native_current_register_bank[0][3].data(),thermia_ctx.runtime.cache.svc1_words,thermia_ctx.runtime.cache.native_register_metadata); } return ::thermia_clean::initializers::native_owned_page_fresh(base,18u,epoch,t,thermia_ctx.runtime.cache.native_service_owned_metadata[0][4],thermia_ctx.runtime.cache.native_service_owned_metadata[1][4],(thermia_ctx.runtime.cache.native_service_owned_words.data()+60u),thermia_ctx.runtime.cache.svc1_words,thermia_ctx.runtime.cache.native_register_metadata); }()))return {};
  const uint16_t v=thermia_ctx.runtime.cache.native_service_owned_words[63];const char* o[]={"Off", "Heating Curve", "Constant Temperature"};if(v>=3u)return {};return std::string(o[v]);
}

// Service-dev085.6 PRIVATE source line 32687: select / 4
template <class Bindings>
inline std::optional<std::string> svc58_buffer_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  const uint32_t t=millis(),epoch=thermia_ctx.runtime.session.write_arm_ms;
  if(!epoch || !thermia_ctx.runtime.session.write_active || thermia_ctx.runtime.session.write_stage!=40u || !thermia_ctx.runtime.session.write_config_synced || thermia_ctx.runtime.session.main01_m6_session_state!=5u || !::thermia_clean::initializers::native_session_identity(epoch,thermia_ctx.runtime.session.main01_m6_session_epoch,thermia_ctx.runtime.session.main01_native_accepted_epoch,thermia_ctx.runtime.session.main01_cm930_shadow_epoch,thermia_ctx.runtime.session.main01_cm930_shadow_version) || thermia_ctx.runtime.session.main01_cm930_info_product_epoch!=epoch || thermia_ctx.runtime.session.main01_cm930_info_product_code!=23u || !thermia_ctx.thermia_bus_healthy->state || thermia_ctx.runtime.session.w2r36_abort_latched)return {};
  const unsigned base=0x0532u-0x03E8u;
  if(!([&]()->bool { if(!epoch)return false; if(base==0x0546u-0x03E8u){ if(thermia_ctx.runtime.cache.native_current_register_bank[0][3].size()!=20u)return false; return ::thermia_clean::initializers::native_owned_page_fresh(base,20u,epoch,t,thermia_ctx.runtime.cache.native_current_page_epoch[3],thermia_ctx.runtime.cache.native_current_page_rx_ms[3],thermia_ctx.runtime.cache.native_current_register_bank[0][3].data(),thermia_ctx.runtime.cache.svc1_words,thermia_ctx.runtime.cache.native_register_metadata); } return ::thermia_clean::initializers::native_owned_page_fresh(base,18u,epoch,t,thermia_ctx.runtime.cache.native_service_owned_metadata[0][4],thermia_ctx.runtime.cache.native_service_owned_metadata[1][4],(thermia_ctx.runtime.cache.native_service_owned_words.data()+60u),thermia_ctx.runtime.cache.svc1_words,thermia_ctx.runtime.cache.native_register_metadata); }()))return {};
  const uint16_t v=thermia_ctx.runtime.cache.native_service_owned_words[64];const char* o[]={"Off", "On"};if(v>=2u)return {};return std::string(o[v]);
}

// Service-dev085.6 PRIVATE source line 32705: select / 5
template <class Bindings>
inline std::optional<std::string> svc58_optimum_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  const uint32_t t=millis(),epoch=thermia_ctx.runtime.session.write_arm_ms;
  if(!epoch || !thermia_ctx.runtime.session.write_active || thermia_ctx.runtime.session.write_stage!=40u || !thermia_ctx.runtime.session.write_config_synced || thermia_ctx.runtime.session.main01_m6_session_state!=5u || !::thermia_clean::initializers::native_session_identity(epoch,thermia_ctx.runtime.session.main01_m6_session_epoch,thermia_ctx.runtime.session.main01_native_accepted_epoch,thermia_ctx.runtime.session.main01_cm930_shadow_epoch,thermia_ctx.runtime.session.main01_cm930_shadow_version) || thermia_ctx.runtime.session.main01_cm930_info_product_epoch!=epoch || thermia_ctx.runtime.session.main01_cm930_info_product_code!=23u || !thermia_ctx.thermia_bus_healthy->state || thermia_ctx.runtime.session.w2r36_abort_latched)return {};
  const unsigned base=0x0532u-0x03E8u;
  if(!([&]()->bool { if(!epoch)return false; if(base==0x0546u-0x03E8u){ if(thermia_ctx.runtime.cache.native_current_register_bank[0][3].size()!=20u)return false; return ::thermia_clean::initializers::native_owned_page_fresh(base,20u,epoch,t,thermia_ctx.runtime.cache.native_current_page_epoch[3],thermia_ctx.runtime.cache.native_current_page_rx_ms[3],thermia_ctx.runtime.cache.native_current_register_bank[0][3].data(),thermia_ctx.runtime.cache.svc1_words,thermia_ctx.runtime.cache.native_register_metadata); } return ::thermia_clean::initializers::native_owned_page_fresh(base,18u,epoch,t,thermia_ctx.runtime.cache.native_service_owned_metadata[0][4],thermia_ctx.runtime.cache.native_service_owned_metadata[1][4],(thermia_ctx.runtime.cache.native_service_owned_words.data()+60u),thermia_ctx.runtime.cache.svc1_words,thermia_ctx.runtime.cache.native_register_metadata); }()))return {};
  const uint16_t v=thermia_ctx.runtime.cache.native_service_owned_words[65];const char* o[]={"Off", "On"};if(v>=2u)return {};return std::string(o[v]);
}

// Service-dev085.6 PRIVATE source line 32723: select / 6
template <class Bindings>
inline std::optional<std::string> svc58_zoning_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  const uint32_t t=millis(),epoch=thermia_ctx.runtime.session.write_arm_ms;
  if(!epoch || !thermia_ctx.runtime.session.write_active || thermia_ctx.runtime.session.write_stage!=40u || !thermia_ctx.runtime.session.write_config_synced || thermia_ctx.runtime.session.main01_m6_session_state!=5u || !::thermia_clean::initializers::native_session_identity(epoch,thermia_ctx.runtime.session.main01_m6_session_epoch,thermia_ctx.runtime.session.main01_native_accepted_epoch,thermia_ctx.runtime.session.main01_cm930_shadow_epoch,thermia_ctx.runtime.session.main01_cm930_shadow_version) || thermia_ctx.runtime.session.main01_cm930_info_product_epoch!=epoch || thermia_ctx.runtime.session.main01_cm930_info_product_code!=23u || !thermia_ctx.thermia_bus_healthy->state || thermia_ctx.runtime.session.w2r36_abort_latched)return {};
  const unsigned base=0x0532u-0x03E8u;
  if(!([&]()->bool { if(!epoch)return false; if(base==0x0546u-0x03E8u){ if(thermia_ctx.runtime.cache.native_current_register_bank[0][3].size()!=20u)return false; return ::thermia_clean::initializers::native_owned_page_fresh(base,20u,epoch,t,thermia_ctx.runtime.cache.native_current_page_epoch[3],thermia_ctx.runtime.cache.native_current_page_rx_ms[3],thermia_ctx.runtime.cache.native_current_register_bank[0][3].data(),thermia_ctx.runtime.cache.svc1_words,thermia_ctx.runtime.cache.native_register_metadata); } return ::thermia_clean::initializers::native_owned_page_fresh(base,18u,epoch,t,thermia_ctx.runtime.cache.native_service_owned_metadata[0][4],thermia_ctx.runtime.cache.native_service_owned_metadata[1][4],(thermia_ctx.runtime.cache.native_service_owned_words.data()+60u),thermia_ctx.runtime.cache.svc1_words,thermia_ctx.runtime.cache.native_register_metadata); }()))return {};
  const uint16_t v=thermia_ctx.runtime.cache.native_service_owned_words[76];const char* o[]={"Off", "1 Zone", "2 Zones"};if(v>=3u)return {};return std::string(o[v]);
}

// Service-dev085.6 PRIVATE source line 32740: select / 7
template <class Bindings>
inline std::optional<std::string> svc55_max_step_read(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  const uint32_t t=millis(),epoch=thermia_ctx.runtime.session.write_arm_ms;
  const unsigned base=0x0456u-0x03E8u;
  if(!epoch || thermia_ctx.runtime.session.main01_m6_session_state!=5u || !::thermia_clean::initializers::native_session_identity(epoch,thermia_ctx.runtime.session.main01_m6_session_epoch,thermia_ctx.runtime.session.main01_native_accepted_epoch,thermia_ctx.runtime.session.main01_cm930_shadow_epoch,thermia_ctx.runtime.session.main01_cm930_shadow_version) || thermia_ctx.runtime.session.main01_cm930_info_product_epoch!=epoch ||
     thermia_ctx.runtime.session.main01_cm930_info_product_code!=23u || !thermia_ctx.thermia_bus_healthy->state ||
     thermia_ctx.runtime.session.w2r36_abort_latched || !thermia_ctx.runtime.session.write_active)return {};
  if(!::thermia_clean::initializers::native_owned_page_fresh(base,12u,epoch,t,thermia_ctx.runtime.cache.native_service_owned_metadata[0][2],thermia_ctx.runtime.cache.native_service_owned_metadata[1][2],(thermia_ctx.runtime.cache.native_service_owned_words.data()+30u),thermia_ctx.runtime.cache.svc1_words,thermia_ctx.runtime.cache.native_register_metadata))return {};
  const uint16_t value=thermia_ctx.runtime.cache.native_service_owned_words[30];
  const char* options[]={"Off","Step 1","Step 2","Step 3","Step 4","Step 5","P (potential-free relay)"};
  if(value>6u)return {};
  return {std::string(options[value])};
}

} // namespace thermia_clean

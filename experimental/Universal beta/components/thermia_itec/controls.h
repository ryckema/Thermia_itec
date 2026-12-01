#pragma once
#include "common.h"
#include "native_build_policy.h"
#include "initializers.h"
#include "runtime_state.h"
namespace thermia_clean {
using namespace esphome;
// Service-dev085.6 PRIVATE source line 254: switch / 0 / turn_on_action / 0
template <class Bindings>
inline void svc28_refresh_enable_turn_on_action_0(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  // Dev034: all twelve locally observed scoped read pages; enabled by default.
  thermia_ctx.runtime.refresh.svc28_failed=0u;
  ESP_LOGW("svc28", "EXTENDED_REFRESH_ENABLED / all 12 scoped pages / one outstanding / no setting writes");
}

// Service-dev085.6 PRIVATE source line 259: switch / 0 / turn_off_action / 0
template <class Bindings>
inline void svc28_refresh_enable_turn_off_action_0(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  // Cancel only our own unsent intent. A sent request may finish its ACK.
  if(thermia_ctx.runtime.refresh.svc28_index<12u && thermia_ctx.runtime.refresh.svc28_epoch==thermia_ctx.runtime.session.write_arm_ms &&
     thermia_ctx.runtime.refresh.native_app_times[1]==thermia_ctx.runtime.refresh.svc28_arm_ms && !thermia_ctx.runtime.refresh.native_app_flags[0] &&
     thermia_ctx.runtime.refresh.native_app_masks[0]==(uint64_t(1)<<thermia_ctx.runtime.refresh.svc28_ledger_index)) {
    ::thermia_clean::initializers::native_app_event(thermia_ctx.runtime.refresh,::thermia_clean::read_transaction::AppEvent::CancelUnsentService,0u,0u,0u);thermia_ctx.runtime.refresh.svc28_index=255u;
  }
}

// Service-dev085.6 PRIVATE source line 343: switch / 3 / turn_on_action / 0
template <class Bindings>
inline void svcclk_auto_sync_enable_turn_on_action_0(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  thermia_ctx.service_clock_auto_sync_status->publish_state("ENABLED / daily check / correction only if >60s / wait qualified native clock");
  ESP_LOGW("service_clock", "[Service-dev007] AUTO_CLOCK_SYNC_ENABLED next=after native read; 24h cooldown; single S92 owner");
}

// Service-dev085.6 PRIVATE source line 347: switch / 3 / turn_off_action / 0
template <class Bindings>
inline void svcclk_auto_sync_enable_turn_off_action_0(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  if(thermia_ctx.runtime.clock.svcclk_daily_pending && (thermia_ctx.runtime.clock.svcclk_state==1u || thermia_ctx.runtime.clock.svcclk_state==2u || thermia_ctx.runtime.clock.svcclk_state==7u)) {
    thermia_ctx.runtime.clock.svcclk_state=5u; // revoke unsent clock data; existing read lease expires normally
    thermia_ctx.service_clock_sync_status->publish_state("COMPLETE / INCONCLUSIVE / automatic clock write cancelled before data TX");
  }
  thermia_ctx.service_clock_auto_sync_status->publish_state("DISABLED / no new automatic clock write will be armed");
  ESP_LOGW("service_clock", "[Service-dev007] AUTO_CLOCK_SYNC_DISABLED; already-sent data may complete; unsent auto data cancelled");
}

// Service-dev085.6 PRIVATE source line 784: switch / 18 / turn_on_action / 0
template <class Bindings>
inline void w2r52_controller_gap_one_shot_turn_on_action_0(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  thermia_ctx.runtime.session.w2r52_controller_gap_arm_ms=millis();
  ESP_LOGE("thermia_write", "\033[31m[W2R52] CONTROLLER_ONLY_RECOVERY_ARMED oneShot=1 valid120s=1 existingS92Only=1 noSettingTX=1\033[0m");
}

// Service-dev085.6 PRIVATE source line 788: switch / 18 / turn_off_action / 0
template <class Bindings>
inline void w2r52_controller_gap_one_shot_turn_off_action_0(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  thermia_ctx.runtime.session.w2r52_controller_gap_arm_ms=0u;
  ESP_LOGW("thermia_write","[W2R52] CONTROLLER_ONLY_RECOVERY_DISARMED noTX=1");
}

// Service-dev085.6 PRIVATE source line 803: switch / 19 / turn_on_action / 0
template <class Bindings>
inline void w2r77_automatic_validated_writes_turn_on_action_0(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  // Opt-in is user initiated. Nothing here sends or stages a setting.
  if (thermia_ctx.runtime.session.w2r36_abort_latched) {
    ESP_LOGW("thermia_auto", "AUTO_ENABLE_DENIED / manual S92 abort latched this boot / NO TX");
    thermia_ctx.runtime.transactions.w2r77_auto_requested=false;
    return;
  }
  thermia_ctx.runtime.transactions.w2r77_auto_requested=true;
  thermia_ctx.runtime.transactions.w2r77_auto_revoke_pending=false;
  if (thermia_ctx.runtime.transactions.w2r25_heating_session_active && thermia_ctx.runtime.transactions.w2r25_heating_session_epoch==thermia_ctx.runtime.session.write_arm_ms)
    thermia_ctx.runtime.transactions.w2r77_auto_lease=true;
  ESP_LOGW("thermia_auto", "AUTO_OPT_IN / automatic owner-scoped grant after CURRENT4/4 / NO PARAM TX");
}

// Service-dev085.6 PRIVATE source line 816: switch / 19 / turn_off_action / 0
template <class Bindings>
inline void w2r77_automatic_validated_writes_turn_off_action_0(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  thermia_ctx.runtime.transactions.w2r77_auto_requested=false;
  for (auto &d:thermia_ctx.runtime.transactions.w2r78_queue_descriptor)d=0u; // queued only; in-flight allowed to finish
  for (auto &k:thermia_ctx.runtime.transactions.w2r78_queue_kind)k=0u;
  thermia_ctx.runtime.transactions.w2r78_queue_epoch=0u;
  const bool busy=thermia_ctx.runtime.transactions.native_transaction_state[0]!=0u ||
    thermia_ctx.runtime.transactions.native_transaction_state[1]!=0u || thermia_ctx.runtime.transactions.write_write_state!=0u ||
    thermia_ctx.runtime.transactions.oemw_alert_pending || thermia_ctx.runtime.transactions.oemw_read_pending ||
    thermia_ctx.runtime.transactions.w1_curve_armed || thermia_ctx.runtime.transactions.w2_curve_desired_pending || thermia_ctx.runtime.transactions.write_pending_valid;
  // Do not interrupt a physical transaction whose controller receipt is pending.
  if (busy) {
    thermia_ctx.runtime.transactions.w2r77_auto_revoke_pending=true;
    ESP_LOGW("thermia_auto", "AUTO_OPT_OUT_DEFERRED / finish in-flight or S92 ABORT / NO NEW TX");
  } else {
    if (thermia_ctx.runtime.transactions.w2r77_auto_lease) {
      thermia_ctx.runtime.transactions.w2r25_heating_session_active=false;
      thermia_ctx.runtime.transactions.w2r25_heating_session_epoch=0u;
    }
    thermia_ctx.runtime.transactions.w2r77_auto_lease=false;
    thermia_ctx.runtime.transactions.w2r77_auto_revoke_pending=false;
    ESP_LOGW("thermia_auto", "AUTO_OPT_OUT / automatic lease revoked / NO PARAM TX");
  }
}

// Service-dev085.6 PRIVATE source line 849: switch / 20 / turn_on_action / 0
template <class Bindings>
inline void c5dh_periodic_current_enabled_turn_on_action_0(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  ESP_LOGW("main01_m6", "[C5DM] PERIODIC_CURRENT_ENABLED BOOT_DEFAULT_OR_HA / SAME_NATIVE_READ / noDirectTX=1 / WRITE_USER_EXPLICIT_ENABLE_ONLY=1");
}

// Service-dev085.6 PRIVATE source line 852: switch / 20 / turn_off_action / 0
template <class Bindings>
inline void c5dh_periodic_current_enabled_turn_off_action_0(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  if (thermia_ctx.runtime.refresh.c5dk_auto_current_pending_kind==2) {
    thermia_ctx.runtime.refresh.c5dk_auto_current_pending_kind=0;
    thermia_ctx.runtime.refresh.c5dk_auto_current_pending_epoch=0;
    thermia_ctx.runtime.refresh.c5dk_auto_current_pending_generation=0;
    thermia_ctx.runtime.refresh.main01_refresh_last_result="PERIODIC_DISABLED / PENDING AUTO READ CANCELLED / NO TX";
  }
  // MAIN04-B: disabling periodic refresh also revokes a pending
  // *unsent* periodic retry, never a previously transmitted request.
  if (thermia_ctx.runtime.refresh.main04b_retry_pending_kind==2u) {
    thermia_ctx.runtime.refresh.main04b_retry_pending_kind=0u;
    thermia_ctx.runtime.refresh.main04b_retry_pending_epoch=0u;
    thermia_ctx.runtime.refresh.main04b_retry_pending_generation=0u;
  }
  ESP_LOGW("main01_m6", "[C5DK] PERIODIC_CURRENT_DISABLED / pending AUTO read revoked / in-flight already-sent read not cancelled");
}

// Service-dev085.6 PRIVATE source line 878: switch / 21 / turn_on_action / 0
template <class Bindings>
inline void c5ds_cal_auto_enabled_turn_on_action_0(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  thermia_ctx.runtime.calendar.c5ds_cal_auto_lockout=false;
  thermia_ctx.runtime.calendar.c5ds_cal_auto_recovery_used=false;
  thermia_ctx.runtime.calendar.c5ds_cal_auto_waiting=false;
  thermia_ctx.runtime.calendar.c5ds_cal_auto_arm_ms=0;
  thermia_ctx.runtime.calendar.c5ds_cal_auto_last_attempt_ms=0;
  ESP_LOGW("main01_m6","[C5DS-CAL4] AUTO_CAL_ENABLED bootDefaultOrHA=1 scoped12pages=1 ownerGuards=UNCHANGED noDirectTX=1 noHAWrites=1");
}

// Service-dev085.6 PRIVATE source line 886: switch / 21 / turn_off_action / 0
template <class Bindings>
inline void c5ds_cal_auto_enabled_turn_off_action_0(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  // Cancels ONLY an unsent arm attributable to the auto calendar owner;
  // a physically sent request is never undone or duplicated.
  if (thermia_ctx.runtime.calendar.c5ds_cal_auto_waiting && thermia_ctx.runtime.calendar.c5ds_cal_auto_arm_ms!=0 &&
      thermia_ctx.runtime.refresh.native_app_times[1]==thermia_ctx.runtime.calendar.c5ds_cal_auto_arm_ms &&
      !thermia_ctx.runtime.refresh.native_app_flags[0]) {
    ::thermia_clean::initializers::native_app_event(thermia_ctx.runtime.refresh,::thermia_clean::read_transaction::AppEvent::RevokeArmEpoch,0u,0u,0u);
    if(thermia_ctx.runtime.transactions.w104_paged_active) thermia_ctx.w104_paged_resync_status->publish_state("ABORTED / native session reset / NO RETRY");
    thermia_ctx.runtime.transactions.w104_paged_active=false; thermia_ctx.runtime.transactions.w104_paged_batch_mask=0u; thermia_ctx.runtime.transactions.w104_paged_batch_started_ms=0u;
    // Exactly this auto-owned, unsent 12-page generation. A sent
    // physical read cannot be undone. Preserve all raw cache data.
    const uint64_t cal_scope=((uint64_t(1)<<12)-1u)<<11;
    ::thermia_clean::initializers::native_app_event(thermia_ctx.runtime.refresh,::thermia_clean::read_transaction::AppEvent::RevokeCalendarScope,cal_scope,0u,0u);
  }
  thermia_ctx.runtime.calendar.c5ds_cal_auto_waiting=false;
  thermia_ctx.runtime.calendar.c5ds_cal_auto_arm_ms=0;
  ESP_LOGW("main01_m6","[C5DS-CAL4] AUTO_CAL_DISABLED noNewReadTX=1 existingInFlightUnchanged=1");
}

// Service-dev085.6 PRIVATE source line 914: switch / 22 / turn_on_action / 0
template <class Bindings>
inline void exp394_cal_monday_turn_on_action_0(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  if(thermia_ctx.runtime.calendar.w2r83_auto_f1_pending || !thermia_ctx.runtime.calendar.exp452_snapshot_valid ||
     thermia_ctx.runtime.calendar.exp452_seen_mask!=0x07u ||
     thermia_ctx.runtime.calendar.w2r37_calendar_snapshot_epoch!=thermia_ctx.runtime.session.write_arm_ms ||
     thermia_ctx.runtime.session.write_arm_ms==0u || thermia_ctx.runtime.calendar.w2r37_calendar_snapshot_ms==0u ||
     uint32_t(millis()-thermia_ctx.runtime.calendar.w2r37_calendar_snapshot_ms)>=300000UL ||
     thermia_ctx.runtime.calendar.exp452_state!=0u || thermia_ctx.runtime.calendar.w2r56_batch_active ||
     thermia_ctx.runtime.session.main01_m6_session_state!=5u) {
    thermia_ctx.exp394_cal_monday->publish_state((thermia_ctx.runtime.calendar.exp394_weekday_mask&0x01u)!=0u);
    thermia_ctx.exp452_status->publish_state("EDITOR NOT READY / automatic F1 read required; no weekday staged");
    return;
  }
  thermia_ctx.runtime.calendar.exp394_weekday_mask |= 0x01;
  ESP_LOGE("thermia_calendar_editor","\033[38;5;130m[CALENDAR_EDITOR] HA_WEEKDAY_STAGE day=Monday on=1 mask=%04X NO_TX=1\033[0m",unsigned(thermia_ctx.runtime.calendar.exp394_weekday_mask));
}

// Service-dev085.6 PRIVATE source line 929: switch / 22 / turn_off_action / 0
template <class Bindings>
inline void exp394_cal_monday_turn_off_action_0(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  if(thermia_ctx.runtime.calendar.w2r83_auto_f1_pending || !thermia_ctx.runtime.calendar.exp452_snapshot_valid ||
     thermia_ctx.runtime.calendar.exp452_seen_mask!=0x07u ||
     thermia_ctx.runtime.calendar.w2r37_calendar_snapshot_epoch!=thermia_ctx.runtime.session.write_arm_ms ||
     thermia_ctx.runtime.session.write_arm_ms==0u || thermia_ctx.runtime.calendar.w2r37_calendar_snapshot_ms==0u ||
     uint32_t(millis()-thermia_ctx.runtime.calendar.w2r37_calendar_snapshot_ms)>=300000UL ||
     thermia_ctx.runtime.calendar.exp452_state!=0u || thermia_ctx.runtime.calendar.w2r56_batch_active ||
     thermia_ctx.runtime.session.main01_m6_session_state!=5u) {
    thermia_ctx.exp394_cal_monday->publish_state((thermia_ctx.runtime.calendar.exp394_weekday_mask&0x01u)!=0u);
    thermia_ctx.exp452_status->publish_state("EDITOR NOT READY / automatic F1 read required; no weekday staged");
    return;
  }
  thermia_ctx.runtime.calendar.exp394_weekday_mask &= uint16_t(~0x01);
  ESP_LOGE("thermia_calendar_editor","\033[38;5;130m[CALENDAR_EDITOR] HA_WEEKDAY_STAGE day=Monday on=0 mask=%04X NO_TX=1\033[0m",unsigned(thermia_ctx.runtime.calendar.exp394_weekday_mask));
}

// Service-dev085.6 PRIVATE source line 954: switch / 23 / turn_on_action / 0
template <class Bindings>
inline void exp394_cal_tuesday_turn_on_action_0(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  if(thermia_ctx.runtime.calendar.w2r83_auto_f1_pending || !thermia_ctx.runtime.calendar.exp452_snapshot_valid ||
     thermia_ctx.runtime.calendar.exp452_seen_mask!=0x07u ||
     thermia_ctx.runtime.calendar.w2r37_calendar_snapshot_epoch!=thermia_ctx.runtime.session.write_arm_ms ||
     thermia_ctx.runtime.session.write_arm_ms==0u || thermia_ctx.runtime.calendar.w2r37_calendar_snapshot_ms==0u ||
     uint32_t(millis()-thermia_ctx.runtime.calendar.w2r37_calendar_snapshot_ms)>=300000UL ||
     thermia_ctx.runtime.calendar.exp452_state!=0u || thermia_ctx.runtime.calendar.w2r56_batch_active ||
     thermia_ctx.runtime.session.main01_m6_session_state!=5u) {
    thermia_ctx.exp394_cal_tuesday->publish_state((thermia_ctx.runtime.calendar.exp394_weekday_mask&0x02u)!=0u);
    thermia_ctx.exp452_status->publish_state("EDITOR NOT READY / automatic F1 read required; no weekday staged");
    return;
  }
  thermia_ctx.runtime.calendar.exp394_weekday_mask |= 0x02;
  ESP_LOGE("thermia_calendar_editor","\033[38;5;130m[CALENDAR_EDITOR] HA_WEEKDAY_STAGE day=Tuesday on=1 mask=%04X NO_TX=1\033[0m",unsigned(thermia_ctx.runtime.calendar.exp394_weekday_mask));
}

// Service-dev085.6 PRIVATE source line 969: switch / 23 / turn_off_action / 0
template <class Bindings>
inline void exp394_cal_tuesday_turn_off_action_0(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  if(thermia_ctx.runtime.calendar.w2r83_auto_f1_pending || !thermia_ctx.runtime.calendar.exp452_snapshot_valid ||
     thermia_ctx.runtime.calendar.exp452_seen_mask!=0x07u ||
     thermia_ctx.runtime.calendar.w2r37_calendar_snapshot_epoch!=thermia_ctx.runtime.session.write_arm_ms ||
     thermia_ctx.runtime.session.write_arm_ms==0u || thermia_ctx.runtime.calendar.w2r37_calendar_snapshot_ms==0u ||
     uint32_t(millis()-thermia_ctx.runtime.calendar.w2r37_calendar_snapshot_ms)>=300000UL ||
     thermia_ctx.runtime.calendar.exp452_state!=0u || thermia_ctx.runtime.calendar.w2r56_batch_active ||
     thermia_ctx.runtime.session.main01_m6_session_state!=5u) {
    thermia_ctx.exp394_cal_tuesday->publish_state((thermia_ctx.runtime.calendar.exp394_weekday_mask&0x02u)!=0u);
    thermia_ctx.exp452_status->publish_state("EDITOR NOT READY / automatic F1 read required; no weekday staged");
    return;
  }
  thermia_ctx.runtime.calendar.exp394_weekday_mask &= uint16_t(~0x02);
  ESP_LOGE("thermia_calendar_editor","\033[38;5;130m[CALENDAR_EDITOR] HA_WEEKDAY_STAGE day=Tuesday on=0 mask=%04X NO_TX=1\033[0m",unsigned(thermia_ctx.runtime.calendar.exp394_weekday_mask));
}

// Service-dev085.6 PRIVATE source line 994: switch / 24 / turn_on_action / 0
template <class Bindings>
inline void exp394_cal_wednesday_turn_on_action_0(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  if(thermia_ctx.runtime.calendar.w2r83_auto_f1_pending || !thermia_ctx.runtime.calendar.exp452_snapshot_valid ||
     thermia_ctx.runtime.calendar.exp452_seen_mask!=0x07u ||
     thermia_ctx.runtime.calendar.w2r37_calendar_snapshot_epoch!=thermia_ctx.runtime.session.write_arm_ms ||
     thermia_ctx.runtime.session.write_arm_ms==0u || thermia_ctx.runtime.calendar.w2r37_calendar_snapshot_ms==0u ||
     uint32_t(millis()-thermia_ctx.runtime.calendar.w2r37_calendar_snapshot_ms)>=300000UL ||
     thermia_ctx.runtime.calendar.exp452_state!=0u || thermia_ctx.runtime.calendar.w2r56_batch_active ||
     thermia_ctx.runtime.session.main01_m6_session_state!=5u) {
    thermia_ctx.exp394_cal_wednesday->publish_state((thermia_ctx.runtime.calendar.exp394_weekday_mask&0x04u)!=0u);
    thermia_ctx.exp452_status->publish_state("EDITOR NOT READY / automatic F1 read required; no weekday staged");
    return;
  }
  thermia_ctx.runtime.calendar.exp394_weekday_mask |= 0x04;
  ESP_LOGE("thermia_calendar_editor","\033[38;5;130m[CALENDAR_EDITOR] HA_WEEKDAY_STAGE day=Wednesday on=1 mask=%04X NO_TX=1\033[0m",unsigned(thermia_ctx.runtime.calendar.exp394_weekday_mask));
}

// Service-dev085.6 PRIVATE source line 1009: switch / 24 / turn_off_action / 0
template <class Bindings>
inline void exp394_cal_wednesday_turn_off_action_0(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  if(thermia_ctx.runtime.calendar.w2r83_auto_f1_pending || !thermia_ctx.runtime.calendar.exp452_snapshot_valid ||
     thermia_ctx.runtime.calendar.exp452_seen_mask!=0x07u ||
     thermia_ctx.runtime.calendar.w2r37_calendar_snapshot_epoch!=thermia_ctx.runtime.session.write_arm_ms ||
     thermia_ctx.runtime.session.write_arm_ms==0u || thermia_ctx.runtime.calendar.w2r37_calendar_snapshot_ms==0u ||
     uint32_t(millis()-thermia_ctx.runtime.calendar.w2r37_calendar_snapshot_ms)>=300000UL ||
     thermia_ctx.runtime.calendar.exp452_state!=0u || thermia_ctx.runtime.calendar.w2r56_batch_active ||
     thermia_ctx.runtime.session.main01_m6_session_state!=5u) {
    thermia_ctx.exp394_cal_wednesday->publish_state((thermia_ctx.runtime.calendar.exp394_weekday_mask&0x04u)!=0u);
    thermia_ctx.exp452_status->publish_state("EDITOR NOT READY / automatic F1 read required; no weekday staged");
    return;
  }
  thermia_ctx.runtime.calendar.exp394_weekday_mask &= uint16_t(~0x04);
  ESP_LOGE("thermia_calendar_editor","\033[38;5;130m[CALENDAR_EDITOR] HA_WEEKDAY_STAGE day=Wednesday on=0 mask=%04X NO_TX=1\033[0m",unsigned(thermia_ctx.runtime.calendar.exp394_weekday_mask));
}

// Service-dev085.6 PRIVATE source line 1034: switch / 25 / turn_on_action / 0
template <class Bindings>
inline void exp394_cal_thursday_turn_on_action_0(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  if(thermia_ctx.runtime.calendar.w2r83_auto_f1_pending || !thermia_ctx.runtime.calendar.exp452_snapshot_valid ||
     thermia_ctx.runtime.calendar.exp452_seen_mask!=0x07u ||
     thermia_ctx.runtime.calendar.w2r37_calendar_snapshot_epoch!=thermia_ctx.runtime.session.write_arm_ms ||
     thermia_ctx.runtime.session.write_arm_ms==0u || thermia_ctx.runtime.calendar.w2r37_calendar_snapshot_ms==0u ||
     uint32_t(millis()-thermia_ctx.runtime.calendar.w2r37_calendar_snapshot_ms)>=300000UL ||
     thermia_ctx.runtime.calendar.exp452_state!=0u || thermia_ctx.runtime.calendar.w2r56_batch_active ||
     thermia_ctx.runtime.session.main01_m6_session_state!=5u) {
    thermia_ctx.exp394_cal_thursday->publish_state((thermia_ctx.runtime.calendar.exp394_weekday_mask&0x08u)!=0u);
    thermia_ctx.exp452_status->publish_state("EDITOR NOT READY / automatic F1 read required; no weekday staged");
    return;
  }
  thermia_ctx.runtime.calendar.exp394_weekday_mask |= 0x08;
  ESP_LOGE("thermia_calendar_editor","\033[38;5;130m[CALENDAR_EDITOR] HA_WEEKDAY_STAGE day=Thursday on=1 mask=%04X NO_TX=1\033[0m",unsigned(thermia_ctx.runtime.calendar.exp394_weekday_mask));
}

// Service-dev085.6 PRIVATE source line 1049: switch / 25 / turn_off_action / 0
template <class Bindings>
inline void exp394_cal_thursday_turn_off_action_0(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  if(thermia_ctx.runtime.calendar.w2r83_auto_f1_pending || !thermia_ctx.runtime.calendar.exp452_snapshot_valid ||
     thermia_ctx.runtime.calendar.exp452_seen_mask!=0x07u ||
     thermia_ctx.runtime.calendar.w2r37_calendar_snapshot_epoch!=thermia_ctx.runtime.session.write_arm_ms ||
     thermia_ctx.runtime.session.write_arm_ms==0u || thermia_ctx.runtime.calendar.w2r37_calendar_snapshot_ms==0u ||
     uint32_t(millis()-thermia_ctx.runtime.calendar.w2r37_calendar_snapshot_ms)>=300000UL ||
     thermia_ctx.runtime.calendar.exp452_state!=0u || thermia_ctx.runtime.calendar.w2r56_batch_active ||
     thermia_ctx.runtime.session.main01_m6_session_state!=5u) {
    thermia_ctx.exp394_cal_thursday->publish_state((thermia_ctx.runtime.calendar.exp394_weekday_mask&0x08u)!=0u);
    thermia_ctx.exp452_status->publish_state("EDITOR NOT READY / automatic F1 read required; no weekday staged");
    return;
  }
  thermia_ctx.runtime.calendar.exp394_weekday_mask &= uint16_t(~0x08);
  ESP_LOGE("thermia_calendar_editor","\033[38;5;130m[CALENDAR_EDITOR] HA_WEEKDAY_STAGE day=Thursday on=0 mask=%04X NO_TX=1\033[0m",unsigned(thermia_ctx.runtime.calendar.exp394_weekday_mask));
}

// Service-dev085.6 PRIVATE source line 1074: switch / 26 / turn_on_action / 0
template <class Bindings>
inline void exp394_cal_friday_turn_on_action_0(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  if(thermia_ctx.runtime.calendar.w2r83_auto_f1_pending || !thermia_ctx.runtime.calendar.exp452_snapshot_valid ||
     thermia_ctx.runtime.calendar.exp452_seen_mask!=0x07u ||
     thermia_ctx.runtime.calendar.w2r37_calendar_snapshot_epoch!=thermia_ctx.runtime.session.write_arm_ms ||
     thermia_ctx.runtime.session.write_arm_ms==0u || thermia_ctx.runtime.calendar.w2r37_calendar_snapshot_ms==0u ||
     uint32_t(millis()-thermia_ctx.runtime.calendar.w2r37_calendar_snapshot_ms)>=300000UL ||
     thermia_ctx.runtime.calendar.exp452_state!=0u || thermia_ctx.runtime.calendar.w2r56_batch_active ||
     thermia_ctx.runtime.session.main01_m6_session_state!=5u) {
    thermia_ctx.exp394_cal_friday->publish_state((thermia_ctx.runtime.calendar.exp394_weekday_mask&0x10u)!=0u);
    thermia_ctx.exp452_status->publish_state("EDITOR NOT READY / automatic F1 read required; no weekday staged");
    return;
  }
  thermia_ctx.runtime.calendar.exp394_weekday_mask |= 0x10;
  ESP_LOGE("thermia_calendar_editor","\033[38;5;130m[CALENDAR_EDITOR] HA_WEEKDAY_STAGE day=Friday on=1 mask=%04X NO_TX=1\033[0m",unsigned(thermia_ctx.runtime.calendar.exp394_weekday_mask));
}

// Service-dev085.6 PRIVATE source line 1089: switch / 26 / turn_off_action / 0
template <class Bindings>
inline void exp394_cal_friday_turn_off_action_0(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  if(thermia_ctx.runtime.calendar.w2r83_auto_f1_pending || !thermia_ctx.runtime.calendar.exp452_snapshot_valid ||
     thermia_ctx.runtime.calendar.exp452_seen_mask!=0x07u ||
     thermia_ctx.runtime.calendar.w2r37_calendar_snapshot_epoch!=thermia_ctx.runtime.session.write_arm_ms ||
     thermia_ctx.runtime.session.write_arm_ms==0u || thermia_ctx.runtime.calendar.w2r37_calendar_snapshot_ms==0u ||
     uint32_t(millis()-thermia_ctx.runtime.calendar.w2r37_calendar_snapshot_ms)>=300000UL ||
     thermia_ctx.runtime.calendar.exp452_state!=0u || thermia_ctx.runtime.calendar.w2r56_batch_active ||
     thermia_ctx.runtime.session.main01_m6_session_state!=5u) {
    thermia_ctx.exp394_cal_friday->publish_state((thermia_ctx.runtime.calendar.exp394_weekday_mask&0x10u)!=0u);
    thermia_ctx.exp452_status->publish_state("EDITOR NOT READY / automatic F1 read required; no weekday staged");
    return;
  }
  thermia_ctx.runtime.calendar.exp394_weekday_mask &= uint16_t(~0x10);
  ESP_LOGE("thermia_calendar_editor","\033[38;5;130m[CALENDAR_EDITOR] HA_WEEKDAY_STAGE day=Friday on=0 mask=%04X NO_TX=1\033[0m",unsigned(thermia_ctx.runtime.calendar.exp394_weekday_mask));
}

// Service-dev085.6 PRIVATE source line 1114: switch / 27 / turn_on_action / 0
template <class Bindings>
inline void exp394_cal_saturday_turn_on_action_0(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  if(thermia_ctx.runtime.calendar.w2r83_auto_f1_pending || !thermia_ctx.runtime.calendar.exp452_snapshot_valid ||
     thermia_ctx.runtime.calendar.exp452_seen_mask!=0x07u ||
     thermia_ctx.runtime.calendar.w2r37_calendar_snapshot_epoch!=thermia_ctx.runtime.session.write_arm_ms ||
     thermia_ctx.runtime.session.write_arm_ms==0u || thermia_ctx.runtime.calendar.w2r37_calendar_snapshot_ms==0u ||
     uint32_t(millis()-thermia_ctx.runtime.calendar.w2r37_calendar_snapshot_ms)>=300000UL ||
     thermia_ctx.runtime.calendar.exp452_state!=0u || thermia_ctx.runtime.calendar.w2r56_batch_active ||
     thermia_ctx.runtime.session.main01_m6_session_state!=5u) {
    thermia_ctx.exp394_cal_saturday->publish_state((thermia_ctx.runtime.calendar.exp394_weekday_mask&0x20u)!=0u);
    thermia_ctx.exp452_status->publish_state("EDITOR NOT READY / automatic F1 read required; no weekday staged");
    return;
  }
  thermia_ctx.runtime.calendar.exp394_weekday_mask |= 0x20;
  ESP_LOGE("thermia_calendar_editor","\033[38;5;130m[CALENDAR_EDITOR] HA_WEEKDAY_STAGE day=Saturday on=1 mask=%04X NO_TX=1\033[0m",unsigned(thermia_ctx.runtime.calendar.exp394_weekday_mask));
}

// Service-dev085.6 PRIVATE source line 1129: switch / 27 / turn_off_action / 0
template <class Bindings>
inline void exp394_cal_saturday_turn_off_action_0(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  if(thermia_ctx.runtime.calendar.w2r83_auto_f1_pending || !thermia_ctx.runtime.calendar.exp452_snapshot_valid ||
     thermia_ctx.runtime.calendar.exp452_seen_mask!=0x07u ||
     thermia_ctx.runtime.calendar.w2r37_calendar_snapshot_epoch!=thermia_ctx.runtime.session.write_arm_ms ||
     thermia_ctx.runtime.session.write_arm_ms==0u || thermia_ctx.runtime.calendar.w2r37_calendar_snapshot_ms==0u ||
     uint32_t(millis()-thermia_ctx.runtime.calendar.w2r37_calendar_snapshot_ms)>=300000UL ||
     thermia_ctx.runtime.calendar.exp452_state!=0u || thermia_ctx.runtime.calendar.w2r56_batch_active ||
     thermia_ctx.runtime.session.main01_m6_session_state!=5u) {
    thermia_ctx.exp394_cal_saturday->publish_state((thermia_ctx.runtime.calendar.exp394_weekday_mask&0x20u)!=0u);
    thermia_ctx.exp452_status->publish_state("EDITOR NOT READY / automatic F1 read required; no weekday staged");
    return;
  }
  thermia_ctx.runtime.calendar.exp394_weekday_mask &= uint16_t(~0x20);
  ESP_LOGE("thermia_calendar_editor","\033[38;5;130m[CALENDAR_EDITOR] HA_WEEKDAY_STAGE day=Saturday on=0 mask=%04X NO_TX=1\033[0m",unsigned(thermia_ctx.runtime.calendar.exp394_weekday_mask));
}

// Service-dev085.6 PRIVATE source line 1154: switch / 28 / turn_on_action / 0
template <class Bindings>
inline void exp394_cal_sunday_turn_on_action_0(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  if(thermia_ctx.runtime.calendar.w2r83_auto_f1_pending || !thermia_ctx.runtime.calendar.exp452_snapshot_valid ||
     thermia_ctx.runtime.calendar.exp452_seen_mask!=0x07u ||
     thermia_ctx.runtime.calendar.w2r37_calendar_snapshot_epoch!=thermia_ctx.runtime.session.write_arm_ms ||
     thermia_ctx.runtime.session.write_arm_ms==0u || thermia_ctx.runtime.calendar.w2r37_calendar_snapshot_ms==0u ||
     uint32_t(millis()-thermia_ctx.runtime.calendar.w2r37_calendar_snapshot_ms)>=300000UL ||
     thermia_ctx.runtime.calendar.exp452_state!=0u || thermia_ctx.runtime.calendar.w2r56_batch_active ||
     thermia_ctx.runtime.session.main01_m6_session_state!=5u) {
    thermia_ctx.exp394_cal_sunday->publish_state((thermia_ctx.runtime.calendar.exp394_weekday_mask&0x40u)!=0u);
    thermia_ctx.exp452_status->publish_state("EDITOR NOT READY / automatic F1 read required; no weekday staged");
    return;
  }
  thermia_ctx.runtime.calendar.exp394_weekday_mask |= 0x40;
  ESP_LOGE("thermia_calendar_editor","\033[38;5;130m[CALENDAR_EDITOR] HA_WEEKDAY_STAGE day=Sunday on=1 mask=%04X NO_TX=1\033[0m",unsigned(thermia_ctx.runtime.calendar.exp394_weekday_mask));
}

// Service-dev085.6 PRIVATE source line 1169: switch / 28 / turn_off_action / 0
template <class Bindings>
inline void exp394_cal_sunday_turn_off_action_0(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  if(thermia_ctx.runtime.calendar.w2r83_auto_f1_pending || !thermia_ctx.runtime.calendar.exp452_snapshot_valid ||
     thermia_ctx.runtime.calendar.exp452_seen_mask!=0x07u ||
     thermia_ctx.runtime.calendar.w2r37_calendar_snapshot_epoch!=thermia_ctx.runtime.session.write_arm_ms ||
     thermia_ctx.runtime.session.write_arm_ms==0u || thermia_ctx.runtime.calendar.w2r37_calendar_snapshot_ms==0u ||
     uint32_t(millis()-thermia_ctx.runtime.calendar.w2r37_calendar_snapshot_ms)>=300000UL ||
     thermia_ctx.runtime.calendar.exp452_state!=0u || thermia_ctx.runtime.calendar.w2r56_batch_active ||
     thermia_ctx.runtime.session.main01_m6_session_state!=5u) {
    thermia_ctx.exp394_cal_sunday->publish_state((thermia_ctx.runtime.calendar.exp394_weekday_mask&0x40u)!=0u);
    thermia_ctx.exp452_status->publish_state("EDITOR NOT READY / automatic F1 read required; no weekday staged");
    return;
  }
  thermia_ctx.runtime.calendar.exp394_weekday_mask &= uint16_t(~0x40);
  ESP_LOGE("thermia_calendar_editor","\033[38;5;130m[CALENDAR_EDITOR] HA_WEEKDAY_STAGE day=Sunday on=0 mask=%04X NO_TX=1\033[0m",unsigned(thermia_ctx.runtime.calendar.exp394_weekday_mask));
}

// Service-dev085.6 PRIVATE source line 1194: switch / 29 / turn_on_action / 0
template <class Bindings>
inline void svc4_0532_auto_enabled_turn_on_action_0(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  if(thermia_ctx.runtime.refresh.svc4_0532_lockout || thermia_ctx.runtime.refresh.svc4_0532_requests>=12u) {
    thermia_ctx.svc4_0532_auto_enabled->publish_state(false);
    thermia_ctx.svc4_0532_status->publish_state("DENIED / bounded session read budget exhausted; reboot before new experiment");
    return;
  }
  thermia_ctx.svc4_0532_status->publish_state("ENABLED by HA / read at age 210s / max 12 read cycles per ESP boot / NO SETTING TX");
}

// Service-dev085.6 PRIVATE source line 1202: switch / 29 / turn_off_action / 0
template <class Bindings>
inline void svc4_0532_auto_enabled_turn_off_action_0(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  // An unsent ONLY-0532 request can be withdrawn; a physically sent
  // native read can finish. Do not cancel any other owner's ledger.
  const uint64_t scope=uint64_t(1)<<9;
  if(thermia_ctx.runtime.refresh.native_app_masks[0]==scope &&
     thermia_ctx.runtime.refresh.native_app_times[1]!=0u &&
     !thermia_ctx.runtime.refresh.native_app_flags[0] &&
     thermia_ctx.runtime.refresh.native_app_times[3]==thermia_ctx.runtime.refresh.svc4_0532_request_epoch) {
    ::thermia_clean::initializers::native_app_event(thermia_ctx.runtime.refresh,::thermia_clean::read_transaction::AppEvent::CancelUnsentInstallation,0u,0u,0u);
  }
  thermia_ctx.svc4_0532_status->publish_state("OFF / no further automatic installation reads / NO TX");
}

// Service-dev085.6 PRIVATE source line 1237: switch / 32 / turn_on_action / 0
template <class Bindings>
inline void exp378_sww_enabled_control_turn_on_action_0(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  // UI-FIX1 (prior): do not bounce the old confirmed value into HA on an edit.
  // Only genuine controller FC16 readback may update this switch.
  thermia_ctx.oemw_prepare_descriptor_preview->execute(24,1);
}

// Service-dev085.6 PRIVATE source line 1242: switch / 32 / turn_off_action / 0
template <class Bindings>
inline void exp378_sww_enabled_control_turn_off_action_0(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  // UI-FIX1 (prior): do not bounce the old confirmed value into HA on an edit.
  // Only genuine controller FC16 readback may update this switch.
  thermia_ctx.oemw_prepare_descriptor_preview->execute(24,0);
}

// Service-dev085.6 PRIVATE source line 1254: switch / 33 / turn_on_action / 0
template <class Bindings>
inline void exp379_cooling_enabled_control_turn_on_action_0(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  // W2R28F1: one canonical S92 ledger; legacy COOLING_NATIVE queue disabled.
  // UI-FIX1 (prior): defer visible ON/OFF until controller-source FC16 confirmation.
  thermia_ctx.oemw_prepare_descriptor_preview->execute(15,1);
}

// Service-dev085.6 PRIVATE source line 1259: switch / 33 / turn_off_action / 0
template <class Bindings>
inline void exp379_cooling_enabled_control_turn_off_action_0(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  // W2R28F1: one canonical S92 ledger; legacy COOLING_NATIVE queue disabled.
  // UI-FIX1 (prior): defer visible ON/OFF until controller-source FC16 confirmation.
  thermia_ctx.oemw_prepare_descriptor_preview->execute(15,0);
}

// Service-dev085.6 PRIVATE source line 1271: switch / 34 / turn_on_action / 0
template <class Bindings>
inline void exp379_room_sensor_control_turn_on_action_0(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  // MAIN04-E: HA setting writes ON HOLD. No legacy queue or S92 abort.
  thermia_ctx.exp379_room_sensor_control->publish_state(thermia_ctx.exp379_room_sensor_control->state);
  ESP_LOGW("main04_e", "HA_SETTING_HELD id=exp379_room_sensor_control noQueue=1 noTX=1");
  return;
}

// Service-dev085.6 PRIVATE source line 1277: switch / 34 / turn_off_action / 0
template <class Bindings>
inline void exp379_room_sensor_control_turn_off_action_0(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  // MAIN04-E: HA setting writes ON HOLD. No legacy queue or S92 abort.
  thermia_ctx.exp379_room_sensor_control->publish_state(thermia_ctx.exp379_room_sensor_control->state);
  ESP_LOGW("main04_e", "HA_SETTING_HELD id=exp379_room_sensor_control noQueue=1 noTX=1");
  return;
}

// Service-dev085.6 PRIVATE source line 30658: number / 19 / set_action / 0
template <class Bindings, class Arg0>
inline void svc15_041d_start_setting_set_action_0(Bindings& bindings, Arg0& x) {
  static Bindings& thermia_ctx = bindings;
  thermia_ctx.svc36_request->execute(13, x);
}

// Service-dev085.6 PRIVATE source line 30705: number / 21 / set_action / 0
template <class Bindings, class Arg0>
inline void svc38_time_trial_set_action_0(Bindings& bindings, Arg0& x) {
  static Bindings& thermia_ctx = bindings;
  thermia_ctx.svc36_request->execute(14, x/1.0f);
}

// Service-dev085.6 PRIVATE source line 30730: number / 22 / set_action / 0
template <class Bindings, class Arg0>
inline void svc38_interval_trial_set_action_0(Bindings& bindings, Arg0& x) {
  static Bindings& thermia_ctx = bindings;
  thermia_ctx.svc36_request->execute(15, x/1.0f);
}

// Service-dev085.6 PRIVATE source line 30754: number / 23 / set_action / 0
template <class Bindings, class Arg0>
inline void svc38_influence_trial_set_action_0(Bindings& bindings, Arg0& x) {
  static Bindings& thermia_ctx = bindings;
  thermia_ctx.svc36_request->execute(18, x/5.0f);
}

// Service-dev085.6 PRIVATE source line 30778: number / 24 / set_action / 0
template <class Bindings, class Arg0>
inline void svc38_eco_influence_trial_set_action_0(Bindings& bindings, Arg0& x) {
  static Bindings& thermia_ctx = bindings;
  thermia_ctx.svc36_request->execute(19, x/5.0f);
}

// Service-dev085.6 PRIVATE source line 30801: number / 25 / set_action / 0
template <class Bindings, class Arg0>
inline void svc43_startup_set_action_0(Bindings& bindings, Arg0& x) {
  static Bindings& thermia_ctx = bindings;
  thermia_ctx.svc36_request->execute(35, x);
}

// Service-dev085.6 PRIVATE source line 30824: number / 26 / set_action / 0
template <class Bindings, class Arg0>
inline void svc43_heating_time_set_action_0(Bindings& bindings, Arg0& x) {
  static Bindings& thermia_ctx = bindings;
  thermia_ctx.svc36_request->execute(36, x);
}

// Service-dev085.6 PRIVATE source line 30847: number / 27 / set_action / 0
template <class Bindings, class Arg0>
inline void svc44_heat_start_set_action_0(Bindings& bindings, Arg0& x) {
  static Bindings& thermia_ctx = bindings;
  thermia_ctx.svc36_request->execute(33, -x/5.0f);
}

// Service-dev085.6 PRIVATE source line 30870: number / 28 / set_action / 0
template <class Bindings, class Arg0>
inline void svc44_heat_stop_set_action_0(Bindings& bindings, Arg0& x) {
  static Bindings& thermia_ctx = bindings;
  thermia_ctx.svc36_request->execute(34, -x/5.0f);
}

// Service-dev085.6 PRIVATE source line 30895: number / 29 / set_action / 0
template <class Bindings, class Arg0>
inline void svc44_leg_duration_set_action_0(Bindings& bindings, Arg0& x) {
  static Bindings& thermia_ctx = bindings;
  thermia_ctx.svc36_request->execute(16, x);
}

// Service-dev085.6 PRIVATE source line 30920: number / 30 / set_action / 0
template <class Bindings, class Arg0>
inline void svc44_leg_stop_set_action_0(Bindings& bindings, Arg0& x) {
  static Bindings& thermia_ctx = bindings;
  thermia_ctx.svc36_request->execute(17, x);
}

// Service-dev085.6 PRIVATE source line 31267: number / 45 / set_action / 0
template <class Bindings, class Arg0>
inline void svc2_draft_0446_set_action_0(Bindings& bindings, Arg0& x) {
  static Bindings& thermia_ctx = bindings;
  const uint32_t now=millis();
  const unsigned ix=94u;
  const uint32_t t=thermia_ctx.runtime.cache.native_register_metadata[0][ix];
  const uint32_t epoch=thermia_ctx.runtime.session.write_arm_ms;
  if(!t || epoch==0u || !thermia_ctx.runtime.session.write_active || thermia_ctx.runtime.session.write_stage!=40u ||
     thermia_ctx.runtime.session.main01_native_accepted_epoch!=epoch ||
     thermia_ctx.runtime.cache.native_register_metadata[1][ix]!=epoch ||
     !thermia_ctx.thermia_bus_healthy->state || uint32_t(now-t)>300000u) {
    ESP_LOGW("thermia_service","[SVC2] STAGE_DENY reg=0446 no fresh controller FC16 / NO TX");
    thermia_ctx.svc2_draft_status->publish_state("STAGE DENIED / 0446: no fresh FC16 / NO TX");
    return;
  }
  if(!std::isfinite(x) || x<0.0f || x>2.0f || fabsf(x-roundf(x))>0.01f) {
    thermia_ctx.svc2_draft_status->publish_state("STAGE DENIED / 0446: outside manual range / NO TX");
    return;
  }
  // Snapshot source plus owner epoch; this is ONLY an HA proposal.
  thermia_ctx.runtime.service.svc2_draft_values[0u]=int32_t(lroundf(x));
  thermia_ctx.runtime.service.svc2_draft_base[0u]=thermia_ctx.runtime.cache.svc1_words[ix];
  thermia_ctx.runtime.service.svc2_draft_epoch[0u]=thermia_ctx.runtime.session.write_arm_ms;
  thermia_ctx.runtime.service.svc2_draft_ms[0u]=now?now:1u;
  thermia_ctx.runtime.service.svc2_draft_valid[0u]=1u;
  thermia_ctx.svc2_draft_0446->publish_state(x);
  thermia_ctx.svc2_draft_status->publish_state("DRAFT 0446: "+std::to_string(int(lroundf(x)))+" raw, NO TX, not applied");
  ESP_LOGW("thermia_service","[SVC2] STAGED 0446 from raw=%u to raw=%d / NO_TX=1",unsigned(thermia_ctx.runtime.service.svc2_draft_base[0u]),int(thermia_ctx.runtime.service.svc2_draft_values[0u]));
}

// Service-dev085.6 PRIVATE source line 31307: number / 46 / set_action / 0
template <class Bindings, class Arg0>
inline void svc2_draft_0448_set_action_0(Bindings& bindings, Arg0& x) {
  static Bindings& thermia_ctx = bindings;
  const uint32_t now=millis();
  const unsigned ix=96u;
  const uint32_t t=thermia_ctx.runtime.cache.native_register_metadata[0][ix];
  const uint32_t epoch=thermia_ctx.runtime.session.write_arm_ms;
  if(!t || epoch==0u || !thermia_ctx.runtime.session.write_active || thermia_ctx.runtime.session.write_stage!=40u ||
     thermia_ctx.runtime.session.main01_native_accepted_epoch!=epoch ||
     thermia_ctx.runtime.cache.native_register_metadata[1][ix]!=epoch ||
     !thermia_ctx.thermia_bus_healthy->state || uint32_t(now-t)>300000u) {
    ESP_LOGW("thermia_service","[SVC2] STAGE_DENY reg=0448 no fresh controller FC16 / NO TX");
    thermia_ctx.svc2_draft_status->publish_state("STAGE DENIED / 0448: no fresh FC16 / NO TX");
    return;
  }
  if(!std::isfinite(x) || x<0.0f || x>100.0f || fabsf(x-roundf(x))>0.01f) {
    thermia_ctx.svc2_draft_status->publish_state("STAGE DENIED / 0448: outside manual range / NO TX");
    return;
  }
  // Snapshot source plus owner epoch; this is ONLY an HA proposal.
  thermia_ctx.runtime.service.svc2_draft_values[1u]=int32_t(lroundf(x));
  thermia_ctx.runtime.service.svc2_draft_base[1u]=thermia_ctx.runtime.cache.svc1_words[ix];
  thermia_ctx.runtime.service.svc2_draft_epoch[1u]=thermia_ctx.runtime.session.write_arm_ms;
  thermia_ctx.runtime.service.svc2_draft_ms[1u]=now?now:1u;
  thermia_ctx.runtime.service.svc2_draft_valid[1u]=1u;
  thermia_ctx.svc2_draft_0448->publish_state(x);
  thermia_ctx.svc2_draft_status->publish_state("DRAFT 0448: "+std::to_string(int(lroundf(x)))+" raw, NO TX, not applied");
  ESP_LOGW("thermia_service","[SVC2] STAGED 0448 from raw=%u to raw=%d / NO_TX=1",unsigned(thermia_ctx.runtime.service.svc2_draft_base[1u]),int(thermia_ctx.runtime.service.svc2_draft_values[1u]));
}

// Service-dev085.6 PRIVATE source line 31347: number / 47 / set_action / 0
template <class Bindings, class Arg0>
inline void svc2_draft_0449_set_action_0(Bindings& bindings, Arg0& x) {
  static Bindings& thermia_ctx = bindings;
  const uint32_t now=millis();
  const unsigned ix=97u;
  const uint32_t t=thermia_ctx.runtime.cache.native_register_metadata[0][ix];
  const uint32_t epoch=thermia_ctx.runtime.session.write_arm_ms;
  if(!t || epoch==0u || !thermia_ctx.runtime.session.write_active || thermia_ctx.runtime.session.write_stage!=40u ||
     thermia_ctx.runtime.session.main01_native_accepted_epoch!=epoch ||
     thermia_ctx.runtime.cache.native_register_metadata[1][ix]!=epoch ||
     !thermia_ctx.thermia_bus_healthy->state || uint32_t(now-t)>300000u) {
    ESP_LOGW("thermia_service","[SVC2] STAGE_DENY reg=0449 no fresh controller FC16 / NO TX");
    thermia_ctx.svc2_draft_status->publish_state("STAGE DENIED / 0449: no fresh FC16 / NO TX");
    return;
  }
  if(!std::isfinite(x) || x<5.0f || x>40.0f || fabsf(x-roundf(x))>0.01f) {
    thermia_ctx.svc2_draft_status->publish_state("STAGE DENIED / 0449: outside manual range / NO TX");
    return;
  }
  // Snapshot source plus owner epoch; this is ONLY an HA proposal.
  thermia_ctx.runtime.service.svc2_draft_values[2u]=int32_t(lroundf(x));
  thermia_ctx.runtime.service.svc2_draft_base[2u]=thermia_ctx.runtime.cache.svc1_words[ix];
  thermia_ctx.runtime.service.svc2_draft_epoch[2u]=thermia_ctx.runtime.session.write_arm_ms;
  thermia_ctx.runtime.service.svc2_draft_ms[2u]=now?now:1u;
  thermia_ctx.runtime.service.svc2_draft_valid[2u]=1u;
  thermia_ctx.svc2_draft_0449->publish_state(x);
  thermia_ctx.svc2_draft_status->publish_state("DRAFT 0449: "+std::to_string(int(lroundf(x)))+" raw, NO TX, not applied");
  ESP_LOGW("thermia_service","[SVC2] STAGED 0449 from raw=%u to raw=%d / NO_TX=1",unsigned(thermia_ctx.runtime.service.svc2_draft_base[2u]),int(thermia_ctx.runtime.service.svc2_draft_values[2u]));
}

// Service-dev085.6 PRIVATE source line 31387: number / 48 / set_action / 0
template <class Bindings, class Arg0>
inline void svc2_draft_044a_set_action_0(Bindings& bindings, Arg0& x) {
  static Bindings& thermia_ctx = bindings;
  const uint32_t now=millis();
  const unsigned ix=98u;
  const uint32_t t=thermia_ctx.runtime.cache.native_register_metadata[0][ix];
  const uint32_t epoch=thermia_ctx.runtime.session.write_arm_ms;
  if(!t || epoch==0u || !thermia_ctx.runtime.session.write_active || thermia_ctx.runtime.session.write_stage!=40u ||
     thermia_ctx.runtime.session.main01_native_accepted_epoch!=epoch ||
     thermia_ctx.runtime.cache.native_register_metadata[1][ix]!=epoch ||
     !thermia_ctx.thermia_bus_healthy->state || uint32_t(now-t)>300000u) {
    ESP_LOGW("thermia_service","[SVC2] STAGE_DENY reg=044A no fresh controller FC16 / NO TX");
    thermia_ctx.svc2_draft_status->publish_state("STAGE DENIED / 044A: no fresh FC16 / NO TX");
    return;
  }
  if(!std::isfinite(x) || x<5.0f || x>55.0f || fabsf(x-roundf(x))>0.01f) {
    thermia_ctx.svc2_draft_status->publish_state("STAGE DENIED / 044A: outside manual range / NO TX");
    return;
  }
  const unsigned other_ix=99u;
  const uint32_t other_t=thermia_ctx.runtime.cache.native_register_metadata[0][other_ix];
  if(!other_t || thermia_ctx.runtime.cache.native_register_metadata[1][other_ix]!=epoch ||
     uint32_t(now-other_t)>300000u || x<float(thermia_ctx.runtime.cache.svc1_words[other_ix])) {
    thermia_ctx.svc2_draft_status->publish_state("STAGE DENIED / 044A: dynamic manual limit 044B / NO TX");
    return;
  }
  // Snapshot source plus owner epoch; this is ONLY an HA proposal.
  thermia_ctx.runtime.service.svc2_draft_values[3u]=int32_t(lroundf(x));
  thermia_ctx.runtime.service.svc2_draft_base[3u]=thermia_ctx.runtime.cache.svc1_words[ix];
  thermia_ctx.runtime.service.svc2_draft_epoch[3u]=thermia_ctx.runtime.session.write_arm_ms;
  thermia_ctx.runtime.service.svc2_draft_ms[3u]=now?now:1u;
  thermia_ctx.runtime.service.svc2_draft_valid[3u]=1u;
  thermia_ctx.svc2_draft_044a->publish_state(x);
  thermia_ctx.svc2_draft_status->publish_state("DRAFT 044A: "+std::to_string(int(lroundf(x)))+" raw, NO TX, not applied");
  ESP_LOGW("thermia_service","[SVC2] STAGED 044A from raw=%u to raw=%d / NO_TX=1",unsigned(thermia_ctx.runtime.service.svc2_draft_base[3u]),int(thermia_ctx.runtime.service.svc2_draft_values[3u]));
}

// Service-dev085.6 PRIVATE source line 31434: number / 49 / set_action / 0
template <class Bindings, class Arg0>
inline void svc2_draft_044b_set_action_0(Bindings& bindings, Arg0& x) {
  static Bindings& thermia_ctx = bindings;
  const uint32_t now=millis();
  const unsigned ix=99u;
  const uint32_t t=thermia_ctx.runtime.cache.native_register_metadata[0][ix];
  const uint32_t epoch=thermia_ctx.runtime.session.write_arm_ms;
  if(!t || epoch==0u || !thermia_ctx.runtime.session.write_active || thermia_ctx.runtime.session.write_stage!=40u ||
     thermia_ctx.runtime.session.main01_native_accepted_epoch!=epoch ||
     thermia_ctx.runtime.cache.native_register_metadata[1][ix]!=epoch ||
     !thermia_ctx.thermia_bus_healthy->state || uint32_t(now-t)>300000u) {
    ESP_LOGW("thermia_service","[SVC2] STAGE_DENY reg=044B no fresh controller FC16 / NO TX");
    thermia_ctx.svc2_draft_status->publish_state("STAGE DENIED / 044B: no fresh FC16 / NO TX");
    return;
  }
  if(!std::isfinite(x) || x<5.0f || x>55.0f || fabsf(x-roundf(x))>0.01f) {
    thermia_ctx.svc2_draft_status->publish_state("STAGE DENIED / 044B: outside manual range / NO TX");
    return;
  }
  const unsigned other_ix=98u;
  const uint32_t other_t=thermia_ctx.runtime.cache.native_register_metadata[0][other_ix];
  if(!other_t || thermia_ctx.runtime.cache.native_register_metadata[1][other_ix]!=epoch ||
     uint32_t(now-other_t)>300000u || x>float(thermia_ctx.runtime.cache.svc1_words[other_ix])) {
    thermia_ctx.svc2_draft_status->publish_state("STAGE DENIED / 044B: dynamic manual limit 044A / NO TX");
    return;
  }
  // Snapshot source plus owner epoch; this is ONLY an HA proposal.
  thermia_ctx.runtime.service.svc2_draft_values[4u]=int32_t(lroundf(x));
  thermia_ctx.runtime.service.svc2_draft_base[4u]=thermia_ctx.runtime.cache.svc1_words[ix];
  thermia_ctx.runtime.service.svc2_draft_epoch[4u]=thermia_ctx.runtime.session.write_arm_ms;
  thermia_ctx.runtime.service.svc2_draft_ms[4u]=now?now:1u;
  thermia_ctx.runtime.service.svc2_draft_valid[4u]=1u;
  thermia_ctx.svc2_draft_044b->publish_state(x);
  thermia_ctx.svc2_draft_status->publish_state("DRAFT 044B: "+std::to_string(int(lroundf(x)))+" raw, NO TX, not applied");
  ESP_LOGW("thermia_service","[SVC2] STAGED 044B from raw=%u to raw=%d / NO_TX=1",unsigned(thermia_ctx.runtime.service.svc2_draft_base[4u]),int(thermia_ctx.runtime.service.svc2_draft_values[4u]));
}

// Service-dev085.6 PRIVATE source line 31481: number / 50 / set_action / 0
template <class Bindings, class Arg0>
inline void svc2_draft_044c_set_action_0(Bindings& bindings, Arg0& x) {
  static Bindings& thermia_ctx = bindings;
  const uint32_t now=millis();
  const unsigned ix=100u;
  const uint32_t t=thermia_ctx.runtime.cache.native_register_metadata[0][ix];
  const uint32_t epoch=thermia_ctx.runtime.session.write_arm_ms;
  if(!t || epoch==0u || !thermia_ctx.runtime.session.write_active || thermia_ctx.runtime.session.write_stage!=40u ||
     thermia_ctx.runtime.session.main01_native_accepted_epoch!=epoch ||
     thermia_ctx.runtime.cache.native_register_metadata[1][ix]!=epoch ||
     !thermia_ctx.thermia_bus_healthy->state || uint32_t(now-t)>300000u) {
    ESP_LOGW("thermia_service","[SVC2] STAGE_DENY reg=044C no fresh controller FC16 / NO TX");
    thermia_ctx.svc2_draft_status->publish_state("STAGE DENIED / 044C: no fresh FC16 / NO TX");
    return;
  }
  if(!std::isfinite(x) || x<0.0f || x>1.0f || fabsf(x-roundf(x))>0.01f) {
    thermia_ctx.svc2_draft_status->publish_state("STAGE DENIED / 044C: outside manual range / NO TX");
    return;
  }
  // Snapshot source plus owner epoch; this is ONLY an HA proposal.
  thermia_ctx.runtime.service.svc2_draft_values[5u]=int32_t(lroundf(x));
  thermia_ctx.runtime.service.svc2_draft_base[5u]=thermia_ctx.runtime.cache.svc1_words[ix];
  thermia_ctx.runtime.service.svc2_draft_epoch[5u]=thermia_ctx.runtime.session.write_arm_ms;
  thermia_ctx.runtime.service.svc2_draft_ms[5u]=now?now:1u;
  thermia_ctx.runtime.service.svc2_draft_valid[5u]=1u;
  thermia_ctx.svc2_draft_044c->publish_state(x);
  thermia_ctx.svc2_draft_status->publish_state("DRAFT 044C: "+std::to_string(int(lroundf(x)))+" raw, NO TX, not applied");
  ESP_LOGW("thermia_service","[SVC2] STAGED 044C from raw=%u to raw=%d / NO_TX=1",unsigned(thermia_ctx.runtime.service.svc2_draft_base[5u]),int(thermia_ctx.runtime.service.svc2_draft_values[5u]));
}

// Service-dev085.6 PRIVATE source line 31521: number / 51 / set_action / 0
template <class Bindings, class Arg0>
inline void svc2_draft_0533_set_action_0(Bindings& bindings, Arg0& x) {
  static Bindings& thermia_ctx = bindings;
  const uint32_t now=millis();
  const unsigned ix=331u;
  const uint32_t t=thermia_ctx.runtime.cache.native_register_metadata[0][ix];
  const uint32_t epoch=thermia_ctx.runtime.session.write_arm_ms;
  if(!t || epoch==0u || !thermia_ctx.runtime.session.write_active || thermia_ctx.runtime.session.write_stage!=40u ||
     thermia_ctx.runtime.session.main01_native_accepted_epoch!=epoch ||
     thermia_ctx.runtime.cache.native_register_metadata[1][ix]!=epoch ||
     !thermia_ctx.thermia_bus_healthy->state || uint32_t(now-t)>300000u) {
    ESP_LOGW("thermia_service","[SVC2] STAGE_DENY reg=0533 no fresh controller FC16 / NO TX");
    thermia_ctx.svc2_draft_status->publish_state("STAGE DENIED / 0533: no fresh FC16 / NO TX");
    return;
  }
  if(!std::isfinite(x) || x<0.0f || x>1.0f || fabsf(x-roundf(x))>0.01f) {
    thermia_ctx.svc2_draft_status->publish_state("STAGE DENIED / 0533: outside manual range / NO TX");
    return;
  }
  // Snapshot source plus owner epoch; this is ONLY an HA proposal.
  thermia_ctx.runtime.service.svc2_draft_values[6u]=int32_t(lroundf(x));
  thermia_ctx.runtime.service.svc2_draft_base[6u]=thermia_ctx.runtime.cache.svc1_words[ix];
  thermia_ctx.runtime.service.svc2_draft_epoch[6u]=thermia_ctx.runtime.session.write_arm_ms;
  thermia_ctx.runtime.service.svc2_draft_ms[6u]=now?now:1u;
  thermia_ctx.runtime.service.svc2_draft_valid[6u]=1u;
  thermia_ctx.svc2_draft_0533->publish_state(x);
  thermia_ctx.svc2_draft_status->publish_state("DRAFT 0533: "+std::to_string(int(lroundf(x)))+" raw, NO TX, not applied");
  ESP_LOGW("thermia_service","[SVC2] STAGED 0533 from raw=%u to raw=%d / NO_TX=1",unsigned(thermia_ctx.runtime.service.svc2_draft_base[6u]),int(thermia_ctx.runtime.service.svc2_draft_values[6u]));
}

// Service-dev085.6 PRIVATE source line 31561: number / 52 / set_action / 0
template <class Bindings, class Arg0>
inline void svc2_draft_0534_set_action_0(Bindings& bindings, Arg0& x) {
  static Bindings& thermia_ctx = bindings;
  const uint32_t now=millis();
  const unsigned ix=332u;
  const uint32_t t=thermia_ctx.runtime.cache.native_register_metadata[0][ix];
  const uint32_t epoch=thermia_ctx.runtime.session.write_arm_ms;
  if(!t || epoch==0u || !thermia_ctx.runtime.session.write_active || thermia_ctx.runtime.session.write_stage!=40u ||
     thermia_ctx.runtime.session.main01_native_accepted_epoch!=epoch ||
     thermia_ctx.runtime.cache.native_register_metadata[1][ix]!=epoch ||
     !thermia_ctx.thermia_bus_healthy->state || uint32_t(now-t)>300000u) {
    ESP_LOGW("thermia_service","[SVC2] STAGE_DENY reg=0534 no fresh controller FC16 / NO TX");
    thermia_ctx.svc2_draft_status->publish_state("STAGE DENIED / 0534: no fresh FC16 / NO TX");
    return;
  }
  if(!std::isfinite(x) || x<0.0f || x>1.0f || fabsf(x-roundf(x))>0.01f) {
    thermia_ctx.svc2_draft_status->publish_state("STAGE DENIED / 0534: outside manual range / NO TX");
    return;
  }
  // Snapshot source plus owner epoch; this is ONLY an HA proposal.
  thermia_ctx.runtime.service.svc2_draft_values[7u]=int32_t(lroundf(x));
  thermia_ctx.runtime.service.svc2_draft_base[7u]=thermia_ctx.runtime.cache.svc1_words[ix];
  thermia_ctx.runtime.service.svc2_draft_epoch[7u]=thermia_ctx.runtime.session.write_arm_ms;
  thermia_ctx.runtime.service.svc2_draft_ms[7u]=now?now:1u;
  thermia_ctx.runtime.service.svc2_draft_valid[7u]=1u;
  thermia_ctx.svc2_draft_0534->publish_state(x);
  thermia_ctx.svc2_draft_status->publish_state("DRAFT 0534: "+std::to_string(int(lroundf(x)))+" raw, NO TX, not applied");
  ESP_LOGW("thermia_service","[SVC2] STAGED 0534 from raw=%u to raw=%d / NO_TX=1",unsigned(thermia_ctx.runtime.service.svc2_draft_base[7u]),int(thermia_ctx.runtime.service.svc2_draft_values[7u]));
}

// Service-dev085.6 PRIVATE source line 31601: number / 53 / set_action / 0
template <class Bindings, class Arg0>
inline void svc2_draft_0535_set_action_0(Bindings& bindings, Arg0& x) {
  static Bindings& thermia_ctx = bindings;
  const uint32_t now=millis();
  const unsigned ix=333u;
  const uint32_t t=thermia_ctx.runtime.cache.native_register_metadata[0][ix];
  const uint32_t epoch=thermia_ctx.runtime.session.write_arm_ms;
  if(!t || epoch==0u || !thermia_ctx.runtime.session.write_active || thermia_ctx.runtime.session.write_stage!=40u ||
     thermia_ctx.runtime.session.main01_native_accepted_epoch!=epoch ||
     thermia_ctx.runtime.cache.native_register_metadata[1][ix]!=epoch ||
     !thermia_ctx.thermia_bus_healthy->state || uint32_t(now-t)>300000u) {
    ESP_LOGW("thermia_service","[SVC2] STAGE_DENY reg=0535 no fresh controller FC16 / NO TX");
    thermia_ctx.svc2_draft_status->publish_state("STAGE DENIED / 0535: no fresh FC16 / NO TX");
    return;
  }
  if(!std::isfinite(x) || x<0.0f || x>1.0f || fabsf(x-roundf(x))>0.01f) {
    thermia_ctx.svc2_draft_status->publish_state("STAGE DENIED / 0535: outside manual range / NO TX");
    return;
  }
  // Snapshot source plus owner epoch; this is ONLY an HA proposal.
  thermia_ctx.runtime.service.svc2_draft_values[8u]=int32_t(lroundf(x));
  thermia_ctx.runtime.service.svc2_draft_base[8u]=thermia_ctx.runtime.cache.svc1_words[ix];
  thermia_ctx.runtime.service.svc2_draft_epoch[8u]=thermia_ctx.runtime.session.write_arm_ms;
  thermia_ctx.runtime.service.svc2_draft_ms[8u]=now?now:1u;
  thermia_ctx.runtime.service.svc2_draft_valid[8u]=1u;
  thermia_ctx.svc2_draft_0535->publish_state(x);
  thermia_ctx.svc2_draft_status->publish_state("DRAFT 0535: "+std::to_string(int(lroundf(x)))+" raw, NO TX, not applied");
  ESP_LOGW("thermia_service","[SVC2] STAGED 0535 from raw=%u to raw=%d / NO_TX=1",unsigned(thermia_ctx.runtime.service.svc2_draft_base[8u]),int(thermia_ctx.runtime.service.svc2_draft_values[8u]));
}

// Service-dev085.6 PRIVATE source line 31974: number / 68 / set_action / 0
template <class Bindings, class Arg0>
inline void exp394_cal_start_hour_control_set_action_0(Bindings& bindings, Arg0& x) {
  static Bindings& thermia_ctx = bindings;
  // W2R83: unowned or expired F1 cannot be edited/applied.
  const uint32_t now=millis();
  const bool ready=!thermia_ctx.runtime.calendar.w2r83_auto_f1_pending &&
    thermia_ctx.runtime.calendar.exp452_state==0u && !thermia_ctx.runtime.calendar.w2r56_batch_active &&
    thermia_ctx.runtime.calendar.exp452_snapshot_valid && thermia_ctx.runtime.calendar.exp452_seen_mask==0x07u &&
    thermia_ctx.runtime.calendar.w2r37_calendar_snapshot_epoch==thermia_ctx.runtime.session.write_arm_ms &&
    thermia_ctx.runtime.session.write_arm_ms!=0u && thermia_ctx.runtime.calendar.w2r37_calendar_snapshot_ms!=0u &&
    uint32_t(now-thermia_ctx.runtime.calendar.w2r37_calendar_snapshot_ms)<300000UL &&
    thermia_ctx.runtime.session.main01_m6_session_state==5u;
  if(!ready) {
    thermia_ctx.exp394_cal_start_hour_control->publish_state(float(thermia_ctx.runtime.calendar.exp394_start_hour));
    thermia_ctx.exp452_status->publish_state("EDITOR NOT READY / automatic controller F1 read required; no change staged");
    return;
  }
  thermia_ctx.runtime.calendar.exp394_start_hour=uint16_t(lroundf(x));
  ESP_LOGE("thermia_calendar_editor","\033[38;5;130m[CALENDAR_EDITOR] HA_TIME_STAGE field=startHour value=%u NO_TX=1\033[0m",unsigned(thermia_ctx.runtime.calendar.exp394_start_hour));
}

// Service-dev085.6 PRIVATE source line 32007: number / 69 / set_action / 0
template <class Bindings, class Arg0>
inline void exp394_cal_start_minute_control_set_action_0(Bindings& bindings, Arg0& x) {
  static Bindings& thermia_ctx = bindings;
  // W2R83: unowned or expired F1 cannot be edited/applied.
  const uint32_t now=millis();
  const bool ready=!thermia_ctx.runtime.calendar.w2r83_auto_f1_pending &&
    thermia_ctx.runtime.calendar.exp452_state==0u && !thermia_ctx.runtime.calendar.w2r56_batch_active &&
    thermia_ctx.runtime.calendar.exp452_snapshot_valid && thermia_ctx.runtime.calendar.exp452_seen_mask==0x07u &&
    thermia_ctx.runtime.calendar.w2r37_calendar_snapshot_epoch==thermia_ctx.runtime.session.write_arm_ms &&
    thermia_ctx.runtime.session.write_arm_ms!=0u && thermia_ctx.runtime.calendar.w2r37_calendar_snapshot_ms!=0u &&
    uint32_t(now-thermia_ctx.runtime.calendar.w2r37_calendar_snapshot_ms)<300000UL &&
    thermia_ctx.runtime.session.main01_m6_session_state==5u;
  if(!ready) {
    thermia_ctx.exp394_cal_start_minute_control->publish_state(float(thermia_ctx.runtime.calendar.exp394_start_minute));
    thermia_ctx.exp452_status->publish_state("EDITOR NOT READY / automatic controller F1 read required; no change staged");
    return;
  }
  thermia_ctx.runtime.calendar.exp394_start_minute=uint16_t(lroundf(x));
  ESP_LOGE("thermia_calendar_editor","\033[38;5;130m[CALENDAR_EDITOR] HA_TIME_STAGE field=startMinute value=%u NO_TX=1\033[0m",unsigned(thermia_ctx.runtime.calendar.exp394_start_minute));
}

// Service-dev085.6 PRIVATE source line 32040: number / 70 / set_action / 0
template <class Bindings, class Arg0>
inline void exp394_cal_stop_hour_control_set_action_0(Bindings& bindings, Arg0& x) {
  static Bindings& thermia_ctx = bindings;
  // W2R83: unowned or expired F1 cannot be edited/applied.
  const uint32_t now=millis();
  const bool ready=!thermia_ctx.runtime.calendar.w2r83_auto_f1_pending &&
    thermia_ctx.runtime.calendar.exp452_state==0u && !thermia_ctx.runtime.calendar.w2r56_batch_active &&
    thermia_ctx.runtime.calendar.exp452_snapshot_valid && thermia_ctx.runtime.calendar.exp452_seen_mask==0x07u &&
    thermia_ctx.runtime.calendar.w2r37_calendar_snapshot_epoch==thermia_ctx.runtime.session.write_arm_ms &&
    thermia_ctx.runtime.session.write_arm_ms!=0u && thermia_ctx.runtime.calendar.w2r37_calendar_snapshot_ms!=0u &&
    uint32_t(now-thermia_ctx.runtime.calendar.w2r37_calendar_snapshot_ms)<300000UL &&
    thermia_ctx.runtime.session.main01_m6_session_state==5u;
  if(!ready) {
    thermia_ctx.exp394_cal_stop_hour_control->publish_state(float(thermia_ctx.runtime.calendar.exp394_stop_hour));
    thermia_ctx.exp452_status->publish_state("EDITOR NOT READY / automatic controller F1 read required; no change staged");
    return;
  }
  thermia_ctx.runtime.calendar.exp394_stop_hour=uint16_t(lroundf(x));
  ESP_LOGE("thermia_calendar_editor","\033[38;5;130m[CALENDAR_EDITOR] HA_TIME_STAGE field=stopHour value=%u NO_TX=1\033[0m",unsigned(thermia_ctx.runtime.calendar.exp394_stop_hour));
}

// Service-dev085.6 PRIVATE source line 32073: number / 71 / set_action / 0
template <class Bindings, class Arg0>
inline void exp394_cal_stop_minute_control_set_action_0(Bindings& bindings, Arg0& x) {
  static Bindings& thermia_ctx = bindings;
  // W2R83: unowned or expired F1 cannot be edited/applied.
  const uint32_t now=millis();
  const bool ready=!thermia_ctx.runtime.calendar.w2r83_auto_f1_pending &&
    thermia_ctx.runtime.calendar.exp452_state==0u && !thermia_ctx.runtime.calendar.w2r56_batch_active &&
    thermia_ctx.runtime.calendar.exp452_snapshot_valid && thermia_ctx.runtime.calendar.exp452_seen_mask==0x07u &&
    thermia_ctx.runtime.calendar.w2r37_calendar_snapshot_epoch==thermia_ctx.runtime.session.write_arm_ms &&
    thermia_ctx.runtime.session.write_arm_ms!=0u && thermia_ctx.runtime.calendar.w2r37_calendar_snapshot_ms!=0u &&
    uint32_t(now-thermia_ctx.runtime.calendar.w2r37_calendar_snapshot_ms)<300000UL &&
    thermia_ctx.runtime.session.main01_m6_session_state==5u;
  if(!ready) {
    thermia_ctx.exp394_cal_stop_minute_control->publish_state(float(thermia_ctx.runtime.calendar.exp394_stop_minute));
    thermia_ctx.exp452_status->publish_state("EDITOR NOT READY / automatic controller F1 read required; no change staged");
    return;
  }
  thermia_ctx.runtime.calendar.exp394_stop_minute=uint16_t(lroundf(x));
  ESP_LOGE("thermia_calendar_editor","\033[38;5;130m[CALENDAR_EDITOR] HA_TIME_STAGE field=stopMinute value=%u NO_TX=1\033[0m",unsigned(thermia_ctx.runtime.calendar.exp394_stop_minute));
}

// Service-dev085.6 PRIVATE source line 32105: number / 72 / set_action / 0
template <class Bindings, class Arg0>
inline void exp379_cooling_temp_control_set_action_0(Bindings& bindings, Arg0& x) {
  static Bindings& thermia_ctx = bindings;
  // W2R28: Cooling desired temperature, one explicit HA edit.
  // UI-FIX1 (prior): no old-value echo on explicit HA edit; FC16 is authoritative.
  if (!std::isfinite(x) || fabsf(x-roundf(x))>0.01f || x<7.0f || x>40.0f) return;
  thermia_ctx.oemw_prepare_descriptor_preview->execute(16,int(lroundf(x)));
  return;
}

// Service-dev085.6 PRIVATE source line 32125: number / 73 / set_action / 0
template <class Bindings, class Arg0>
inline void exp379_cooling_active_control_set_action_0(Bindings& bindings, Arg0& x) {
  static Bindings& thermia_ctx = bindings;
  // W2R28: preserve Heating Stop +3K constraint also at source/physical grant.
  // UI2: accepted intent is shown by shared ledger; controller FC16 confirms.
  if (!std::isfinite(x) || fabsf(x-roundf(x))>0.01f || x<10.0f || x>50.0f) return;
  thermia_ctx.oemw_prepare_descriptor_preview->execute(17,int(lroundf(x)));
  return;
}

// Service-dev085.6 PRIVATE source line 32147: number / 74 / set_action / 0
template <class Bindings, class Arg0>
inline void exp379_cooling_time_control_set_action_0(Bindings& bindings, Arg0& x) {
  static Bindings& thermia_ctx = bindings;
  // SVC3: one deliberate edit after manual ARM; never a routine service write.
  // UI2: keep the Service D18 arm and source checks below.
  if (!std::isfinite(x) || fabsf(x-roundf(x))>0.01f || x<5.0f || x>40.0f) return;
  const uint32_t now=millis(),epoch=thermia_ctx.runtime.session.write_arm_ms;
  const unsigned ix=unsigned(0x0449u-0x03E8u);
  const bool armed=!thermia_ctx.runtime.service.svc3_0449_used && thermia_ctx.runtime.service.svc3_0449_arm_ms!=0u &&
    epoch!=0u && thermia_ctx.runtime.service.svc3_0449_arm_epoch==epoch &&
    uint32_t(now-thermia_ctx.runtime.service.svc3_0449_arm_ms)<=120000u &&
    thermia_ctx.runtime.cache.native_register_metadata[1][ix]==epoch && thermia_ctx.runtime.cache.native_register_metadata[0][ix]!=0u &&
    uint32_t(now-thermia_ctx.runtime.cache.native_register_metadata[0][ix])<300000u &&
    thermia_ctx.runtime.cache.svc1_words[ix]==thermia_ctx.runtime.service.svc3_0449_arm_baseline &&
    int(lroundf(x))!=int(thermia_ctx.runtime.service.svc3_0449_arm_baseline);
  if(!armed) {
    thermia_ctx.svc3_0449_trial_status->publish_state(
      "EDIT DENIED / press 120s service trial ARM and choose a different value / NO TX");
    ESP_LOGW("thermia_service","[SVC3] 0449_EDIT_DENIED no arm/noop/stale NO_TX");
    return;
  }
  thermia_ctx.oemw_prepare_descriptor_preview->execute(18,int(lroundf(x)));
  return;
}

// Service-dev085.6 PRIVATE source line 32183: number / 75 / set_action / 0
template <class Bindings, class Arg0>
inline void exp379_hyst_low_control_set_action_0(Bindings& bindings, Arg0& x) {
  static Bindings& thermia_ctx = bindings;
  // W2R28F1: descriptor D2 reg044D, page 0442/13 word11, raw 5..50 (0.5..5.0 K).
  // Authoritative value until real controller FC16; same user grant and single S92 writer.
  // UI-FIX1 (prior): no old-value echo on explicit HA edit; FC16 is authoritative.
  if (!std::isfinite(x) || x<0.5f || x>5.0f || fabsf(x*10.0f-roundf(x*10.0f))>0.01f) return;
  thermia_ctx.oemw_prepare_descriptor_preview->execute(2,int(lroundf(x*10.0f)));
}

// Service-dev085.6 PRIVATE source line 32205: number / 76 / set_action / 0
template <class Bindings, class Arg0>
inline void exp379_hyst_high_control_set_action_0(Bindings& bindings, Arg0& x) {
  static Bindings& thermia_ctx = bindings;
  // W2R28: 0.1 K engineering scale, raw 5..50; D20 reg044E.
  // UI-FIX1 (prior): no old-value echo on explicit HA edit; FC16 is authoritative.
  if (!std::isfinite(x) || x<0.5f || x>5.0f || fabsf(x*10.0f-roundf(x*10.0f))>0.01f) return;
  thermia_ctx.oemw_prepare_descriptor_preview->execute(20,int(lroundf(x*10.0f)));
  return;
}

// Service-dev085.6 PRIVATE source line 32227: number / 77 / set_action / 0
template <class Bindings, class Arg0>
inline void exp378_opstart_ht_control_set_action_0(Bindings& bindings, Arg0& x) {
  static Bindings& thermia_ctx = bindings;
  // W2R27: same guarded OEM descriptor ledger, no legacy DHW_NATIVE queue.
  // UI-FIX1 (prior): no old-value echo on explicit HA edit; FC16 is authoritative.
  if (!std::isfinite(x) || fabsf(x-roundf(x))>0.01f || x<1.0f || x>30.0f) return;
  thermia_ctx.oemw_prepare_descriptor_preview->execute(14,int(lroundf(x)));
  return;
}

// Service-dev085.6 PRIVATE source line 32248: number / 78 / set_action / 0
template <class Bindings, class Arg0>
inline void exp378_verwarmingstijd_control_set_action_0(Bindings& bindings, Arg0& x) {
  static Bindings& thermia_ctx = bindings;
  // MAIN04-E: HA setting writes ON HOLD. No legacy queue or S92 abort.
  thermia_ctx.exp378_verwarmingstijd_control->publish_state(thermia_ctx.exp378_verwarmingstijd_control->state);
  ESP_LOGW("main04_e", "HA_SETTING_HELD id=exp378_verwarmingstijd_control noQueue=1 noTX=1");
  return;
}

// Service-dev085.6 PRIVATE source line 32267: number / 79 / set_action / 0
template <class Bindings, class Arg0>
inline void thermia_write_room_setpoint_target_control_set_action_0(Bindings& bindings, Arg0& x) {
  static Bindings& thermia_ctx = bindings;
  // W2R20: deliberate Home Assistant edit initiates ONE guarded OEM ledger transaction.
  // No separate ARM/test button, no physical TX from this callback.
  if (!std::isfinite(x) || fabsf(x-roundf(x))>0.01f) return;
  thermia_ctx.oemw_prepare_descriptor_preview->execute(12,int(lroundf(x)));
}

// Service-dev085.6 PRIVATE source line 32287: number / 80 / set_action / 0
template <class Bindings, class Arg0>
inline void w1_heating_curve_candidate_control_set_action_0(Bindings& bindings, Arg0& x) {
  static Bindings& thermia_ctx = bindings;
  if (!std::isfinite(x) || fabsf(x-roundf(x))>0.01f || x<22 || x>56) return;
  if (thermia_ctx.runtime.transactions.w1_curve_armed ||
      (thermia_ctx.runtime.transactions.exp441_target_id==1 && thermia_ctx.runtime.transactions.native_transaction_state[0]>=1 && thermia_ctx.runtime.transactions.native_transaction_state[0]<=5)) {
    thermia_ctx.w1_heating_curve_candidate_control->publish_state(float(thermia_ctx.runtime.transactions.w1_curve_candidate));
    ESP_LOGE("main04_e","[W1] CANDIDATE_EDIT_DENIED / active transaction / NO_TX");
    return;
  }
  // W2R3: an explicit HA edit is staged ONLY after a proven 4/4
  // native CURRENT snapshot. An unavailable source must not latch a
  // stale candidate and prevent later UI synchronization.
  const uint32_t now=millis();
  const bool current_ok=thermia_ctx.runtime.session.write_active && thermia_ctx.runtime.session.write_stage==40 &&
    thermia_ctx.runtime.session.main01_m6_session_state==5 && thermia_ctx.runtime.session.write_arm_ms!=0u &&
    thermia_ctx.runtime.refresh.m6s_epoch==thermia_ctx.runtime.session.write_arm_ms && thermia_ctx.runtime.refresh.m6s_generation!=0u &&
    thermia_ctx.runtime.refresh.m6s_oldest_ms!=0u && (now-thermia_ctx.runtime.refresh.m6s_oldest_ms)<300000UL &&
    thermia_ctx.runtime.cache.native_current_register_bank[1][0].size()>=14u; // accepted 4/4 snapshot is the UI source
  const int requested=int(lroundf(x));
  // W2R3: unavailable source is NOT a staged choice. W2R2 incorrectly
  // set staged=1 with controller=-1; this blocked all later UI sync.
  if (!current_ok) {
    thermia_ctx.runtime.transactions.w1_curve_candidate_staged=false;
    thermia_ctx.w1_heating_curve_candidate_control->publish_state(float(thermia_ctx.runtime.transactions.w1_curve_candidate));
    ESP_LOGW("main04_e","[W2R3] CANDIDATE_NOT_STAGED / CURRENT 4of4 not qualified / NO_TX");
    return;
  }
  const bool verified_newer=thermia_ctx.runtime.transactions.w2_curve_verified_ms!=0u &&
    thermia_ctx.runtime.transactions.w2_curve_verified_epoch==thermia_ctx.runtime.session.write_arm_ms &&
    ::thermia_clean::initializers::native_receipt_order(thermia_ctx.runtime.transactions.w2_curve_verified_ms,thermia_ctx.runtime.refresh.m6s_oldest_ms,now,300000u,true) &&
    thermia_ctx.runtime.transactions.w2_curve_verified_value>=22 && thermia_ctx.runtime.transactions.w2_curve_verified_value<=56;
  // Post-write FC16 is authoritative for the GUI but an old prewrite
  // 4/4 cannot authorize another edit/ARM. No physical TX from here.
  if (verified_newer) {
    thermia_ctx.runtime.transactions.w1_curve_candidate_staged=false;
    thermia_ctx.runtime.transactions.w1_curve_candidate=thermia_ctx.runtime.transactions.w2_curve_verified_value;
    thermia_ctx.w1_heating_curve_candidate_control->publish_state(float(thermia_ctx.runtime.transactions.w1_curve_candidate));
    ESP_LOGW("main04_e","[W2R5] CANDIDATE_WAIT_NEW_CURRENT verified=%u NO_TX",
      unsigned(thermia_ctx.runtime.transactions.w1_curve_candidate));
    return;
  }
  const int original=int(thermia_ctx.runtime.cache.native_current_register_bank[1][0][0]);
  if (original<22 || original>56) {
    thermia_ctx.runtime.transactions.w1_curve_candidate_staged=false;
    ESP_LOGW("main04_e","[W2R3] CANDIDATE_NOT_STAGED controller=%d out of range / NO_TX", original);
    return;
  }
  // Selecting controller's existing setting is a NOOP, not authorization.
  if (requested==original || (requested!=original-1 && requested!=original+1)) {
    thermia_ctx.runtime.transactions.w1_curve_candidate_staged=false;
    thermia_ctx.runtime.transactions.w1_curve_candidate=uint16_t(original);
    thermia_ctx.w1_heating_curve_candidate_control->publish_state(float(original));
    ESP_LOGW("main04_e","[W2R3] CANDIDATE_%s requested=%d controller=%d NO_TX",
      requested==original?"NOOP":"REJECTED_ONE_STEP",requested,original);
    return;
  }
  thermia_ctx.runtime.transactions.w1_curve_candidate=uint16_t(requested);
  thermia_ctx.runtime.transactions.w1_curve_candidate_staged=true;
  thermia_ctx.w1_heating_curve_candidate_control->publish_state(float(thermia_ctx.runtime.transactions.w1_curve_candidate));
  ESP_LOGW("main04_e","[W2R3] CANDIDATE_STAGED value=%u controller=%d RAM_ONLY noQueue=1 noTX=1",
    unsigned(thermia_ctx.runtime.transactions.w1_curve_candidate),original);
}

// Service-dev085.6 PRIVATE source line 32361: number / 81 / set_action / 0
template <class Bindings, class Arg0>
inline void thermia_write_heating_curve_target_control_set_action_0(Bindings& bindings, Arg0& x) {
  static Bindings& thermia_ctx = bindings;
  // W2R20: deliberate Home Assistant edit initiates ONE guarded OEM ledger transaction.
  // No separate ARM/test button, no physical TX from this callback.
  if (!std::isfinite(x) || fabsf(x-roundf(x))>0.01f) return;
  thermia_ctx.oemw_prepare_descriptor_preview->execute(1,int(lroundf(x)));
}

// Service-dev085.6 PRIVATE source line 32380: number / 82 / set_action / 0
template <class Bindings, class Arg0>
inline void thermia_write_heating_min_target_control_set_action_0(Bindings& bindings, Arg0& x) {
  static Bindings& thermia_ctx = bindings;
  // W2R20: deliberate Home Assistant edit initiates ONE guarded OEM ledger transaction.
  // No separate ARM/test button, no physical TX from this callback.
  if (!std::isfinite(x) || fabsf(x-roundf(x))>0.01f) return;
  thermia_ctx.oemw_prepare_descriptor_preview->execute(4,int(lroundf(x)));
}

// Service-dev085.6 PRIVATE source line 32399: number / 83 / set_action / 0
template <class Bindings, class Arg0>
inline void thermia_write_heating_max_target_control_set_action_0(Bindings& bindings, Arg0& x) {
  static Bindings& thermia_ctx = bindings;
  // W2R20: deliberate Home Assistant edit initiates ONE guarded OEM ledger transaction.
  // No separate ARM/test button, no physical TX from this callback.
  if (!std::isfinite(x) || fabsf(x-roundf(x))>0.01f) return;
  thermia_ctx.oemw_prepare_descriptor_preview->execute(5,int(lroundf(x)));
}

// Service-dev085.6 PRIVATE source line 32418: number / 84 / set_action / 0
template <class Bindings, class Arg0>
inline void thermia_write_curve_plus5_target_control_set_action_0(Bindings& bindings, Arg0& x) {
  static Bindings& thermia_ctx = bindings;
  // W2R20: deliberate Home Assistant edit initiates ONE guarded OEM ledger transaction.
  // No separate ARM/test button, no physical TX from this callback.
  if (!std::isfinite(x) || fabsf(x-roundf(x))>0.01f) return;
  thermia_ctx.oemw_prepare_descriptor_preview->execute(6,int(lroundf(x)));
}

// Service-dev085.6 PRIVATE source line 32437: number / 85 / set_action / 0
template <class Bindings, class Arg0>
inline void thermia_write_curve_zero_target_control_set_action_0(Bindings& bindings, Arg0& x) {
  static Bindings& thermia_ctx = bindings;
  // W2R20: deliberate Home Assistant edit initiates ONE guarded OEM ledger transaction.
  // No separate ARM/test button, no physical TX from this callback.
  if (!std::isfinite(x) || fabsf(x-roundf(x))>0.01f) return;
  thermia_ctx.oemw_prepare_descriptor_preview->execute(7,int(lroundf(x)));
}

// Service-dev085.6 PRIVATE source line 32456: number / 86 / set_action / 0
template <class Bindings, class Arg0>
inline void thermia_write_curve_minus5_target_control_set_action_0(Bindings& bindings, Arg0& x) {
  static Bindings& thermia_ctx = bindings;
  // W2R20: deliberate Home Assistant edit initiates ONE guarded OEM ledger transaction.
  // No separate ARM/test button, no physical TX from this callback.
  if (!std::isfinite(x) || fabsf(x-roundf(x))>0.01f) return;
  thermia_ctx.oemw_prepare_descriptor_preview->execute(8,int(lroundf(x)));
}

// Service-dev085.6 PRIVATE source line 32475: number / 87 / set_action / 0
template <class Bindings, class Arg0>
inline void thermia_write_heating_stop_target_control_set_action_0(Bindings& bindings, Arg0& x) {
  static Bindings& thermia_ctx = bindings;
  // W2R20: deliberate Home Assistant edit initiates ONE guarded OEM ledger transaction.
  // No separate ARM/test button, no physical TX from this callback.
  if (!std::isfinite(x) || fabsf(x-roundf(x))>0.01f) return;
  thermia_ctx.oemw_prepare_descriptor_preview->execute(9,int(lroundf(x)));
}

// Service-dev085.6 PRIVATE source line 32494: number / 88 / set_action / 0
template <class Bindings, class Arg0>
inline void thermia_write_reduced_temperature_target_control_set_action_0(Bindings& bindings, Arg0& x) {
  static Bindings& thermia_ctx = bindings;
  // W2R20: deliberate Home Assistant edit initiates ONE guarded OEM ledger transaction.
  // No separate ARM/test button, no physical TX from this callback.
  if (!std::isfinite(x) || fabsf(x-roundf(x))>0.01f) return;
  thermia_ctx.oemw_prepare_descriptor_preview->execute(10,int(lroundf(x)));
}

// Service-dev085.6 PRIVATE source line 32512: number / 89 / set_action / 0
template <class Bindings, class Arg0>
inline void thermia_write_room_factor_target_control_set_action_0(Bindings& bindings, Arg0& x) {
  static Bindings& thermia_ctx = bindings;
  // W2R20: deliberate Home Assistant edit initiates ONE guarded OEM ledger transaction.
  // No separate ARM/test button, no physical TX from this callback.
  if (!std::isfinite(x) || fabsf(x-roundf(x))>0.01f) return;
  thermia_ctx.oemw_prepare_descriptor_preview->execute(11,int(lroundf(x)));
}

// Service-dev085.6 PRIVATE source line 32918: select / 11 / set_action / 0
template <class Bindings, class Arg0>
inline void exp452_program_select_set_action_0(Bindings& bindings, Arg0& x) {
  static Bindings& thermia_ctx = bindings;
  uint8_t p=0;
  if (x=="Program 1") p=1;
  else if (x=="Program 2") p=2;
  else if (x=="Program 3") p=3;
  else if (x=="Program 4") p=4;
  else if (x=="Program 5") p=5;
  else if (x=="Program 6") p=6;
  else if (x=="Program 7") p=7;
  else if (x=="Program 8") p=8;
  else return;

  if (thermia_ctx.runtime.calendar.w2r56_batch_active) {
    char restore[16];
    snprintf(restore,sizeof(restore),"Program %u",unsigned(thermia_ctx.runtime.calendar.exp452_selected_program));
    thermia_ctx.exp452_program_select->publish_state(restore);
    thermia_ctx.exp452_status->publish_state("SAVE IN PROGRESS / program selection unchanged");
    return;
  }
  if (thermia_ctx.runtime.transactions.native_transaction_state[1]!=0u &&
      (thermia_ctx.runtime.transactions.oemw_descriptor==22u || thermia_ctx.runtime.transactions.oemw_descriptor==23u)) {
    char old[16];
    snprintf(old,sizeof(old),"Program %u",unsigned(thermia_ctx.runtime.calendar.exp452_selected_program));
    thermia_ctx.exp452_program_select->publish_state(old);
    thermia_ctx.exp452_status->publish_state("EDITOR BUSY / ongoing OEMW field / program unchanged");
    return;
  }
  if (thermia_ctx.runtime.calendar.exp452_state==11 ||
      ((thermia_ctx.runtime.calendar.exp452_state==12 || thermia_ctx.runtime.calendar.exp452_state==13) &&
       !thermia_ctx.runtime.calendar.w2r56_batch_active &&
       ::thermia_clean::initializers::native_physical_ledger_idle(thermia_ctx.runtime.transactions.native_transaction_state[1],thermia_ctx.runtime.transactions.oemw_alert_pending,thermia_ctx.runtime.transactions.oemw_read_pending))) {
    // Only terminal editor states with NO outstanding physical page
    // may be cleared by reselecting. This never retries a setting.
    thermia_ctx.runtime.calendar.exp452_state=0;
    thermia_ctx.runtime.calendar.exp452_action=0;
    ESP_LOGE("thermia_exp454",
      "\033[38;5;130m[EXP454] ===== TERMINAL_SUCCESS_CLEARED_FOR_NEW_SELECTION previousState=11 NO_TX=1 =====\033[0m");
  } else if (thermia_ctx.runtime.calendar.exp452_state!=0) {
    // Keep an actually in-flight/aborted transaction immutable.
    char restore[16];
    snprintf(restore,sizeof(restore),"Program %u",unsigned(thermia_ctx.runtime.calendar.exp452_selected_program));
    thermia_ctx.exp452_program_select->publish_state(restore);
    thermia_ctx.exp452_status->publish_state(
      "BLOCKED / calendar transaction active / program selection restored");
    return;
  }

  // Selecting another program invalidates both existing fast and new
  // W2R85 larger-edit user scope. In-flight batch is already denied above.
  (void)0;
  (void)0;
  (void)0;
  (void)0;
  (void)0;
  (void)0;
  (void)0;
  thermia_ctx.runtime.calendar.exp452_selected_program=p;
  // New selection must obtain a fresh, *owned* F1 3/3 snapshot.
  // Interval requests existing reader when S92 owner is ready.
  thermia_ctx.runtime.calendar.w2r83_auto_f1_pending=false; // Dev027: legacy selection remains internal; CAL12 supplies editor
  (void)0;
  (void)0;
  (void)0;
  thermia_ctx.runtime.calendar.w2r37_calendar_snapshot_ms=0u;
  thermia_ctx.runtime.calendar.w2r37_calendar_snapshot_epoch=0u;
  thermia_ctx.runtime.calendar.exp452_seen_mask=0u;
  thermia_ctx.exp394_cal_start_minute_control->publish_state(NAN);
  thermia_ctx.exp394_cal_start_hour_control->publish_state(NAN);
  thermia_ctx.exp394_cal_stop_minute_control->publish_state(NAN);
  thermia_ctx.exp394_cal_stop_hour_control->publish_state(NAN);
  (void)0;
  thermia_ctx.runtime.calendar.exp452_snapshot_valid=false;
  thermia_ctx.runtime.calendar.w2r38_calendar_plan_count=0u;
  thermia_ctx.runtime.calendar.w2r38_calendar_plan_epoch=0u;
  thermia_ctx.runtime.calendar.w2r38_calendar_plan_ms=0u;
  thermia_ctx.runtime.calendar.w2r38_calendar_plan_program=0u;
  char msg[220];
  snprintf(msg,sizeof(msg),
    "Program %u selected / AUTO READING controller F1 3/3; wait for READY, then edit and Apply",
    unsigned(p));
  thermia_ctx.exp452_status->publish_state(msg);
  ESP_LOGE("thermia_calendar_reader",
    "\033[38;5;130m[CALENDAR_READER] ===== PROGRAM_SELECTED program=%u writeEnabled=%u snapshotInvalidated=1 NO_TX=1 =====\033[0m",
    unsigned(p),unsigned(p==1 || p==2 || p==4 || p==5));
}

// Service-dev085.6 PRIVATE source line 33015: select / 12 / set_action / 0
template <class Bindings, class Arg0>
inline void exp378_sww_mode_control_set_action_0(Bindings& bindings, Arg0& x) {
  static Bindings& thermia_ctx = bindings;
  uint16_t target=0xFFFFu;
  if (x=="Comfort") target=0u;
  else if (x=="Eco") target=1u;
  else if (x=="Away") target=2u;
  // UI-FIX1 (prior): no old mode forced into HA; wait for native FC16 confirmation.
  // W2R64HW verified controller FC16 in Comfort/Eco/Away domain.
  // Manual HA edit still requires session-granted Write User and
  // existing exact one-page S92 controller readback.
  if (target<=2u) thermia_ctx.oemw_prepare_descriptor_preview->execute(13,int(target));
  else ESP_LOGW("thermia_write_user","[W2R63HW] HW_MODE_INVALID_TARGET NO_TX");
}

// Service-dev085.6 PRIVATE source line 33041: select / 13 / set_action / 0
template <class Bindings, class Arg0>
inline void exp380_operation_mode_control_set_action_0(Bindings& bindings, Arg0& x) {
  static Bindings& thermia_ctx = bindings;
  // RC09F6: all five observed OEM enum values 0..4 can be manually
  // selected after explicit Write User enable. Physical source/owner,
  // FC03, S92 one-page TX, no retry and FC16 semantic receipt still apply.
  // TOP-UP is direct manual one-shot; native RX/TX/epoch/FC16 guards unchanged.
  uint16_t target=0xFFFFu;
  if (x=="Off") target=0u;
  else if (x=="Auto") target=1u;
  else if (x=="Compressor") target=2u;
  else if (x=="Auxiliary Heater") target=3u;
  else if (x=="Hot Water") target=4u;
  if (target==0xFFFFu) {
    if (thermia_ctx.runtime.transactions.native_legacy_lifecycle_sync_valid[2]) {
      const uint16_t c=thermia_ctx.runtime.transactions.exp380_confirmed_mode;
      const char* v=c==0?"Off":c==1?"Auto":c==2?"Compressor":c==3?"Auxiliary Heater":"Hot Water";
      thermia_ctx.exp380_operation_mode_control->publish_state(v);
    }
    ESP_LOGW("thermia_oemw","[W2R59] MODE_HELD unknown option / NO TX");
    return;
  }
  // The ONLY entry point into the already shared S92 OEMW descriptor ledger.
  thermia_ctx.oemw_prepare_descriptor_preview->execute(3,int(target));
}

// Service-dev085.6 PRIVATE source line 33125: button / 5 / on_press / 0
template <class Bindings>
inline void svcclk_sync_once_on_press_0(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  // This is the sole clock one-shot entry point for manual presses
  // AND explicitly enabled low-rate auto calls. No TX in callback:
  // the native S92 owner waits for real controller-offered slots.
  const uint32_t t=millis(), epoch=thermia_ctx.runtime.session.write_arm_ms;
  const auto ha=thermia_ctx.service_ha_time->now();
  bool queue=true;
  if(!::thermia_clean::initializers::native_write_queue_empty(thermia_ctx.runtime.transactions.w2r78_queue_descriptor))queue=false;
  const bool owner=!thermia_ctx.runtime.session.w2r36_abort_latched && !thermia_ctx.runtime.transactions.w2r79f_write_user_manual_lockout && thermia_ctx.runtime.clock.service_ha_time_synced && ha.is_valid() &&
    ha.year>=2000 && ha.year<=2099 && ha.month>=1 && ha.month<=12 &&
    ha.day_of_month>=1 && ha.day_of_month<=31 &&
    ha.hour<=23 && ha.minute<=59 && ha.second<=59 &&
    ha.day_of_week>=1 && ha.day_of_week<=7 &&
    epoch!=0u && thermia_ctx.runtime.session.write_active && thermia_ctx.runtime.session.write_stage==40u &&
    thermia_ctx.runtime.session.main01_m6_session_state==5u &&
    ::thermia_clean::initializers::native_session_identity(epoch,thermia_ctx.runtime.session.main01_m6_session_epoch,thermia_ctx.runtime.session.main01_native_accepted_epoch,thermia_ctx.runtime.session.main01_cm930_shadow_epoch,thermia_ctx.runtime.session.main01_cm930_shadow_version) &&
    thermia_ctx.runtime.session.write_runtime_fc16_ack_count>0u &&
    thermia_ctx.runtime.session.write_runtime_0708_reply_count>0u;
  const bool bus=thermia_ctx.runtime.transport.thermia_last_valid_frame_ms!=0u &&
    uint32_t(t-thermia_ctx.runtime.transport.thermia_last_valid_frame_ms)<=2000u &&
    ::thermia_clean::initializers::native_bus_counters_clean(thermia_ctx.runtime.transport.thermia_parser_resync_count,thermia_ctx.runtime.session.write_resync_baseline,thermia_ctx.runtime.transport.thermia_rx_buffer_drop_count,thermia_ctx.runtime.session.write_drop_baseline,thermia_ctx.runtime.transport.s92_v5_crc_shadow_disagreements,thermia_ctx.runtime.transport.s92_v5_ambiguous_count) &&
    thermia_ctx.runtime.transport.write_peer_fc17_count==0u &&
    thermia_ctx.runtime.transport.write_peer_fc16_ack_count==0u &&
    thermia_ctx.runtime.transport.write_runtime_unknown_fc03_count==0u &&
    thermia_ctx.runtime.transport.write_runtime_unknown_fc16_count==0u;
  const bool idle=!thermia_ctx.runtime.calendar.svc22_delete_pending && !thermia_ctx.runtime.clock.svcclk_auto_inflight && thermia_ctx.runtime.service.svc13_state!=9u &&
    !(thermia_ctx.runtime.service.svc13_state>=1u && thermia_ctx.runtime.service.svc13_state<=6u) &&
    ::thermia_clean::initializers::native_clock_terminal(thermia_ctx.runtime.clock.svcclk_state) && thermia_ctx.runtime.transactions.native_transaction_state[0]==0u &&
    thermia_ctx.runtime.transactions.native_transaction_state[1]==0u &&
    thermia_ctx.runtime.transactions.write_write_state==0u && thermia_ctx.runtime.transactions.write_dirty_mask==0u &&
    !thermia_ctx.runtime.transactions.write_pending_valid && !thermia_ctx.runtime.transactions.w1_curve_armed &&
    !thermia_ctx.runtime.transactions.oemw_alert_pending && !thermia_ctx.runtime.transactions.oemw_read_pending && queue &&
    !thermia_ctx.runtime.refresh.main01_m6_refresh_active &&
    !thermia_ctx.runtime.refresh.native_app_flags[0] &&
    !thermia_ctx.runtime.refresh.native_app_times[1] &&
    thermia_ctx.runtime.refresh.native_app_masks[2]==0u &&
    !thermia_ctx.runtime.session.write_recovery_in_progress &&
    !thermia_ctx.runtime.session.write_hot_rejoin_in_progress &&
    !thermia_ctx.runtime.session.write_hot_rejoin_wait_runtime &&
    !(thermia_ctx.runtime.session.write_resume_started && !thermia_ctx.runtime.session.write_resume_done);
  constexpr unsigned base=unsigned(0x06EAu-0x03E8u);
  bool source=thermia_ctx.runtime.cache.native_register_metadata[0][base]!=0u &&
    uint32_t(t-thermia_ctx.runtime.cache.native_register_metadata[0][base])<=300000u;
  for(unsigned i=0;i<7u;i++) {
    if(thermia_ctx.runtime.cache.native_register_metadata[1][base+i]!=epoch ||
       thermia_ctx.runtime.cache.native_register_metadata[0][base+i]!=thermia_ctx.runtime.cache.native_register_metadata[0][base]) source=false;
  }
  if(!owner || !bus || !idle) {
    thermia_ctx.service_clock_sync_status->publish_state("DENIED / require HA time, clean idle native owner / NO TX");
    ESP_LOGW("service_clock","[Service-dev004] SYNC_DENIED owner=%u bus=%u idle=%u NO_TX",
      unsigned(owner),unsigned(bus),unsigned(idle));
    return;
  }
  if(!source || thermia_ctx.runtime.clock.svcclk_daily_pending) {
    // ONE HA button -> existing native read ledger first; controller
    // FC16 06EA then arms the write attempt. No second button needed.
    const uint64_t scope=uint64_t(1)<<23;
    ::thermia_clean::initializers::native_app_event(thermia_ctx.runtime.refresh,::thermia_clean::read_transaction::AppEvent::Prepare,scope,0u,0u);
    ::thermia_clean::initializers::native_app_event(thermia_ctx.runtime.refresh,::thermia_clean::read_transaction::AppEvent::Arm,0u,epoch,t?t:1u);
    thermia_ctx.runtime.clock.svcclk_epoch=epoch;
    thermia_ctx.runtime.clock.svcclk_arm_ms=t?t:1u;
    thermia_ctx.runtime.clock.svcclk_attempts=0u;
    thermia_ctx.runtime.clock.svcclk_state=7u;
    thermia_ctx.service_clock_sync_status->publish_state("RUNNING / native W2bit13 clock refresh first; automatic next step only after controller FC16");
    return;
  }
  uint16_t old[7]={};
  for(unsigned i=0u;i<7u;i++) old[i]=thermia_ctx.runtime.cache.svc1_words[base+i];
  if(old[0]>59u || old[1]>59u || old[2]>23u || old[3]<1u || old[3]>31u ||
     old[4]<1u || old[4]>12u || old[5]>99u || old[6]>6u) {
    thermia_ctx.service_clock_sync_status->publish_state("DENIED / invalid OEM 06EA clock source / NO TX");
    return;
  }
  const int64_t old_epoch=::thermia_clean::initializers::svc27_wall_seconds(2000u+old[5],old[4],old[3],old[2],old[1],old[0]);
  if(old_epoch<0 || ::thermia_clean::initializers::svc27_wall_seconds(ha.year,ha.month,ha.day_of_month,ha.hour,ha.minute,ha.second)<0) {
    thermia_ctx.service_clock_sync_status->publish_state("DENIED / unrepresentable native time / NO TX");
    return;
  }
  // The source page was captured earlier. Compensate for elapsed time
  // so we do not write merely because the clock page is a few minutes old.
  const int64_t clock_est=int64_t(old_epoch)+
    int64_t(uint32_t(t-thermia_ctx.runtime.cache.native_register_metadata[0][base]))/1000LL;
  if(llabs(::thermia_clean::initializers::svc27_wall_seconds(ha.year,ha.month,ha.day_of_month,ha.hour,ha.minute,ha.second)-clock_est)<=60LL) {
    thermia_ctx.runtime.clock.svcclk_state=4u;
    thermia_ctx.service_clock_sync_status->publish_state("ALREADY SYNCED / difference <=60 s / NO TX");
    return;
  }
  thermia_ctx.runtime.clock.svcclk_desired[0]=uint16_t(ha.second);
  thermia_ctx.runtime.clock.svcclk_desired[1]=uint16_t(ha.minute);
  thermia_ctx.runtime.clock.svcclk_desired[2]=uint16_t(ha.hour);
  thermia_ctx.runtime.clock.svcclk_desired[3]=uint16_t(ha.day_of_month);
  thermia_ctx.runtime.clock.svcclk_desired[4]=uint16_t(ha.month);
  thermia_ctx.runtime.clock.svcclk_desired[5]=uint16_t(ha.year-2000);
  thermia_ctx.runtime.clock.svcclk_desired[6]=uint16_t((ha.day_of_week+5u)%7u); // ESPHome Sunday=1
  for(unsigned i=0u;i<7u;i++)thermia_ctx.runtime.clock.svcclk_source[i]=old[i];
  thermia_ctx.runtime.clock.svcclk_epoch=epoch;
  thermia_ctx.runtime.clock.svcclk_arm_ms=t?t:1u;
  thermia_ctx.runtime.clock.svcclk_selector_ms=0u;
  thermia_ctx.runtime.clock.svcclk_sent_ms=0u;
  thermia_ctx.runtime.clock.svcclk_attempts=0u;
  thermia_ctx.runtime.clock.svcclk_state=1u;
  thermia_ctx.service_clock_sync_status->publish_state("RUNNING / HA one-shot armed / wait genuine controller 0708 slot; no TX yet");
  ESP_LOGW("service_clock","[Service-dev004] CLOCK_USER_ONE_SHOT_ARMED needDelta>60sec nativeOwner=1 onePageMax=1");
}

// Service-dev085.6 PRIVATE source line 33235: button / 6 / on_press / 0
template <class Bindings>
inline void svcclk_native_refresh_once_on_press_0(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  // No desired page. Exact OEM read map: 06EA/7 -> W2 bit13.
  const uint32_t t=millis(), epoch=thermia_ctx.runtime.session.write_arm_ms;
  const bool ok=epoch!=0u && thermia_ctx.runtime.session.write_active && thermia_ctx.runtime.session.write_stage==40u &&
    thermia_ctx.runtime.session.main01_m6_session_state==5u &&
    thermia_ctx.runtime.session.main01_m6_session_epoch==epoch &&
    thermia_ctx.runtime.session.main01_native_accepted_epoch==epoch &&
    thermia_ctx.runtime.refresh.native_app_times[0]==epoch &&
    thermia_ctx.runtime.session.write_runtime_fc16_ack_count>0u &&
    thermia_ctx.runtime.session.write_runtime_0708_reply_count>0u &&
    thermia_ctx.runtime.session.main01_cm930_shadow_epoch==epoch &&
    thermia_ctx.runtime.session.main01_cm930_shadow_version==242u &&
    !thermia_ctx.runtime.refresh.native_app_times[1] &&
    !thermia_ctx.runtime.refresh.native_app_flags[0] &&
    thermia_ctx.runtime.refresh.native_app_masks[2]==0u &&
    !thermia_ctx.runtime.refresh.main01_m6_refresh_active &&
    thermia_ctx.runtime.transactions.native_transaction_state[0]==0u &&
    thermia_ctx.runtime.transactions.native_transaction_state[1]==0u &&
    ::thermia_clean::initializers::native_clock_terminal(thermia_ctx.runtime.clock.svcclk_state) &&
    thermia_ctx.runtime.transport.thermia_last_valid_frame_ms!=0u &&
    uint32_t(t-thermia_ctx.runtime.transport.thermia_last_valid_frame_ms)<2000u &&
    thermia_ctx.runtime.transport.thermia_parser_resync_count==thermia_ctx.runtime.session.write_resync_baseline &&
    thermia_ctx.runtime.transport.thermia_rx_buffer_drop_count==thermia_ctx.runtime.session.write_drop_baseline &&
    thermia_ctx.runtime.transport.s92_v5_crc_shadow_disagreements==0u &&
    !thermia_ctx.runtime.session.write_recovery_in_progress && !thermia_ctx.runtime.session.write_hot_rejoin_in_progress;
  if(!ok) {
    thermia_ctx.service_clock_sync_status->publish_state("CLOCK READ DENIED / native owner or other transaction busy / NO TX");
    return;
  }
  const uint64_t scope=uint64_t(1)<<23; // 06EA index23, OEM W2 bit13
  ::thermia_clean::initializers::native_app_event(thermia_ctx.runtime.refresh,::thermia_clean::read_transaction::AppEvent::Prepare,scope,0u,0u);
  ::thermia_clean::initializers::native_app_event(thermia_ctx.runtime.refresh,::thermia_clean::read_transaction::AppEvent::Arm,0u,epoch,t?t:1u);
  thermia_ctx.service_clock_sync_status->publish_state("CLOCK READ ARMED / W2 bit13 only; await controller 06EA/7 FC16 / NO SETTING WRITE");
  ESP_LOGW("service_clock","[Service-dev004] CLOCK_CURRENT_READ_ARMED W2bit13=1 via single S92 OEM APP ledger");
}

// Service-dev085.6 PRIVATE source line 33278: button / 7 / on_press / 0
template <class Bindings>
inline void w2r97_alarm_read_once_on_press_0(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  // Shared manual/automatic bounded ALARM read intent; no TX until owned 0708.
  // OEM 930 2.4.2 modbus-flags: address 1804 (W4) bit7 requests 2143..2147 (0x085F/5).
  // Only the existing S92 UART/DE owner may service a FUTURE real controller 0708 poll.
  const uint32_t now=millis(), epoch=thermia_ctx.runtime.session.write_arm_ms;
  const bool owned=epoch!=0u && !thermia_ctx.runtime.session.w2r36_abort_latched &&
    thermia_ctx.runtime.session.write_active && thermia_ctx.runtime.session.write_stage==40u && thermia_ctx.runtime.session.write_config_synced &&
    thermia_ctx.runtime.session.main01_m6_session_state==5u &&
    ::thermia_clean::initializers::native_session_identity(epoch,thermia_ctx.runtime.session.main01_m6_session_epoch,thermia_ctx.runtime.session.main01_native_accepted_epoch,thermia_ctx.runtime.session.main01_cm930_shadow_epoch,thermia_ctx.runtime.session.main01_cm930_shadow_version) &&
    (thermia_ctx.runtime.session.main01_cm930_shadow_state==1u || thermia_ctx.runtime.session.main01_cm930_shadow_state==2u) &&
    thermia_ctx.runtime.refresh.m6s_epoch==epoch && thermia_ctx.runtime.refresh.m6s_generation!=0u &&
    thermia_ctx.runtime.refresh.m6s_oldest_ms!=0u && uint32_t(now-thermia_ctx.runtime.refresh.m6s_oldest_ms)<300000u;
  const bool integrity=thermia_ctx.runtime.transport.thermia_last_valid_frame_ms!=0u &&
    uint32_t(now-thermia_ctx.runtime.transport.thermia_last_valid_frame_ms)<2000u &&
    ::thermia_clean::initializers::native_bus_counters_clean(thermia_ctx.runtime.transport.thermia_parser_resync_count,thermia_ctx.runtime.session.write_resync_baseline,thermia_ctx.runtime.transport.thermia_rx_buffer_drop_count,thermia_ctx.runtime.session.write_drop_baseline,thermia_ctx.runtime.transport.s92_v5_crc_shadow_disagreements,thermia_ctx.runtime.transport.s92_v5_ambiguous_count) &&
    thermia_ctx.runtime.transport.write_runtime_unknown_fc16_count==0u &&
    thermia_ctx.runtime.transport.write_runtime_unknown_fc03_count==0u &&
    thermia_ctx.runtime.transport.write_peer_fc17_count==0u && thermia_ctx.runtime.transport.write_peer_fc16_ack_count==0u;
  const bool cooldown=thermia_ctx.runtime.alarms_and_optional.w2rfc_alarm_last_arm_epoch==epoch &&
    thermia_ctx.runtime.alarms_and_optional.w2rfc_alarm_last_arm_ms!=0u &&
    uint32_t(now-thermia_ctx.runtime.alarms_and_optional.w2rfc_alarm_last_arm_ms)<240000u;
  if(!owned || !integrity || thermia_ctx.runtime.alarms_and_optional.w2r97_alarm_read_state==1u ||
     thermia_ctx.runtime.alarms_and_optional.w2r97_alarm_read_state==2u || cooldown) {
    ESP_LOGD("thermia_alarm","[W2RFC] ALARM_READ_ARM_HELD owned=%u integrity=%u cooldown=%u pending=%u NO_TX",
      unsigned(owned), unsigned(integrity),unsigned(cooldown),
      unsigned(thermia_ctx.runtime.alarms_and_optional.w2r97_alarm_read_state==1u || thermia_ctx.runtime.alarms_and_optional.w2r97_alarm_read_state==2u));
    return;
  }
  if(thermia_ctx.runtime.alarms_and_optional.c5do_alarms_rx_ms!=0u && ::thermia_clean::initializers::native_stamp_since_floor(thermia_ctx.runtime.alarms_and_optional.c5do_alarms_rx_ms,thermia_ctx.runtime.session.native_session_order_floor,millis()) &&
     uint32_t(now-thermia_ctx.runtime.alarms_and_optional.c5do_alarms_rx_ms)<240000u) {
    ESP_LOGI("thermia_alarm","[W2R97] ALARM_PAGE_NOT_DUE ageBelow240s NO_TX");
    return;
  }
  thermia_ctx.runtime.alarms_and_optional.w2rfc_alarm_last_arm_epoch=epoch;
  thermia_ctx.runtime.alarms_and_optional.w2rfc_alarm_last_arm_ms=now;
  thermia_ctx.runtime.alarms_and_optional.w2r97_alarm_read_epoch=epoch;
  thermia_ctx.runtime.alarms_and_optional.w2r97_alarm_read_arm_ms=now;
  thermia_ctx.runtime.alarms_and_optional.w2r97_alarm_read_tx_ms=0u;
  thermia_ctx.runtime.alarms_and_optional.w2r97_alarm_read_state=1u;
  ESP_LOGW("thermia_alarm","[W2R97] ALARM_READ_ARMED oneShot=1 ttl45s W4bit7=0080 page=085F/5 future0708Only=1 NO_TX_YET");
}

// Service-dev085.6 PRIVATE source line 33380: button / 12 / on_press / 0
template <class Bindings>
inline void thermia_hw_topup_oneshot_on_press_0(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  const uint32_t now=millis();
  const bool fresh=thermia_ctx.runtime.transport.thermia_last_valid_frame_ms!=0u &&
    uint32_t(now-thermia_ctx.runtime.transport.thermia_last_valid_frame_ms)<1500UL;
  const bool owner=fresh && thermia_ctx.runtime.session.write_active && thermia_ctx.runtime.session.write_stage==40u &&
    thermia_ctx.runtime.session.main01_m6_session_state==5u && thermia_ctx.runtime.session.write_arm_ms!=0u &&
    thermia_ctx.runtime.session.main01_m6_session_epoch==thermia_ctx.runtime.session.write_arm_ms &&
    thermia_ctx.runtime.session.main01_native_accepted_epoch==thermia_ctx.runtime.session.write_arm_ms &&
    thermia_ctx.runtime.refresh.m6s_epoch==thermia_ctx.runtime.session.write_arm_ms &&
    thermia_ctx.runtime.transactions.native_legacy_lifecycle_sync_valid[0] &&
    thermia_ctx.runtime.cache.native_current_register_bank[1][1].size()==15u;
  if (!owner) {
    thermia_ctx.exp378_status->publish_state("TOP-UP NO-GO / native owner or HOT WATER cache not qualified / NO TX");
    ESP_LOGW("thermia_hw", "[HW] TOP_UP_BUTTON_DENIED owner=0 NO_TX=1");
    return;
  }
  if (!thermia_ctx.runtime.transactions.w2r25_heating_session_active ||
      thermia_ctx.runtime.transactions.w2r25_heating_session_epoch!=thermia_ctx.runtime.session.write_arm_ms) {
    thermia_ctx.exp378_status->publish_state("TOP-UP DENIED / Enable Write User first / NO TX");
    return;
  }
  const uint16_t current=thermia_ctx.runtime.cache.native_current_register_bank[1][1][2]; // OEM 1072 (0x0430), one-shot
  if (current!=0u) {
    thermia_ctx.exp378_status->publish_state("TOP-UP DENIED / controller 1072 is not idle zero / NO TX");
    return;
  }
  thermia_ctx.oemw_prepare_descriptor_preview->execute(25,1); // only the existing sole S92 OEMW ledger
  ESP_LOGW("thermia_w2r65", "[W2R65] TOP_UP_ONE_SHOT_REQUEST d=25 reg=0430 target=1 sharedS92=1 separateARM=0 manualButton=1");
}

// Service-dev085.6 PRIVATE source line 33416: button / 13 / on_press / 0
template <class Bindings>
inline void w2r37_calendar_read_selected_on_press_0(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  if(thermia_ctx.runtime.calendar.w2r56_batch_active &&
     thermia_ctx.runtime.calendar.w2r56_batch_index<thermia_ctx.runtime.calendar.w2r56_batch_count) {
    thermia_ctx.exp452_status->publish_state("W2R56 BATCH ACTIVE / no parallel manual calendar read / NO TX");
    return;
  }
  const uint32_t now=millis();
  const uint8_t p=thermia_ctx.runtime.calendar.exp452_selected_program;
  // W2R53: W2R42F1 live editor staging was overwritten by an extra
  // Read Selected press. An active OWNED 3/3 snapshot is the only
  // source for checking unsaved edits; never compare another slot.
  // Do not consume an existing staged field or start any read/TX.
  if (p>=1u && p<=8u && thermia_ctx.runtime.calendar.exp452_state==0u &&
      thermia_ctx.runtime.calendar.exp452_snapshot_valid && thermia_ctx.runtime.calendar.exp452_seen_mask==0x07u &&
      thermia_ctx.runtime.calendar.w2r37_calendar_snapshot_epoch!=0u &&
      thermia_ctx.runtime.calendar.w2r37_calendar_snapshot_epoch==thermia_ctx.runtime.session.write_arm_ms) {
    const unsigned base=12u*(unsigned(p)-1u);
    const auto &f1=thermia_ctx.runtime.calendar.native_cal_f1_words;
    const bool unsaved=
      thermia_ctx.runtime.calendar.exp394_start_minute!=f1[base+1u] ||
      thermia_ctx.runtime.calendar.exp394_start_hour!=f1[base+2u] ||
      thermia_ctx.runtime.calendar.exp394_stop_minute!=f1[base+6u] ||
      thermia_ctx.runtime.calendar.exp394_stop_hour!=f1[base+7u] ||
      (thermia_ctx.runtime.calendar.exp394_weekday_mask&0x007Fu)!=(f1[base+11u]&0x007Fu);
    if (unsaved) {
      thermia_ctx.exp452_status->publish_state(
        "READ BLOCKED / unsaved staged weekly changes / Apply Staged P4 or Discard Staged Changes first / NO TX");
      ESP_LOGW("thermia_calendar",
        "W2R53 READ_BLOCKED_UNSAVED p=%u noReadTX=1 settingHold=1",
        unsigned(p));
      return;
    }
  }
  // W2R37 same native owner / local profile / integrity conditions as
  // the existing verified M6 CURRENT reader. No TX in this button.
  const bool owner=thermia_ctx.runtime.session.write_active && thermia_ctx.runtime.session.write_stage==40u &&
    thermia_ctx.runtime.session.write_config_synced && thermia_ctx.runtime.session.main01_m6_session_state==5u &&
    thermia_ctx.runtime.session.write_arm_ms!=0u &&
    thermia_ctx.runtime.session.main01_m6_session_epoch==thermia_ctx.runtime.session.write_arm_ms &&
    thermia_ctx.runtime.session.main01_native_accepted_epoch==thermia_ctx.runtime.session.write_arm_ms &&
    thermia_ctx.runtime.refresh.m6s_epoch==thermia_ctx.runtime.session.write_arm_ms && thermia_ctx.runtime.refresh.m6s_generation!=0u &&
    thermia_ctx.runtime.session.main01_cm930_shadow_epoch==thermia_ctx.runtime.session.write_arm_ms &&
    thermia_ctx.runtime.session.main01_cm930_shadow_version==242u &&
    (thermia_ctx.runtime.session.main01_cm930_shadow_state==1u || thermia_ctx.runtime.session.main01_cm930_shadow_state==2u);
  const bool fresh=thermia_ctx.runtime.transport.thermia_last_valid_frame_ms!=0u &&
    uint32_t(now-thermia_ctx.runtime.transport.thermia_last_valid_frame_ms)<2000UL;
  const bool clean=::thermia_clean::initializers::native_bus_counters_clean(thermia_ctx.runtime.transport.thermia_parser_resync_count,thermia_ctx.runtime.session.write_resync_baseline,thermia_ctx.runtime.transport.thermia_rx_buffer_drop_count,thermia_ctx.runtime.session.write_drop_baseline,thermia_ctx.runtime.transport.s92_v5_crc_shadow_disagreements,thermia_ctx.runtime.transport.s92_v5_ambiguous_count) &&
    thermia_ctx.runtime.transport.write_runtime_unknown_fc16_count==0u &&
    thermia_ctx.runtime.transport.write_runtime_unknown_fc03_count==0u &&
    thermia_ctx.runtime.transport.write_peer_fc17_count==0u && thermia_ctx.runtime.transport.write_peer_fc16_ack_count==0u;
  const bool terminal=thermia_ctx.runtime.calendar.exp452_state==0u || thermia_ctx.runtime.calendar.exp452_state==11u ||
    thermia_ctx.runtime.calendar.exp452_state==12u || thermia_ctx.runtime.calendar.exp452_state==13u;
  const bool idle=terminal && thermia_ctx.runtime.transactions.native_transaction_state[0]==0u && 0u==0u &&
    0u==0u && thermia_ctx.runtime.transactions.write_write_state==0u &&
    thermia_ctx.runtime.transactions.write_dirty_mask==0u && !thermia_ctx.runtime.transactions.write_pending_valid &&
    !thermia_ctx.runtime.refresh.write_delayed_refresh_pending &&
    !thermia_ctx.runtime.refresh.main01_m6_refresh_active && !thermia_ctx.runtime.refresh.native_app_flags[0] &&
    !thermia_ctx.runtime.refresh.native_app_times[1] &&
    0u==0u && thermia_ctx.runtime.transactions.exp379_dirty_mask==0u &&
    !false && !false &&
    !(thermia_ctx.runtime.session.write_resume_started && !thermia_ctx.runtime.session.write_resume_done) &&
    !thermia_ctx.runtime.session.write_recovery_in_progress && !thermia_ctx.runtime.session.write_hot_rejoin_in_progress &&
    !thermia_ctx.runtime.session.write_hot_rejoin_wait_runtime;
  if (p<1u || p>8u || !owner || !fresh || !clean || !idle) {
    char msg[215];
    snprintf(msg,sizeof(msg),"READ DENIED / program=%u owner=%u fresh=%u clean=%u idle=%u / NO TX",
      unsigned(p),unsigned(owner),unsigned(fresh),unsigned(clean),unsigned(idle));
    thermia_ctx.exp452_status->publish_state(msg);
    ESP_LOGW("thermia_w2r37","CAL_READ_DENIED p=%u owner=%u fresh=%u clean=%u idle=%u NO_TX",
      unsigned(p),unsigned(owner),unsigned(fresh),unsigned(clean),unsigned(idle));
    return;
  }
  // Existing CALENDAR_READER S92 reader issues only its known CURRENT-page
  // selector after a NEW genuine controller 0708 poll.
  thermia_ctx.runtime.calendar.exp452_state=1u;
  thermia_ctx.runtime.calendar.exp452_action=1u;
  thermia_ctx.runtime.calendar.exp452_seen_mask=0u;
  thermia_ctx.runtime.calendar.exp452_snapshot_valid=false;
  thermia_ctx.runtime.calendar.w2r38_calendar_plan_count=0u;
  thermia_ctx.runtime.calendar.w2r38_calendar_plan_epoch=0u;
  thermia_ctx.runtime.calendar.w2r38_calendar_plan_ms=0u;
  thermia_ctx.runtime.calendar.w2r38_calendar_plan_program=0u;
  thermia_ctx.runtime.calendar.w2r37_calendar_snapshot_ms=0u;
  thermia_ctx.runtime.calendar.w2r37_calendar_snapshot_epoch=0u;
  thermia_ctx.runtime.calendar.exp452_phase_ms=now;
  thermia_ctx.runtime.calendar.exp452_resync_base=thermia_ctx.runtime.transport.thermia_parser_resync_count;
  thermia_ctx.runtime.calendar.exp452_drop_base=thermia_ctx.runtime.transport.thermia_rx_buffer_drop_count;
  thermia_ctx.exp452_status->publish_state(
    "READ ARMED / wait genuine controller 0708 / F1 3 pages / NO CALENDAR WRITE");
  ESP_LOGI("thermia_w2r37","CAL_READ_ARMED program=%u epoch=%u F1_3PAGE=1 future0708Only=1 NO_VALUE_TX=1",
    unsigned(p),unsigned(thermia_ctx.runtime.session.write_arm_ms));
}

// Service-dev085.6 PRIVATE source line 33524: button / 14 / on_press / 0
template <class Bindings>
inline void w2r56_calendar_cancel_batch_on_press_0(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  // Existing already-armed OEMW field may still finish. This action
  // disallows next fields; for immediate DE/owner ABORT use S92 ABORT.
  thermia_ctx.runtime.calendar.w2r56_batch_active=false;
  thermia_ctx.runtime.calendar.w2r56_batch_verify_requested=false;
  thermia_ctx.runtime.transactions.w2r85_ext_batch=false;
  (void)0;
  // Stop prevents next field; current OEMW may finish as before.
  // A new Apply still needs new owned F1 after last attempt.
  thermia_ctx.exp452_status->publish_state(
    "W2R56 BATCH STOPPED BY USER / no subsequent fields; current OEMW may finish / use S92 ABORT for immediate revocation");
  ESP_LOGW("thermia_w2r56", "BATCH_USER_STOP no_following_fields=1 inFlightMayFinish=1");
}

// Service-dev085.6 PRIVATE source line 33544: button / 15 / on_press / 0
template <class Bindings>
inline void w2r25_start_heating_acceptance_on_press_0(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  const uint32_t now=millis();
  const bool fresh=thermia_ctx.runtime.transport.thermia_last_valid_frame_ms!=0u &&
    uint32_t(now-thermia_ctx.runtime.transport.thermia_last_valid_frame_ms)<1500UL;
  const bool owner=thermia_ctx.runtime.session.write_active && thermia_ctx.runtime.session.write_stage==40u &&
    thermia_ctx.runtime.session.write_arm_ms!=0u &&
    thermia_ctx.runtime.session.main01_m6_session_state==5u &&
    thermia_ctx.runtime.session.main01_m6_session_epoch==thermia_ctx.runtime.session.write_arm_ms &&
    thermia_ctx.runtime.session.main01_native_accepted_epoch==thermia_ctx.runtime.session.write_arm_ms &&
    thermia_ctx.runtime.refresh.m6s_epoch==thermia_ctx.runtime.session.write_arm_ms && thermia_ctx.runtime.refresh.m6s_generation!=0u &&
    thermia_ctx.runtime.refresh.m6s_oldest_ms!=0u && uint32_t(now-thermia_ctx.runtime.refresh.m6s_oldest_ms)<300000UL &&
    thermia_ctx.runtime.session.main01_cm930_shadow_epoch==thermia_ctx.runtime.session.write_arm_ms &&
    thermia_ctx.runtime.session.main01_cm930_shadow_version==242u &&
    (thermia_ctx.runtime.session.main01_cm930_shadow_state==1u || thermia_ctx.runtime.session.main01_cm930_shadow_state==2u);
  const bool clean=thermia_ctx.runtime.transport.thermia_parser_resync_count==thermia_ctx.runtime.session.write_resync_baseline &&
    thermia_ctx.runtime.transport.thermia_rx_buffer_drop_count==thermia_ctx.runtime.session.write_drop_baseline &&
    thermia_ctx.runtime.transport.s92_v5_ambiguous_count==0u &&
    thermia_ctx.runtime.transport.write_runtime_unknown_fc16_count==0u &&
    thermia_ctx.runtime.transport.write_runtime_unknown_fc03_count==0u &&
    thermia_ctx.runtime.transport.write_peer_fc17_count==0u && thermia_ctx.runtime.transport.write_peer_fc16_ack_count==0u;
  const bool idle=thermia_ctx.runtime.transactions.native_transaction_state[1]==0u && thermia_ctx.runtime.transactions.native_transaction_state[0]==0u &&
    thermia_ctx.runtime.transactions.write_write_state==0u && !thermia_ctx.runtime.transactions.write_pending_valid &&
    !thermia_ctx.runtime.transactions.w1_curve_armed && !thermia_ctx.runtime.transactions.w2_curve_desired_pending &&
    !thermia_ctx.runtime.refresh.main01_m6_refresh_active && !thermia_ctx.runtime.refresh.native_app_flags[0];
  if (!owner || !clean || !fresh || !idle ||
      !::thermia_clean::native_build_policy::user_parameter_control) {
    ESP_LOGW("thermia_oemw","[W2R25F4] SESSION_ENABLE_DENIED owner=%u clean=%u fresh=%u idle=%u NO_TX",
      unsigned(owner),unsigned(clean),unsigned(fresh),unsigned(idle));
    thermia_ctx.oemw_descriptor_preview_status->publish_state("W2R27 / ENABLE DENIED / owner, bus, cache or busy");
    return;
  }
  // A fresh deliberate click can re-enable after a legitimate native
  // epoch transition once all owner/integrity/idle guards are satisfied.
  // Never clear previous physical-attempt state or write diagnostics here.
  thermia_ctx.runtime.transactions.w2r25_heating_session_active=true;
  thermia_ctx.runtime.transactions.w2r25_heating_session_epoch=thermia_ctx.runtime.session.write_arm_ms;
  thermia_ctx.runtime.transactions.w2r77_auto_lease=thermia_ctx.runtime.transactions.w2r77_auto_requested;
  thermia_ctx.runtime.transactions.w2r77_auto_revoke_pending=false;
  thermia_ctx.oemw_descriptor_preview_status->publish_state("WRITE USER ENABLED / Heating, Cooling, Hot Water and Operation 0-4 manual HA; TOP-UP direct manual one-shot (no ARM) / native status 0864 proof");
  ESP_LOGW("thermia_write_user","[W2R59] WRITE_USER_ENABLED epoch=%u authorizedDescriptors=19 controllerFC16=REQUIRED noAutoRetries=1 NO_IMMEDIATE_TX",
    unsigned(thermia_ctx.runtime.session.write_arm_ms));
}

// Service-dev085.6 PRIVATE source line 33592: button / 16 / on_press / 0
template <class Bindings>
inline void w2r59_disable_write_user_on_press_0(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  const bool busy=thermia_ctx.runtime.transactions.native_transaction_state[1]!=0u || thermia_ctx.runtime.transactions.native_transaction_state[0]!=0u ||
    thermia_ctx.runtime.transactions.oemw_alert_pending || thermia_ctx.runtime.transactions.oemw_read_pending ||
    thermia_ctx.runtime.transactions.w1_curve_armed || thermia_ctx.runtime.transactions.w2_curve_desired_pending ||
    thermia_ctx.runtime.transactions.write_write_state!=0u || thermia_ctx.runtime.transactions.write_pending_valid;
  if (busy) {
    thermia_ctx.oemw_descriptor_preview_status->publish_state(
      "Write User disable deferred: active setting transaction; wait for controller result or use S92 ABORT");
    ESP_LOGW("thermia_write_user","[W2R59] DISABLE_DENIED_INFLIGHT / no state change / S92 ABORT for emergency");
    return;
  }
  thermia_ctx.runtime.transactions.w2r79f_write_user_manual_lockout=true; // Explicit Disable prevents auto re-grant until ESP restart.
  for (auto &d:thermia_ctx.runtime.transactions.w2r78_queue_descriptor)d=0u;
  for (auto &k:thermia_ctx.runtime.transactions.w2r78_queue_kind)k=0u;
  thermia_ctx.runtime.transactions.w2r78_queue_epoch=0u; // No deferred manual edit can outlive Disable.
  thermia_ctx.runtime.transactions.w2r25_heating_session_active=false;
  thermia_ctx.runtime.transactions.w2r25_heating_session_epoch=0u;
  thermia_ctx.runtime.transactions.w2r77_auto_requested=false;
  thermia_ctx.runtime.transactions.w2r77_auto_lease=false;
  thermia_ctx.runtime.transactions.w2r77_auto_revoke_pending=false;
  thermia_ctx.runtime.transactions.w2r63_hw_trial_arm_ms=0u;
  thermia_ctx.runtime.transactions.w2r63_hw_trial_arm_epoch=0u;
  thermia_ctx.runtime.transactions.w2r63_hw_trial_commit_ms=0u;
  thermia_ctx.runtime.transactions.w2r65_trial_arm_ms=0u; thermia_ctx.runtime.transactions.w2r65_trial_arm_epoch=0u;
  thermia_ctx.runtime.transactions.w2r65_trial_commit_ms=0u; thermia_ctx.runtime.transactions.w2r65_trial_commit_epoch=0u; thermia_ctx.runtime.transactions.w2r65_trial_commit_descriptor=0u;
  thermia_ctx.runtime.telemetry.w2r65_topup_observation=0u; thermia_ctx.runtime.transactions.w2r65_topup_tx_ms=0u; thermia_ctx.runtime.transactions.w2r65_topup_tx_epoch=0u;
  thermia_ctx.runtime.transactions.w2r63_hw_trial_commit_epoch=0u;
  thermia_ctx.runtime.transactions.w2r63_hw_trial_commit_descriptor=0u;
  thermia_ctx.oemw_descriptor_preview_status->publish_state(
    "W2R59 / WRITE USER DISABLED by user / native reads + independent P4 remain available");
  ESP_LOGW("thermia_write_user","[W2R59] WRITE_USER_DISABLED / no pending setting TX / native owner retained");
}

// Service-dev085.6 PRIVATE source line 33630: button / 17 / on_press / 0
template <class Bindings>
inline void main01_m3_arm_current_refresh_on_press_0(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  // Mapping check: use existing guarded CURRENT request, never a setting write.
  if(::thermia_clean::initializers::native_service_transaction_busy(thermia_ctx.runtime.service.svc13_state) ||
     thermia_ctx.runtime.service.svc46_count || thermia_ctx.runtime.service.svc40_wait_ms) {
    ESP_LOGW("thermia_service","[SVC49] CURRENT_READ_DEFERRED_SERVICE_BUSY / NO TX");
    return;
  }
  // MAIN04-D standalone: same pure C++ predicates, local to this ESPHome lambda.
  const auto m04_inline_main04a_clean_bus = [](unsigned drops, unsigned drop_base, unsigned resync, unsigned resync_base, unsigned peer_fc17, unsigned peer_fc16, unsigned unknown_fc16, unsigned unknown_fc03) -> bool {
    return drops==drop_base && resync==resync_base && peer_fc17==0 && peer_fc16==0 && unknown_fc16==0 && unknown_fc03==0;
  };
  const auto m04_inline_main04a_profile_242 = [](unsigned epoch, unsigned arm, unsigned version, unsigned state) -> bool {
    return epoch==arm && version==242 && (state==1 || state==2);
  };

  // FIX1: record button delivery immediately, before ANY authorization test.
  // This is observable even when ESPHome's log stream is backpressured.
  thermia_ctx.runtime.refresh.main01_refresh_press_count++;
  const uint32_t now=millis();
  thermia_ctx.runtime.refresh.main01_refresh_last_press_ms=now;
  thermia_ctx.runtime.refresh.main01_refresh_last_result="RECEIVED / CHECKING";
  ESP_LOGE("main01_button","[MAIN01-M5-FIX1] PRESS_RECEIVED count=%u uptime_ms=%u NO_TX=1",
    unsigned(thermia_ctx.runtime.refresh.main01_refresh_press_count),unsigned(now));
  const uint32_t last=thermia_ctx.runtime.transport.thermia_last_valid_frame_ms;
  const bool fresh=last && (now-last)<2000UL;
  const bool idle=thermia_ctx.runtime.transactions.write_write_state==0 && thermia_ctx.runtime.transactions.write_dirty_mask==0 &&
    !thermia_ctx.runtime.transactions.write_pending_valid && !thermia_ctx.runtime.refresh.write_delayed_refresh_pending &&
    !thermia_ctx.runtime.refresh.main01_m6_refresh_active &&
    !thermia_ctx.runtime.refresh.main01_m3_refresh_armed_ms && // FIX47: never extend an outstanding arm
    !thermia_ctx.runtime.refresh.native_app_flags[0] &&
    !thermia_ctx.runtime.refresh.native_app_times[1] &&
    thermia_ctx.runtime.refresh.main01_m6_refresh_attempts<12 &&
    (thermia_ctx.runtime.refresh.main01_m6_refresh_last_tx_ms==0 ||
     (now-thermia_ctx.runtime.refresh.main01_m6_refresh_last_tx_ms)>=45000UL) &&
    thermia_ctx.runtime.transactions.native_transaction_state[0]==0 && 0u==0 &&
    0u==0 && thermia_ctx.runtime.calendar.exp452_state==0 &&
    (thermia_ctx.runtime.transactions.native_legacy_lifecycle_state[0]==0 || thermia_ctx.runtime.transactions.native_legacy_lifecycle_state[0]==5 || thermia_ctx.runtime.transactions.native_legacy_lifecycle_state[0]==7) && 0u==0 &&
    (thermia_ctx.runtime.transactions.native_legacy_lifecycle_state[1]==0 || thermia_ctx.runtime.transactions.native_legacy_lifecycle_state[1]==5 || thermia_ctx.runtime.transactions.native_legacy_lifecycle_state[1]==7) && thermia_ctx.runtime.transactions.exp379_dirty_mask==0 &&
    (thermia_ctx.runtime.transactions.native_legacy_lifecycle_state[2]==0 || thermia_ctx.runtime.transactions.native_legacy_lifecycle_state[2]==5 || thermia_ctx.runtime.transactions.native_legacy_lifecycle_state[2]==7) && !false && !false;
  const bool healthy=m04_inline_main04a_clean_bus(
    thermia_ctx.runtime.transport.thermia_rx_buffer_drop_count,thermia_ctx.runtime.session.write_drop_baseline,
    thermia_ctx.runtime.transport.thermia_parser_resync_count,thermia_ctx.runtime.session.write_resync_baseline,
    thermia_ctx.runtime.transport.write_peer_fc17_count,thermia_ctx.runtime.transport.write_peer_fc16_ack_count,
    thermia_ctx.runtime.transport.write_runtime_unknown_fc16_count,thermia_ctx.runtime.transport.write_runtime_unknown_fc03_count);
  const bool profile_ok=m04_inline_main04a_profile_242(
    thermia_ctx.runtime.session.main01_cm930_shadow_epoch,thermia_ctx.runtime.session.write_arm_ms,
    thermia_ctx.runtime.session.main01_cm930_shadow_version,thermia_ctx.runtime.session.main01_cm930_shadow_state);
  // FIX47: no recent-poll prerequisite. The button NEVER sends.
  // An exact NEW 0708 must arrive in the one RX owner before expiry.
  const bool eligible=profile_ok &&
    thermia_ctx.runtime.session.write_active && thermia_ctx.runtime.session.write_stage==40 &&
    // C5BD: a separately proven cold-start runtime owner needs no
    // retained hot-rejoin approval to ARM a user-requested read.
    // The button itself sends nothing; the single S92 RX/TX owner
    // still requires a future real controller 0708 and all guards.
    thermia_ctx.runtime.session.main01_m6_session_epoch==thermia_ctx.runtime.session.write_arm_ms &&
    thermia_ctx.runtime.session.main01_native_accepted_epoch==thermia_ctx.runtime.session.write_arm_ms &&
    (thermia_ctx.runtime.session.main01_m6_session_state==4 || thermia_ctx.runtime.session.main01_m6_session_state==5) &&
    !thermia_ctx.runtime.session.write_recovery_in_progress && !(thermia_ctx.runtime.session.write_resume_started && !thermia_ctx.runtime.session.write_resume_done) &&
    thermia_ctx.runtime.session.write_runtime_fc16_ack_count>0 &&
    thermia_ctx.runtime.session.write_runtime_0708_reply_count>0 && fresh && idle && healthy;
  if (!eligible) {
    thermia_ctx.runtime.refresh.main01_refresh_denied_count++;
    thermia_ctx.runtime.refresh.main01_refresh_last_result=!profile_ok?"DENIED / WAIT_PROFILE_242":
      thermia_ctx.runtime.refresh.main01_m3_refresh_armed_ms?"DENIED / ALREADY_ARMED_NO_EXTEND":
      thermia_ctx.runtime.refresh.main01_m6_refresh_attempts>=12?"DENIED / 12 UNCONFIRMED REFRESH ATTEMPTS":
      (thermia_ctx.runtime.refresh.main01_m6_refresh_last_tx_ms!=0 &&
       (now-thermia_ctx.runtime.refresh.main01_m6_refresh_last_tx_ms)<45000UL)?"DENIED / 45S CURRENT COOLDOWN":
      "DENIED / GUARDS";
    thermia_ctx.thermia_write_last_event->publish_state("MAIN01 refresh DENIED / see FC03 and Cache Freshness / NO TX");
    ESP_LOGE("main01_m3","\033[38;5;130m[MAIN01-M3] REFRESH_ARM_DENIED stage=%u active=%u fresh=%u idle=%u healthy=%u NO_TX=1\033[0m",
      unsigned(thermia_ctx.runtime.session.write_stage),unsigned(thermia_ctx.runtime.session.write_active),unsigned(fresh),unsigned(idle),unsigned(healthy));
    return;
  }
  thermia_ctx.runtime.refresh.main01_refresh_last_result="ARMED / WAIT FUTURE REAL 0708 / 60s / NO TX";
  thermia_ctx.thermia_write_last_event->publish_state("MAIN01 refresh armed 60s / NO TX until future controller 0708");
  thermia_ctx.runtime.refresh.main01_m3_refresh_armed_ms=now?now:1;
  thermia_ctx.runtime.refresh.main01_m3_refresh_session_epoch=thermia_ctx.runtime.session.write_arm_ms;
  ESP_LOGE("main01_m3","\033[31m[FIX47] FOUR_PAGE_CURRENT_ARMED waitFuture0708=1 expiry=60s userOnly=1 buttonTX=0 W2bit0 W3bits0/3/4 W0W1=ZERO NO_SETTING_WRITE\033[0m");
}

// Service-dev085.6 PRIVATE source line 33716: button / 18 / on_press / 0
template <class Bindings>
inline void c5ds_calendar_manual_read_on_press_0(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  // MAIN04-D standalone: same pure C++ predicates, local to this ESPHome lambda.
  const auto m04_inline_main04a_profile_242 = [](unsigned epoch, unsigned arm, unsigned version, unsigned state) -> bool {
    return epoch==arm && version==242 && (state==1 || state==2);
  };
  const auto m04_inline_main04d_next_calendar_cycle_allowed = [](uint8_t poll_count, uint8_t receipt_state, bool same_epoch) -> bool {
    return poll_count == 0u || (same_epoch && (receipt_state == 2u || receipt_state == 3u));
  };

  // FIX27: one explicit bounded source-grounded read experiment.
  // This button NEVER sends on its own; next real 0708 poll only.
  const uint32_t now=millis();
  const uint32_t last=thermia_ctx.runtime.transport.thermia_last_valid_frame_ms;
  const bool profile=m04_inline_main04a_profile_242(
    thermia_ctx.runtime.session.main01_cm930_shadow_epoch,thermia_ctx.runtime.session.write_arm_ms,
    thermia_ctx.runtime.session.main01_cm930_shadow_version,thermia_ctx.runtime.session.main01_cm930_shadow_state);
  // CAL10: once this physically acknowledged native epoch is
  // ACCEPTED, the transient manual/hot-rejoin latch is not an extra
  // lifetime authorization. This matches CAL9's sole S92 dispatcher.
  // Still requires real HA manual enablement or explicit button,
  // intact session/epoch/ACK, clean bus, and owner TX guards below.
  const bool owned=thermia_ctx.runtime.session.write_active && thermia_ctx.runtime.session.write_stage==40 &&
    thermia_ctx.runtime.session.write_arm_ms!=0 &&
    thermia_ctx.runtime.session.main01_m6_session_epoch==thermia_ctx.runtime.session.write_arm_ms &&
    thermia_ctx.runtime.session.main01_native_accepted_epoch==thermia_ctx.runtime.session.write_arm_ms &&
    (thermia_ctx.runtime.session.main01_m6_session_state==4 || thermia_ctx.runtime.session.main01_m6_session_state==5) &&
    thermia_ctx.runtime.session.write_runtime_fc16_ack_count>0 && thermia_ctx.runtime.session.write_runtime_0708_reply_count>0;
  const bool clean=last && now-last<2000UL &&
    thermia_ctx.runtime.transport.thermia_rx_buffer_drop_count==thermia_ctx.runtime.session.write_drop_baseline &&
    thermia_ctx.runtime.transport.thermia_parser_resync_count==thermia_ctx.runtime.session.write_resync_baseline &&
    thermia_ctx.runtime.transport.write_runtime_unknown_fc16_count==0 &&
    thermia_ctx.runtime.transport.write_runtime_unknown_fc03_count==0 &&
    thermia_ctx.runtime.transport.write_peer_fc17_count==0 && thermia_ctx.runtime.transport.write_peer_fc16_ack_count==0;
  const bool idle=!thermia_ctx.runtime.refresh.native_app_times[1] &&
    !thermia_ctx.runtime.refresh.native_app_flags[0] &&
    !thermia_ctx.runtime.refresh.main01_m3_refresh_armed_ms &&
    !thermia_ctx.runtime.refresh.main01_m6_refresh_active && thermia_ctx.runtime.transactions.write_write_state==0 &&
    !thermia_ctx.runtime.transactions.write_pending_valid && thermia_ctx.runtime.transactions.write_dirty_mask==0 &&
    !thermia_ctx.runtime.refresh.write_delayed_refresh_pending &&
    thermia_ctx.runtime.transactions.native_transaction_state[0]==0 && ::thermia_clean::initializers::native_physical_ledger_idle(thermia_ctx.runtime.transactions.native_transaction_state[1],thermia_ctx.runtime.transactions.oemw_alert_pending,thermia_ctx.runtime.transactions.oemw_read_pending) &&
    0u==0 && thermia_ctx.runtime.calendar.exp452_state==0 &&
    (thermia_ctx.runtime.transactions.native_legacy_lifecycle_state[0]==0 || thermia_ctx.runtime.transactions.native_legacy_lifecycle_state[0]==5 || thermia_ctx.runtime.transactions.native_legacy_lifecycle_state[0]==7) &&
    0u==0 &&
    (thermia_ctx.runtime.transactions.native_legacy_lifecycle_state[1]==0 || thermia_ctx.runtime.transactions.native_legacy_lifecycle_state[1]==5 || thermia_ctx.runtime.transactions.native_legacy_lifecycle_state[1]==7) &&
    thermia_ctx.runtime.transactions.exp379_dirty_mask==0 &&
    (thermia_ctx.runtime.transactions.native_legacy_lifecycle_state[2]==0 || thermia_ctx.runtime.transactions.native_legacy_lifecycle_state[2]==5 || thermia_ctx.runtime.transactions.native_legacy_lifecycle_state[2]==7) &&
    !false && !false &&
    !thermia_ctx.runtime.session.write_recovery_in_progress &&
    !thermia_ctx.runtime.session.write_hot_rejoin_in_progress &&
    !thermia_ctx.runtime.session.write_hot_rejoin_wait_runtime &&
    !(thermia_ctx.runtime.session.write_resume_started && !thermia_ctx.runtime.session.write_resume_done);
  if (!(profile && owned && clean && idle &&
        thermia_ctx.runtime.refresh.native_app_times[0]==thermia_ctx.runtime.session.write_arm_ms &&
        m04_inline_main04d_next_calendar_cycle_allowed(
          thermia_ctx.runtime.refresh.native_app_phase[1],thermia_ctx.runtime.refresh.native_app_phase[0],
          thermia_ctx.runtime.refresh.native_app_times[3]==thermia_ctx.runtime.session.write_arm_ms))) {
    ESP_LOGE("main01_m6","\033[38;5;130m[FIX27] APP_READ_ARM_DENIED noTX=1 profile=%u owned=%u clean=%u idle=%u pending=%u\033[0m",
      unsigned(profile),unsigned(owned),unsigned(clean),unsigned(idle),
      unsigned(thermia_ctx.runtime.refresh.native_app_masks[2]!=0));
    return;
  }
  // C5DS-CAL: OEM CM930 930/2.4.2 source-mapped calendar bits ONLY.
  // Page indexes: 11=055A, 12=057B, 13=059C (DHW),
  // 16=05FF (EVU), 19=0662 (silent), 22=06C5 (reduction).
  // Existing 0708 handler encodes these indexes to ORIGINAL W2 flags;
  // no new wire form, no second TX owner, no HA parameter writes.
  const uint64_t calendar_scope=((uint64_t(1)<<12)-1u)<<11;
  const uint64_t missing=calendar_scope; // explicitly requested new generation
  if (!missing) {
    ESP_LOGW("main01_m6","[C5DS-CAL] CALENDAR_ALREADY_RECEIVED_THIS_EPOCH / no request / NO TX");
    return;
  }
  // MAIN04-D: an explicit new calendar read starts a fresh receipt
  // generation, not an extension of the previous observer.
  // New generation: invalidate only the 12 calendar receipt credits, not last-good RX data.
  ::thermia_clean::initializers::native_app_event(thermia_ctx.runtime.refresh,::thermia_clean::read_transaction::AppEvent::Prepare,calendar_scope,0u,0u);
  ESP_LOGW("main01_m6","[C5DS-CAL] MANUAL_READ_ARM calendarMissing=%u/12 / future real 0708 ONLY / NO TX YET",unsigned(__builtin_popcountll(missing)));
  ::thermia_clean::initializers::native_app_event(thermia_ctx.runtime.refresh,::thermia_clean::read_transaction::AppEvent::Arm,0u,thermia_ctx.runtime.session.write_arm_ms,now?now:1u);
  ESP_LOGE("main01_m6","\033[31m[CAL10] CALENDAR_PENDING_UNTIL_SENT sameEpoch=1 / future0708Only=1 / 60s TX / 48 polls / NO_PARAM_WRITES\033[0m");
}

// Service-dev085.6 PRIVATE source line 33800: button / 19 / on_press / 0
template <class Bindings>
inline void svc5_0410_read_once_on_press_0(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  // SVC12: internal first read + periodic read from SAME S92 owner.
  // Verified CM930 W3 bit2 -> FC16 0410/22, no setting write.
  // NO direct TX, no new UART/DE owner or parameter-write path.
  const uint32_t now=millis(), epoch=thermia_ctx.runtime.session.write_arm_ms;
  const uint32_t last=thermia_ctx.runtime.transport.thermia_last_valid_frame_ms;
  const bool owner=epoch && thermia_ctx.runtime.session.write_active && thermia_ctx.runtime.session.write_stage==40u &&
    thermia_ctx.runtime.session.main01_m6_session_epoch==epoch && thermia_ctx.runtime.session.main01_native_accepted_epoch==epoch &&
    thermia_ctx.runtime.refresh.native_app_times[0]==epoch && thermia_ctx.runtime.session.main01_m6_session_state==5u &&
    thermia_ctx.runtime.session.main01_cm930_shadow_epoch==epoch && thermia_ctx.runtime.session.main01_cm930_shadow_version==242u &&
    (thermia_ctx.runtime.session.main01_cm930_shadow_state==1u || thermia_ctx.runtime.session.main01_cm930_shadow_state==2u) &&
    thermia_ctx.runtime.session.write_runtime_fc16_ack_count>0u && thermia_ctx.runtime.session.write_runtime_0708_reply_count>0u;
  const bool clean=last && uint32_t(now-last)<2000u &&
    thermia_ctx.runtime.transport.thermia_rx_buffer_drop_count==thermia_ctx.runtime.session.write_drop_baseline &&
    thermia_ctx.runtime.transport.thermia_parser_resync_count==thermia_ctx.runtime.session.write_resync_baseline &&
    thermia_ctx.runtime.transport.write_runtime_unknown_fc16_count==0u &&
    thermia_ctx.runtime.transport.write_runtime_unknown_fc03_count==0u &&
    thermia_ctx.runtime.transport.write_peer_fc17_count==0u && thermia_ctx.runtime.transport.write_peer_fc16_ack_count==0u &&
    thermia_ctx.runtime.transport.s92_v5_crc_shadow_disagreements==0u;
  const bool idle=!thermia_ctx.runtime.refresh.native_app_times[1] &&
    !thermia_ctx.runtime.refresh.native_app_flags[0] && thermia_ctx.runtime.refresh.native_app_masks[2]==0u &&
    !thermia_ctx.runtime.refresh.main01_m3_refresh_armed_ms &&
    !thermia_ctx.runtime.refresh.main01_m6_refresh_active && thermia_ctx.runtime.transactions.write_write_state==0u &&
    !thermia_ctx.runtime.transactions.write_pending_valid && thermia_ctx.runtime.transactions.write_dirty_mask==0u &&
    !thermia_ctx.runtime.refresh.write_delayed_refresh_pending &&
    thermia_ctx.runtime.transactions.native_transaction_state[0]==0u && thermia_ctx.runtime.transactions.native_transaction_state[1]==0u &&
    0u==0u && thermia_ctx.runtime.calendar.exp452_state==0u &&
    !thermia_ctx.runtime.calendar.w2r56_batch_active && !thermia_ctx.runtime.calendar.cal32_batch_active &&
    !thermia_ctx.runtime.calendar.c5ds_cal_auto_waiting &&
    !thermia_ctx.runtime.session.write_recovery_in_progress && !thermia_ctx.runtime.session.write_hot_rejoin_in_progress &&
    !thermia_ctx.runtime.session.write_hot_rejoin_wait_runtime &&
    !(thermia_ctx.runtime.session.write_resume_started && !thermia_ctx.runtime.session.write_resume_done);
  const bool spacing=thermia_ctx.runtime.refresh.svc5_0410_request_epoch!=epoch || !thermia_ctx.runtime.refresh.svc5_0410_last_request_ms ||
    uint32_t(now-thermia_ctx.runtime.refresh.svc5_0410_last_request_ms)>=(thermia_ctx.runtime.service.svc40_wait_ms?30000u:150000u);
  const bool allowance=!thermia_ctx.runtime.refresh.svc5_0410_lockout;
  const bool restart_ok=thermia_ctx.runtime.refresh.native_app_phase[1]==0u ||
    ((thermia_ctx.runtime.refresh.native_app_phase[0]==2u || thermia_ctx.runtime.refresh.native_app_phase[0]==3u) &&
     thermia_ctx.runtime.refresh.native_app_times[3]==epoch);
  if(!(owner && clean && idle && spacing && allowance && restart_ok)) {
    thermia_ctx.svc5_0410_status->publish_state("DENIED / native owner, clean bus, cooldown or active read / NO TX");
    ESP_LOGW("thermia_service", "[SVC5] 0410_REQUEST_DENIED owner=%u clean=%u idle=%u spacing=%u budget=%u noTX=1",
      unsigned(owner),unsigned(clean),unsigned(idle),unsigned(spacing),unsigned(allowance));
    return;
  }
  const uint64_t scope=uint64_t(1)<<2; // exact OEM 0410 page index
  ::thermia_clean::initializers::native_app_event(thermia_ctx.runtime.refresh,::thermia_clean::read_transaction::AppEvent::Prepare,scope,0u,0u);
  ::thermia_clean::initializers::native_app_event(thermia_ctx.runtime.refresh,::thermia_clean::read_transaction::AppEvent::Arm,0u,epoch,now?now:1u);
  thermia_ctx.runtime.refresh.svc5_0410_last_request_ms=now?now:1u;
  thermia_ctx.runtime.refresh.svc5_0410_request_epoch=epoch;
  ++thermia_ctx.runtime.refresh.svc5_0410_requests;
  thermia_ctx.svc5_0410_status->publish_state("ARMED / scoped 0410/22 READ, one owner-ACK after controller FC16; check 0708 resume; NO SETTING WRITE");
  ESP_LOGW("thermia_service", "[SVC12] 0410_NATIVE_READ_ARMED count=%u W3b2 only, post-read owner ACK in 15s, S92 guards unchanged",
    unsigned(thermia_ctx.runtime.refresh.svc5_0410_requests));
}

// Service-dev085.6 PRIVATE source line 33861: button / 20 / on_press / 0
template <class Bindings>
inline void s92_manual_dcm_start_on_press_0(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  if (thermia_ctx.runtime.session.write_active) {
    ESP_LOGE("thermia_write","[S92] START_DENIED already active");
    return;
  }
  thermia_ctx.waveshare_rs485_direction->turn_off();
  thermia_ctx.runtime.session.c5bu_controller_gap_seen=false; // W2R52: manual START is a new return context
  // Fresh manual authority only. Retained-sessions use existing V4.x stage40.
  const uint32_t now=millis(), last=thermia_ctx.runtime.transport.thermia_last_valid_frame_ms;
  const uint32_t age=last?now-last:0xFFFFFFFFUL;
  // Retained-runtime candidate is passive evidence only; this explicit
  // user START remains the sole TX authority for the current boot.
  thermia_ctx.runtime.session.s92_recovery_runtime_epoch=0;
  thermia_ctx.runtime.session.c5cd_auto_entry_epoch=0; // auto detector only sets AFTER START
  thermia_ctx.runtime.session.svc6f5_entry_role=0u;   // new local epoch: no inherited classification
  thermia_ctx.runtime.session.svc6f5_entry_epoch=0u;  // AUTO or physical 085F may set later
  thermia_ctx.runtime.session.c5dg_alarm_identity_ack_epoch=0u;
  thermia_ctx.runtime.refresh.svc39_expired_auto_epoch=0u;
  // C5R: explicit new manual lifecycle starts NOT_ACCEPTED.
  thermia_ctx.runtime.session.c5_oem_internal_acceptance=0u;
  thermia_ctx.runtime.session.c5_oem_accepted_fc16_start=0u;
  thermia_ctx.runtime.session.s92_rejoin_approved=true;
  thermia_ctx.runtime.session.write_active=true;
  // FIX16: no previously valid bus frame (last==0) is UNKNOWN,
  // not a verified >=5s controller-silence epoch. A retained/unknown
  // case may only use the proven exact A80E/A80F guarded path.
  const bool observed_silence=last!=0 && age>=5000UL;
  thermia_ctx.runtime.session.write_stage=observed_silence?1:40;
  // A user START creates a new local owner epoch: prior write intents
  // cannot leak into this session, irrespective of controller state.
  thermia_ctx.runtime.transactions.w1_curve_armed=false;
  thermia_ctx.runtime.transactions.w1_curve_selector_sent=false;
  thermia_ctx.runtime.transactions.w1_curve_session_epoch=0u;
  thermia_ctx.runtime.transactions.w2_curve_desired_pending=false;
  (void)0;
  thermia_ctx.runtime.transactions.w2_curve_page_tx_ms=0u;
  thermia_ctx.runtime.session.write_arm_ms=now;
  thermia_ctx.runtime.session.native_session_order_floor=now;
  thermia_ctx.runtime.session.fix19_fc23_arm_ms=0u; thermia_ctx.runtime.session.fix19_fc23_epoch=0u; thermia_ctx.runtime.session.fix19_fc23_consumed=false; thermia_ctx.runtime.session.cold_profile_geometry=0u; thermia_ctx.runtime.session.svc32_offer_epoch=0u; thermia_ctx.runtime.session.svc32_auto_episode=false;
  // C5AN: ordinary alarm transport needs no second PREARM button.
  // S92 START is the sole manual TX authority; do not inherit an
  // earlier 085F response across a new epoch.
  thermia_ctx.runtime.session.c5an_oem_085f_first_ack_used=false;
  thermia_ctx.runtime.session.c5bb_alarm_read_pending=false;
  thermia_ctx.runtime.session.c5bb_alarm_read_used=false;
  // C5AZ fresh manual-epoch prefix provenance, no inherited authority.
  thermia_ctx.runtime.session.c5az_first_normal_ack_ms=0;
  thermia_ctx.runtime.session.c5cf_042e_ack_epoch=0;
    thermia_ctx.runtime.session.c5cg_first_0884_ack_epoch=0;
    thermia_ctx.runtime.session.svc6f4_first_0884_ms=0u;
    thermia_ctx.runtime.session.svc6f4_identity_ack_ms=0u;
    thermia_ctx.runtime.session.svc6f4_second_0884_epoch=0u;
    thermia_ctx.runtime.session.c5ch_first_07d0_ack_epoch=0;
    // FIX13: never inherit physical pre-085F evidence or FIX12 budget.
    thermia_ctx.runtime.session.svc6f12_second_0884_ms=0u;
    thermia_ctx.runtime.session.svc6f12_07d0_repeat_epoch=0u;
    thermia_ctx.runtime.session.svc6f12_07d0_ack_count=0u;
    thermia_ctx.runtime.session.svc6f18_post_second_07d0_ms=0u;
    thermia_ctx.runtime.session.svc6f18_second_07e4_ack_epoch=0u;
    thermia_ctx.runtime.session.svc6f13_pre085f_07d0_epoch=0u;
    thermia_ctx.runtime.session.svc6f13_pre085f_07d0_count=0u;
  thermia_ctx.runtime.session.c5ay_prefix_epoch=0;
  thermia_ctx.runtime.session.c5ay_prefix_acked_mask=0;
  thermia_ctx.runtime.session.c5ay_prefix_tx_count=0;
  thermia_ctx.runtime.session.c5az_0546_ack_epoch=0u;
  thermia_ctx.runtime.session.c5az_0546_setup_count=0u;
  // FIX17: fresh session TX accounting; the absolute owner counter
  // remains monotonic until ESP reboot.
  thermia_ctx.runtime.session.main01_m6_physical_tx_at_start=thermia_ctx.runtime.session.main01_m6_physical_tx_total;
  thermia_ctx.runtime.session.main01_m6_0708_no_owner_count=0;
  thermia_ctx.runtime.refresh.main01_m3_refresh_armed_ms=0;
  thermia_ctx.runtime.refresh.main01_m3_refresh_session_epoch=0;
  // MAIN01-M1/M2: discard all receipts at the manual session boundary.
  thermia_ctx.runtime.session.main01_cm930_shadow_epoch=0;
  thermia_ctx.runtime.session.main01_cm930_shadow_state=0;
  thermia_ctx.runtime.session.main01_cm930_shadow_version=0;
  thermia_ctx.runtime.session.main01_cm930_shadow_received=0;
  // No acceptance carried across an ESP reboot or manual session boundary.
  thermia_ctx.runtime.session.main01_native_accepted_epoch=0;
  thermia_ctx.runtime.session.main01_native_sync_needed=false;
  // M6-FIX1: previous controller page is historical, never current-session proof.
  thermia_ctx.runtime.session.main01_m7_0662_arm_ms=0; thermia_ctx.runtime.session.main01_m7_0662_arm_epoch=0;
  thermia_ctx.runtime.session.main01_m7_0662_retry_count=0; thermia_ctx.runtime.session.main01_m7_0662_tail_active=false;
  thermia_ctx.runtime.session.main01_m7_0662_used=false;
  thermia_ctx.runtime.session.write_config_synced=false;
  thermia_ctx.runtime.cache.write_page_cache_valid=false;
  thermia_ctx.runtime.cache.write_page_cache_ms=0;
  thermia_ctx.runtime.cache.native_rx_page_valid[0]=false;
  thermia_ctx.runtime.cache.native_rx_page_ms[0]=0;
  thermia_ctx.main01_m6_transition->execute(1);
  thermia_ctx.runtime.session.write_boot_ms=0;
  thermia_ctx.runtime.session.write_tx_ms=0;
  thermia_ctx.runtime.session.write_tx_used=false;
  // FIX54 / M4: manual START defines a NEW session epoch, including
  // the full ordered FC16 one-shot ACK ledger. FIX53 only reset these
  // latches in the bus-loss fallback; after STOP and another START
  // an old 03E8/06F4 latch could incorrectly veto fresh cold sync or
  // masquerade as export evidence. Exact same resets as proven fallback;
  // no physical TX, owner grant, register or challenge change here.
  // Reset ordered fresh-session ACK latches/timestamps. Frame contents,
  // ordering and time guards below remain byte-for-byte unchanged.
  thermia_ctx.runtime.session.native_startup_ack_used[0]=false; thermia_ctx.runtime.session.native_startup_ack_ms[0]=0;
  thermia_ctx.runtime.session.native_startup_ack_used[1]=false; thermia_ctx.runtime.session.native_startup_ack_ms[1]=0;
  thermia_ctx.runtime.session.native_startup_ack_used[2]=false; thermia_ctx.runtime.session.native_startup_ack_ms[2]=0;
  thermia_ctx.runtime.session.native_startup_ack_used[3]=false; thermia_ctx.runtime.session.native_startup_ack_ms[3]=0;
  thermia_ctx.runtime.session.native_startup_ack_used[4]=false; thermia_ctx.runtime.session.native_startup_ack_ms[4]=0;
  thermia_ctx.runtime.session.native_startup_ack_used[5]=false; thermia_ctx.runtime.session.native_startup_ack_ms[5]=0;
  thermia_ctx.runtime.session.native_startup_ack_used[6]=false; thermia_ctx.runtime.session.native_startup_ack_ms[6]=0;
  thermia_ctx.runtime.session.native_startup_ack_used[7]=false; thermia_ctx.runtime.session.native_startup_ack_ms[7]=0;
  thermia_ctx.runtime.session.native_startup_ack_used[8]=false; thermia_ctx.runtime.session.native_startup_ack_ms[8]=0;
  thermia_ctx.runtime.session.native_startup_ack_used[9]=false; thermia_ctx.runtime.session.native_startup_ack_ms[9]=0;
  thermia_ctx.runtime.session.native_startup_ack_used[10]=false; thermia_ctx.runtime.session.native_startup_ack_ms[10]=0;
  thermia_ctx.runtime.session.native_startup_ack_used[11]=false; thermia_ctx.runtime.session.native_startup_ack_ms[11]=0;
  thermia_ctx.runtime.session.native_startup_ack_used[12]=false; thermia_ctx.runtime.session.native_startup_ack_ms[12]=0;
  thermia_ctx.runtime.session.native_startup_ack_used[13]=false; thermia_ctx.runtime.session.native_startup_ack_ms[13]=0;
  thermia_ctx.runtime.session.native_startup_ack_used[14]=false; thermia_ctx.runtime.session.native_startup_ack_ms[14]=0;
  thermia_ctx.runtime.session.native_startup_ack_used[15]=false; thermia_ctx.runtime.session.native_startup_ack_ms[15]=0;
  thermia_ctx.runtime.session.native_startup_ack_used[16]=false; thermia_ctx.runtime.session.native_startup_ack_ms[16]=0;
  thermia_ctx.runtime.session.native_startup_ack_used[17]=false; thermia_ctx.runtime.session.native_startup_ack_ms[17]=0;
  thermia_ctx.runtime.session.native_startup_ack_used[18]=false; thermia_ctx.runtime.session.native_startup_ack_ms[18]=0;
  thermia_ctx.runtime.session.native_startup_ack_used[19]=false; thermia_ctx.runtime.session.native_startup_ack_ms[19]=0;
  thermia_ctx.runtime.session.native_startup_ack_used[20]=false; thermia_ctx.runtime.session.native_startup_ack_ms[20]=0;
  thermia_ctx.runtime.session.native_startup_ack_used[21]=false; thermia_ctx.runtime.session.native_startup_ack_ms[21]=0;
  thermia_ctx.runtime.session.native_startup_ack_used[22]=false; thermia_ctx.runtime.session.native_startup_ack_ms[22]=0;
  thermia_ctx.runtime.session.native_startup_ack_used[23]=false; thermia_ctx.runtime.session.native_startup_ack_ms[23]=0;
  thermia_ctx.runtime.session.native_startup_ack_used[24]=false; thermia_ctx.runtime.session.native_startup_ack_ms[24]=0;
  thermia_ctx.runtime.session.native_startup_ack_used[25]=false; thermia_ctx.runtime.session.native_startup_ack_ms[25]=0;
  thermia_ctx.runtime.session.native_startup_ack_used[26]=false; thermia_ctx.runtime.session.native_startup_ack_ms[26]=0;
  thermia_ctx.runtime.session.native_startup_ack_used[27]=false; thermia_ctx.runtime.session.native_startup_ack_ms[27]=0;
  thermia_ctx.runtime.session.native_startup_ack_used[28]=false; thermia_ctx.runtime.session.native_startup_ack_ms[28]=0;
  thermia_ctx.runtime.session.native_startup_ack_used[29]=false; thermia_ctx.runtime.session.native_startup_ack_ms[29]=0;
  thermia_ctx.runtime.session.native_startup_ack_used[30]=false; thermia_ctx.runtime.session.native_startup_ack_ms[30]=0;
  thermia_ctx.runtime.session.native_startup_ack_used[31]=false; thermia_ctx.runtime.session.native_startup_ack_ms[31]=0;
  thermia_ctx.runtime.session.write_runtime_enter_ms=0;
  thermia_ctx.runtime.session.write_runtime_last_service_ms=0;
  thermia_ctx.runtime.session.write_runtime_last_ack_ms=0;
  thermia_ctx.runtime.session.write_runtime_last_ack_start=0;
  thermia_ctx.runtime.session.write_runtime_last_ack_count=0;
  thermia_ctx.runtime.session.write_silence_seen=observed_silence;
  thermia_ctx.runtime.session.write_a80e_known=false; thermia_ctx.runtime.session.write_a80f_known=false;
  thermia_ctx.runtime.session.write_a80e=0; thermia_ctx.runtime.session.write_a80f=0;
  thermia_ctx.runtime.session.write_challenge_count=0; thermia_ctx.runtime.session.write_post_tx_challenge_count=0;
  // S92-FIX: a new explicit manual experiment must never inherit a
  // one-shot controller-recovery latch from an aborted prior attempt.
  // No TX occurs here. Cold boot still requires the existing exact
  // 071C/0730 challenge and the original A80E/A80F guard.
  thermia_ctx.runtime.session.write_recovery_attempted=false;
  thermia_ctx.runtime.session.write_recovery_in_progress=false;
  thermia_ctx.runtime.session.write_hot_rejoin_in_progress=false;
  thermia_ctx.runtime.session.write_hot_rejoin_wait_runtime=false;
  // C5AL: no hot-rejoin authority crosses an explicit START or ESP reboot.
  (void)0; thermia_ctx.runtime.session.c5al_arm_epoch=0;
  thermia_ctx.runtime.session.c5al_entry_ack_ms=0;
  thermia_ctx.runtime.session.c5al_followup_0870_ms=0; thermia_ctx.runtime.session.c5al_handoff_epoch=0;
  thermia_ctx.runtime.session.c5al_used=false; thermia_ctx.runtime.session.c5al_auto_current_armed=false;
  // FIX21: a fresh START revokes the prior session's export provenance.
  // The first 0708 consumes wait_runtime, not completed export scope.
  thermia_ctx.runtime.session.write_hot_rejoin_export_complete=false;
  thermia_ctx.runtime.session.write_hot_rejoin_complete_ms=0;
  thermia_ctx.runtime.session.write_resume_armed=false;
  thermia_ctx.runtime.session.write_resume_started=false;
  thermia_ctx.runtime.session.write_resume_done=false;
  thermia_ctx.runtime.session.write_pre_resume_04a6_seen=0;
  thermia_ctx.runtime.session.write_resync_baseline=thermia_ctx.runtime.transport.thermia_parser_resync_count;
  thermia_ctx.runtime.session.write_drop_baseline=thermia_ctx.runtime.transport.thermia_rx_buffer_drop_count;
  thermia_ctx.runtime.transport.write_peer_fc17_count=0; thermia_ctx.runtime.transport.write_peer_fc16_ack_count=0;
  thermia_ctx.runtime.session.write_runtime_fc16_ack_count=0;
  // W2R33: this ACK counter was previously reset only on cold stage1.
  // A new manual stage40 epoch must not inherit earlier 085F ACKs.
  thermia_ctx.runtime.session.write_runtime_085f_acked=0;
  thermia_ctx.runtime.session.c5ax_info_request_ms=0;
  thermia_ctx.runtime.session.c5ax_info_acked_mask=0;
  thermia_ctx.runtime.session.c5ba_followup_count=0;
  thermia_ctx.runtime.session.c5bc_idle_repeat_count=0;
  thermia_ctx.runtime.session.write_runtime_0708_reply_count=0;
  thermia_ctx.runtime.transport.write_runtime_unknown_fc16_count=0;
  thermia_ctx.runtime.transport.write_runtime_unknown_fc03_count=0;
  thermia_ctx.runtime.transport.write_runtime_self_echo_ack_count=0;
  thermia_ctx.runtime.transactions.write_pending_valid=false; thermia_ctx.runtime.transactions.write_dirty_mask=0;
  (void)0; thermia_ctx.runtime.transactions.exp379_dirty_mask=0;
  (void)0; (void)0;
  thermia_ctx.thermia_write_active->publish_state(true);
  thermia_ctx.thermia_write_status->publish_state(
    thermia_ctx.runtime.session.write_stage==40
      ? "S92 ARMED / WAIT CONTROLLER COLD START / NO TX until proven guard"
      : "S92 ARMED / WAIT EXACT COLD BOOT CHALLENGE / guarded TX only");
  thermia_ctx.thermia_write_stage_text->publish_state(
    thermia_ctx.runtime.session.write_stage==40
      ? "stage 40 / live bus / waiting qualified controller cold restart"
      : "stage 1 / observed bus silence / awaiting fresh controller ADU");
  ESP_LOGE("thermia_write","\033[31m[S92-FIX] MANUAL_START stage=%u age=%u recoveryLatches=CLEARED NO_UNSOLICITED_TX DE_LOW\033[0m",unsigned(thermia_ctx.runtime.session.write_stage),unsigned(age));
}

// Service-dev085.6 PRIVATE source line 34063: button / 21 / on_press / 0 / if / condition
template <class Bindings>
inline bool svc6_hj_one_shot_on_press_0_if_condition(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  const uint32_t epoch=thermia_ctx.runtime.session.write_arm_ms;
  return epoch!=0u && thermia_ctx.runtime.session.write_active && thermia_ctx.runtime.session.write_stage==40u &&
    thermia_ctx.runtime.session.main01_m6_session_epoch==epoch && thermia_ctx.runtime.session.main01_native_accepted_epoch==epoch &&
    (thermia_ctx.runtime.session.main01_m6_session_state==4u || thermia_ctx.runtime.session.main01_m6_session_state==5u);
}

// Service-dev085.6 PRIVATE source line 34069: button / 21 / on_press / 0 / if / then / 0
template <class Bindings>
inline void svc6_hj_one_shot_on_press_0_if_then_0(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  // WU102: retain a proven owner, refresh only if CURRENT is stale.
  const uint32_t now=millis(),epoch=thermia_ctx.runtime.session.write_arm_ms;
  if(thermia_ctx.runtime.session.w2r36_abort_latched || thermia_ctx.runtime.session.svc6_hj_preflight || thermia_ctx.runtime.session.svc6_hj_monitoring ||
     thermia_ctx.runtime.transactions.w104_paged_active || thermia_ctx.runtime.refresh.c5dk_auto_current_pending_kind || thermia_ctx.runtime.refresh.main04b_retry_pending_kind ||
     ::thermia_clean::initializers::native_service_transaction_busy(thermia_ctx.runtime.service.svc13_state) ||
     !::thermia_clean::initializers::native_clock_terminal(thermia_ctx.runtime.clock.svcclk_state)) return;
  const bool fresh=thermia_ctx.runtime.refresh.m6s_epoch==epoch && thermia_ctx.runtime.refresh.m6s_generation!=0u &&
    thermia_ctx.runtime.refresh.m6s_oldest_ms!=0u && uint32_t(now-thermia_ctx.runtime.refresh.m6s_oldest_ms)<300000u &&
    !thermia_ctx.runtime.session.main01_native_sync_needed;
  if(fresh){
    ESP_LOGI("thermia_write","[DEV023] RECOVERY_NOT_NEEDED ownerCurrentFresh=1 NO_TX");return;
  }
  thermia_ctx.main01_m3_arm_current_refresh->press();
}

// Service-dev085.6 PRIVATE source line 34086: button / 21 / on_press / 0 / if / else / 0 / if / condition
template <class Bindings>
inline bool svc6_hj_one_shot_on_press_0_if_else_0_if_condition(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  return !thermia_ctx.runtime.session.write_active && !thermia_ctx.runtime.session.svc6_hj_used && !thermia_ctx.runtime.session.svc6_hj_preflight && !thermia_ctx.runtime.session.svc6_hj_monitoring && !thermia_ctx.runtime.session.w2r36_abort_latched;
}

// Service-dev085.6 PRIVATE source line 34090: button / 21 / on_press / 0 / if / else / 0 / if / else / 0
template <class Bindings>
inline void svc6_hj_one_shot_on_press_0_if_else_0_if_else_0(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  // Active qualification/cold recovery keeps its own epoch.
  // Do not consume the user retry while an AUTO is running.
  ESP_LOGW("thermia_write", "[SVC39] START_RECOVER_HELD active=%u used=%u preflight=%u abort=%u / NO TX",
    unsigned(thermia_ctx.runtime.session.write_active),unsigned(thermia_ctx.runtime.session.svc6_hj_used),unsigned(thermia_ctx.runtime.session.svc6_hj_preflight),unsigned(thermia_ctx.runtime.session.w2r36_abort_latched));
}

// Service-dev085.6 PRIVATE source line 34102: button / 22 / on_press / 0
template <class Bindings>
inline void w2r33_trial_start_button_on_press_0(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  const uint32_t now=millis();
  const uint32_t last=thermia_ctx.runtime.transport.thermia_last_valid_frame_ms;
  const bool fresh=last!=0u && (now-last)<=1500UL;
  const bool clean=thermia_ctx.runtime.transport.thermia_parser_resync_count==thermia_ctx.runtime.session.write_resync_baseline &&
    thermia_ctx.runtime.transport.thermia_rx_buffer_drop_count==thermia_ctx.runtime.session.write_drop_baseline &&
    thermia_ctx.runtime.transport.write_peer_fc17_count==0u && thermia_ctx.runtime.transport.write_peer_fc16_ack_count==0u &&
    thermia_ctx.runtime.transport.write_runtime_unknown_fc16_count==0u &&
    thermia_ctx.runtime.transport.write_runtime_unknown_fc03_count==0u &&
    thermia_ctx.runtime.transport.s92_v5_crc_shadow_disagreements==0u &&
    thermia_ctx.runtime.transport.s92_v5_ambiguous_count==0u &&
    thermia_ctx.runtime.session.c5bo_peer_native_reply_seen==0u;
  if (thermia_ctx.runtime.session.w2r36_abort_latched || thermia_ctx.runtime.session.w2r33_trial_used || !fresh || !clean ||
      thermia_ctx.runtime.transactions.write_write_state!=0 || thermia_ctx.runtime.transactions.write_pending_valid ||
      thermia_ctx.runtime.transactions.write_dirty_mask!=0 || 0u!=0 ||
      thermia_ctx.runtime.transactions.exp379_dirty_mask!=0 || false ||
      false || thermia_ctx.runtime.session.main01_native_accepted_epoch!=0u ||
      (thermia_ctx.runtime.session.write_active &&
       (thermia_ctx.runtime.session.write_stage!=40 || thermia_ctx.runtime.session.main01_m6_session_state!=2u)) ||
      (!thermia_ctx.runtime.session.write_active && thermia_ctx.runtime.session.write_stage!=99 && thermia_ctx.runtime.session.write_stage!=0)) {
    ESP_LOGE("thermia_write","[W2R33] USER_RECOVERY_DENIED / state, bus, or prior trial / NO_TX");
    return;
  }
  // If the former one-owner session stopped, begin exactly one NEW
  // existing S92 manual session, not a second writer or a fake owner.
  if (!thermia_ctx.runtime.session.write_active) thermia_ctx.s92_manual_dcm_start->press();
  const uint32_t trial_now=millis(); // AFTER S92 start stamps its epoch
  if (!thermia_ctx.runtime.session.write_active || thermia_ctx.runtime.session.write_stage!=40 ||
      thermia_ctx.runtime.session.main01_m6_session_state!=2u || thermia_ctx.runtime.session.write_arm_ms==0u ||
      trial_now<thermia_ctx.runtime.session.write_arm_ms ||
      (trial_now-thermia_ctx.runtime.session.write_arm_ms)>=45000UL) {
    ESP_LOGE("thermia_write","[W2R33] USER_RECOVERY_START_NOT_QUALIFIED / NO_TX");
    return;
  }
  thermia_ctx.runtime.session.w2r33_trial_used=true; // consumed even if controller never continues
  thermia_ctx.runtime.session.w2r33_trial_epoch=thermia_ctx.runtime.session.write_arm_ms;
  thermia_ctx.runtime.session.w2r33_trial_setup_base=thermia_ctx.runtime.session.c5bx_setup_fc16_seen;
  thermia_ctx.runtime.session.w2r33_trial_0884_sent=false;
  (void)0;
  // Same local ESP session start role as C5CF AUTO. NOT a
  // controller reboot epoch or proof of session acceptance.
  thermia_ctx.runtime.session.c5bo_auto_rejoin_attempted=true;
  thermia_ctx.runtime.session.c5cd_auto_entry_epoch=thermia_ctx.runtime.session.write_arm_ms;
  ESP_LOGE("thermia_write",
    "[W2R33] USER_RECOVERY_ARMED epoch=%u state=M6_2 / ONE_SHOT / <=55s / ONLY_REAL_085F_0884_0708 / NO_PARAM_WRITES",
    unsigned(thermia_ctx.runtime.session.write_arm_ms));
}

// Service-dev085.6 PRIVATE source line 34156: button / 23 / on_press / 0
template <class Bindings>
inline void s92_manual_04a6_resume_on_press_0(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  // R4: separate user-initiated experiment on an already manually armed
  // retained session. This button DOES NOT transmit. Only the existing
  // CRC-valid frame handler may send its preexisting 04A6 one-shot ACK.
  const uint32_t now=millis();
  const uint32_t last=thermia_ctx.runtime.transport.thermia_last_valid_frame_ms;
  const bool fresh=last && (now-last)<=1500UL;
  const bool clean=
    (thermia_ctx.runtime.transport.thermia_parser_resync_count-thermia_ctx.runtime.session.write_resync_baseline)==0 &&
    (thermia_ctx.runtime.transport.thermia_rx_buffer_drop_count-thermia_ctx.runtime.session.write_drop_baseline)==0 &&
    thermia_ctx.runtime.transport.write_runtime_unknown_fc16_count==0 &&
    thermia_ctx.runtime.transport.write_runtime_unknown_fc03_count==0 &&
    thermia_ctx.runtime.transport.write_peer_fc17_count==0 && thermia_ctx.runtime.transport.write_peer_fc16_ack_count==0;
  const bool allow=thermia_ctx.runtime.session.write_active && thermia_ctx.runtime.session.write_stage==40 &&
    thermia_ctx.runtime.session.s92_rejoin_approved && thermia_ctx.runtime.session.write_arm_ms!=0 &&
    thermia_ctx.runtime.session.main01_m6_session_epoch==thermia_ctx.runtime.session.write_arm_ms && fresh && clean &&
    thermia_ctx.runtime.session.write_runtime_fc16_ack_count>=1 &&
    thermia_ctx.runtime.session.write_runtime_0708_reply_count==0 &&
    thermia_ctx.runtime.session.write_pre_resume_04a6_seen>=2 &&
    !thermia_ctx.runtime.session.write_resume_started && !thermia_ctx.runtime.session.write_resume_done &&
    !thermia_ctx.runtime.session.write_resume_armed && !thermia_ctx.runtime.session.write_tx_used &&
    !thermia_ctx.runtime.session.write_recovery_in_progress &&
    !thermia_ctx.runtime.session.write_hot_rejoin_in_progress &&
    !thermia_ctx.runtime.session.write_hot_rejoin_wait_runtime &&
    thermia_ctx.runtime.transactions.write_write_state==0 && !thermia_ctx.runtime.transactions.write_pending_valid &&
    thermia_ctx.runtime.transactions.write_dirty_mask==0;
  if (!allow) {
    ESP_LOGE("thermia_write","\033[38;5;130m[S92-R4] 04A6_RESUME_DENIED fresh=%u clean=%u stage=%u fc16ACK=%u 0708=%u seen=%u TX=0 DE=LOW\033[0m",
      unsigned(fresh),unsigned(clean),unsigned(thermia_ctx.runtime.session.write_stage),
      unsigned(thermia_ctx.runtime.session.write_runtime_fc16_ack_count),
      unsigned(thermia_ctx.runtime.session.write_runtime_0708_reply_count),
      unsigned(thermia_ctx.runtime.session.write_pre_resume_04a6_seen));
    return;
  }
  thermia_ctx.runtime.session.write_resume_start_ms=now;
  thermia_ctx.runtime.session.write_resume_armed=true;
  ESP_LOGE("thermia_write","\033[31m[S92-R4] MANUAL_04A6_RESUME_ARMED oneShot=1 ttl=12s wait=CRC_VALID_04A6 NO_TX_YET DE=LOW\033[0m");
}

// Service-dev085.6 PRIVATE source line 34199: button / 24 / on_press / 0
template <class Bindings>
inline void s92_manual_dcm_abort_on_press_0(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  const auto native_transition = [&](unsigned event, uint32_t arg=0u, bool selector_desired=false) {
    ::thermia_clean::initializers::native_transaction_transition(event, arg, selector_desired,
      thermia_ctx.runtime.transactions.native_transaction_state, thermia_ctx.runtime.transactions.exp430_phase_ms, thermia_ctx.runtime.transactions.exp430_cache_ms,
      thermia_ctx.runtime.transactions.exp430_confirmed_count, thermia_ctx.runtime.transactions.exp430_abort_count, thermia_ctx.runtime.transactions.oemw_result,
      thermia_ctx.runtime.transactions.oemw_alert_pending, thermia_ctx.runtime.transactions.oemw_read_pending);
  };
  // W2R36: ABORT is the highest-priority one-boot automatic lockout.
  // No automatic rearming, including on later passive FC16 requests.
  thermia_ctx.runtime.session.w2r36_abort_latched=true;
  thermia_ctx.runtime.refresh.svc39_expired_auto_epoch=0u;
  if(thermia_ctx.runtime.calendar.svc22_delete_pending){
    thermia_ctx.cal32_status->publish_state("COMPLETE / INCONCLUSIVE / ABORT; inspect controller; no retry");
    if(thermia_ctx.runtime.calendar.cal26_sends){thermia_ctx.runtime.calendar.cal26_reload_since=millis();thermia_ctx.runtime.calendar.cal26_reload_epoch=thermia_ctx.runtime.session.write_arm_ms;thermia_ctx.runtime.calendar.cal32_read_once=false;}
  }
  thermia_ctx.runtime.calendar.svc22_delete_pending=false;thermia_ctx.runtime.calendar.svc25_delete_phase=0u;thermia_ctx.runtime.calendar.cal26_status_latched=true;thermia_ctx.runtime.calendar.cal32_loaded=false;thermia_ctx.runtime.calendar.cal32_need_hydrate=true;
  thermia_ctx.runtime.session.svc16_auto_cold_armed=false;
  (void)0;
  thermia_ctx.svc16_auto_cold_status->publish_state("ABORTED / automatic cold recovery disabled until next ESP boot; NO TX");
  thermia_ctx.runtime.session.fix19_fc23_arm_ms=0u; thermia_ctx.runtime.session.fix19_fc23_epoch=0u; thermia_ctx.runtime.session.fix19_fc23_consumed=true; thermia_ctx.runtime.session.cold_profile_geometry=0u;
  thermia_ctx.runtime.alarms_and_optional.w2r97_alarm_read_arm_ms=0u;
  thermia_ctx.runtime.alarms_and_optional.w2r97_alarm_read_state=5u; // W2R97 read trial also ABORTed synchronously
  for (auto &d:thermia_ctx.runtime.transactions.w2r78_queue_descriptor)d=0u;
  for (auto &k:thermia_ctx.runtime.transactions.w2r78_queue_kind)k=0u;
  thermia_ctx.runtime.transactions.w2r78_queue_epoch=0u; // Synchronous ABORT rejects all deferred requests.
  thermia_ctx.runtime.session.w2r36_auto_candidate_epoch=0u;
  thermia_ctx.runtime.session.w2r36_auto_attempt_epoch=0u;
  thermia_ctx.runtime.session.w2r36_confirmed_epoch=0u;
  thermia_ctx.runtime.session.w2r36_rearm_once=false;
  // W2R33: ABORT cancels all future recovery TX permission this boot.
  thermia_ctx.runtime.session.w2r33_trial_epoch=0u;
  thermia_ctx.runtime.session.w2r33_trial_0884_sent=false;
  (void)0;
  // C5BN: ABORT is an explicit automatic-recovery lockout for this ESP
  // boot. Re-arm requires a user-selected future firmware/ESP reboot.
  thermia_ctx.runtime.transactions.w2r25_heating_session_active=false;
  thermia_ctx.runtime.transactions.w2r77_auto_requested=false;
  thermia_ctx.runtime.transactions.w2r77_auto_lease=false;
  thermia_ctx.runtime.transactions.w2r77_auto_revoke_pending=false;
  // W2R63HW: immediate native ABORT revokes experimental write lease.
  thermia_ctx.runtime.transactions.w2r63_hw_trial_arm_ms=0u;
  thermia_ctx.runtime.transactions.w2r63_hw_trial_arm_epoch=0u;
  thermia_ctx.runtime.transactions.w2r63_hw_trial_commit_ms=0u;
  thermia_ctx.runtime.transactions.w2r65_trial_arm_ms=0u; thermia_ctx.runtime.transactions.w2r65_trial_arm_epoch=0u;
  thermia_ctx.runtime.transactions.w2r65_trial_commit_ms=0u; thermia_ctx.runtime.transactions.w2r65_trial_commit_epoch=0u; thermia_ctx.runtime.transactions.w2r65_trial_commit_descriptor=0u;
  thermia_ctx.runtime.telemetry.w2r65_topup_observation=0u; thermia_ctx.runtime.transactions.w2r65_topup_tx_ms=0u; thermia_ctx.runtime.transactions.w2r65_topup_tx_epoch=0u;
  thermia_ctx.runtime.transactions.w2r63_hw_trial_commit_epoch=0u;
  thermia_ctx.runtime.transactions.w2r63_hw_trial_commit_descriptor=0u;
  // W2R85: ABORT revokes any unsent extended experiment and batch.
  (void)0;
  (void)0;
  (void)0;
  (void)0;
  thermia_ctx.runtime.transactions.w2r85_ext_batch=false;
  // W2R56: manual ABORT revokes all queued future distinct fields.
  thermia_ctx.runtime.calendar.w2r56_batch_active=false;
  thermia_ctx.runtime.calendar.w2r56_batch_wait_receipt=false;
  thermia_ctx.runtime.calendar.w2r56_batch_verify_requested=false;
  // W2R54: manual ABORT immediately consumes scoped calendar lease.
  thermia_ctx.runtime.calendar.w2r54_cal_trial_arm_ms=0u;
  thermia_ctx.runtime.calendar.w2r54_cal_trial_epoch=0u;
  thermia_ctx.runtime.calendar.w2r54_cal_trial_once=false;
  thermia_ctx.runtime.session.c5ai_rearm_used=true;
  thermia_ctx.runtime.session.c5bo_auto_rejoin_attempted=true;
  thermia_ctx.runtime.session.c5v_07e4_arm_ms=0; thermia_ctx.runtime.session.c5v_07e4_repeat=0;
  thermia_ctx.runtime.session.c5v_07e4_handoff_epoch=0;
  (void)0; thermia_ctx.runtime.session.c5al_arm_epoch=0;
  thermia_ctx.runtime.session.c5al_entry_ack_ms=0; thermia_ctx.runtime.session.c5al_followup_0870_ms=0;
  thermia_ctx.runtime.session.c5al_handoff_epoch=0; thermia_ctx.runtime.session.c5al_used=true;
  thermia_ctx.waveshare_rs485_direction->turn_off();
  // W1R1: synchronous user ABORT revokes unsent desired TX and
  // disowns any outstanding semantic confirmation from this trial.
  thermia_ctx.runtime.transactions.w1_curve_armed=false;
  thermia_ctx.runtime.transactions.w1_curve_selector_sent=false;
  thermia_ctx.runtime.transactions.w1_curve_session_epoch=0u;
  thermia_ctx.runtime.transactions.w1_curve_arm_ms=0u;
  thermia_ctx.runtime.transactions.w2_curve_desired_pending=false;
  (void)0;
  thermia_ctx.runtime.session.write_active=false; thermia_ctx.runtime.session.write_stage=99;
  thermia_ctx.runtime.session.c5_oem_internal_acceptance=0u;
  thermia_ctx.runtime.session.c5_oem_accepted_fc16_start=0u;
  thermia_ctx.runtime.session.c5ag_origin=0u;
  thermia_ctx.runtime.session.c5ag_controller_init_start=0u;
  thermia_ctx.runtime.session.main01_native_accepted_epoch=0;
  thermia_ctx.runtime.session.c5az_0546_ack_epoch=0u;
  thermia_ctx.runtime.session.c5az_0546_setup_count=0u;
  thermia_ctx.runtime.session.main01_native_sync_needed=false;
  // FIX45: synchronous user-ABORT read-only/current fence. The queued
  // M6 event2 remains the sole authoritative state transition.
  if (thermia_ctx.runtime.transactions.write_write_state==8 && thermia_ctx.runtime.refresh.main01_m6_refresh_active &&
      thermia_ctx.runtime.refresh.main01_m6_refresh_epoch==thermia_ctx.runtime.session.write_arm_ms &&
      thermia_ctx.runtime.session.write_arm_ms!=0 && !thermia_ctx.runtime.transactions.write_pending_valid &&
      thermia_ctx.runtime.transactions.write_dirty_mask==0) {
    thermia_ctx.runtime.transactions.write_write_state=0;
    thermia_ctx.runtime.refresh.write_refresh_request_ms=0;
    thermia_ctx.runtime.refresh.write_delayed_refresh_pending=false;
  }
  thermia_ctx.runtime.session.main01_m6_session_epoch=0;
  thermia_ctx.runtime.refresh.main01_m3_refresh_armed_ms=0;
  thermia_ctx.runtime.refresh.main01_m3_refresh_session_epoch=0;
  ::thermia_clean::initializers::native_current_refresh_reset(false, thermia_ctx.runtime.refresh.main01_m6_refresh_active, thermia_ctx.runtime.refresh.main01_m6_refresh_epoch, thermia_ctx.runtime.refresh.main01_m6_refresh_ack_mask, thermia_ctx.runtime.refresh.main01_m6_refresh_base_generation, thermia_ctx.runtime.refresh.main01_m6_refresh_attempts, thermia_ctx.runtime.refresh.main01_m6_refresh_last_tx_ms);
  // MAIN04-C: do not wait for queued event2 to clear unsent requests.
  ::thermia_clean::initializers::native_app_event(thermia_ctx.runtime.refresh,::thermia_clean::read_transaction::AppEvent::ResetReceiptPhase,0u,0u,0u);
  ::thermia_clean::initializers::native_read_intents_revoke(thermia_ctx.runtime.refresh.c5dk_auto_current_pending_kind, thermia_ctx.runtime.refresh.c5dk_auto_current_pending_epoch, thermia_ctx.runtime.refresh.c5dk_auto_current_pending_generation, thermia_ctx.runtime.refresh.main04b_retry_pending_kind, thermia_ctx.runtime.refresh.main04b_retry_pending_epoch, thermia_ctx.runtime.refresh.main04b_retry_pending_generation, thermia_ctx.runtime.refresh.main04b_auto_inflight_kind, thermia_ctx.runtime.refresh.main04b_retry_consumed, thermia_ctx.runtime.calendar.c5ds_cal_auto_waiting, thermia_ctx.runtime.calendar.c5ds_cal_auto_arm_ms);
  ::thermia_clean::initializers::native_app_event(thermia_ctx.runtime.refresh,::thermia_clean::read_transaction::AppEvent::ResetScope,0u,0u,0u);
  if(thermia_ctx.runtime.transactions.w104_paged_active) thermia_ctx.w104_paged_resync_status->publish_state("ABORTED / native session reset / NO RETRY");
  thermia_ctx.runtime.transactions.w104_paged_active=false; thermia_ctx.runtime.transactions.w104_paged_batch_mask=0u; thermia_ctx.runtime.transactions.w104_paged_batch_started_ms=0u;
  ::thermia_clean::initializers::native_app_event(thermia_ctx.runtime.refresh,::thermia_clean::read_transaction::AppEvent::ResetPolls,0u,0u,0u);
  thermia_ctx.runtime.session.main01_cm930_shadow_epoch=0;
  thermia_ctx.runtime.session.main01_cm930_shadow_state=0;
  thermia_ctx.runtime.session.main01_cm930_shadow_version=0;
  thermia_ctx.runtime.session.main01_cm930_shadow_received=0;
  thermia_ctx.runtime.cache.native_current_page_rx_ms.fill(0u); thermia_ctx.runtime.cache.native_current_page_epoch.fill(0u);
  // FIX48: stage and accepted read-only snapshot share revocation.
  ::thermia_clean::initializers::native_current_receipt_revoke(thermia_ctx.runtime.refresh.m6s_stage_mask,thermia_ctx.runtime.refresh.m6s_stage_epoch,thermia_ctx.runtime.refresh.m6s_epoch,thermia_ctx.runtime.refresh.m6s_oldest_ms);
  thermia_ctx.main01_m6_transition->execute(2);
  thermia_ctx.runtime.session.main01_m7_0662_arm_ms=0; thermia_ctx.runtime.session.main01_m7_0662_arm_epoch=0;
  thermia_ctx.runtime.session.main01_m7_0662_retry_count=0; thermia_ctx.runtime.session.main01_m7_0662_tail_active=false;
  thermia_ctx.runtime.session.main01_m7_0662_used=false;
  thermia_ctx.runtime.session.write_config_synced=false;
  thermia_ctx.runtime.cache.write_page_cache_valid=false;
  thermia_ctx.runtime.cache.write_page_cache_ms=0;
  thermia_ctx.runtime.cache.native_rx_page_valid[0]=false;
  thermia_ctx.runtime.cache.native_rx_page_ms[0]=0;

  thermia_ctx.runtime.session.s92_recovery_runtime_epoch=0;
  thermia_ctx.runtime.session.s92_rejoin_approved=false;
  thermia_ctx.runtime.session.s92_rejoin_candidate=false;
  thermia_ctx.runtime.session.s92_rejoin_rejected=true;
  thermia_ctx.runtime.session.write_recovery_attempted=false;
  thermia_ctx.runtime.session.write_recovery_in_progress=false;
  thermia_ctx.runtime.session.write_hot_rejoin_in_progress=false;
  thermia_ctx.runtime.session.write_hot_rejoin_wait_runtime=false;
  thermia_ctx.runtime.session.write_resume_armed=false;
  thermia_ctx.runtime.session.write_resume_started=false;
  thermia_ctx.runtime.transactions.write_pending_valid=false; thermia_ctx.runtime.transactions.write_dirty_mask=0;
  (void)0; thermia_ctx.runtime.transactions.exp379_dirty_mask=0;
  (void)0; (void)0;
  thermia_ctx.runtime.calendar.exp452_state=13; native_transition(22u /* SEMANTIC_ABORT */);
  thermia_ctx.thermia_write_active->publish_state(false);
  thermia_ctx.thermia_write_status->publish_state("S92 ABORTED / RX ONLY / DE LOW");
  ESP_LOGE("thermia_write",
    "\033[38;5;130m[FIX18] ABORT_SUMMARY age=%ums FC16ACK=%u FC03POLLS=%u blocked0708=%u FC03SERVED=%u physicalTXthisSession=%u physicalTXtotal=%u DE=LOW RX_ONLY\033[0m",
    unsigned(thermia_ctx.runtime.session.write_arm_ms?millis()-thermia_ctx.runtime.session.write_arm_ms:0),
    unsigned(thermia_ctx.runtime.session.write_runtime_fc16_ack_count),
    unsigned(thermia_ctx.runtime.transport.s92_r3_fc03_seen),
    unsigned(thermia_ctx.runtime.session.main01_m6_0708_no_owner_count),
    unsigned(thermia_ctx.runtime.session.write_runtime_0708_reply_count),
    unsigned(thermia_ctx.runtime.session.main01_m6_physical_tx_total-thermia_ctx.runtime.session.main01_m6_physical_tx_at_start),
    unsigned(thermia_ctx.runtime.session.main01_m6_physical_tx_total));
  ESP_LOGE("thermia_write","\033[31m[S92] MANUAL_ABORT DE_LOW RX_ONLY\033[0m");
}

} // namespace thermia_clean

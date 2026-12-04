#pragma once
#include "read_transaction.h"
#include "session_policy.h"
#include <esphome/core/log.h>
namespace thermia_clean::native_engine {
// Shared legacy-native watchdog. No new admission, request or TX path.
// All references point to original profile state. STOP runs synchronously before event6.
template<class T0,class T1,class T2,class T3,class T4,class T5,class T6,class T7,class T8,class T9,class T10,class T11,class T12,class T13,class T14,class T15,class T16,class T17,class T18,class T19,class T20,class T21,class T22,class T23,class T24,class T25,class T26,class T27,class T28,class T29,class T30,class T31,class T32,class T33,class T34,class T35,class T36,class T37,class T38,class T39,class T40,class T41,class T42,class T43,class T44,class T45,class T46,class T47,class T48,class T49,class T50,class T51,class T52,class T53,class T54,class T55>
struct revoke_legacyState {
  T0& c5_oem_accepted_fc16_start;
  T1& c5_oem_internal_acceptance;
  T2& c5dk_auto_current_pending_epoch;
  T3& c5dk_auto_current_pending_generation;
  T4& c5dk_auto_current_pending_kind;
  T5& c5ds_cal_auto_arm_ms;
  T6& c5ds_cal_auto_waiting;
  T7& m6s_epoch;
  T8& m6s_oldest_ms;
  T9& m6s_stage_epoch;
  T10& m6s_stage_mask;
  T11& main01_cm930_shadow_epoch;
  T12& main01_cm930_shadow_received;
  T13& main01_cm930_shadow_state;
  T14& main01_cm930_shadow_version;
  T15& main01_m3_refresh_armed_ms;
  T16& main01_m3_refresh_session_epoch;
  T17& main01_m6_refresh_ack_mask;
  T18& main01_m6_refresh_active;
  T19& main01_m6_refresh_attempts;
  T20& main01_m6_refresh_base_generation;
  T21& main01_m6_refresh_epoch;
  T22& main01_m6_refresh_last_tx_ms;
  T23& main01_m6_session_epoch;
  T24& main01_native_accepted_epoch;
  T25& main01_native_sync_needed;
  T26& main04b_auto_inflight_kind;
  T27& main04b_retry_consumed;
  T28& main04b_retry_pending_epoch;
  T29& main04b_retry_pending_generation;
  T30& main04b_retry_pending_kind;
  T31& native_current_page_epoch;
  T32& native_current_page_rx_ms;
  T33& s92_recovery_runtime_epoch;
  T34& s92_rejoin_approved;
  T35& w104_paged_active;
  T36& w104_paged_batch_mask;
  T37& w104_paged_batch_started_ms;
  T38& write_active;
  T39& write_arm_ms;
  T40& write_config_synced;
  T41& write_delayed_refresh_pending;
  T42& write_dirty_mask;
  T43& write_hot_rejoin_complete_ms;
  T44& write_hot_rejoin_export_complete;
  T45& write_hot_rejoin_in_progress;
  T46& write_hot_rejoin_wait_runtime;
  T47& write_page_cache_ms;
  T48& write_page_cache_valid;
  T49& write_pending_valid;
  T50& write_refresh_request_ms;
  T51& write_resume_armed;
  T52& write_resume_done;
  T53& write_resume_started;
  T54& write_stage;
  T55& write_write_state;
};
template<class T0,class T1,class T2,class T3,class T4,class T5,class T6,class T7,class T8,class T9,class T10,class T11,class T12,class T13,class T14,class T15,class T16,class T17,class T18,class T19,class T20,class T21,class T22,class T23,class T24,class T25,class T26,class T27,class T28,class T29,class T30,class T31,class T32,class T33,class T34,class T35,class T36,class T37,class T38,class T39,class T40,class T41,class T42,class T43,class T44,class T45,class T46,class T47,class T48,class T49,class T50,class T51,class T52,class T53,class T54,class T55>
revoke_legacyState(T0&,T1&,T2&,T3&,T4&,T5&,T6&,T7&,T8&,T9&,T10&,T11&,T12&,T13&,T14&,T15&,T16&,T17&,T18&,T19&,T20&,T21&,T22&,T23&,T24&,T25&,T26&,T27&,T28&,T29&,T30&,T31&,T32&,T33&,T34&,T35&,T36&,T37&,T38&,T39&,T40&,T41&,T42&,T43&,T44&,T45&,T46&,T47&,T48&,T49&,T50&,T51&,T52&,T53&,T54&,T55&)->revoke_legacyState<T0,T1,T2,T3,T4,T5,T6,T7,T8,T9,T10,T11,T12,T13,T14,T15,T16,T17,T18,T19,T20,T21,T22,T23,T24,T25,T26,T27,T28,T29,T30,T31,T32,T33,T34,T35,T36,T37,T38,T39,T40,T41,T42,T43,T44,T45,T46,T47,T48,T49,T50,T51,T52,T53,T54,T55>;
template<class T0,class T1,class T2,class T3,class T4,class T5,class T6>
struct revoke_legacyActions {
  T0 app_event;
  T1 main01_m6_transition_execute;
  T2 reset_current;
  T3 revoke_current;
  T4 revoke_intents;
  T5 w104_paged_resync_status_publish_state;
  T6 waveshare_rs485_direction_turn_off;
};
template<class T0,class T1,class T2,class T3,class T4,class T5,class T6>
revoke_legacyActions(T0,T1,T2,T3,T4,T5,T6)->revoke_legacyActions<T0,T1,T2,T3,T4,T5,T6>;
template<class S,class A>
inline void revoke_legacy(S s,A a) {

    a.waveshare_rs485_direction_turn_off();
    // FIX45: remove an outstanding MANUAL native CURRENT read before
    // queuing STOP. Do not touch any unrelated legacy/setting state.
    // This is a cancellation only, never a new read or physical TX.
    if (s.write_write_state==8 && s.main01_m6_refresh_active &&
        s.main01_m6_refresh_epoch==s.write_arm_ms &&
        s.write_arm_ms!=0 && !s.write_pending_valid &&
        s.write_dirty_mask==0) {
      s.write_write_state=0;
      s.write_refresh_request_ms=0;
      s.write_delayed_refresh_pending=false;
    }
    s.write_active=false;
    s.write_stage=99;
    s.c5_oem_internal_acceptance=0u;
    s.c5_oem_accepted_fc16_start=0u;
    s.main01_native_accepted_epoch=0;
    s.main01_m6_session_epoch=0;
    s.s92_recovery_runtime_epoch=0;
    s.s92_rejoin_approved=false;
    s.write_resume_armed=false;
    s.write_resume_started=false;
    s.write_resume_done=false;
    s.write_hot_rejoin_in_progress=false;
    s.write_hot_rejoin_wait_runtime=false;
    s.write_hot_rejoin_export_complete=false;
    s.write_hot_rejoin_complete_ms=0;
    s.write_config_synced=false;
    s.write_page_cache_valid=false;
    s.write_page_cache_ms=0;
    s.native_current_page_rx_ms.fill(0u); s.native_current_page_epoch.fill(0u);
    // FIX48: stage and accepted read-only snapshot share revocation.
    a.revoke_current(s.m6s_stage_mask,s.m6s_stage_epoch,s.m6s_epoch,s.m6s_oldest_ms);
    s.main01_cm930_shadow_epoch=0;
    s.main01_cm930_shadow_version=0;
    s.main01_cm930_shadow_state=0;
    s.main01_cm930_shadow_received=0;
    a.app_event(read_transaction::AppEvent::InvalidateGeneration);
    // FIX45: revoke per-page and active-read proof in this same
    // watchdog tick, not after an asynchronously queued event6.
    a.app_event(read_transaction::AppEvent::ClearPageStamps);
    a.app_event(read_transaction::AppEvent::ClearSentTimestamp);
    a.app_event(read_transaction::AppEvent::ResetPolls);
    a.app_event(read_transaction::AppEvent::StopTx);
    a.app_event(read_transaction::AppEvent::RevokeSyncEpoch);
    if(s.w104_paged_active) a.w104_paged_resync_status_publish_state("ABORTED / native session reset / NO RETRY");
    s.w104_paged_active=false; s.w104_paged_batch_mask=0u; s.w104_paged_batch_started_ms=0u;
    a.reset_current(false, s.main01_m6_refresh_active, s.main01_m6_refresh_epoch, s.main01_m6_refresh_ack_mask, s.main01_m6_refresh_base_generation, s.main01_m6_refresh_attempts, s.main01_m6_refresh_last_tx_ms);
    // MAIN04-C: synchronous STOP fence BEFORE queued M6 event6.
    a.app_event(read_transaction::AppEvent::ResetReceiptPhase);
    a.revoke_intents(s.c5dk_auto_current_pending_kind, s.c5dk_auto_current_pending_epoch, s.c5dk_auto_current_pending_generation, s.main04b_retry_pending_kind, s.main04b_retry_pending_epoch, s.main04b_retry_pending_generation, s.main04b_auto_inflight_kind, s.main04b_retry_consumed, s.c5ds_cal_auto_waiting, s.c5ds_cal_auto_arm_ms);
    s.main01_m3_refresh_armed_ms=0;
    s.main01_m3_refresh_session_epoch=0;
    s.main01_native_sync_needed=false;
    a.main01_m6_transition_execute(6);

}
template<class T0,class T1,class T2,class T3,class T4,class T5,class T6,class T7,class T8,class T9,class T10,class T11,class T12,class T13,class T14,class T15,class T16,class T17,class T18,class T19,class T20,class T21,class T22,class T23,class T24,class T25,class T26,class T27,class T28,class T29,class T30,class T31,class T32,class T33,class T34,class T35,class T36,class T37,class T38,class T39,class T40,class T41,class T42,class T43,class T44,class T45,class T46,class T47,class T48,class T49,class T50,class T51,class T52,class T53,class T54,class T55,class T56,class T57,class T58,class T59,class T60,class T61,class T62,class T63,class T64,class T65,class T66,class T67,class T68,class T69>
struct legacy_deadlinesState {
  T0& c5ai_rearm_used;
  T1& m6s_stage_epoch;
  T2& m6s_stage_mask;
  T3& main01_cm930_shadow_epoch;
  T4& main01_cm930_shadow_state;
  T5& main01_cm930_shadow_version;
  T6& main01_m6_refresh_ack_mask;
  T7& main01_m6_refresh_active;
  T8& main01_m6_refresh_attempts;
  T9& main01_m6_refresh_base_generation;
  T10& main01_m6_session_epoch;
  T11& main01_m6_session_state;
  T12& main01_native_accepted_epoch;
  T13& main01_refresh_last_result;
  T14& main04b_auto_inflight_kind;
  T15& main04b_retry_consumed;
  T16& main04b_retry_pending_epoch;
  T17& main04b_retry_pending_generation;
  T18& main04b_retry_pending_kind;
  T19& native_startup_ack_ms;
  T20& thermia_parser_resync_count;
  T21& thermia_rx_buffer_drop_count;
  T22& write_03e8_seen;
  T23& write_03fc_seen;
  T24& write_0410_seen;
  T25& write_active;
  T26& write_arm_ms;
  T27& write_boot_ms;
  T28& write_challenge_count;
  T29& write_delayed_refresh_pending;
  T30& write_desired_ms;
  T31& write_dirty_mask;
  T32& write_dirty_queue_ms;
  T33& write_drop_baseline;
  T34& write_fc16_seen;
  T35& write_hot_rejoin_in_progress;
  T36& write_hot_rejoin_sent;
  T37& write_page_cache_ms;
  T38& write_page_cache_valid;
  T39& write_peer_fc16_ack_count;
  T40& write_peer_fc17_count;
  T41& write_pending_valid;
  T42& write_post_tx_challenge_count;
  T43& write_queue_not_before_ms;
  T44& write_recovery_in_progress;
  T45& write_refresh_confirmed_count;
  T46& write_refresh_request_count;
  T47& write_refresh_request_ms;
  T48& write_resync_baseline;
  T49& write_runtime_04a6_acked;
  T50& write_runtime_0708_reply_count;
  T51& write_runtime_085f_acked;
  T52& write_runtime_enter_ms;
  T53& write_runtime_fc16_ack_count;
  T54& write_runtime_unknown_fc03_count;
  T55& write_runtime_unknown_fc16_count;
  T56& write_same_03e8_after_ack;
  T57& write_same_03fc_after_ack;
  T58& write_selector_ms;
  T59& write_semantic_response_count;
  T60& write_silence_seen;
  T61& write_soak_15m_passed;
  T62& write_stage;
  T63& write_target_value;
  T64& write_tx_ms;
  T65& write_tx_used;
  T66& write_write_arm_ms;
  T67& write_write_register;
  T68& write_write_state;
  T69& write_write_word_index;
};
template<class T0,class T1,class T2,class T3,class T4,class T5,class T6,class T7,class T8,class T9,class T10,class T11,class T12,class T13,class T14,class T15,class T16,class T17,class T18,class T19,class T20,class T21,class T22,class T23,class T24,class T25,class T26,class T27,class T28,class T29,class T30,class T31,class T32,class T33,class T34,class T35,class T36,class T37,class T38,class T39,class T40,class T41,class T42,class T43,class T44,class T45,class T46,class T47,class T48,class T49,class T50,class T51,class T52,class T53,class T54,class T55,class T56,class T57,class T58,class T59,class T60,class T61,class T62,class T63,class T64,class T65,class T66,class T67,class T68,class T69>
legacy_deadlinesState(T0&,T1&,T2&,T3&,T4&,T5&,T6&,T7&,T8&,T9&,T10&,T11&,T12&,T13&,T14&,T15&,T16&,T17&,T18&,T19&,T20&,T21&,T22&,T23&,T24&,T25&,T26&,T27&,T28&,T29&,T30&,T31&,T32&,T33&,T34&,T35&,T36&,T37&,T38&,T39&,T40&,T41&,T42&,T43&,T44&,T45&,T46&,T47&,T48&,T49&,T50&,T51&,T52&,T53&,T54&,T55&,T56&,T57&,T58&,T59&,T60&,T61&,T62&,T63&,T64&,T65&,T66&,T67&,T68&,T69&)->legacy_deadlinesState<T0,T1,T2,T3,T4,T5,T6,T7,T8,T9,T10,T11,T12,T13,T14,T15,T16,T17,T18,T19,T20,T21,T22,T23,T24,T25,T26,T27,T28,T29,T30,T31,T32,T33,T34,T35,T36,T37,T38,T39,T40,T41,T42,T43,T44,T45,T46,T47,T48,T49,T50,T51,T52,T53,T54,T55,T56,T57,T58,T59,T60,T61,T62,T63,T64,T65,T66,T67,T68,T69>;
template<class T0,class T1,class T2,class T3,class T4,class T5,class T6>
struct legacy_deadlinesActions {
  T0 c5dh_periodic_current_enabled_state;
  T1 thermia_write_active_publish_state;
  T2 thermia_write_last_event_publish_state;
  T3 thermia_write_runtime_active_sensor_publish_state;
  T4 thermia_write_stage_text_publish_state;
  T5 thermia_write_status_publish_state;
  T6 waveshare_rs485_direction_turn_off;
};
template<class T0,class T1,class T2,class T3,class T4,class T5,class T6>
legacy_deadlinesActions(T0,T1,T2,T3,T4,T5,T6)->legacy_deadlinesActions<T0,T1,T2,T3,T4,T5,T6>;
template<class S,class A,class Stop>
inline void legacy_deadlines(S s,A a, uint32_t now, uint32_t last, Stop&& m6_revoke_stop) {
  if (s.write_stage==1) {
    // This newly authorized recovery is bounded if bus never returns;
    // prior manual and already C5Y-verified stage1 logic is untouched.
    if (s.c5ai_rearm_used && s.write_recovery_in_progress &&
        s.write_arm_ms && (now-s.write_arm_ms)>=120000UL) {
      m6_revoke_stop();
      a.thermia_write_active_publish_state(false);
      a.thermia_write_runtime_active_sensor_publish_state(false);
      a.thermia_write_status_publish_state("COMPLETE / INCONCLUSIVE / C5BN cold return not observed; RX ONLY");
      a.thermia_write_stage_text_publish_state("stage 99 / C5BN cold return timeout / DE LOW");
      a.thermia_write_last_event_publish_state("C5BN 120s cold wait ended; no repeat until an actually qualified recovery or next ESP boot");
      ESP_LOGE("thermia_write","\033[38;5;130m[C5BN] COLD_RETURN_NOT_OBSERVED 120s NO_TX RX_ONLY DE_LOW\033[0m");
      return;
    }
    if (last && (now-last)>=5000UL && !s.write_silence_seen) {
      s.write_silence_seen=true;
      a.thermia_write_status_publish_state("REBOOT SILENCE DETECTED / wait bus return");
      a.thermia_write_last_event_publish_state(">=5 s bus silence detected");
      ESP_LOGE("thermia_write","\033[31m[WRITE] ===== REBOOT_SILENCE_DETECTED age=%ums TX=0 DE=LOW =====\033[0m",unsigned(now-last));
    }
    if ((now-s.write_arm_ms)>=120000UL && !s.write_silence_seen) {
      m6_revoke_stop();  a.thermia_write_active_publish_state(false);
      a.thermia_write_status_publish_state("COMPLETE / INCONCLUSIVE / no controller reboot detected");
      a.thermia_write_stage_text_publish_state("stage 36 / DE LOW"); a.thermia_write_last_event_publish_state("no >=5 s silence within 120 s");
      ESP_LOGE("thermia_write","\033[31m[WRITE] ===== NO_REBOOT_TIMEOUT challenges=%u txUsed=%u DE=LOW =====\033[0m",unsigned(s.write_challenge_count),unsigned(s.write_tx_used));
      return;
    }
  }
  if (s.write_stage>=2) {
    const uint32_t rd=s.thermia_parser_resync_count-s.write_resync_baseline;
    const uint32_t dd=s.thermia_rx_buffer_drop_count-s.write_drop_baseline;
    if (rd || dd) {
      m6_revoke_stop();  a.thermia_write_active_publish_state(false);
      a.thermia_write_status_publish_state("ABORTED / parser-RX integrity delta"); a.thermia_write_stage_text_publish_state("stage 36 / DE LOW");
      a.thermia_write_last_event_publish_state("integrity delta after boot return");
      ESP_LOGE("thermia_write","\033[31m[WRITE] ===== ABORT integrity resync=%u drops=%u challenges=%u txUsed=%u DE=LOW =====\033[0m",unsigned(rd),unsigned(dd),unsigned(s.write_challenge_count),unsigned(s.write_tx_used));
      return;
    }
  }
  if (s.write_stage==2 && s.write_boot_ms && (now-s.write_boot_ms)>=300000UL) {
    m6_revoke_stop();  a.thermia_write_active_publish_state(false);
    a.thermia_write_status_publish_state("COMPLETE / INCONCLUSIVE / no exact challenge in 300 s");
    a.thermia_write_stage_text_publish_state("stage 36 / DE LOW"); a.thermia_write_last_event_publish_state("first challenge not observed");
    ESP_LOGE("thermia_write","\033[31m[WRITE] ===== PRETX_TIMEOUT_300S challenges=%u txUsed=%u fc16=%u DE=LOW =====\033[0m",unsigned(s.write_challenge_count),unsigned(s.write_tx_used),unsigned(s.write_fc16_seen));
    return;
  }
  if (s.write_stage==3 && s.write_tx_ms && (now-s.write_tx_ms)>=10000UL) {
    m6_revoke_stop();  a.thermia_write_active_publish_state(false);
    if (s.write_hot_rejoin_in_progress || s.write_hot_rejoin_sent) {
      s.write_hot_rejoin_in_progress=false;
      a.thermia_write_status_publish_state("COMPLETE / NEGATIVE / broad bitmap sent but no 03E8-count14 within 10 s");
      a.thermia_write_stage_text_publish_state("stage 99 / hot-rejoin negative / DE LOW");
      a.thermia_write_last_event_publish_state("HOT_REJOIN_NEGATIVE: broad W2/W3 advertisement produced no first requested page");
      ESP_LOGE("thermia_write","\033[31m[WRITE] ===== HOT_REJOIN_TIMEOUT_10S_NEGATIVE broadTX=1 challenges=%u fc16=%u 03E8=%u noR1=%u DE=LOW =====\033[0m",
        unsigned(s.write_challenge_count),unsigned(s.write_fc16_seen),unsigned(s.write_03e8_seen),unsigned(!s.write_tx_used));
    } else {
      a.thermia_write_status_publish_state("COMPLETE / NEGATIVE / R1 sent but no 03E8-count14 within 10 s");
      a.thermia_write_stage_text_publish_state("stage 99 / DE LOW");
      a.thermia_write_last_event_publish_state("post-R1 03E8 gate did not open");
      ESP_LOGE("thermia_write","\033[31m[WRITE] ===== POST_R1_TIMEOUT_10S_NEGATIVE challenges=%u postTX=%u fc16=%u 03E8=%u DE=LOW =====\033[0m",
        unsigned(s.write_challenge_count),unsigned(s.write_post_tx_challenge_count),unsigned(s.write_fc16_seen),unsigned(s.write_03e8_seen));
    }
    return;
  }
  if (s.write_stage==4 && s.native_startup_ack_ms[0] && (now-s.native_startup_ack_ms[0])>=15000UL) {
    m6_revoke_stop();  a.thermia_write_active_publish_state(false);
    a.thermia_write_status_publish_state("COMPLETE / NEGATIVE / no different post-03E8-ACK stage within 15 s");
    a.thermia_write_stage_text_publish_state("stage 36 / DE LOW"); a.thermia_write_last_event_publish_state("no next stage after one 03E8 ACK");
    ESP_LOGE("thermia_write","\033[31m[WRITE] ===== POST_03E8_ACK_TIMEOUT_15S_NEGATIVE same03E8=%u 03FC=%u DE=LOW =====\033[0m",unsigned(s.write_same_03e8_after_ack),unsigned(s.write_03fc_seen));
    return;
  }
  if (s.write_stage==5 && s.native_startup_ack_ms[1] && (now-s.native_startup_ack_ms[1])>=15000UL) {
    m6_revoke_stop();  a.thermia_write_active_publish_state(false);
    a.thermia_write_status_publish_state("COMPLETE / NEGATIVE / no different post-03FC-ACK stage within 15 s");
    a.thermia_write_stage_text_publish_state("stage 36 / DE LOW"); a.thermia_write_last_event_publish_state("no next stage after one 03FC ACK");
    ESP_LOGE("thermia_write","\033[31m[WRITE] ===== POST_03FC_ACK_TIMEOUT_15S_NEGATIVE same03FC=%u 0410=%u DE=LOW =====\033[0m",
      unsigned(s.write_same_03fc_after_ack),unsigned(s.write_0410_seen));
    return;
  }
  if (s.write_stage==6 && s.native_startup_ack_ms[2] && (now-s.native_startup_ack_ms[2])>=15000UL) {
    m6_revoke_stop();  a.thermia_write_active_publish_state(false);
    a.thermia_write_status_publish_state("COMPLETE / NEGATIVE / no 042E after 0410 ACK within 15 s"); a.thermia_write_stage_text_publish_state("stage 36 / DE LOW"); return;
  }
  if (s.write_stage==7 && s.native_startup_ack_ms[3] && (now-s.native_startup_ack_ms[3])>=15000UL) {
    m6_revoke_stop();  a.thermia_write_active_publish_state(false);
    a.thermia_write_status_publish_state("COMPLETE / NEGATIVE / no 0442 after 042E ACK within 15 s"); a.thermia_write_stage_text_publish_state("stage 36 / DE LOW"); return;
  }
  if (s.write_stage==8 && s.native_startup_ack_ms[4] && (now-s.native_startup_ack_ms[4])>=15000UL) {
    m6_revoke_stop();  a.thermia_write_active_publish_state(false);
    a.thermia_write_status_publish_state("COMPLETE / NEGATIVE / no 0456 after 0442 ACK within 15 s"); a.thermia_write_stage_text_publish_state("stage 36 / DE LOW"); return;
  }
  if (s.write_stage==9 && s.native_startup_ack_ms[5] && (now-s.native_startup_ack_ms[5])>=15000UL) {
    m6_revoke_stop();  a.thermia_write_active_publish_state(false);
    a.thermia_write_status_publish_state("COMPLETE / NEGATIVE / no 046A after 0456 ACK within 15 s"); a.thermia_write_stage_text_publish_state("stage 36 / DE LOW"); return;
  }
  if (s.write_stage==10 && s.native_startup_ack_ms[6] && (now-s.native_startup_ack_ms[6])>=15000UL) {
    m6_revoke_stop();  a.thermia_write_active_publish_state(false);
    a.thermia_write_status_publish_state("COMPLETE / NEGATIVE / no 047E after 046A ACK within 15 s"); a.thermia_write_stage_text_publish_state("stage 36 / DE LOW"); return;
  }
  if (s.write_stage==11 && s.native_startup_ack_ms[7] && (now-s.native_startup_ack_ms[7])>=15000UL) {
    m6_revoke_stop();  a.thermia_write_active_publish_state(false);
    a.thermia_write_status_publish_state("COMPLETE / NEGATIVE / no 0492 after 047E ACK within 15 s"); a.thermia_write_stage_text_publish_state("stage 36 / DE LOW"); return;
  }
  if (s.write_stage==12 && s.native_startup_ack_ms[8] && (now-s.native_startup_ack_ms[8])>=15000UL) {
    m6_revoke_stop();  a.thermia_write_active_publish_state(false);
    a.thermia_write_status_publish_state("COMPLETE / NEGATIVE / no 04A6 after 0492 ACK within 15 s"); a.thermia_write_stage_text_publish_state("stage 36 / DE LOW"); return;
  }
  if (s.write_stage==13 && s.native_startup_ack_ms[9] && (now-s.native_startup_ack_ms[9])>=15000UL) {
    m6_revoke_stop();  a.thermia_write_active_publish_state(false);
    a.thermia_write_status_publish_state("COMPLETE / NEGATIVE / no 04BA after 04A6 ACK within 15 s"); a.thermia_write_stage_text_publish_state("stage 36 / DE LOW"); return;
  }
  if (s.write_stage==14 && s.native_startup_ack_ms[10] && (now-s.native_startup_ack_ms[10])>=15000UL) {
    m6_revoke_stop();  a.thermia_write_active_publish_state(false);
    a.thermia_write_status_publish_state("COMPLETE / NEGATIVE / no 04D8 after 04BA ACK within 15 s"); a.thermia_write_stage_text_publish_state("stage 36 / DE LOW"); return;
  }
  if (s.write_stage==15 && s.native_startup_ack_ms[11] && (now-s.native_startup_ack_ms[11])>=15000UL) {
    m6_revoke_stop();  a.thermia_write_active_publish_state(false);
    a.thermia_write_status_publish_state("COMPLETE / NEGATIVE / no 04F6 after 04D8 ACK within 15 s"); a.thermia_write_stage_text_publish_state("stage 36 / DE LOW"); return;
  }
  if (s.write_stage==16 && s.native_startup_ack_ms[12] && (now-s.native_startup_ack_ms[12])>=15000UL) {
    m6_revoke_stop();  a.thermia_write_active_publish_state(false);
    a.thermia_write_status_publish_state("COMPLETE / NEGATIVE / no 050A after 04F6 ACK within 15 s"); a.thermia_write_stage_text_publish_state("stage 36 / DE LOW"); return;
  }
  if (s.write_stage==17 && s.native_startup_ack_ms[13] && (now-s.native_startup_ack_ms[13])>=15000UL) {
    m6_revoke_stop();  a.thermia_write_active_publish_state(false);
    a.thermia_write_status_publish_state("COMPLETE / NEGATIVE / no 051E after 050A ACK within 15 s"); a.thermia_write_stage_text_publish_state("stage 36 / DE LOW"); return;
  }
  if (s.write_stage==18 && s.native_startup_ack_ms[14] && (now-s.native_startup_ack_ms[14])>=15000UL) {
    m6_revoke_stop();  a.thermia_write_active_publish_state(false);
    a.thermia_write_status_publish_state("COMPLETE / NEGATIVE / no 0532 after 051E ACK within 15 s"); a.thermia_write_stage_text_publish_state("stage 36 / DE LOW"); return;
  }
  if (s.write_stage==19 && s.native_startup_ack_ms[15] && (now-s.native_startup_ack_ms[15])>=15000UL) {
    m6_revoke_stop();  a.thermia_write_active_publish_state(false);
    a.thermia_write_status_publish_state("COMPLETE / NEGATIVE / no 0546 after 0532 ACK within 15 s"); a.thermia_write_stage_text_publish_state("stage 36 / DE LOW"); return;
  }
  if (s.write_stage==20 && s.native_startup_ack_ms[16] && (now-s.native_startup_ack_ms[16])>=15000UL) {
    m6_revoke_stop();  a.thermia_write_active_publish_state(false);
    a.thermia_write_status_publish_state("COMPLETE / NEGATIVE / no 055A after 0546 ACK within 15 s"); a.thermia_write_stage_text_publish_state("stage 36 / DE LOW"); return;
  }
  if (s.write_stage==21 && s.native_startup_ack_ms[17] && (now-s.native_startup_ack_ms[17])>=15000UL) {
    m6_revoke_stop();  a.thermia_write_active_publish_state(false);
    a.thermia_write_status_publish_state("COMPLETE / NEGATIVE / no 057B after 055A ACK within 15 s"); a.thermia_write_stage_text_publish_state("stage 36 / DE LOW"); return;
  }
  if (s.write_stage==22 && s.native_startup_ack_ms[18] && (now-s.native_startup_ack_ms[18])>=15000UL) {
    m6_revoke_stop();  a.thermia_write_active_publish_state(false);
    a.thermia_write_status_publish_state("COMPLETE / NEGATIVE / no 059C after 057B ACK within 15 s"); a.thermia_write_stage_text_publish_state("stage 36 / DE LOW"); return;
  }
  if (s.write_stage==23 && s.native_startup_ack_ms[19] && (now-s.native_startup_ack_ms[19])>=15000UL) {
    m6_revoke_stop();  a.thermia_write_active_publish_state(false);
    a.thermia_write_status_publish_state("COMPLETE / NEGATIVE / no 05BD after 059C ACK within 15 s"); a.thermia_write_stage_text_publish_state("stage 36 / DE LOW"); return;
  }
  if (s.write_stage==24 && s.native_startup_ack_ms[20] && (now-s.native_startup_ack_ms[20])>=15000UL) {
    m6_revoke_stop();  a.thermia_write_active_publish_state(false);
    a.thermia_write_status_publish_state("COMPLETE / NEGATIVE / no 05DE after 05BD ACK within 15 s"); a.thermia_write_stage_text_publish_state("stage 36 / DE LOW"); return;
  }
  if (s.write_stage==25 && s.native_startup_ack_ms[21] && (now-s.native_startup_ack_ms[21])>=15000UL) {
    m6_revoke_stop();  a.thermia_write_active_publish_state(false);
    a.thermia_write_status_publish_state("COMPLETE / NEGATIVE / no 05FF after 05DE ACK within 15 s"); a.thermia_write_stage_text_publish_state("stage 36 / DE LOW"); return;
  }
  if (s.write_stage==26 && s.native_startup_ack_ms[22] && (now-s.native_startup_ack_ms[22])>=15000UL) {
    m6_revoke_stop();  a.thermia_write_active_publish_state(false);
    a.thermia_write_status_publish_state("COMPLETE / NEGATIVE / no 0620 after 05FF ACK within 15 s"); a.thermia_write_stage_text_publish_state("stage 36 / DE LOW"); return;
  }
  if (s.write_stage==27 && s.native_startup_ack_ms[23] && (now-s.native_startup_ack_ms[23])>=15000UL) {
    m6_revoke_stop();  a.thermia_write_active_publish_state(false);
    a.thermia_write_status_publish_state("COMPLETE / NEGATIVE / no 0641 after 0620 ACK within 15 s"); a.thermia_write_stage_text_publish_state("stage 36 / DE LOW"); return;
  }
  if (s.write_stage==28 && s.native_startup_ack_ms[24] && (now-s.native_startup_ack_ms[24])>=15000UL) {
    m6_revoke_stop();  a.thermia_write_active_publish_state(false);
    a.thermia_write_status_publish_state("COMPLETE / NEGATIVE / no 0662 after 0641 ACK within 15 s"); a.thermia_write_stage_text_publish_state("stage 36 / DE LOW"); return;
  }
  if (s.write_stage==29 && s.native_startup_ack_ms[25] && (now-s.native_startup_ack_ms[25])>=15000UL) {
    m6_revoke_stop();  a.thermia_write_active_publish_state(false);
    a.thermia_write_status_publish_state("COMPLETE / NEGATIVE / no 0683 after 0662 ACK within 15 s"); a.thermia_write_stage_text_publish_state("stage 36 / DE LOW"); return;
  }
  if (s.write_stage==30 && s.native_startup_ack_ms[26] && (now-s.native_startup_ack_ms[26])>=15000UL) {
    m6_revoke_stop();  a.thermia_write_active_publish_state(false);
    a.thermia_write_status_publish_state("COMPLETE / NEGATIVE / no 06A4 after 0683 ACK within 15 s"); a.thermia_write_stage_text_publish_state("stage 36 / DE LOW"); return;
  }
  if (s.write_stage==31 && s.native_startup_ack_ms[27] && (now-s.native_startup_ack_ms[27])>=15000UL) {
    m6_revoke_stop();  a.thermia_write_active_publish_state(false);
    a.thermia_write_status_publish_state("COMPLETE / NEGATIVE / no 06C5 after 06A4 ACK within 15 s"); a.thermia_write_stage_text_publish_state("stage 36 / DE LOW"); return;
  }
  if (s.write_stage==32 && s.native_startup_ack_ms[28] && (now-s.native_startup_ack_ms[28])>=15000UL) {
    m6_revoke_stop();  a.thermia_write_active_publish_state(false);
    a.thermia_write_status_publish_state("COMPLETE / NEGATIVE / no 06EA after 06C5 ACK within 15 s"); a.thermia_write_stage_text_publish_state("stage 36 / DE LOW"); return;
  }
  if (s.write_stage==33 && s.native_startup_ack_ms[29] && (now-s.native_startup_ack_ms[29])>=15000UL) {
    m6_revoke_stop();  a.thermia_write_active_publish_state(false);
    a.thermia_write_status_publish_state("COMPLETE / NEGATIVE / no 06F1 after 06EA ACK within 15 s"); a.thermia_write_stage_text_publish_state("stage 36 / DE LOW"); return;
  }
  if (s.write_stage==34 && s.native_startup_ack_ms[30] && (now-s.native_startup_ack_ms[30])>=15000UL) {
    m6_revoke_stop();  a.thermia_write_active_publish_state(false);
    a.thermia_write_status_publish_state("COMPLETE / NEGATIVE / no 06F4 after 06F1 ACK within 15 s"); a.thermia_write_stage_text_publish_state("stage 36 / DE LOW"); return;
  }
  if (s.write_stage==40 && s.write_write_state==5 &&
      s.write_write_arm_ms && (now-s.write_write_arm_ms)>=30000UL) {
    // EXP387 controlled change: no TX has occurred yet. Do not discard the
    // immutable selected-word latch merely because persistent-runtime 0708
    // traffic is sparse. Park fail-closed in state 7 and wait for the next
    // genuine controller 0708; that request may only restart the EXISTING
    // fresh-current-page step (W3 bit0), never a desired-page/value TX.
    a.waveshare_rs485_direction_turn_off();
    s.write_write_state=7;
    s.write_delayed_refresh_pending=true;
    s.write_write_arm_ms=0;
    s.write_pending_valid=false; s.write_queue_not_before_ms=0;
    a.thermia_write_status_publish_state("RUNNING / PARKED / no 0708 in 30 s / wait genuine 0708 to re-arm fresh-page request");
    a.thermia_write_last_event_publish_state("EXP387_PARKED_BEFORE_TX: target retained; next genuine 0708 may request fresh 03E8; no setting TX yet");
    ESP_LOGE("thermia_write","\033[31m[WRITE] ===== EXP387_PARKED_BEFORE_TX reg=%04X word=%u target=%u wait0708>30s TX=0 delayedRefreshPending=1 runtimeService=CONTINUE DE=LOW =====\033[0m",
      unsigned(s.write_write_register),unsigned(s.write_write_word_index),unsigned(s.write_target_value));
  }
  if (s.write_stage==40 && s.write_write_state==6 &&
      s.write_refresh_request_ms && (now-s.write_refresh_request_ms)>=10000UL) {
    a.waveshare_rs485_direction_turn_off();
    s.write_write_state=7;
    s.write_delayed_refresh_pending=false;
    s.write_refresh_request_ms=0;
    s.write_pending_valid=false; s.write_queue_not_before_ms=0; s.write_dirty_mask=0; s.write_dirty_queue_ms=0;
    a.thermia_write_status_publish_state("COMPLETE / NEGATIVE / W3-bit0 refresh-only request produced no FC16 03E8 within 10 s / runtime-only");
    a.thermia_write_last_event_publish_state("refresh-only request not confirmed; semantic TX disabled; known-good runtime continues");
    ESP_LOGE("thermia_write","\033[31m[WRITE] ===== REFRESH_TIMEOUT_NEGATIVE phase=wait_FC16_03E8 refreshRequests=%u refreshConfirmed=%u semanticTX=DISABLED runtimeService=CONTINUE DE=LOW =====\033[0m",
      unsigned(s.write_refresh_request_count),unsigned(s.write_refresh_confirmed_count));
  }
  if (s.write_stage==40 && s.write_write_state==8 &&
      s.write_refresh_request_ms && (now-s.write_refresh_request_ms)>=10000UL) {
    a.waveshare_rs485_direction_turn_off();
    // The manual M6 CURRENT-only transaction has no setting-write side
    // effects. On timeout, return it to idle so a NEW user button press
    // can retry after cooldown; all other legacy failures remain parked.
    const bool m6_manual_timeout=s.main01_m6_refresh_active;
    s.write_write_state=m6_manual_timeout?0:7;
    s.write_delayed_refresh_pending=false;
    s.write_refresh_request_ms=0;
    s.write_dirty_mask=0; s.write_dirty_queue_ms=0;
    if (m6_manual_timeout) {
      const uint8_t observed=s.main01_m6_refresh_ack_mask;
      // MAIN04-B: a failed automatic CURRENT read gets at
      // most ONE scoped retry with no new frame/selector. No manual
      // retry, no retry for a broken session or after a physical retry.
      const bool m04b_owned=SessionPolicy::a_owner_epoch(
        s.write_active,s.write_stage,s.write_arm_ms,
        s.main01_m6_session_epoch,s.main01_native_accepted_epoch,
        s.main01_m6_session_state) &&
        SessionPolicy::a_clean_bus(
          s.thermia_rx_buffer_drop_count,s.write_drop_baseline,
          s.thermia_parser_resync_count,s.write_resync_baseline,
          s.write_peer_fc17_count,s.write_peer_fc16_ack_count,
          s.write_runtime_unknown_fc16_count,s.write_runtime_unknown_fc03_count) &&
        SessionPolicy::a_profile_242(
          s.main01_cm930_shadow_epoch,s.write_arm_ms,
          s.main01_cm930_shadow_version,s.main01_cm930_shadow_state);
      if (SessionPolicy::b_eligible_after_incomplete(
            s.main04b_auto_inflight_kind,s.main04b_retry_consumed,
            m04b_owned,s.main01_m6_refresh_attempts,
            a.c5dh_periodic_current_enabled_state())) {
        s.main04b_retry_pending_kind=s.main04b_auto_inflight_kind;
        s.main04b_retry_pending_epoch=s.write_arm_ms;
        s.main04b_retry_pending_generation=s.main01_m6_refresh_base_generation;
        s.main01_refresh_last_result="AUTO CURRENT INCOMPLETE / ONE RETRY PENDING 0708";
        ESP_LOGW("main01_m6","[MAIN04-B] AUTO_CURRENT_TIMEOUT_RETRY_ARMED mask=%02X/0F next0708=REQUIRED cooldown=45s maxOne=1 noDirectTX=1",
          unsigned(s.main01_m6_refresh_ack_mask));
      }
      s.main04b_auto_inflight_kind=0u;
      // MAIN03-C0: interval timeout must make the same atomic
      // rollback as the RX timeout. Real, ACKed per-page diagnostic
      // timestamps stay available; only failed group aggregation is
      // invalidated. Do not alter the qualified transport owner.
      s.m6s_stage_mask=0;
      s.m6s_stage_epoch=0;
      // MAIN03-C1C3: do not revoke a still-fresh previous
      // complete snapshot just because a new read timed out.
      s.main01_m6_refresh_active=false;
      s.main01_refresh_last_result=s.main04b_retry_pending_kind!=0u ?
      "TIMEOUT / AUTO CURRENT RETRY PENDING REAL 0708" :
      (s.main04b_retry_consumed ?
       "TIMEOUT / AUTO CURRENT RETRY EXHAUSTED" :
       "TIMEOUT / FOUR CURRENT PAGES INCOMPLETE");
      ESP_LOGE("main01_m6","\033[31m[MAIN03-C0] FOUR_PAGE_CURRENT_TIMEOUT ackMask=%02X/0F STAGING_REVOKED=1 LAST_GOOD_TTL_UNCHANGED=1 NO_AUTO_RETRY DE=LOW\033[0m",unsigned(observed));
    } else s.main01_refresh_last_result="TIMEOUT / NO CONTROLLER FC16 03E8";
    if (m6_manual_timeout) {
      a.thermia_write_status_publish_state("RUNTIME / Four-CURRENT read timeout / partial data may remain / NO AUTO RETRY");
      a.thermia_write_last_event_publish_state("M6_CURRENT_READ_TIMEOUT: same native session retained; manual refresh incomplete");
      ESP_LOGE("main01_m6","\033[38;5;130m[FIX42] CURRENT_READ_TIMEOUT ownerUnchanged=1 retry=MANUAL_ONLY DE=LOW\033[0m");
    } else {
      a.thermia_write_status_publish_state("COMPLETE / NEGATIVE / CURRENT refresh incomplete after 10 s / parameter writes disabled");
      a.thermia_write_last_event_publish_state("CONFIG_AUTOSYNC_TIMEOUT: no authoritative 03E8 page; semantic writes remain disabled");
      ESP_LOGE("thermia_write","\033[31m[WRITE] ===== CONFIG_AUTOSYNC_TIMEOUT refreshRequests=%u refreshConfirmed=%u semanticTX=DISABLED DE=LOW =====\033[0m",
        unsigned(s.write_refresh_request_count),unsigned(s.write_refresh_confirmed_count));
    }
  }
  if (s.write_stage==40 && s.write_write_state==1 &&
      s.write_write_arm_ms && (now-s.write_write_arm_ms)>=30000UL) {
    // EXP387: the semantic selector itself has NOT been sent. The cached
    // 03E8 page is no longer treated as fresh enough after this wait. Park
    // and make the next genuine 0708 restart at CURRENT-page refresh instead
    // of ever selecting a desired page from this aged cache.
    a.waveshare_rs485_direction_turn_off();
    s.write_write_state=7;
    s.write_delayed_refresh_pending=true;
    s.write_page_cache_valid=false;
    s.write_page_cache_ms=0;
    s.write_write_arm_ms=0;
    s.write_pending_valid=false; s.write_queue_not_before_ms=0;
    a.thermia_write_status_publish_state("RUNNING / PARKED / fresh page aged before next 0708 / reacquire fresh 03E8 first");
    a.thermia_write_last_event_publish_state("EXP387_PARKED_AFTER_REFRESH: no semantic selector TX; next genuine 0708 must reacquire fresh 03E8");
    ESP_LOGE("thermia_write","\033[31m[WRITE] ===== EXP387_PARKED_AFTER_REFRESH reg=%04X word=%u target=%u cacheInvalidated=1 semanticSelectorTX=0 delayedRefreshPending=1 DE=LOW =====\033[0m",
      unsigned(s.write_write_register),unsigned(s.write_write_word_index),unsigned(s.write_target_value));
  }
  if (s.write_stage==40 && s.write_write_state==2 &&
      s.write_selector_ms && (now-s.write_selector_ms)>=5000UL) {
    m6_revoke_stop(); 
    s.write_pending_valid=false; s.write_queue_not_before_ms=0; s.write_dirty_mask=0; s.write_dirty_queue_ms=0;
    a.thermia_write_active_publish_state(false);
    a.thermia_write_status_publish_state("COMPLETE / NEGATIVE / selector sent but no FC03 03E8 pull within 5 s");
    a.thermia_write_last_event_publish_state("selector did not produce expected desired-page pull");
    ESP_LOGE("thermia_write","\033[31m[WRITE] ===== SEMANTIC_TIMEOUT phase=wait_pull writeState=%u afterSelector=%ums DE=LOW =====\033[0m",
      unsigned(s.write_write_state),unsigned(now-s.write_selector_ms));
    return;
  }
  if (s.write_stage==40 && s.write_write_state==3 &&
      s.write_desired_ms && (now-s.write_desired_ms)>=5000UL) {
    m6_revoke_stop(); 
    s.write_pending_valid=false; s.write_queue_not_before_ms=0; s.write_dirty_mask=0; s.write_dirty_queue_ms=0;
    a.thermia_write_active_publish_state(false);
    a.thermia_write_status_publish_state("COMPLETE / NEGATIVE / desired page sent but no exact republish within 5 s");
    a.thermia_write_last_event_publish_state("no exact controller FC16 03E8 republish after semantic response");
    ESP_LOGE("thermia_write","\033[31m[WRITE] ===== SEMANTIC_TIMEOUT phase=wait_republish writeState=%u afterDesired=%ums semanticResponses=%u DE=LOW =====\033[0m",
      unsigned(s.write_write_state),unsigned(now-s.write_desired_ms),unsigned(s.write_semantic_response_count));
    return;
  }

  if (s.write_stage==40 && s.write_runtime_enter_ms &&
      !s.write_soak_15m_passed &&
      (now-s.write_runtime_enter_ms)>=900000UL) {
    s.write_soak_15m_passed=true;
  
    a.thermia_write_status_publish_state("SOAK 15 MIN PASS / persistent DCM service still active");
    a.thermia_write_last_event_publish_state("15-minute runtime milestone passed; emulator continues");
    ESP_LOGE("thermia_write","\033[31m[WRITE] ===== SOAK_15M_PASS runtimeFC16ACK=%u idle0708=%u rt085F=%u rt04A6=%u unknown16=%u unknown03=%u peer17=%u peer16ack=%u resync=%u drops=%u CONTINUE_RUNNING=1 DE=LOW =====\033[0m",
      unsigned(s.write_runtime_fc16_ack_count),unsigned(s.write_runtime_0708_reply_count),
      unsigned(s.write_runtime_085f_acked),unsigned(s.write_runtime_04a6_acked),
      unsigned(s.write_runtime_unknown_fc16_count),unsigned(s.write_runtime_unknown_fc03_count),
      unsigned(s.write_peer_fc17_count),unsigned(s.write_peer_fc16_ack_count),
      unsigned(s.thermia_parser_resync_count-s.write_resync_baseline),
      unsigned(s.thermia_rx_buffer_drop_count-s.write_drop_baseline));
  }
}
}

#pragma once
#include "native_build_policy.h"
#include "session_policy.h"
#include <esphome/core/log.h>
#include <esphome/core/hal.h>
#include <cstdint>
namespace thermia_clean::native_engine {
// Model selection is not authorization. Preserve each existing admission/owner check.
struct LifecycleCoordinator {
 static constexpr bool alternate_selected(bool modern, bool atec, unsigned route) {
   return (modern || route==1u) || (atec || route==2u);
 }
 static constexpr bool foreign_context(bool modern, bool atec, unsigned route, uint32_t saved, bool pending) {
   return modern || atec || route!=0u || saved!=0u || pending;
 }
 static constexpr bool legacy_selected(uint8_t profile,bool opt_in) {return profile==1u || (profile==0u && opt_in);}
 static constexpr bool legacy_admitted(bool selected,bool conflict,bool modern,bool atec,unsigned route,bool abort) {
   return selected && !conflict && !alternate_selected(modern,atec,route) && !abort;
 }
};
// Retained and page-mask routes retain distinct session state and qualification.
template<class T0,class T1,class T2,class T3,class T4,class T5,class T6,class T7,class T8,class T9,class T10,class T11,class T12,class T13,class T14,class T15,class T16,class T17,class T18,class T19,class T20,class T21,class T22,class T23,class T24,class T25,class T26,class T27>
struct hot_rejoinState {
  T0& c5an_oem_085f_first_ack_used;
  T1& c5bo_peer_native_reply_seen;
  T2& m6s_epoch;
  T3& m6s_generation;
  T4& m6s_oldest_ms;
  T5& main01_m6_session_state;
  T6& main01_native_accepted_epoch;
  T7& native_session_order_floor;
  T8& svc6_hj_epoch;
  T9& svc6_hj_monitoring;
  T10& svc6_hj_start_ms;
  T11& svc6f13_pre085f_07d0_count;
  T12& svc6f13_pre085f_07d0_epoch;
  T13& svc6f5_entry_epoch;
  T14& svc6f5_entry_role;
  T15& thermia_parser_resync_count;
  T16& thermia_rx_buffer_drop_count;
  T17& w2r33_trial_0884_sent;
  T18& write_active;
  T19& write_arm_ms;
  T20& write_drop_baseline;
  T21& write_resync_baseline;
  T22& write_runtime_0708_reply_count;
  T23& write_runtime_085f_acked;
  T24& write_runtime_fc16_ack_count;
  T25& write_runtime_last_ack_ms;
  T26& write_runtime_last_ack_start;
  T27& write_stage;
};
template<class T0,class T1,class T2,class T3,class T4,class T5,class T6,class T7,class T8,class T9,class T10,class T11,class T12,class T13,class T14,class T15,class T16,class T17,class T18,class T19,class T20,class T21,class T22,class T23,class T24,class T25,class T26,class T27>
hot_rejoinState(T0&,T1&,T2&,T3&,T4&,T5&,T6&,T7&,T8&,T9&,T10&,T11&,T12&,T13&,T14&,T15&,T16&,T17&,T18&,T19&,T20&,T21&,T22&,T23&,T24&,T25&,T26&,T27&)->hot_rejoinState<T0,T1,T2,T3,T4,T5,T6,T7,T8,T9,T10,T11,T12,T13,T14,T15,T16,T17,T18,T19,T20,T21,T22,T23,T24,T25,T26,T27>;
template<class T0,class T1,class T2>
struct hot_rejoinActions {
  T0 s92_manual_dcm_abort_press;
  T1 stamp_since_floor;
  T2 svc6_hj_status_publish_state;
};
template<class T0,class T1,class T2>
hot_rejoinActions(T0,T1,T2)->hot_rejoinActions<T0,T1,T2>;
template<class S,class A> inline void hot_rejoin(S s,A a) {
  if (!s.svc6_hj_monitoring) return;
  const uint32_t now=::esphome::millis();
  const uint32_t epoch=s.svc6_hj_epoch;
  const uint32_t started=s.svc6_hj_start_ms;
  if (!epoch || !started || s.write_arm_ms!=epoch ||
      !s.write_active || s.main01_m6_session_state==7u) {
    s.svc6_hj_monitoring=false;
    a.svc6_hj_status_publish_state(
      "COMPLETE / NEGATIVE / retained session ended or epoch revoked; RX ONLY");
    return;
  }
  // A genuine controller restart transitions to original guarded
  // cold stages. Never abort the cold-start engine as retained failure.
  if (s.write_stage>=1u && s.write_stage<40u) {
    s.svc6_hj_monitoring=false;
    a.svc6_hj_status_publish_state(
      "RUNNING / PARTIAL / real cold-start fallback active; original R1 guards apply");
    ESP_LOGW("thermia_write", "[SVC6] HOT_REJOIN_SUPERSEDED_BY_COLD_STAGE noRetainedTX=1");
    return;
  }
  // Positive is controller-origin CURRENT4/4 in the same qualified
  // owner epoch, not transport ACK, page receipts or FC03 alone.
  const bool current4=s.main01_m6_session_state==5u &&
    s.main01_native_accepted_epoch==epoch &&
    s.m6s_epoch==epoch && s.m6s_generation!=0u &&
    s.m6s_oldest_ms!=0u &&
    (now-s.m6s_oldest_ms)<300000UL &&
    s.write_runtime_fc16_ack_count>=1u &&
    s.write_runtime_0708_reply_count>=1u;
  if (current4) {
    s.svc6_hj_monitoring=false;
    a.svc6_hj_status_publish_state(
      "COMPLETE / POSITIVE / native owner M6=5 CURRENT4/4 same epoch; calendar can refresh");
    ESP_LOGE("thermia_write", "[SVC6] HOT_REJOIN_CURRENT4_CONFIRMED epoch=%u 0708=%u FC16ACK=%u",
      unsigned(epoch),unsigned(s.write_runtime_0708_reply_count),
      unsigned(s.write_runtime_fc16_ack_count));
    return;
  }
  const uint32_t age=now-started;
  // No W2R34 first controller-authored 0884 phase by 75s,
  // except FIX11's physically proven late 085F continuation up to 110s,
  // or no complete current qualification by 240s.
  // ABORT consumes the episode and leaves RX/DE LOW; NO retries.
  const bool svc6f11_late_085f_wait =
    s.svc6f5_entry_role==2u &&
    s.svc6f5_entry_epoch==epoch &&
    s.c5an_oem_085f_first_ack_used &&
    s.write_runtime_085f_acked>=1u &&
    s.write_runtime_085f_acked<=2u &&
    s.write_runtime_last_ack_start==0x085Fu &&
    a.stamp_since_floor(s.write_runtime_last_ack_ms,s.native_session_order_floor,::esphome::millis()) &&
    (s.write_runtime_fc16_ack_count==s.write_runtime_085f_acked ||
                   (s.svc6f13_pre085f_07d0_epoch==s.write_arm_ms &&
                    s.svc6f13_pre085f_07d0_count>=1u &&
                    s.svc6f13_pre085f_07d0_count<=8u &&
                    s.write_runtime_fc16_ack_count==s.write_runtime_085f_acked+
                    s.svc6f13_pre085f_07d0_count)) &&
    s.c5bo_peer_native_reply_seen==0u &&
    s.thermia_parser_resync_count==s.write_resync_baseline &&
    s.thermia_rx_buffer_drop_count==s.write_drop_baseline;
  const bool first_timeout=age>=75000UL &&
    !s.w2r33_trial_0884_sent &&
    !(svc6f11_late_085f_wait &&
      uint32_t(now-epoch)<110000UL);
  const bool final_timeout=age>=240000UL;
  if (first_timeout || final_timeout) {
    s.svc6_hj_monitoring=false;
    a.svc6_hj_status_publish_state(
      "COMPLETE / INCONCLUSIVE / no qualified S92 owner by bounded deadline; ABORT RX ONLY");
    ESP_LOGE("thermia_write",
      "[SVC6] HOT_REJOIN_BOUNDED_ABORT age=%u first0884=%u M6=%u ownerAccepted=%u / DE_LOW",
      unsigned(age),unsigned(s.w2r33_trial_0884_sent),
      unsigned(s.main01_m6_session_state),
      unsigned(s.main01_native_accepted_epoch==epoch));
    a.s92_manual_dcm_abort_press();
  }
}
template<class T0,class T1,class T2,class T3,class T4,class T5,class T6,class T7,class T8,class T9,class T10,class T11,class T12,class T13,class T14,class T15,class T16,class T17,class T18,class T19,class T20,class T21,class T22,class T23,class T24,class T25,class T26,class T27,class T28,class T29,class T30,class T31,class T32,class T33,class T34,class T35,class T36,class T37,class T38,class T39,class T40,class T41,class T42,class T43,class T44,class T45,class T46,class T47,class T48,class T49,class T50,class T51,class T52,class T53>
struct retained_admissionState {
  T0& c5ag_origin;
  T1& c5ai_rearm_used;
  T2& c5bo_auto_rejoin_attempted;
  T3& c5bo_peer_native_reply_seen;
  T4& c5bo_peer_reply_baseline;
  T5& c5bx_0708_poll_seen;
  T6& c5bx_runtime_fc16_seen;
  T7& c5bx_setup_fc16_seen;
  T8& c5cd_auto_entry_epoch;
  T9& c5cd_normal_fc16_baseline;
  T10& c5cd_normal_fc16_seen;
  T11& c5cl_setup_entry_baseline;
  T12& c5cl_setup_window_baseline;
  T13& c5cr_mixed_retained_epoch;
  T14& c5cv_export_auto_epoch;
  T15& c5cv_export_last_start;
  T16& c5cv_export_offer_count;
  T17& c5cv_export_repeat_count;
  T18& c5de_alarm_offer_count;
  T19& c5de_last_alarm_offer_ms;
  T20& exp379_dirty_mask;
  T21& main01_m6_refresh_active;
  T22& main01_native_accepted_epoch;
  T23& native_app_flags;
  T24& s92_rejoin_approved;
  T25& s92_rejoin_candidate;
  T26& s92_rejoin_drops_baseline;
  T27& s92_rejoin_fc16_baseline;
  T28& s92_rejoin_frames_baseline;
  T29& s92_rejoin_observed_start_ms;
  T30& s92_rejoin_other_baseline;
  T31& s92_rejoin_rejected;
  T32& s92_rejoin_resync_baseline;
  T33& s92_v5_ambiguous_count;
  T34& s92_v5_crc_shadow_disagreements;
  T35& s92_v5_known_fc16_shape_checked;
  T36& s92_v5_known_fc16_shape_other;
  T37& svc6f5_entry_epoch;
  T38& svc6f5_entry_role;
  T39& thermia_last_s02_ms;
  T40& thermia_last_valid_frame_ms;
  T41& thermia_parser_resync_count;
  T42& thermia_rx_buffer_drop_count;
  T43& thermia_valid_frame_count;
  T44& w2r36_abort_latched;
  T45& w2r36_auto_candidate_epoch;
  T46& w2r36_rearm_once;
  T47& write_active;
  T48& write_arm_ms;
  T49& write_delayed_refresh_pending;
  T50& write_dirty_mask;
  T51& write_pending_valid;
  T52& write_stage;
  T53& write_write_state;
};
template<class T0,class T1,class T2,class T3,class T4,class T5,class T6,class T7,class T8,class T9,class T10,class T11,class T12,class T13,class T14,class T15,class T16,class T17,class T18,class T19,class T20,class T21,class T22,class T23,class T24,class T25,class T26,class T27,class T28,class T29,class T30,class T31,class T32,class T33,class T34,class T35,class T36,class T37,class T38,class T39,class T40,class T41,class T42,class T43,class T44,class T45,class T46,class T47,class T48,class T49,class T50,class T51,class T52,class T53>
retained_admissionState(T0&,T1&,T2&,T3&,T4&,T5&,T6&,T7&,T8&,T9&,T10&,T11&,T12&,T13&,T14&,T15&,T16&,T17&,T18&,T19&,T20&,T21&,T22&,T23&,T24&,T25&,T26&,T27&,T28&,T29&,T30&,T31&,T32&,T33&,T34&,T35&,T36&,T37&,T38&,T39&,T40&,T41&,T42&,T43&,T44&,T45&,T46&,T47&,T48&,T49&,T50&,T51&,T52&,T53&)->retained_admissionState<T0,T1,T2,T3,T4,T5,T6,T7,T8,T9,T10,T11,T12,T13,T14,T15,T16,T17,T18,T19,T20,T21,T22,T23,T24,T25,T26,T27,T28,T29,T30,T31,T32,T33,T34,T35,T36,T37,T38,T39,T40,T41,T42,T43,T44,T45,T46,T47,T48,T49,T50,T51,T52,T53>;
template<class T0,class T1,class T2,class T3>
struct retained_admissionActions {
  T0 route_admitted;
  T1 s92_manual_dcm_start_press;
  T2 thermia_write_stage_text_publish_state;
  T3 thermia_write_status_publish_state;
};
template<class T0,class T1,class T2,class T3>
retained_admissionActions(T0,T1,T2,T3)->retained_admissionActions<T0,T1,T2,T3>;
template<class S,class A> inline void retained_admission(S s,A a) {
  // MAIN04-D standalone: same pure C++ predicates, local to this ESPHome lambda.
  const auto m04_inline_main04c_retained_entry_eligible = [](bool controller_offer, bool passive_lifecycle_ready, bool passive_integrity_ready) -> bool {
    return controller_offer && passive_lifecycle_ready && passive_integrity_ready;
  };

  const uint32_t now = ::esphome::millis();
  if (s.write_active || s.s92_rejoin_approved) return;
  if (now < 5000UL) return;
  const uint32_t last=s.thermia_last_valid_frame_ms;
  const bool fresh=last && (now-last)<2000UL;
  const bool changed_integrity =
    s.thermia_rx_buffer_drop_count!=s.s92_rejoin_drops_baseline ||
    s.thermia_parser_resync_count!=s.s92_rejoin_resync_baseline;
  const bool competing_reply =
    s.c5bo_peer_native_reply_seen!=s.c5bo_peer_reply_baseline;
  // C5CC: one window-reset branch for invalid geometry, stale RX,
  // parser/CRC drift, competing replies and the 30s window rollover.
  // Previously both the revoke and reset branches wrote candidate and
  // rejected flags; every revocation already entered the reset branch.
  // This remains PASSIVE evidence, never a TX/session grant.
  const bool other_in_window=
    s.s92_v5_known_fc16_shape_other!=s.s92_rejoin_other_baseline;
  const bool window_broken=
    !fresh || changed_integrity || other_in_window || competing_reply;
  const uint32_t began=s.s92_rejoin_observed_start_ms;
  if (!began || window_broken || (now-began)>=30000UL) {
    s.s92_rejoin_observed_start_ms=now;
    s.s92_rejoin_frames_baseline=s.thermia_valid_frame_count;
    s.s92_rejoin_fc16_baseline=s.s92_v5_known_fc16_shape_checked;
    s.c5cd_normal_fc16_baseline=s.c5cd_normal_fc16_seen;
    s.c5cl_setup_window_baseline=s.c5bx_setup_fc16_seen;
    // Preserve the chronological export ledger across windows, but
    // repeat authorization must be NEW in this existing RX window;
    // a page seen in an earlier controller phase cannot vote again.
    s.c5cv_export_repeat_count=0;
    s.c5de_alarm_offer_count=0;
    s.c5de_last_alarm_offer_ms=0;
    s.s92_rejoin_other_baseline=s.s92_v5_known_fc16_shape_other;
    s.s92_rejoin_resync_baseline=s.thermia_parser_resync_count;
    s.s92_rejoin_drops_baseline=s.thermia_rx_buffer_drop_count;
    s.c5bo_peer_reply_baseline=s.c5bo_peer_native_reply_seen;
    s.s92_rejoin_candidate=false;
    s.s92_rejoin_rejected=window_broken;
    return;
  }
  // C5BZ: the passive 15/3 candidate is a LATCH, not a one-shot
  // return. Runtime phase may qualify LATER when a genuine 0708 arrives.
  if (!s.s92_rejoin_candidate &&
      s.thermia_valid_frame_count-s.s92_rejoin_frames_baseline>=15 &&
      s.s92_v5_known_fc16_shape_checked-s.s92_rejoin_fc16_baseline>=3 &&
      s.s92_v5_known_fc16_shape_other==s.s92_rejoin_other_baseline &&
      now-began>=3000UL) {
    s.s92_rejoin_candidate=true;
    s.s92_rejoin_rejected=false;
    ESP_LOGI("s92_rejoin","FIX38 PASSIVE_NATIVE_FC16_CONFIRMED / OWNER_UNKNOWN / NO_TX / NOT_AUTHORIZED");
  }
  if (s.s92_rejoin_candidate) {
    // C5BX: one guarded auto-entry ONLY after verified runtime phase while XTR already
    // offers legitimate 0x0F FC16 requests. This does NOT claim owner,
    // freshness or permission to transmit unsolicited frames.
    // The EXISTING physical responder still checks each real request.
    const bool no_peer_reply =
      s.c5bo_peer_native_reply_seen==0u;
    const bool tx_idle = s.write_write_state==0 &&
      !s.write_pending_valid && !s.write_dirty_mask &&
      !s.write_delayed_refresh_pending &&
      0u==0 && s.exp379_dirty_mask==0 &&
      !false && !false &&
      !s.main01_m6_refresh_active && !s.native_app_flags[0];
    // Two evidenced native-entry paths, neither a semantic owner grant:
    // (1) Genuine retained runtime FC16+0708 as before.
    // (2) The existing C5AZ normal XTR sync pages 042E/15 or 0442/13.
    //     A controller may offer these before its first 0708; waiting
    //     for a 0708 first deadlocked the responder. Only the existing
    //     controller-requested, CRC/shape-guarded C5AA first ACK may TX.
    // No generalized ACK of unknown FC16, no setup/export page grant.
    const bool retained_runtime_phase =
      s.c5bx_0708_poll_seen>=1u &&
      s.c5bx_runtime_fc16_seen>=3u;
    // C5CS: C5AZ normal pages qualify on their OWN exact controller
    // request geometry, even when setup/export FC16 is interleaved.
    // The existing passive 15/3, integrity, no-peer, idle-TX and
    // one-epoch fences still apply. Setup pages never confer TX rights.
    const bool normal_entry_phase =
      s.c5cd_normal_fc16_seen-s.c5cd_normal_fc16_baseline>=3u;
    // C5CV: separate one-pass OEM CONFIG_EXPORT from existing
    // retained-runtime and normal-page routes; source-verified reply
    // geometry, controller repetition and live 0x02 heartbeat only.
    // Production policy preserves the existing enabled build route.
    // The existing runtime admission and transport guards remain mandatory.
    const bool export_entry_phase =
      ::thermia_clean::native_build_policy::retained_export_transport &&
      s.c5cv_export_repeat_count>=3u &&
      s.c5cv_export_last_start>=0x042Eu &&
      s.c5cv_export_last_start!=0x085Fu &&
      s.thermia_last_s02_ms!=0 &&
      (now-s.thermia_last_s02_ms)<=5000UL &&
      s.c5bo_peer_native_reply_seen==0u;
    // OEM FC16 handles the alarm transport separately from acceptance.
    // This arms the already implemented one-shot C5AN 085F ACK path;
    // the physical handler still checks the real payload and all
    // original UART/DE, freshness, collision and ABORT guards.
    const bool alarm_transport_entry_phase =
      ::thermia_clean::native_build_policy::retained_export_transport &&
      s.c5de_alarm_offer_count>=3u &&
      s.c5de_last_alarm_offer_ms!=0u &&
      (now-s.c5de_last_alarm_offer_ms)<=5000UL &&
      s.thermia_last_s02_ms!=0u &&
      (now-s.thermia_last_s02_ms)<=5000UL;
    if (!retained_runtime_phase &&
        s.c5bx_setup_fc16_seen>s.c5cl_setup_window_baseline &&
        !s.c5bo_auto_rejoin_attempted) {
      ESP_LOGW("thermia_write","[C5BX] CONFIG_EXPORT_OBSERVED / HOT_REJOIN_NOT_AUTHORIZED / RX_ONLY / COLD_RESTART_ENGINE_INDEPENDENT");
    }
    // C5CC: name the pre-existing auto-entry fences. The following
    // state transition still delegates exclusively to S92 START.
    const bool passive_lifecycle_ready =
      a.route_admitted() && !s.c5bo_auto_rejoin_attempted && !s.c5ai_rearm_used &&
      (s.write_stage==0 || s.write_stage==99) &&
      (s.c5ag_origin==0u ||
       (s.w2r36_rearm_once && s.c5ag_origin==1u)) &&
      !s.w2r36_abort_latched &&
      s.main01_native_accepted_epoch==0;
    const bool passive_integrity_ready =
      no_peer_reply && tx_idle &&
      s.s92_v5_crc_shadow_disagreements==0 &&
      s.s92_v5_ambiguous_count==0;
    if (m04_inline_main04c_retained_entry_eligible(
          (retained_runtime_phase || normal_entry_phase ||
           export_entry_phase || alarm_transport_entry_phase),
          passive_lifecycle_ready,passive_integrity_ready)) {
      // One mixed-phase token shared by retained and normal native
      // entry; only after the existing single S92 session arms.
      const bool c5cr_mixed_retained =
        s.c5bx_setup_fc16_seen!=s.c5cl_setup_window_baseline &&
        (retained_runtime_phase || normal_entry_phase || export_entry_phase);
      s.c5cl_setup_entry_baseline=s.c5bx_setup_fc16_seen;
      s.c5bo_auto_rejoin_attempted=true; // no retry loop after timeout/ABORT
      a.s92_manual_dcm_start_press(); // reuses sole native M6 engine
      if (s.write_active && s.write_stage==40 &&
          s.s92_rejoin_approved) {
        s.c5cd_auto_entry_epoch=s.write_arm_ms; // exact current epoch
        // FIX5: freeze evidence already OBSERVED before S92 START.
        // Retained requires actual passive runtime FC16 AND 0708;
        // alarm-first uses repeated real controller 085F offers.
        // Neither role grants ownership, INFO or a packet by itself.
        s.svc6f5_entry_epoch=s.write_arm_ms;
        s.svc6f5_entry_role=retained_runtime_phase?1u:
          (alarm_transport_entry_phase && !normal_entry_phase &&
           !export_entry_phase)?2u:
          normal_entry_phase?3u:export_entry_phase?4u:0u;
        ESP_LOGW("thermia_write",
          "[SVC6F5] ENTRY_CLASSIFIED role=%u epoch=%u passiveRuntime=%u passive0708=%u alarmOffers=%u OWNER_UNPROVEN NO_TX",
          unsigned(s.svc6f5_entry_role),unsigned(s.svc6f5_entry_epoch),
          unsigned(s.c5bx_runtime_fc16_seen),unsigned(s.c5bx_0708_poll_seen),
          unsigned(s.c5de_alarm_offer_count));
        // W2R36: only the genuinely controller-evidenced alarm-first
        // entry can nominate the SAME S92 session for automatic
        // continuation. The nomination alone enables NO physical TX.
        // A rearm token, if any, is consumed on this one entry.
        s.w2r36_rearm_once=false;
        if (alarm_transport_entry_phase && !retained_runtime_phase &&
            !normal_entry_phase && !export_entry_phase) {
          s.w2r36_auto_candidate_epoch=s.write_arm_ms;
          ESP_LOGW("thermia_write","[W2R36] AUTO_NATIVE_CANDIDATE epoch=%u owner=UNPROVEN / NO_TX_YET",unsigned(s.write_arm_ms));
        }
        if (alarm_transport_entry_phase && !retained_runtime_phase &&
            !normal_entry_phase && !export_entry_phase)
          ESP_LOGE("thermia_write", "[C5DE] OEM_ALARM_TRANSPORT_ARMED offers=%u epoch=%u ONE_SHOT_085F_ONLY OWNER_UNPROVEN",
                   unsigned(s.c5de_alarm_offer_count),unsigned(s.write_arm_ms));
        if (export_entry_phase && !retained_runtime_phase) {
          s.c5cv_export_auto_epoch=s.write_arm_ms;
          ESP_LOGE("thermia_write", "[C5DD] EXPORT_REJOIN_EXPERIMENT_ARMED epoch=%u offered=%u repeated=%u last=%04X oneEpoch=1 bounded55s=1",unsigned(s.write_arm_ms),unsigned(s.c5cv_export_offer_count),unsigned(s.c5cv_export_repeat_count),unsigned(s.c5cv_export_last_start));
        }
        // C5CR: controller setup pages do not veto a later independently
        // evidenced 0708 + native runtime phase. This token is scoped
        // to this single AUTO rejoin epoch only, never manual/cold.
        s.c5cr_mixed_retained_epoch=c5cr_mixed_retained ? s.write_arm_ms : 0u;
        if (c5cr_mixed_retained) ESP_LOGE("thermia_write",
          "[C5CS] MIXED_NATIVE_ENTRY runtime0708=%u normalFC16=%u setupObserved=%u NO_SETUP_ACK_DE_LOW",
          unsigned(retained_runtime_phase),
          unsigned(s.c5cd_normal_fc16_seen-s.c5cd_normal_fc16_baseline),
          unsigned(s.c5bx_setup_fc16_seen-s.c5cl_setup_window_baseline));
        a.thermia_write_status_publish_state(
          export_entry_phase && !retained_runtime_phase && !normal_entry_phase
            ? "C5DE / BOUNDED OEM CONFIG EXPORT RESPONSE / OWNER UNPROVEN"
            : alarm_transport_entry_phase && !retained_runtime_phase && !normal_entry_phase
            ? "C5DE / OEM 085F ONE SHOT WAIT / OWNER UNPROVEN"
            : normal_entry_phase && !retained_runtime_phase
            ? "C5CD / CONTROLLER NORMAL FC16 ENTRY / WAIT EXACT RESPONSE"
            : "C5CD / RUNTIME-QUALIFIED OTA REJOIN / WAIT REAL REQUEST");
        a.thermia_write_stage_text_publish_state(
          "stage 40 / auto native responder armed / NO UNSOLICITED TX");
        ESP_LOGE("thermia_write",
          "[C5CF] AUTO_NATIVE_ENTRY_ARMED route=%s normalFC16=%u FC03_0708=%u runtimeFC16=%u setupFC16=%u DE_LOW",
          (alarm_transport_entry_phase && !retained_runtime_phase && !normal_entry_phase && !export_entry_phase)?"C5DE_085F":
          (export_entry_phase && !retained_runtime_phase && !normal_entry_phase)?"C5DE_EXPORT":
          ((normal_entry_phase && !retained_runtime_phase)?"C5AZ_NORMAL":"RETAINED_RUNTIME"),
          unsigned(s.c5cd_normal_fc16_seen-s.c5cd_normal_fc16_baseline),
          unsigned(s.c5bx_0708_poll_seen),unsigned(s.c5bx_runtime_fc16_seen),
          unsigned(s.c5bx_setup_fc16_seen));
      } else {
        ESP_LOGE("thermia_write",
          "[C5BP] AUTO_OTA_REJOIN_NOT_ARMED / RX_ONLY / NO RETRY");
      }
    }
  }
}
template<class T0,class T1,class T2,class T3,class T4,class T5,class T6,class T7,class T8,class T9,class T10,class T11,class T12,class T13>
struct foreign_recoveryState {
  T0& c5bo_peer_native_reply_seen;
  T1& cm930u_install_profile;
  T2& cm930u_native_conflict;
  T3& cm930u_pending_start;
  T4& cm930u_saved_profile;
  T5& cm930u_trial_route;
  T6& cm930u_trial_target;
  T7& s92_v5_ambiguous_count;
  T8& s92_v5_crc_shadow_disagreements;
  T9& svc32_peer_latched;
  T10& thermia_parser_resync_count;
  T11& thermia_rx_buffer_drop_count;
  T12& w2r36_abort_latched;
  T13& write_active;
};
template<class T0,class T1,class T2,class T3,class T4,class T5,class T6,class T7,class T8,class T9,class T10,class T11,class T12,class T13>
foreign_recoveryState(T0&,T1&,T2&,T3&,T4&,T5&,T6&,T7&,T8&,T9&,T10&,T11&,T12&,T13&)->foreign_recoveryState<T0,T1,T2,T3,T4,T5,T6,T7,T8,T9,T10,T11,T12,T13>;
template<class T0,class T1>
struct foreign_recoveryActions {
  T0 profile_label;
  T1 start;
};
template<class T0,class T1>
foreign_recoveryActions(T0,T1)->foreign_recoveryActions<T0,T1>;
template<class Policy,class S,class A,class Phase>
inline void foreign_recovery(Policy& p,S s,A a,uint32_t tick,bool yaml_modern,bool yaml_atec,Phase transport_phase,Phase stopped_phase) {

  p.tick(tick,s.w2r36_abort_latched,s.thermia_parser_resync_count,
    s.thermia_rx_buffer_drop_count,s.s92_v5_ambiguous_count,s.s92_v5_crc_shadow_disagreements);
  if (yaml_modern || yaml_atec || s.cm930u_install_profile!=2u) return;
  auto &saved=s.cm930u_saved_profile;
  auto &pending=s.cm930u_pending_start;
  if (s.cm930u_native_conflict||s.w2r36_abort_latched||p.peer||s.svc32_peer_latched||s.c5bo_peer_native_reply_seen!=0u||
      s.s92_v5_crc_shadow_disagreements||s.write_active) {
    saved&=0x7fffffffu;pending=false;return;
  }
  if(p.active()){
    // Full fresh transport qualification is the live native-session evidence, not merely an ACK.
    // The initial selection explicitly opted into ongoing read-only operation; no second button.
    if(p.ongoing&&p.qualified_once&&p.phase==transport_phase&&p.fw_seen&&p.product_seen&&
       p.last_runtime&&p.last_service&&uint32_t(tick-p.last_runtime)<=30000u&&uint32_t(tick-p.last_service)<=10000u&&
       saved==s.cm930u_trial_target){
      saved|=0x80000000u;ESP_LOGI("cm930u","U019 session qualified / automatic read-only operation enabled");
    }
    return;
  }
  if(!pending&&!(saved&0x80000000u)&&!(p.ongoing&&p.rejoined&&p.stopped_challenge)&&!(p.ongoing&&p.integrity_retry_reason()))return;
  const uint32_t key=saved&0x7fffffffu;
  if(a.profile_label(key).empty()){saved=0u;pending=false;return;}
  if(p.phase==stopped_phase){
    if(!p.recoverable()||p.resync!=s.thermia_parser_resync_count||p.drops!=s.thermia_rx_buffer_drop_count||
        p.ambiguous!=s.s92_v5_ambiguous_count||p.shadow!=s.s92_v5_crc_shadow_disagreements){
      saved&=0x7fffffffu;pending=false;return;
    }
    if(!p.stopped_since){p.stopped_since=tick?tick:1u;return;}
    if(uint32_t(tick-p.stopped_since)>=300000u){saved&=0x7fffffffu;pending=false;return;}
    if(!p.reset_for_recovery(tick))return;
    s.cm930u_trial_route=0u;pending=true;
  }else if(p.used||s.cm930u_trial_route!=0u){saved&=0x7fffffffu;pending=false;return;}
  if(!p.first_rx||uint32_t(tick-p.first_rx)<15000u||!p.rx_seen||uint32_t(tick-p.rx_seen)>10000u)return;
  s.cm930u_trial_target=key;
  a.start(tick);
  if(s.cm930u_trial_route==0u){saved&=0x7fffffffu;pending=false;s.cm930u_trial_target=0u;}
  return;

}
template<class T0,class T1,class T2,class T3,class T4,class T5,class T6,class T7,class T8,class T9,class T10,class T11,class T12,class T13,class T14,class T15,class T16,class T17,class T18,class T19>
struct foreign_admissionState {
  T0& c5bo_peer_native_reply_seen;
  T1& cm930u_install_profile;
  T2& cm930u_native_conflict;
  T3& cm930u_pending_start;
  T4& cm930u_profile_label;
  T5& cm930u_saved_profile;
  T6& cm930u_stamps;
  T7& cm930u_trial_label;
  T8& cm930u_trial_route;
  T9& cm930u_trial_target;
  T10& cm930u_words;
  T11& cm930u_xtr_selected;
  T12& s92_v5_ambiguous_count;
  T13& s92_v5_crc_shadow_disagreements;
  T14& svc16_auto_cold_armed;
  T15& svc32_peer_latched;
  T16& thermia_parser_resync_count;
  T17& thermia_rx_buffer_drop_count;
  T18& w2r36_abort_latched;
  T19& write_active;
};
template<class T0,class T1,class T2,class T3,class T4,class T5,class T6,class T7,class T8,class T9,class T10,class T11,class T12,class T13,class T14,class T15,class T16,class T17,class T18,class T19>
foreign_admissionState(T0&,T1&,T2&,T3&,T4&,T5&,T6&,T7&,T8&,T9&,T10&,T11&,T12&,T13&,T14&,T15&,T16&,T17&,T18&,T19&)->foreign_admissionState<T0,T1,T2,T3,T4,T5,T6,T7,T8,T9,T10,T11,T12,T13,T14,T15,T16,T17,T18,T19>;
struct ForeignAdmissionConfig {
  bool cm930_modern_trial_enabled;
  bool cm930_atec_trial_enabled;
  bool cm930_xtr_native_enabled;
  uint16_t cm930_modern_expected_version;
  uint16_t cm930_modern_expected_product;
  uint16_t cm930_panel_version_hint;
  bool cm930_atec_rejoin_enabled;
  bool cm930_atec_write_trial_enabled;
};
template<class Transport,class Registry,class Policy,class Cache,class S,class A>
inline void foreign_admission(Policy& p,Cache& cache,S s,A a,ForeignAdmissionConfig cfg) {
  const uint32_t now=::esphome::millis();

  const bool yaml_modern=cfg.cm930_modern_trial_enabled, yaml_atec=cfg.cm930_atec_trial_enabled;
  const bool ui_trial=!yaml_modern && !yaml_atec && s.cm930u_trial_target!=0u &&
    !s.cm930u_profile_label(s.cm930u_trial_target).empty();
  if ((!ui_trial && !(yaml_modern || yaml_atec)) || (yaml_modern && yaml_atec) ||
      s.cm930u_xtr_selected(s.cm930u_install_profile,cfg.cm930_xtr_native_enabled) ||
      s.cm930u_trial_route!=0u || s.cm930u_native_conflict || s.w2r36_abort_latched || s.write_active ||
      s.svc32_peer_latched || s.c5bo_peer_native_reply_seen!=0u ||
      a()) {
    ESP_LOGW("cm930u","START denied / mode, ABORT, or native owner conflict"); return;
  }
  const uint16_t ver=ui_trial?uint16_t(s.cm930u_trial_target>>16):uint16_t(cfg.cm930_modern_expected_version);
  const uint16_t product=ui_trial?uint16_t(s.cm930u_trial_target):uint16_t(cfg.cm930_modern_expected_product);
  const auto &w=s.cm930u_words; const auto &stamps=s.cm930u_stamps;
  const bool atec=ui_trial?Transport::atec(ver):yaml_atec;
  const uint16_t hint=ui_trial?ver:(s.cm930u_trial_route?uint16_t(s.cm930u_trial_target>>16):uint16_t(cfg.cm930_panel_version_hint));
  const unsigned pi=Transport::product_index(atec);
  if ((Registry::recent(stamps[0],now,300000u)&&!(atec?Transport::version_matches(w[0],ver,hint):w[0]==ver)) ||
      (Registry::recent(stamps[pi],now,3600000u)&&w[pi]!=product)) {
    ESP_LOGW("cm930u","START denied / observed identity mismatch");return;
  }
  if (!p.arm(now,ver,product,s.thermia_parser_resync_count,s.thermia_rx_buffer_drop_count,
       s.s92_v5_ambiguous_count,s.s92_v5_crc_shadow_disagreements,atec,hint,
       ui_trial?true:(atec&&cfg.cm930_atec_rejoin_enabled))) {
    ESP_LOGW("cm930u","START denied / target, listen, peer or one-shot guard; allow 15s valid RX before selecting");return;
  }
  p.write_mode=!ui_trial && atec && cfg.cm930_atec_write_trial_enabled;
  if(ui_trial) {
    s.cm930u_trial_route=atec?2u:1u;
    s.cm930u_install_profile=2u; // no XTR permission can coexist with a non-XTR selection
    const uint32_t key=s.cm930u_trial_target;
    p.ongoing=true; // explicit automatic beta selection; qualification still required
    if((s.cm930u_saved_profile&0x7fffffffu)!=key)s.cm930u_saved_profile=key;
    s.cm930u_pending_start=false;
    s.cm930u_trial_label=s.cm930u_profile_label(key);
    s.svc16_auto_cold_armed=false;
  }
  cache.clear();
  Registry::clear(s.cm930u_words,s.cm930u_stamps);
  ESP_LOGW("cm930u","CM930 READ-ONLY trial armed / wait for qualified controller traffic / no setting TX");
  return;

}
}

#pragma once
// Shared legacy receive observations. No ownership or write permission is granted here.
#include "frame_parser.h"
#include "model_geometry.h"
#include "read_transaction.h"
#include "esphome/core/hal.h"
#include "esphome/core/log.h"
namespace thermia_clean::native_engine {
using namespace esphome;
template<class T0, class T1, class T2, class T3, class T4, class T5, class T6, class T7, class T8, class T9, class T10, class T11, class T12, class T13, class T14, class T15, class T16, class T17, class T18, class T19, class T20, class T21, class T22, class T23, class T24, class T25, class T26, class T27, class T28, class T29, class T30, class T31, class T32, class T33, class T34, class T35, class T36, class T37, class T38, class T39, class T40, class T41, class T42, class T43, class T44, class T45, class T46, class T47, class T48, class T49>
struct LegacyObservationRefs {
  T0& w2r97_alarm_read_attempt_epoch;
  T1& w2r97_alarm_read_tx_ms;
  T2& native_register_metadata;
  T3& svc1_rx_page_count;
  T4& svc1_words;
  T5& main01_m3_refresh_armed_ms;
  T6& main01_m6_refresh_active;
  T7& main01_m6_refresh_epoch;
  T8& main01_m6_refresh_last_tx_ms;
  T9& native_app_flags;
  T10& native_app_times;
  T11& c5_oem_accepted_fc16_start;
  T12& c5_oem_internal_acceptance;
  T13& c5av_first_join_read_used;
  T14& c5aw_runtime_first_ack_used;
  T15& c5ax_info_request_ms;
  T16& c5bo_auto_rejoin_attempted;
  T17& c5bo_peer_native_reply_seen;
  T18& c5bx_0708_poll_seen;
  T19& c5bx_runtime_fc16_seen;
  T20& c5bx_setup_fc16_seen;
  T21& c5cd_normal_fc16_seen;
  T22& c5ce_retained_0884_ack_epoch;
  T23& c5cv_export_last_start;
  T24& c5cv_export_offer_count;
  T25& c5cv_export_repeat_count;
  T26& c5de_alarm_offer_count;
  T27& c5de_last_alarm_offer_ms;
  T28& main01_m6_session_epoch;
  T29& main01_m6_session_state;
  T30& main01_native_accepted_epoch;
  T31& native_session_order_floor;
  T32& s92_rejoin_approved;
  T33& svc32_peer_latched;
  T34& write_active;
  T35& write_arm_ms;
  T36& write_config_synced;
  T37& write_hot_rejoin_in_progress;
  T38& write_recovery_in_progress;
  T39& write_resume_armed;
  T40& write_resume_started;
  T41& write_runtime_fc16_ack_count;
  T42& write_runtime_last_ack_ms;
  T43& write_stage;
  T44& write_tx_used;
  T45& write_dirty_mask;
  T46& write_pending_valid;
  T47& write_write_state;
  T48& s92_v5_known_fc16_shape_checked;
  T49& s92_v5_known_fc16_shape_other;
};
template<class T0, class T1, class T2, class T3, class T4, class T5, class T6, class T7, class T8, class T9, class T10, class T11, class T12, class T13, class T14, class T15, class T16, class T17, class T18, class T19, class T20, class T21, class T22, class T23, class T24, class T25, class T26, class T27, class T28, class T29, class T30, class T31, class T32, class T33, class T34, class T35, class T36, class T37, class T38, class T39, class T40, class T41, class T42, class T43, class T44, class T45, class T46, class T47, class T48, class T49>
LegacyObservationRefs(T0&, T1&, T2&, T3&, T4&, T5&, T6&, T7&, T8&, T9&, T10&, T11&, T12&, T13&, T14&, T15&, T16&, T17&, T18&, T19&, T20&, T21&, T22&, T23&, T24&, T25&, T26&, T27&, T28&, T29&, T30&, T31&, T32&, T33&, T34&, T35&, T36&, T37&, T38&, T39&, T40&, T41&, T42&, T43&, T44&, T45&, T46&, T47&, T48&, T49&)->LegacyObservationRefs<T0, T1, T2, T3, T4, T5, T6, T7, T8, T9, T10, T11, T12, T13, T14, T15, T16, T17, T18, T19, T20, T21, T22, T23, T24, T25, T26, T27, T28, T29, T30, T31, T32, T33, T34, T35, T36, T37, T38, T39, T40, T41, T42, T43, T44, T45, T46, T47, T48, T49>;
template<class State,class Stamp,class Event>
inline void observe_legacy(const ThermiaV5InlineCore::Frame& s92_frame,State& state,Stamp&& stamp_since_floor,Event&& app_event) {
  const auto& v=s92_frame.bytes;
  // C5BP: a second gateway speaking as 0x0F must prevent OTA takeover.
  // Only count CRC-valid parsed slave replies; this does not add RX ownership.
  if (v[0]==0x0Fu &&
      (s92_frame.fc16_ack() || s92_frame.fc03_six_reply())) {
    ++state.c5bo_peer_native_reply_seen;
  }
  if (!state.write_active && v[0]==0x0Fu &&
      (s92_frame.fc16_ack() || s92_frame.fc03_six_reply() ||
       (v.size()==21u && v[1]==0x17u && v[2]==16u))) {
    if (!state.svc32_peer_latched)
      ESP_LOGE("thermia_write","[DEV032] PASSIVE_FOREIGN_REPLY / TX locked until reboot");
    state.svc32_peer_latched=true;
  }
  // C5CC: one RX-only taxonomy for 0x0F FC16 geometry, native
  // phase evidence and known-shape diagnostics. No TX authorization.
  // Shape-only diagnostic pages (e.g. 06F4) must NOT silently
  // become retained or export phase votes.
  if (v[0]==0x0Fu && s92_frame.fc03_poll() &&
      s92_frame.start()==0x0708u && s92_frame.count()==6u) {
    ++state.c5bx_0708_poll_seen;
  }
  if (v[0]==0x0Fu && s92_frame.fc16_request()) {
    const uint16_t page=s92_frame.start();
    const uint16_t words=s92_frame.count();
    // SERVICE1: controller-origin 0x0F FC16 cache mirror, read-only.
    // Frames come from the existing V5 CRC-valid owner, not a second parser.
    // Observe only locally encountered canonical XTR page starts; never
    // turn a foreign/partial frame into an accepted setting/value.
    // FIX1: accept only locally observed (start, count) geometries.
    // A CRC-valid FC16 with an unexpected count is not a qualified
    // native service snapshot. Some XTR captures contain both OEM
    // variants for 03E8, 0410, 0492 and 051E; keep both observed
    // counts instead of silently losing known valid pages.
    const bool svc1_canonical=universal::ObservedGeometry::xtr_cache(page,words);
    if (svc1_canonical && words>0u && words<=33u &&
        page>=0x03E8u && uint32_t(page)+words<=0x0898u &&
        v.size()==size_t(9u)+size_t(words)*2u &&
        v[6]==uint8_t(words*2u)) {
      const uint32_t rxms=millis();
      for (unsigned i=0u;i<words;++i) {
        const unsigned ix=unsigned(page-0x03E8u)+i;
        state.svc1_words[ix]=uint16_t((uint16_t(v[7u+2u*i])<<8)|v[8u+2u*i]);
        state.native_register_metadata[0][ix]=rxms;
        state.native_register_metadata[1][ix]=state.write_arm_ms;
      }
      ++state.svc1_rx_page_count;
    }
    const auto geometry=universal::ObservedGeometry::xtr_phase(page);
    const uint16_t expected=geometry.expected, expected_alt=geometry.alt;
    const bool export_phase=geometry.export_phase;
    const bool runtime_phase=geometry.runtime_phase;
    const bool normal_entry_phase=geometry.normal_entry_phase;
    const bool shape_audit=geometry.shape_audit;
    // A mismatched count never votes for a retained or cold page.
    const bool shape_matches=expected!=0u && (words==expected || (expected_alt!=0u && words==expected_alt));
    if (shape_matches) {
      // C5CW: a same-epoch, PHYSICALLY SENT first INFO read
      // reclassifies the subsequently offered 0532/18 and 06F1/3
      // as INFO receipts, NOT a NEW setup/export phase. C5CV
      // previously incremented the setup counter here, causing
      // c5cp_retained_transport_scope() to reject the first INFO
      // page immediately after the valid 0708 response. Before an
      // actual sent INFO read, both retain their OEM export role.
      const bool c5cw_retained_info_followup =
        (page==0x0532u || page==0x06F1u) &&
        state.c5bo_auto_rejoin_attempted &&
        state.write_active && state.write_stage==40 &&
        state.write_arm_ms!=0u &&
        state.main01_m6_session_epoch==state.write_arm_ms &&
        (state.main01_m6_session_state==2 ||
         state.main01_m6_session_state==4 ||
         state.main01_m6_session_state==5) &&
        state.c5av_first_join_read_used &&
        state.c5ax_info_request_ms!=0u &&
        state.c5ax_info_request_ms>=state.write_arm_ms;
      // A requested CURRENT M page (0546/20) is not a fresh
      // OEM setup/export entry. Require the actual TX receipt and
      // the ongoing same-epoch four-page transaction; outside this
      // precise context it retains its original export evidence.
      const bool c5cz_owned_current_mode_page =
        page==0x0546u && words==20u &&
        state.write_active && state.write_stage==40 &&
        state.write_arm_ms!=0u &&
        state.main01_m6_session_epoch==state.write_arm_ms &&
        state.main01_native_accepted_epoch==state.write_arm_ms &&
        (state.main01_m6_session_state==4 || state.main01_m6_session_state==5) &&
        state.main01_m6_refresh_active &&
        state.main01_m6_refresh_epoch==state.write_arm_ms &&
        state.main01_m6_refresh_last_tx_ms!=0u &&
        stamp_since_floor(state.main01_m6_refresh_last_tx_ms,state.native_session_order_floor,millis()) &&
        state.write_write_state==8 && !state.write_pending_valid &&
        state.write_dirty_mask==0;
      // C5DA: OEM distinguishes 085F ALARM from config export.
      // In this exact retained session an ordinary controller FC16
      // was already physically ACKed via the single S92 owner.
      // A later observed ALARM page is not a new setup/session.
      // An 085F without this proof keeps its old classification;
      // no ACK permission is created by passive RX observations.
      // W2R97: an exact 085F/5 controller receipt directly following
      // our ONE physically served, explicitly enabled or scheduled read is a runtime
      // alarm reply, not a cold controller export. Does not grant owner,
      // confirm settings or authorize a new UART response.
      const bool w2r97_owned_alarm_response =
        page==0x085Fu && words==5u &&
        state.w2r97_alarm_read_attempt_epoch!=0u &&
        state.w2r97_alarm_read_attempt_epoch==state.write_arm_ms &&
        state.w2r97_alarm_read_tx_ms!=0u &&
        uint32_t(millis()-state.w2r97_alarm_read_tx_ms)<=15000u &&
        state.write_active && state.write_stage==40u &&
        state.write_config_synced &&
        state.main01_native_accepted_epoch==state.write_arm_ms &&
        state.main01_m6_session_epoch==state.write_arm_ms &&
        state.main01_m6_session_state==5u &&
        !state.write_recovery_in_progress && !state.write_hot_rejoin_in_progress;
      const bool c5da_retained_alarm_followup =
        page==0x085Fu && words==5u &&
        (w2r97_owned_alarm_response ||
         (state.c5bo_auto_rejoin_attempted &&
          state.write_active && state.write_stage==40 &&
          state.write_arm_ms!=0u &&
          state.main01_m6_session_epoch==state.write_arm_ms &&
          (state.main01_m6_session_state==2 ||
           state.main01_m6_session_state==4 ||
           state.main01_m6_session_state==5) &&
          state.c5aw_runtime_first_ack_used &&
          state.write_runtime_fc16_ack_count>=1u &&
          stamp_since_floor(state.write_runtime_last_ack_ms,state.native_session_order_floor,millis()) &&
          !state.write_recovery_in_progress &&
          !state.write_hot_rejoin_in_progress));
      // C5DI: a controller may repeat valid export-shaped pages
      // (observed 0662/33) as normal FC16 traffic after M6=4/5.
      // This must not fabricate a NEW setup epoch or revoke the
      // previously physically qualified native responder. A real
      // unqualified/cold setup still votes exactly as before.
      const bool c5di_rx_owned_runtime =
        state.write_arm_ms!=0u && state.write_active &&
        state.write_stage==40 && state.s92_rejoin_approved &&
        state.c5bo_auto_rejoin_attempted &&
        state.main01_m6_session_epoch==state.write_arm_ms &&
        state.main01_native_accepted_epoch==state.write_arm_ms &&
        state.c5ce_retained_0884_ack_epoch==state.write_arm_ms &&
        (state.main01_m6_session_state==4u ||
         state.main01_m6_session_state==5u) &&
        !state.write_tx_used && !state.write_resume_started &&
        !state.write_resume_armed;
      if (export_phase && !c5di_rx_owned_runtime &&
          !c5cw_retained_info_followup &&
          !c5cz_owned_current_mode_page &&
          !c5da_retained_alarm_followup)
        ++state.c5bx_setup_fc16_seen;
      // C5DE: alarm FC16 is not config acceptance (OEM), but
      // repeated exact 085F/5 offers can qualify the EXISTING
      // bounded first-alarm transport responder, never an owner.
      if (page==0x085Fu && words==5u) {
        if (state.c5de_alarm_offer_count<255u) ++state.c5de_alarm_offer_count;
        state.c5de_last_alarm_offer_ms=millis();
      }
      if (runtime_phase) ++state.c5bx_runtime_fc16_seen;
      if (normal_entry_phase) ++state.c5cd_normal_fc16_seen;
        // C5DC: qualified, exact-shape controller CONFIG_EXPORT
        // pages may repeat the SAME page address. Requiring a
        // changed address can starve the existing entry.
        // Count qualifying FC16 offers within this 30s clean RX window;
        // the existing reset branch clears this scoped counter.
        // This never counts the 085F alarm page or an INFO/CURRENT
        // followup and never confers semantic ownership itself.
        // C5DJ: a physically qualified retained runtime remains
        // runtime, not a new config-export candidate. Keep the
        // initial passive setup evidence unchanged.
        if (export_phase && !c5di_rx_owned_runtime &&
          !c5cw_retained_info_followup &&
          !c5cz_owned_current_mode_page && page>=0x042Eu &&
          page!=0x085Fu) {
        ++state.c5cv_export_offer_count;
        // OEM FC16 reception does not require alternating page
        // addresses. Count each valid offered export frame in this
        // clean 30s observation window; no RX-only frame grants TX.
        state.c5cv_export_last_start=page;
        ++state.c5cv_export_repeat_count;
      }
    }
    // DEV033: same exact-shape predicate for passive evidence and audit; unknown lengths remain faults.
    if (shape_audit) {
      ++state.s92_v5_known_fc16_shape_checked;
      if (!shape_matches) {
        ++state.s92_v5_known_fc16_shape_other;
        ESP_LOGW("thermia_v5_diag","\033[38;5;130m[S92-V5] FC16_SHAPE_OTHER page=%04X observed=%u expected=%u alt=%u / OBSERVE_ONLY\033[0m",
          unsigned(page),unsigned(words),unsigned(expected),unsigned(expected_alt));
      }
    }
  }
  // C5 OEM internal accept rule: Connect _on_function16 accepts any
  // controller FC16 start except ALARM_START_ADDRESS (2143/0x085F)
  // and SETTINGS_BUFFER_TANK (1210/0x04BA). The explicit settings
  // start (1000/0x03E8) is already included by this equivalent test.
  // IMPORTANT: this is only software handshake classification,
  // never native session/ownership authorization or TX permission.
  if (s92_frame.fc16_request() && v[0]==0x0Fu) {
    const uint16_t oem_page=s92_frame.start();
    if (state.c5_oem_internal_acceptance!=2u &&
        oem_page!=0x085Fu && oem_page!=0x04BAu) {
      state.c5_oem_internal_acceptance=2u;
      // OEM internal acceptance is deliberately NOT promoted into
      // controller-epoch, session-owner or physical TX provenance.
      state.c5_oem_accepted_fc16_start=oem_page;
      // OEM on_handshake_state_changed_event(ACCEPTED) requests
      // information/operation packages. Reconcile the EXISTING
      // 33-page logical request ledger only inside an already owned
      // native session. This does not arm physical TX or a button.
      // The existing controller-led 0708 responder remains sole sender.
      if (state.write_active && state.write_stage==40 &&
          state.write_arm_ms!=0 &&
          state.main01_m6_session_epoch==state.write_arm_ms &&
          state.main01_native_accepted_epoch==state.write_arm_ms &&
          state.native_app_times[0]==state.write_arm_ms &&
          (state.main01_m6_session_state==4 || state.main01_m6_session_state==5)) {
        const uint64_t requestable=((uint64_t(1)<<33)-1) &
          ~(uint64_t(1)<<31); // OEM excludes operation bit 8
        // New accepted-event read generation: previously credited
        // receipts do not satisfy a NEW OEM data request. Preserve
        // last-good cache/timestamps separately; clear only ledger.
        app_event(read_transaction::AppEvent::ExtendScope,requestable,0u,0u);
        app_event(read_transaction::AppEvent::ClearPageStamps,0u,0u,0u);
        app_event(read_transaction::AppEvent::ReconcilePending,0u,0u,0u);
        // Reuse existing guarded 12s arm / 60s / 48-poll sync.
        // Explicitly enabled manual S92 ownership is required;
        // internal OEM ACCEPTED never grants physical TX by itself.
        // C5U: OEM read-demand follows accepted existing owner;
        // `s92_rejoin_approved` is not a persistent runtime latch.
        // Same native accepted epoch and stage40 already required
        // by the enclosing predicate; physical TX still checked
        // independently by the central owner on every response.
        if (state.main01_native_accepted_epoch==state.write_arm_ms &&
            state.native_app_times[1]==0 &&
            !state.native_app_flags[0] &&
            !state.main01_m6_refresh_active &&
            !state.main01_m3_refresh_armed_ms &&
            state.write_write_state==0 &&
            !state.write_pending_valid && state.write_dirty_mask==0 &&
            !state.write_recovery_in_progress &&
            !state.write_hot_rejoin_in_progress) {
          app_event(read_transaction::AppEvent::RearmAccepted,0u,state.write_arm_ms,millis());
          ESP_LOGI("thermia_c5", "OEM_ACCEPTED_READ_REARM queuedWithinSession=1 TXLeaseUnchanged=1");
        }
      }
      ESP_LOGI("thermia_c5","OEM_INTERNAL_ACCEPTED FC16 start=%04X / NO_TX_AUTH / OWNER_UNCHANGED",
               unsigned(oem_page));
    }
  }
}
}

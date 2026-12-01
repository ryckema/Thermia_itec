// Private shared refresh statement body. Inactive at file scope; selected by the original profile.
#if defined(THERMIA_REFRESH_ACTIVE)
// DEV075: retain the real session epoch, but bound time ordering.
// Sampled on the existing 1s tick; no new scheduler or TX request.
constexpr uint32_t provenance_horizon=7u*24u*60u*60u*1000u;
if(THR_RF_F(write_arm_ms) && uint32_t(tick-THR_RF_F(native_session_order_floor))>=2u*provenance_horizon)
  THR_RF_F(native_session_order_floor)=tick-provenance_horizon;
static uint32_t provenance_sweep_ms=0u;
if(!provenance_sweep_ms || uint32_t(tick-provenance_sweep_ms)>=60000u) {
  provenance_sweep_ms=tick?tick:1u;
  const auto retire_stale=[&](uint32_t &stamp) {if(stamp && !(tick==0u && stamp==1u) && uint32_t(tick-stamp)>provenance_horizon)stamp=0u;};
  for(unsigned i=0;i<THR_RF_F(native_register_metadata)[0].size();++i) {
    auto &stamp=THR_RF_F(native_register_metadata)[0][i];
    if(stamp && uint32_t(tick-stamp)>provenance_horizon) {stamp=0u;THR_RF_F(native_register_metadata)[1][i]=0u;}
  }
  for(auto &stamp:THR_RF_F(native_cal_f1_rx_ms))retire_stale(stamp);
  for(unsigned i=0;i<THR_RF_F(native_rx_page_ms).size();++i) {
    auto &stamp=THR_RF_F(native_rx_page_ms)[i];
    if(stamp && uint32_t(tick-stamp)>provenance_horizon) {stamp=0u;THR_RF_F(native_rx_page_valid)[i]=false;}
  }
  for(unsigned i=0;i<THR_RF_F(native_current_page_rx_ms).size();++i) {
    auto &stamp=THR_RF_F(native_current_page_rx_ms)[i];
    if(stamp && uint32_t(tick-stamp)>provenance_horizon) {stamp=0u;THR_RF_F(native_current_page_epoch)[i]=0u;}
  }
  for(unsigned i=0;i<THR_RF_F(native_service_owned_metadata)[1].size();++i) {
    auto &stamp=THR_RF_F(native_service_owned_metadata)[1][i];
    if(stamp && uint32_t(tick-stamp)>provenance_horizon) {stamp=0u;THR_RF_F(native_service_owned_metadata)[0][i]=0u;}
  }
  retire_stale(THR_RF_F(c5dn_targets_rx_ms));
  retire_stale(THR_RF_F(c5dn_hydraulic_rx_ms));
  retire_stale(THR_RF_F(c5dn_optional_actual_rx_ms));
  retire_stale(THR_RF_F(c5dn_capabilities_rx_ms));
  retire_stale(THR_RF_F(w2r65_0820_ms));
  retire_stale(THR_RF_F(w2r65_0864_ms));
  retire_stale(THR_RF_F(w2r65_0870_ms));
  retire_stale(THR_RF_F(c5do_alarms_rx_ms));
  retire_stale(THR_RF_F(c5do_history_rx_ms));
  retire_stale(THR_RF_F(svc62_fault_ms));
  retire_stale(THR_RF_F(svc5_0410_22_rx_ms));
  retire_stale(THR_RF_F(svc8_0410_owned_ack_ms));
  retire_stale(THR_RF_F(m6s_oldest_ms));
  retire_stale(THR_RF_F(c5do_evu1_rx_ms));
  retire_stale(THR_RF_F(c5do_evu2_rx_ms));
  retire_stale(THR_RF_F(c5do_evu3_rx_ms));
  retire_stale(THR_RF_F(c5do_silent1_rx_ms));
  retire_stale(THR_RF_F(c5do_silent2_rx_ms));
  retire_stale(THR_RF_F(c5do_silent3_rx_ms));
  retire_stale(THR_RF_F(c5do_reduct1_rx_ms));
  retire_stale(THR_RF_F(c5do_reduct2_rx_ms));
  retire_stale(THR_RF_F(c5do_reduct3_rx_ms));
  retire_stale(THR_RF_F(c5dn_sg_rx_ms));
  retire_stale(THR_RF_F(c5dn_shunt1_rx_ms));
  retire_stale(THR_RF_F(c5dn_shunt2_dhw_pool_rx_ms));
  retire_stale(THR_RF_F(w2r37_calendar_snapshot_ms));
  retire_stale(THR_RF_F(cal32_source_ms));
  retire_stale(THR_RF_F(w2r87_f3_source_ms));
  retire_stale(THR_RF_F(svcclk_auto_last_rx_ms));
  retire_stale(THR_RF_F(w2_curve_verified_ms));
  retire_stale(THR_RF_F(oemw_last_controller_receipt_ms));
  retire_stale(THR_RF_F(write_runtime_last_ack_ms));
  retire_stale(THR_RF_F(s92_r3_0708_last_ms));
  retire_stale(THR_RF_F(svc5_0410_last_accepted_rx_ms));
  // Old editor barrier no longer needs a second historical timer: the
  // rolling session floor is newer after seven days, but only retire
  // when that floor is at or after the barrier, and no write is active.
  if(!THR_RF_F(cal32_batch_active) && THR_RF_F(cal26_reload_since) &&
     uint32_t(tick-THR_RF_F(cal26_reload_since))>provenance_horizon &&
     uint32_t(tick-THR_RF_F(native_session_order_floor))<=uint32_t(tick-THR_RF_F(cal26_reload_since)))
    THR_RF_F(cal26_reload_since)=0u;
  for(size_t i=0;i<THR_RF_F(main01_m6_app_page_ms).size();++i) {
    const uint32_t stamp=THR_RF_F(main01_m6_app_page_ms)[i];
    if(stamp && uint32_t(tick-stamp)>provenance_horizon)
#if defined(THERMIA_REFRESH_MIGRATION)
      THR_RF_F(native_app_transition)(35u /* CLEAR_PAGE_STAMP */,i,0u,0u,THR_RF_F(native_app_masks),THR_RF_F(native_app_times),THR_RF_F(native_app_phase),THR_RF_F(native_app_flags),THR_RF_F(main01_m6_app_page_ms));
#else
      THR_RF_F(native_app_event)(thermia_ctx.runtime.refresh,::thermia_clean::read_transaction::AppEvent::ClearPageStamp,i,0u,0u);
#endif
  }
}
// Lane-specific common contention policy: evaluate at each decision, not once per tick.
const auto admit_read=[&](uint8_t lane)->bool {
  return THR_RF_F(native_refresh_admit)(lane,THR_RF_F(svc28_index),THR_RF_F(svc22_delete_pending),
    THR_RF_F(cal32_batch_active),THR_RF_F(w2r56_batch_active),
    THR_RF_F(native_physical_ledger_idle)(THR_RF_F(native_transaction_state)[1],THR_RF_F(oemw_alert_pending),THR_RF_F(oemw_read_pending)),THR_RF_F(c5dk_auto_current_pending_kind),THR_RF_F(main04b_retry_pending_kind),
    THR_RF_F(w2r97_alarm_read_state),THR_RF_F(w2r78_queue_descriptor));
};
if(THR_RF_F(native_app_phase)[0]==3u && !THR_RF_F(native_app_flags)[0] && !THR_RF_F(native_app_times)[1] &&
    THR_RF_F(svc28_index)>=12u && !THR_RF_F(c5ds_cal_auto_waiting) && !THR_RF_F(svc9_0410_auto_pending) && !THR_RF_F(svcclk_auto_inflight) && !THR_RF_F(svc22_delete_pending)) {
#if defined(THERMIA_REFRESH_MIGRATION)
  THR_RF_F(native_app_transition)(29u /* RETAIN_COMPLETED_SCOPE */,0u,0u,0u,THR_RF_F(native_app_masks),THR_RF_F(native_app_times),THR_RF_F(native_app_phase),THR_RF_F(native_app_flags),THR_RF_F(main01_m6_app_page_ms));
#else
  THR_RF_F(native_app_event)(thermia_ctx.runtime.refresh,::thermia_clean::read_transaction::AppEvent::RetainCompletedScope,0u,0u,0u);
#endif
}
// current: retained original observer and scheduling policy.
static uint32_t last_current=0u;
if(!last_current || uint32_t(tick-last_current)>=1000u){
  last_current=tick?tick:1u;
  [&](){
    // MAIN04-D standalone: same pure C++ predicates, local to this ESPHome lambda.
    const auto m04_inline_main04b_retry_matches = [](uint8_t kind, uint32_t retry_epoch, uint32_t live_epoch, uint32_t retry_generation, uint32_t snapshot_generation, bool periodic_enabled) -> bool {
      return (kind==1u || (kind==2u && periodic_enabled)) && live_epoch!=0u && retry_epoch==live_epoch && retry_generation==snapshot_generation;
    };

    const uint32_t now=millis(), epoch=THR_RF_F(write_arm_ms);
    if (!epoch) return;
    const bool first_sync=THR_RF_F(c5cu_auto_current_epoch)!=epoch;
    // MAIN04-B: expired credentials/generation/OFF settings cancel an
    // UNSENT retry; neither passive observation nor this timer sends TX.
    if (THR_RF_F(main04b_retry_pending_kind)!=0u) {
      if (!m04_inline_main04b_retry_matches(
            THR_RF_F(main04b_retry_pending_kind),THR_RF_F(main04b_retry_pending_epoch),
            epoch,THR_RF_F(main04b_retry_pending_generation),
            THR_RF_F(m6s_generation),THR_RF_O(c5dh_periodic_current_enabled).state) ||
          !THR_RF_F(write_active) || THR_RF_F(write_stage)!=40 ||
          THR_RF_F(main01_m6_session_epoch)!=epoch ||
          THR_RF_F(main01_native_accepted_epoch)!=epoch) {
        THR_RF_F(main04b_retry_pending_kind)=0u;
        THR_RF_F(main04b_retry_pending_epoch)=0u;
        THR_RF_F(main04b_retry_pending_generation)=0u;
        THR_RF_F(main04b_auto_inflight_kind)=0u;
      } else return; // ONE existing owner, no extra auto intent
    }
    // Existing validated 300s snapshot TTL and 45s CURRENT cooldown:
    // request a fresh snapshot within the final 45s of validity.
    // No polling, no UART and no requests without explicit HA enablement.
    const bool periodic_due=!first_sync &&
      THR_RF_O(c5dh_periodic_current_enabled).state &&
      THR_RF_F(m6s_epoch)==epoch && THR_RF_F(m6s_generation)>0u &&
      THR_RF_F(m6s_oldest_ms)!=0u && THR_RF_F(native_stamp_since_floor)(THR_RF_F(m6s_oldest_ms),THR_RF_F(native_session_order_floor),now) &&
      (now-THR_RF_F(m6s_oldest_ms))>=255000UL &&
      (THR_RF_F(c5dh_periodic_arm_epoch)!=epoch ||
       THR_RF_F(c5dh_periodic_arm_generation)!=THR_RF_F(m6s_generation));
    // Pending AUTO intent remains until a future actual controller 0708;
    // no repeated timers can create extra bus requests. Manual user
    // arms keep their independent 60-second semantics.
    if (THR_RF_F(c5dk_auto_current_pending_kind)!=0) {
      if (THR_RF_F(c5dk_auto_current_pending_epoch)!=epoch ||
          (THR_RF_F(c5dk_auto_current_pending_kind)==2 &&
            (!THR_RF_O(c5dh_periodic_current_enabled).state ||
             THR_RF_F(c5dk_auto_current_pending_generation)!=THR_RF_F(m6s_generation)))) {
        THR_RF_F(c5dk_auto_current_pending_kind)=0;
        THR_RF_F(c5dk_auto_current_pending_epoch)=0;
        THR_RF_F(c5dk_auto_current_pending_generation)=0;
      } else if (THR_RF_F(c5dk_auto_current_pending_kind)==1 &&
                 THR_RF_F(m6s_epoch)==epoch && THR_RF_F(m6s_generation)>0 &&
                 THR_RF_F(m6s_oldest_ms)!=0 &&
                 now-THR_RF_F(m6s_oldest_ms)<300000UL) {
        // A genuine 4/4 snapshot arrived while the read was pending.
        THR_RF_F(c5cu_auto_current_epoch)=epoch;
        THR_RF_F(c5dk_auto_current_pending_kind)=0;
        THR_RF_F(c5dk_auto_current_pending_epoch)=0;
        THR_RF_F(c5dk_auto_current_pending_generation)=0;
      } else return;
    }
    if(!admit_read(0u))return; // CURRENT
    if (!first_sync && !periodic_due) return;
    if (!THR_RF_F(write_active) || THR_RF_F(write_stage)!=40 ||
        THR_RF_F(main01_m6_session_epoch)!=epoch ||
        THR_RF_F(main01_native_accepted_epoch)!=epoch ||
        (THR_RF_F(main01_m6_session_state)!=4 && THR_RF_F(main01_m6_session_state)!=5)) return;
    // Cold-start may already have a real fresh 4/4 snapshot: no repeat.
    if (first_sync && THR_RF_F(m6s_epoch)==epoch && THR_RF_F(m6s_generation)>0 &&
        THR_RF_F(m6s_oldest_ms) && now-THR_RF_F(m6s_oldest_ms)<300000UL) {
      THR_RF_F(c5cu_auto_current_epoch)=epoch;
      ESP_LOGI("main01_m6","[C5CU] SESSION_CURRENT_ALREADY_FRESH epoch=%u noReadTX=1",unsigned(epoch));
      return;
    }
    // A previously armed manual/legacy auto request is sufficient;
    // no second arming from the session hook.
    if (THR_RF_F(main01_m3_refresh_armed_ms) &&
        THR_RF_F(main01_m3_refresh_session_epoch)==epoch) {
      ESP_LOGI("main01_m6","[C5DK] MANUAL_CURRENT_ARM_PRESENT epoch=%u noDuplicate=1",unsigned(epoch));
      return;
    }
    const uint32_t last=THR_RF_F(thermia_last_valid_frame_ms);
    const bool clean=last && now-last<2000UL &&
      THR_RF_F(thermia_rx_buffer_drop_count)==THR_RF_F(write_drop_baseline) &&
      THR_RF_F(thermia_parser_resync_count)==THR_RF_F(write_resync_baseline) &&
      !THR_RF_F(write_runtime_unknown_fc16_count) && !THR_RF_F(write_runtime_unknown_fc03_count) &&
      !THR_RF_F(write_peer_fc17_count) && !THR_RF_F(write_peer_fc16_ack_count);
    const bool profile=THR_RF_F(main01_cm930_shadow_epoch)==epoch &&
      THR_RF_F(main01_cm930_shadow_version)==242 &&
      (THR_RF_F(main01_cm930_shadow_state)==1 || THR_RF_F(main01_cm930_shadow_state)==2);
    const bool idle=!THR_RF_F(main01_m6_refresh_active) &&
      !THR_RF_F(main01_m3_refresh_armed_ms) && !THR_RF_F(native_app_flags)[0] &&
      !THR_RF_F(native_app_times)[1] && !THR_RF_F(write_delayed_refresh_pending) &&
      THR_RF_F(write_write_state)==0 && !THR_RF_F(write_pending_valid) && !THR_RF_F(write_dirty_mask) &&
      !THR_RF_F(write_recovery_in_progress) &&
      !(THR_RF_F(write_resume_started) && !THR_RF_F(write_resume_done)) &&
      THR_RF_F(main01_m6_refresh_attempts)<12 &&
      (!THR_RF_F(main01_m6_refresh_last_tx_ms) ||
       now-THR_RF_F(main01_m6_refresh_last_tx_ms)>=45000UL) &&
      !THR_RF_F(native_transaction_state)[0] && !0u && !0u && !THR_RF_F(exp452_state) &&
      (THR_RF_F(native_legacy_lifecycle_state)[0]==0 || THR_RF_F(native_legacy_lifecycle_state)[0]==5 || THR_RF_F(native_legacy_lifecycle_state)[0]==7) &&
      !0u &&
      (THR_RF_F(native_legacy_lifecycle_state)[1]==0 || THR_RF_F(native_legacy_lifecycle_state)[1]==5 || THR_RF_F(native_legacy_lifecycle_state)[1]==7) &&
      !THR_RF_F(exp379_dirty_mask) &&
      (THR_RF_F(native_legacy_lifecycle_state)[2]==0 || THR_RF_F(native_legacy_lifecycle_state)[2]==5 || THR_RF_F(native_legacy_lifecycle_state)[2]==7) &&
      !false && !false;
    if (!profile || !clean || !idle ||
        !THR_RF_F(write_runtime_fc16_ack_count) || !THR_RF_F(write_runtime_0708_reply_count)) return;
    // NO direct UART here. Only a genuine later controller 0708 enters
    // the original S92 guarded 4-page CURRENT TX; no independent writer.
    // C5DK: the older C5CU/C5DH scheduler marked the read 'used'
    // BEFORE the controller supplied 0708. If the 60s arm expired
    // without an actual 0708, CURRENT could never self-refresh again.
    // Record ONLY a session/generation-scoped *intent* here. One actual
    // physical response on a future 0708 consumes it in the S92 owner.
    THR_RF_F(c5dk_auto_current_pending_kind)=first_sync?1u:2u;
    THR_RF_F(c5dk_auto_current_pending_epoch)=epoch;
    THR_RF_F(c5dk_auto_current_pending_generation)=first_sync?0u:THR_RF_F(m6s_generation);
    THR_RF_F(main01_refresh_last_result)=first_sync ?
      "AUTO_PENDING / WAIT REAL CONTROLLER 0708 / NO TX" :
      "PERIODIC_PENDING / WAIT REAL CONTROLLER 0708 / NO TX";
    ESP_LOGI("main01_m6",
      "[C5DK] AUTO_CURRENT_PENDING kind=%u epoch=%u snapshotGeneration=%u ON_REAL_0708_ONLY NO_TX noHAWrites=1",
      unsigned(THR_RF_F(c5dk_auto_current_pending_kind)),unsigned(epoch),
      unsigned(THR_RF_F(c5dk_auto_current_pending_generation)));
  }();
}
// alarm: retained original observer and scheduling policy.
static uint32_t last_alarm=0u;
if(!last_alarm || uint32_t(tick-last_alarm)>=15000u){
  last_alarm=tick?tick:1u;
  [&](){
    const uint32_t now=millis(), epoch=THR_RF_F(write_arm_ms);
    if(!epoch || THR_RF_F(w2r36_abort_latched) || !THR_RF_F(write_active) ||
       THR_RF_F(write_stage)!=40u || !THR_RF_F(write_config_synced) ||
       THR_RF_F(main01_m6_session_state)!=5u ||
       THR_RF_F(main01_m6_session_epoch)!=epoch ||
       THR_RF_F(main01_native_accepted_epoch)!=epoch ||
       THR_RF_F(main01_cm930_shadow_epoch)!=epoch ||
       THR_RF_F(main01_cm930_shadow_version)!=242u ||
       (THR_RF_F(main01_cm930_shadow_state)!=1u && THR_RF_F(main01_cm930_shadow_state)!=2u) ||
       THR_RF_F(w2r97_alarm_read_state)==1u || THR_RF_F(w2r97_alarm_read_state)==2u ||
       THR_RF_F(native_app_flags)[0] || THR_RF_F(native_app_times)[1] ||
       THR_RF_F(main01_m6_refresh_active) || THR_RF_F(main01_m3_refresh_armed_ms) ||
       THR_RF_F(exp452_state)!=0u || 0u!=0u ||
       THR_RF_F(w2r83_auto_f1_pending) || THR_RF_F(w2r56_batch_active) ||
       THR_RF_F(write_write_state)!=0u || THR_RF_F(write_pending_valid) ||
       THR_RF_F(write_dirty_mask)!=0u || THR_RF_F(oemw_alert_pending) ||
       THR_RF_F(oemw_read_pending) || THR_RF_F(write_recovery_in_progress) ||
       THR_RF_F(write_hot_rejoin_in_progress) || THR_RF_F(write_hot_rejoin_wait_runtime))return;
    if(!admit_read(1u))return; // alarm
    // A controller-origin, current-session snapshot postpones the next read.
    const uint32_t rx=THR_RF_F(c5do_alarms_rx_ms);
    if(rx!=0u && THR_RF_F(native_stamp_since_floor)(rx,THR_RF_F(native_session_order_floor),millis()) && uint32_t(now-rx)<240000u)return;
    if(THR_RF_F(w2rfc_alarm_last_arm_epoch)==epoch &&
       THR_RF_F(w2rfc_alarm_last_arm_ms)!=0u &&
       uint32_t(now-THR_RF_F(w2rfc_alarm_last_arm_ms))<240000u)return;
    // This UI action only ARMS the already verified selector; the actual
    // physical request still needs a fresh controller 0708 and all S92 guards.
    THR_RF_O(w2r97_alarm_read_once).press();
    if(THR_RF_F(w2r97_alarm_read_state)==1u &&
       THR_RF_F(w2r97_alarm_read_epoch)==epoch) {
#if defined(THERMIA_REFRESH_MIGRATION)
      do { if (private_diagnostics) { ESP_LOGI("thermia_alarm","[W2RFC] AUTO_ALARM_READ_ARMED epoch=%u oneRequestPer240s=1 W4=0080 NO_TX_YET",unsigned(epoch)); } } while (false);
#else
      ESP_LOGI("thermia_alarm","[W2RFC] AUTO_ALARM_READ_ARMED epoch=%u oneRequestPer240s=1 W4=0080 NO_TX_YET",unsigned(epoch));
#endif
    }
  }();
}
// clock: retained original observer and scheduling policy.
static uint32_t last_clock=0u;
if(!last_clock || uint32_t(tick-last_clock)>=10000u){
  last_clock=tick?tick:1u;
  [&](){
    const uint32_t t=millis(), epoch=THR_RF_F(write_arm_ms);
    if (THR_RF_F(svcclk_auto_epoch)!=epoch) {
      THR_RF_F(svcclk_auto_epoch)=epoch;
      THR_RF_F(svcclk_auto_request_ms)=0u;
      THR_RF_F(svcclk_auto_last_attempt_ms)=0u;
      THR_RF_F(svcclk_auto_last_rx_ms)=0u;
      THR_RF_F(svcclk_auto_inflight)=false;
    }
    if (THR_RF_F(svcclk_auto_inflight)) {
      // Preserve an already physically sent request until its own
      // 240s observer expires. No retry or lease theft.
      if (!epoch || !THR_RF_F(write_active) || THR_RF_F(write_stage)!=40u ||
          THR_RF_F(main01_m6_session_epoch)!=epoch ||
          THR_RF_F(main01_native_accepted_epoch)!=epoch ||
          THR_RF_F(native_app_times)[3]!=epoch ||
          (THR_RF_F(svcclk_auto_request_ms)!=0u &&
           uint32_t(t-THR_RF_F(svcclk_auto_request_ms))>300000u)) {
        THR_RF_F(svcclk_auto_inflight)=false;
        ESP_LOGW("service_clock","[Service-dev006] AUTO_CLOCK_READ_EXPIRED_OR_EPOCH_LOST noRetry=1 noTX=1");
      }
      return;
    }
    if (!epoch || !THR_RF_F(write_active) || THR_RF_F(write_stage)!=40u ||
        THR_RF_F(main01_m6_session_state)!=5u ||
        THR_RF_F(main01_m6_session_epoch)!=epoch ||
        THR_RF_F(main01_native_accepted_epoch)!=epoch ||
        THR_RF_F(native_app_times)[0]!=epoch ||
        THR_RF_F(main01_cm930_shadow_epoch)!=epoch ||
        THR_RF_F(main01_cm930_shadow_version)!=242u ||
        (THR_RF_F(main01_cm930_shadow_state)!=1u && THR_RF_F(main01_cm930_shadow_state)!=2u) ||
        !THR_RF_F(write_runtime_fc16_ack_count) ||
        !THR_RF_F(write_runtime_0708_reply_count) ||
        THR_RF_F(svcclk_state)==1u || THR_RF_F(svcclk_state)==2u ||
        THR_RF_F(svcclk_state)==3u || THR_RF_F(svcclk_state)==7u ||
        THR_RF_F(native_app_times)[1]!=0u ||
        THR_RF_F(native_app_flags)[0] ||
        THR_RF_F(native_app_masks)[2]!=0u ||
        THR_RF_F(main01_m3_refresh_armed_ms)!=0u ||
        THR_RF_F(main01_m6_refresh_active) ||
        THR_RF_F(c5ds_cal_auto_waiting) ||
        THR_RF_F(native_transaction_state)[0]!=0u ||
        THR_RF_F(native_transaction_state)[1]!=0u ||
        THR_RF_F(write_write_state)!=0u ||
        THR_RF_F(write_pending_valid) || THR_RF_F(write_dirty_mask)!=0u ||
        0u!=0u || THR_RF_F(exp379_dirty_mask)!=0u ||
        false || false ||
        THR_RF_F(write_recovery_in_progress) || THR_RF_F(write_hot_rejoin_in_progress) ||
        THR_RF_F(write_hot_rejoin_wait_runtime) ||
        THR_RF_F(thermia_last_valid_frame_ms)==0u ||
        uint32_t(t-THR_RF_F(thermia_last_valid_frame_ms))>=2000u ||
        THR_RF_F(thermia_parser_resync_count)!=THR_RF_F(write_resync_baseline) ||
        THR_RF_F(thermia_rx_buffer_drop_count)!=THR_RF_F(write_drop_baseline) ||
        THR_RF_F(s92_v5_crc_shadow_disagreements)!=0u)
      return;
    if(!admit_read(2u))return; // clock / 0410 / calendar
    // A fresh native page from any legitimate source counts. No request
    // merely to repaint the text sensor, and no back-to-back polls.
    constexpr unsigned base=unsigned(0x06EAu-0x03E8u);
    if (THR_RF_F(native_register_metadata)[0][base]!=0u &&
        THR_RF_F(native_register_metadata)[1][base]==epoch &&
        uint32_t(t-THR_RF_F(native_register_metadata)[0][base])<240000u) return;
    if (THR_RF_F(svcclk_auto_last_attempt_ms)!=0u &&
        uint32_t(t-THR_RF_F(svcclk_auto_last_attempt_ms))<240000u) return;
    const uint64_t scope=uint64_t(1)<<23; // OEM 930 W2 bit13, 06EA/7.
#if defined(THERMIA_REFRESH_MIGRATION)
    THR_RF_F(native_app_transition)(0u /* PREPARE */,scope,0u,0u,THR_RF_F(native_app_masks),THR_RF_F(native_app_times),THR_RF_F(native_app_phase),THR_RF_F(native_app_flags),THR_RF_F(main01_m6_app_page_ms));
    THR_RF_F(native_app_transition)(1u /* ARM */,0u,epoch,t?t:1u,THR_RF_F(native_app_masks),THR_RF_F(native_app_times),THR_RF_F(native_app_phase),THR_RF_F(native_app_flags),THR_RF_F(main01_m6_app_page_ms));
#else
    THR_RF_F(native_app_event)(thermia_ctx.runtime.refresh,::thermia_clean::read_transaction::AppEvent::Prepare,scope,0u,0u);
    THR_RF_F(native_app_event)(thermia_ctx.runtime.refresh,::thermia_clean::read_transaction::AppEvent::Arm,0u,epoch,t?t:1u);
#endif
    THR_RF_F(svcclk_auto_request_ms)=t?t:1u;
    THR_RF_F(svcclk_auto_last_attempt_ms)=t?t:1u;
    THR_RF_F(svcclk_auto_inflight)=true;
    ESP_LOGW("service_clock","[Service-dev006] AUTO_CLOCK_READ_ARM W2bit13=1 existingS92=1 userWrite=0 noDirectTX=1");
  }();
}
// dhw: retained original observer and scheduling policy.
static uint32_t last_dhw=0u;
if(!last_dhw || uint32_t(tick-last_dhw)>=5000u){
  last_dhw=tick?tick:1u;
  [&](){
    const uint32_t now=millis(), epoch=THR_RF_F(write_arm_ms);
    const bool qualified=epoch && THR_RF_F(write_active) && THR_RF_F(write_stage)==40u &&
      THR_RF_F(main01_m6_session_state)==5u &&
      THR_RF_F(main01_m6_session_epoch)==epoch &&
      THR_RF_F(main01_native_accepted_epoch)==epoch &&
      THR_RF_F(native_app_times)[0]==epoch &&
      THR_RF_F(write_config_synced);
    // Never carry a physical read proof over to a new session. Existing
    // S92 session teardown owns all its application ledger state.
    if(!qualified) {
      if(THR_RF_O(svc5_0410_auto_enabled).state) {
        THR_RF_O(svc5_0410_auto_enabled).publish_state(false);
        THR_RF_O(svc5_0410_status).publish_state("PAUSED / native session no longer qualified; read-only AUTO will requalify");
      }
      THR_RF_F(svc9_0410_auto_pending)=false;
      return;
    }
    if(THR_RF_O(svc5_0410_auto_enabled).state &&
       THR_RF_F(svc8_0410_continuity_epoch)!=epoch) {
      THR_RF_O(svc5_0410_auto_enabled).publish_state(false);
      THR_RF_F(svc9_0410_auto_pending)=false;
      THR_RF_O(svc5_0410_status).publish_state("PAUSED / 0410 proof belongs to other session; requalify automatically");
    }
    if(THR_RF_F(svc5_0410_lockout)) return;

    // Physical ACK is source-credit only. Qualify session continuation
    // from two *later* actually served native 0708 responses and idle
    // owner ledger, with RX and peer/CRC guard baselines intact.
    if(THR_RF_F(svc8_0410_owned_ack_epoch)==epoch &&
       THR_RF_F(svc8_0410_owned_ack_ms)!=0u &&
       THR_RF_F(svc8_0410_continuity_epoch)!=epoch &&
       THR_RF_F(native_app_masks)[2]==0u &&
       !THR_RF_F(native_app_flags)[0] &&
       !THR_RF_F(native_app_times)[1] &&
       THR_RF_F(write_runtime_0708_reply_count)>=THR_RF_F(svc8_0410_0708_baseline)+2u &&
       uint32_t(now-THR_RF_F(svc8_0410_owned_ack_ms))<240000u &&
       THR_RF_F(thermia_rx_buffer_drop_count)==THR_RF_F(write_drop_baseline) &&
       THR_RF_F(thermia_parser_resync_count)==THR_RF_F(write_resync_baseline) &&
       THR_RF_F(s92_v5_crc_shadow_disagreements)==0u &&
       THR_RF_F(write_peer_fc16_ack_count)==0u) {
      THR_RF_F(svc8_0410_continuity_epoch)=epoch;
      ESP_LOGW("thermia_service","[SVC12] 0410_POST_ACK_0708_VERIFIED epoch=%u replies=%u READ_ONLY=1",
        unsigned(epoch),unsigned(THR_RF_F(write_runtime_0708_reply_count)));
    }
    const uint32_t seen=THR_RF_F(svc5_0410_22_rx_ms);
    const bool fresh_this_epoch=seen!=0u && THR_RF_F(native_stamp_since_floor)(seen,THR_RF_F(native_session_order_floor),millis()) &&
      uint32_t(now-seen)<150000u && THR_RF_F(svc8_0410_owned_ack_epoch)==epoch &&
      THR_RF_F(svc8_0410_owned_ack_ms) && uint32_t(now-THR_RF_F(svc8_0410_owned_ack_ms))<150000u;
    const uint32_t attempt=THR_RF_F(svc5_0410_request_epoch)==epoch?THR_RF_F(svc5_0410_last_request_ms):0u;
    if(attempt && THR_RF_F(svc5_0410_request_epoch)==epoch &&
       seen!=0u && int32_t(seen-attempt)>=0 &&
       seen!=THR_RF_F(svc5_0410_last_accepted_rx_ms)) {
      THR_RF_F(svc5_0410_last_accepted_rx_ms)=seen;
      (void)0;
    }

    // One complete controller page + physical owner ACK + two later
    // native replies is needed for EVERY automatic cycle, including
    // the first, automatically triggered bootstrap read.
    if(THR_RF_F(svc9_0410_auto_pending)) {
      const uint32_t started=THR_RF_F(svc9_0410_auto_started_ms);
      const bool page=seen && int32_t(seen-started)>=0 &&
        THR_RF_F(svc5_0410_request_epoch)==epoch;
      const bool ack=THR_RF_F(svc8_0410_owned_ack_epoch)==epoch &&
        THR_RF_F(svc8_0410_owned_ack_ms)!=0u &&
        int32_t(THR_RF_F(svc8_0410_owned_ack_ms)-started)>=0;
      const bool resumed=ack &&
        THR_RF_F(write_runtime_0708_reply_count)>=THR_RF_F(svc8_0410_0708_baseline)+2u;
      const bool closed=THR_RF_F(native_app_masks)[2]==0u &&
        !THR_RF_F(native_app_flags)[0] && !THR_RF_F(native_app_times)[1];
      const bool safe=THR_RF_F(thermia_rx_buffer_drop_count)==THR_RF_F(write_drop_baseline) &&
        THR_RF_F(thermia_parser_resync_count)==THR_RF_F(write_resync_baseline) &&
        THR_RF_F(s92_v5_crc_shadow_disagreements)==0u &&
        THR_RF_F(write_peer_fc16_ack_count)==0u;
      if(page && ack && resumed && closed && safe &&
         THR_RF_F(svc8_0410_continuity_epoch)==epoch) {
        const bool bootstrap=!THR_RF_O(svc5_0410_auto_enabled).state;
        THR_RF_F(svc9_0410_auto_pending)=false;
        THR_RF_F(svc9_0410_auto_success_ms)=now?now:1u;
        THR_RF_F(svc9_0410_auto_success_epoch)=epoch;
        ++THR_RF_F(svc9_0410_auto_success_count);
        if(bootstrap) {
          THR_RF_O(svc5_0410_auto_enabled).publish_state(true);
          THR_RF_O(svc5_0410_status).publish_state(
            "AUTO STARTUP / COMPLETE / POSITIVE / 0410/22 + S92 ACK + 2 later 0708 / periodic READ ENABLED");
          ESP_LOGW("thermia_service","[SVC12] AUTO_0410_BOOTSTRAP_COMPLETE epoch=%u periodic=ON NO_SETTING_TX=1",unsigned(epoch));
        } else {
          THR_RF_O(svc5_0410_status).publish_state(
            "AUTO / COMPLETE / POSITIVE / 0410/22 + S92 ACK + 2 later 0708 / NO SETTING WRITE");
          ESP_LOGW("thermia_service","[SVC12] AUTO_0410_COMPLETE_POSITIVE count=%u epoch=%u READ_ONLY=1",
            unsigned(THR_RF_F(svc9_0410_auto_success_count)),unsigned(epoch));
        }
      } else if(uint32_t(now-started)>=240000u) {
        THR_RF_F(svc9_0410_auto_pending)=false;
        THR_RF_F(svc5_0410_lockout)=true;
        THR_RF_O(svc5_0410_auto_enabled).publish_state(false);
        THR_RF_O(svc5_0410_status).publish_state(
          "AUTO / COMPLETE / INCONCLUSIVE / 0410/22 + ACK + 2 later 0708 NOT proven; LOCKOUT until ESP restart");
        ESP_LOGW("thermia_service","[SVC12] AUTO_0410_NO_PROOF_ABORT no retry NO_SETTING_TX=1");
        return;
      }
      if(THR_RF_F(svc9_0410_auto_pending)) return;
    }
    if(!admit_read(2u))return; // clock / 0410 / calendar
#if !defined(THERMIA_REFRESH_MIGRATION) || defined(THERMIA_SERVICE_MIGRATION)
    // SVC13: auto-read is deferred while the one-user-started 041D
    // transaction owns its readback/restore sequence (max 120s).
    if(THR_RF_F(native_service_transaction_busy)(THR_RF_F(svc13_state)) ||
       (THR_RF_F(svc46_count) && !THR_RF_F(svc40_wait_ms))) return;
#endif
    // No scheduled read until this same session passed full automatic
    // post-ACK proof. Use the existing guarded read action for startup.
    if(!THR_RF_O(svc5_0410_auto_enabled).state) {
      if(THR_RF_F(svc12_0410_bootstrap_epoch)==epoch) return;
      // Read only on the CM930 2.4.2 profile already qualified by RX.
      if(THR_RF_F(main01_cm930_shadow_epoch)!=epoch ||
         THR_RF_F(main01_cm930_shadow_version)!=242u ||
         !(THR_RF_F(main01_cm930_shadow_state)==1u || THR_RF_F(main01_cm930_shadow_state)==2u) ||
         !THR_RF_F(write_runtime_0708_reply_count) ||
         !THR_RF_F(write_runtime_fc16_ack_count)) return;
      if(THR_RF_F(c5ds_cal_auto_waiting) || THR_RF_F(native_app_times)[1] ||
         THR_RF_F(native_app_flags)[0] || THR_RF_F(native_app_masks)[2] ||
         THR_RF_F(main01_m6_refresh_active) || THR_RF_F(main01_m3_refresh_armed_ms) ||
         THR_RF_F(write_recovery_in_progress) || THR_RF_F(write_hot_rejoin_in_progress)) return;
      const uint32_t before=THR_RF_F(svc5_0410_requests);
      THR_RF_O(svc5_0410_read_once).press(); // existing S92 W3 bit2 only
      if(THR_RF_F(svc5_0410_requests)!=before) {
        THR_RF_F(svc12_0410_bootstrap_epoch)=epoch;
        THR_RF_F(svc9_0410_auto_pending)=true;
        THR_RF_F(svc9_0410_auto_started_ms)=now?now:1u;
        THR_RF_O(svc5_0410_status).publish_state(
          "AUTO STARTUP / 0410 read armed; verify exact FC16 + S92 ACK + 2 native 0708");
        ESP_LOGW("thermia_service","[SVC12] AUTO_0410_BOOTSTRAP_ARMED epoch=%u READ_ONLY=1",unsigned(epoch));
      }
      return;
    }
    if(THR_RF_F(svc8_0410_continuity_epoch)!=epoch) return;
#if defined(THERMIA_REFRESH_MIGRATION)
    if(fresh_this_epoch) return;
    if(attempt && uint32_t(now-attempt)<150000u) return;
#else
    if(fresh_this_epoch && !THR_RF_F(svc40_wait_ms)) return;
    if(attempt && uint32_t(now-attempt)<(THR_RF_F(svc40_wait_ms)?30000u:150000u)) return;
#endif
    if(attempt && (!seen || int32_t(seen-attempt)<0) &&
       uint32_t(now-attempt)<300000u) return;
    if(THR_RF_F(c5ds_cal_auto_waiting) || THR_RF_F(native_app_times)[1] ||
       THR_RF_F(native_app_flags)[0] || THR_RF_F(native_app_masks)[2] ||
       THR_RF_F(main01_m6_refresh_active) || THR_RF_F(main01_m3_refresh_armed_ms)) return;
    const uint32_t before=THR_RF_F(svc5_0410_requests);
    THR_RF_O(svc5_0410_read_once).press(); // same S92 guarded owner, no extra TX
    if(THR_RF_F(svc5_0410_requests)!=before) {
      THR_RF_F(svc9_0410_auto_pending)=true;
      THR_RF_F(svc9_0410_auto_started_ms)=now?now:1u;
      ESP_LOGW("thermia_service","[SVC12] AUTO_0410_REQUEST_ARMED count=%u epoch=%u READ_ONLY=1",
        unsigned(THR_RF_F(svc5_0410_requests)),unsigned(epoch));
    }
  }();
}
// calendar: retained original observer and scheduling policy.
static uint32_t last_calendar=0u;
if(!last_calendar || uint32_t(tick-last_calendar)>=10000u){
  last_calendar=tick?tick:1u;
  [&](){
    if (!THR_RF_O(c5ds_cal_auto_enabled).state) return;
    if(THR_RF_F(svc22_delete_pending) && !THR_RF_F(c5ds_cal_auto_waiting))return;
    const uint32_t now=millis();
    const uint32_t epoch=THR_RF_F(write_arm_ms);
    if (THR_RF_F(c5ds_cal_auto_epoch)!=epoch) {
      THR_RF_F(c5ds_cal_auto_epoch)=epoch;
      THR_RF_F(c5ds_cal_auto_waiting)=false;
      THR_RF_F(c5ds_cal_auto_arm_ms)=0;
      THR_RF_F(c5ds_cal_auto_last_attempt_ms)=0;
      THR_RF_F(c5ds_cal_auto_lockout)=false;
      THR_RF_F(c5ds_cal_auto_recovery_used)=false;
    }
    if (!epoch || !THR_RF_F(write_active) || THR_RF_F(write_stage)!=40 ||
        THR_RF_F(main01_m6_session_epoch)!=epoch ||
        THR_RF_F(main01_native_accepted_epoch)!=epoch ||
        (THR_RF_F(main01_m6_session_state)!=4 && THR_RF_F(main01_m6_session_state)!=5)) return;
    const uint32_t page_ms[12]={
      THR_RF_F(native_cal_f1_rx_ms)[0u],THR_RF_F(native_cal_f1_rx_ms)[1u],THR_RF_F(native_cal_f1_rx_ms)[2u],
      THR_RF_F(c5do_evu1_rx_ms),THR_RF_F(c5do_evu2_rx_ms),THR_RF_F(c5do_evu3_rx_ms),
      THR_RF_F(c5do_silent1_rx_ms),THR_RF_F(c5do_silent2_rx_ms),THR_RF_F(c5do_silent3_rx_ms),
      THR_RF_F(c5do_reduct1_rx_ms),THR_RF_F(c5do_reduct2_rx_ms),THR_RF_F(c5do_reduct3_rx_ms)
    };
    if (THR_RF_F(c5ds_cal_auto_waiting)) {
      // CAL7: an arm revoked by the existing single S92 owner before
      // physical TX is NOT an incomplete calendar receipt. No extra
      // authorization or physical TX is granted by this distinction.
      if (THR_RF_F(native_app_phase)[0]==0u &&
          THR_RF_F(native_app_times)[1]==0u &&
          !THR_RF_F(native_app_flags)[0]) {
        THR_RF_F(c5ds_cal_auto_waiting)=false;
        THR_RF_F(c5ds_cal_auto_arm_ms)=0u;
        ESP_LOGW("main01_m6","[CAL7] AUTO_CAL_ARM_REVOKED_UNSENT / no receipt failure counted / normal 180s spacing retained");
        return;
      }
      bool complete=true;
      for (unsigned i=0;i<12;++i) {
        if (!THR_RF_F(native_stamp_since_floor)(page_ms[i],THR_RF_F(native_session_order_floor),now) ||
            !THR_RF_F(native_receipt_order)(page_ms[i],THR_RF_F(c5ds_cal_auto_arm_ms),now,604800000u,false)) {
          complete=false;break;
        }
      }
      if (complete && THR_RF_F(native_app_phase)[0]==2u &&
          THR_RF_F(native_app_times)[3]==epoch &&
          THR_RF_F(native_app_masks)[0]!=0 &&
          THR_RF_F(native_app_masks)[2]==0) {
        THR_RF_F(c5ds_cal_auto_waiting)=false;
        THR_RF_F(c5ds_cal_auto_recovery_used)=false;
        ESP_LOGW("main01_m6","[CAL5] AUTO_CAL_TWELVE_OWNED_ACKED / next cycle after original 200s freshness threshold");
      } else if (now-THR_RF_F(c5ds_cal_auto_arm_ms)>=240000UL) {
        // Never charge an unsent authorization failure as a received
        // incomplete read, including one revoked by S92 at a real 0708.
        if (THR_RF_F(native_app_phase)[0]==0u &&
            !THR_RF_F(native_app_flags)[0] &&
            THR_RF_F(native_app_times)[1]==0u) {
          THR_RF_F(c5ds_cal_auto_waiting)=false;
          THR_RF_F(c5ds_cal_auto_arm_ms)=0u;
          ESP_LOGW("main01_m6","[CAL7] AUTO_CAL_NO_PHYSICAL_TX / no lockout / spacing retained");
          return;
        }
        // A real expired/incomplete owned receipt can be retried ONCE using
        // the same guarded calendar button, 180s spacing and future 0708.
        // Never retry while the old TX lease or receipt observation is active.
        const bool closed=THR_RF_F(native_app_phase)[0]==3u ||
          (THR_RF_F(native_app_phase)[0]==0u &&
           !THR_RF_F(native_app_flags)[0] && !THR_RF_F(native_app_times)[1]);
        if (!closed) return;  // let the sole M6 owner expire its observer first
        THR_RF_F(c5ds_cal_auto_waiting)=false;
        if (!THR_RF_F(c5ds_cal_auto_recovery_used)) {
          THR_RF_F(c5ds_cal_auto_recovery_used)=true;
          ESP_LOGW("main01_m6","[CAL5] AUTO_CAL_INCOMPLETE recovery=ONE_MORE_SCOPED_CYCLE after180s / normalOwnerGuards / noDirectTX");
        } else {
          THR_RF_F(c5ds_cal_auto_lockout)=true;
          ESP_LOGE("main01_m6","[CAL5] AUTO_CAL_SECOND_INCOMPLETE / LOCKOUT / HA OFF-ON rearms / noBusTX");
        }
      }
      return;
    }
    if(!admit_read(2u))return; // clock / 0410 / calendar
#if defined(THERMIA_REFRESH_MIGRATION) && !defined(THERMIA_SERVICE_MIGRATION)
    if (THR_RF_F(c5ds_cal_auto_lockout)) return;
#else
    if (THR_RF_F(c5ds_cal_auto_lockout) || THR_RF_F(svc46_count) || THR_RF_F(svc13_state)==9u ||
        (THR_RF_F(svc13_state)>=1u && THR_RF_F(svc13_state)<=6u)) return;
#endif
    uint32_t oldest_age=0;
    for (unsigned i=0;i<12;++i) {
      if (!THR_RF_F(native_stamp_since_floor)(page_ms[i],THR_RF_F(native_session_order_floor),now)) {
        oldest_age=0xFFFFFFFFUL;break; // prior-session calendar page is NOT current owner evidence
      }
      const uint32_t age=now-page_ms[i];
      if (age>oldest_age) oldest_age=age;
    }
    // Reuse a fresh manual-cycle snapshot instead of requesting again.
    if (oldest_age<200000UL) return;
    if (THR_RF_F(c5ds_cal_auto_last_attempt_ms) &&
        now-THR_RF_F(c5ds_cal_auto_last_attempt_ms)<180000UL) return;
    if (THR_RF_F(native_app_times)[1] || THR_RF_F(native_app_flags)[0] ||
        THR_RF_F(main01_m3_refresh_armed_ms) || THR_RF_F(main01_m6_refresh_active) ||
        THR_RF_F(c5dk_auto_current_pending_kind)!=0) return;
    // Delegate every eligibility check, 12s arm and six-bit selector to
    // the UNMODIFIED, previously user-operated C5DS calendar button.
    THR_RF_O(c5ds_calendar_manual_read).press();
    if (THR_RF_F(native_app_times)[1] &&
        THR_RF_F(native_app_times)[3]==epoch) {
      THR_RF_F(c5ds_cal_auto_arm_ms)=THR_RF_F(native_app_times)[1];
      THR_RF_F(c5ds_cal_auto_last_attempt_ms)=now;
      THR_RF_F(c5ds_cal_auto_waiting)=true;
      ESP_LOGW("main01_m6","[C5DS-CAL4] AUTO_CAL_SCOPED_ARM future0708Only=1 singleAttempt=1 / noNewTXPath");
    }
  }();
}
// Dev034: all 12 scoped Service pages, one outstanding; master switch and all owner guards retained.
[&](){
  const uint32_t now=millis(),epoch=THR_RF_F(write_arm_ms);
  const auto starts=[&](){ std::array<uint16_t,12> v{}; for(unsigned i=0;i<v.size();++i)v[i]=THR_RF_F(native_app_page_starts)[THR_RF_F(native_service_page_indices)[i]]; return v; }();
  const auto counts=[&](){ std::array<uint8_t,12> v{}; for(unsigned i=0;i<v.size();++i)v[i]=THR_RF_F(native_app_page_counts)[THR_RF_F(native_service_page_indices)[i]]; return v; }();
  const auto &indices=THR_RF_F(native_service_page_indices);
  const auto source_fresh=[&](unsigned k,uint32_t age,uint32_t since)->bool {
    const unsigned base=starts[k]-0x03E8u;
#if defined(THERMIA_REFRESH_MIGRATION)
    const uint32_t t=THR_RF_F(native_register_metadata)[0][base];
    if(!t || uint32_t(now-t)>age || int32_t(t-since)<0)return false;
    for(unsigned j=0;j<counts[k];++j)
      if(THR_RF_F(native_register_metadata)[0][base+j]!=t || THR_RF_F(native_register_metadata)[1][base+j]!=epoch)return false;
    return true;
#else
    return read_lifecycle::coherent_page(THR_RF_F(native_register_metadata)[0],THR_RF_F(native_register_metadata)[1],base,counts[k],now,age,since,epoch);
#endif
  };
#if defined(THERMIA_SERVICE_MIGRATION)
  auto& maintenance=::thermia_clean::read_lifecycle::service_refresh_policy();
  const bool manual_pending=THR_RF_F(svc22_delete_pending) || THR_RF_F(cal32_batch_active) || THR_RF_F(w2r56_batch_active) ||
    std::any_of(THR_RF_F(w2r78_queue_descriptor).begin(),THR_RF_F(w2r78_queue_descriptor).end(),[](auto d){return d!=0u;}) ||
    (THR_RF_F(svc13_state)==9u && THR_RF_F(svc13_epoch)==epoch) || THR_RF_F(svc46_count) || THR_RF_F(svc40_wait_ms);
#endif
  if(THR_RF_F(svc28_epoch)!=epoch){
    if(THR_RF_F(svc28_index)<12u)THR_RF_F(svc28_failed)|=uint16_t(1u<<THR_RF_F(svc28_index));
    THR_RF_F(svc28_index)=255u;THR_RF_F(svc28_ledger_index)=255u;THR_RF_F(svc28_epoch)=epoch;
    THR_RF_F(svc28_confirmed)=0u;THR_RF_F(svc28_cursor)=0u;THR_RF_F(svc28_last_end_ms)=0u;
    // Do not carry retry eligibility into a new session. Existing held pages
    // remain quarantined until explicit OFF/ON, as in the original policy.
#if defined(THERMIA_SERVICE_MIGRATION)
    maintenance.reset();
#endif
  }
  if(THR_RF_F(svc28_index)<12u){
    const unsigned k=THR_RF_F(svc28_index),idx=indices[k];
    const uint64_t scope=uint64_t(1)<<idx;
    const uint32_t sent=THR_RF_F(native_app_times)[2];
    const bool ours=epoch && THR_RF_F(native_app_times)[3]==epoch &&
      THR_RF_F(native_app_masks)[0]==scope
#if defined(THERMIA_SERVICE_MIGRATION)
      && THR_RF_F(native_app_times)[0]==epoch && THR_RF_F(svc28_epoch)==epoch &&
      THR_RF_F(svc28_ledger_index)==idx && THR_RF_F(svc28_arm_ms) &&
      (!THR_RF_F(native_app_times)[1] || THR_RF_F(native_app_times)[1]==THR_RF_F(svc28_arm_ms)) &&
      (!sent || int32_t(sent-THR_RF_F(svc28_arm_ms))>=0)
#endif
      ;
    const bool receipt=ours && THR_RF_F(native_app_phase)[0]==2u &&
      THR_RF_F(native_app_masks)[2]==0u && sent && int32_t(sent-THR_RF_F(svc28_arm_ms))>=0 &&
      THR_RF_F(main01_m6_app_page_ms).size()==39u && THR_RF_F(main01_m6_app_page_ms)[idx] &&
      int32_t(THR_RF_F(main01_m6_app_page_ms)[idx]-sent)>=0;
    if(receipt && source_fresh(k,30000u,sent)){
      THR_RF_F(svc28_confirmed)|=uint16_t(1u<<k);
#if defined(THERMIA_SERVICE_MIGRATION)
      maintenance.success(k);THR_RF_F(svc28_failed)&=~uint16_t(1u<<k);
#endif
      THR_RF_F(svc28_last_end_ms)=now;THR_RF_F(svc28_index)=255u;THR_RF_F(svc28_ledger_index)=255u;
      ESP_LOGW("svc28","PAGE_CONFIRMED %04X/%u exact owned FC16 and current source / no setting TX",unsigned(starts[k]),unsigned(counts[k]));
      return;
    }
    const bool qualified=epoch && THR_RF_F(write_active) && THR_RF_F(write_stage)==40u &&
      THR_RF_F(main01_native_accepted_epoch)==epoch && !THR_RF_F(w2r36_abort_latched);
#if !defined(THERMIA_REFRESH_MIGRATION) || defined(THERMIA_SERVICE_MIGRATION)
    // DEV045: a queued explicit Service edit must not deadlock with an
    // UNSENT extended automatic read. Only retire our exact unsent ledger;
    // a transmitted request keeps its original receipt/timeout path.
#if defined(THERMIA_SERVICE_MIGRATION)
    if(qualified && ours && manual_pending &&
#else
    if(qualified && ours && THR_RF_F(svc13_state)==9u && THR_RF_F(svc13_epoch)==epoch &&
#endif
       THR_RF_F(svc28_epoch)==epoch && THR_RF_F(svc28_ledger_index)==idx &&
       THR_RF_F(native_app_times)[0]==epoch && THR_RF_F(native_app_times)[1]==THR_RF_F(svc28_arm_ms) &&
       THR_RF_F(svc28_arm_ms)!=0u && !sent && !THR_RF_F(native_app_flags)[0] &&
       THR_RF_F(native_app_phase)[1]==0u && THR_RF_F(native_app_phase)[0]==0u &&
       THR_RF_F(native_app_masks)[2]==scope) {
      #if defined(THERMIA_REFRESH_MIGRATION)
      THR_RF_F(native_app_transition)(8u /* DEFER_UNSENT_SERVICE */,scope,epoch,THR_RF_F(svc28_arm_ms),THR_RF_F(native_app_masks),THR_RF_F(native_app_times),THR_RF_F(native_app_phase),THR_RF_F(native_app_flags),THR_RF_F(main01_m6_app_page_ms));
#else
      THR_RF_F(native_app_event)(thermia_ctx.runtime.refresh,::thermia_clean::read_transaction::AppEvent::DeferUnsentService,0u,0u,0u);
#endif
#if defined(THERMIA_SERVICE_MIGRATION)
      // Do not release our local bookkeeping unless the actual ledger retired.
      if(THR_RF_F(native_app_times)[1] || THR_RF_F(native_app_masks)[0] || THR_RF_F(native_app_masks)[2])return;
#endif
      THR_RF_F(svc28_cursor)=uint8_t(k); // defer, not a failed read; revisit after the write
      THR_RF_F(svc28_last_end_ms)=now;THR_RF_F(svc28_index)=255u;THR_RF_F(svc28_ledger_index)=255u;
      ESP_LOGW("svc28","[SVC45] UNSENT_READ_DEFERRED_FOR_MANUAL_WRITE page=%04X / no TX / resume when idle",unsigned(starts[k]));
      return;
    }
#endif
    const bool expired=sent && ours && int32_t(sent-THR_RF_F(svc28_arm_ms))>=0 ?
      uint32_t(now-sent)>21000u : uint32_t(now-THR_RF_F(svc28_arm_ms))>30000u;
    // Never steal another owner's ledger. Retire only our exact generation.
    if(!qualified || !ours || expired || (!THR_RF_O(svc28_refresh_enable).state && !sent)){
      if(ours){
#if defined(THERMIA_REFRESH_MIGRATION)
        THR_RF_F(native_app_transition)(3u /* STOP_TX */,0u,0u,0u,THR_RF_F(native_app_masks),THR_RF_F(native_app_times),THR_RF_F(native_app_phase),THR_RF_F(native_app_flags),THR_RF_F(main01_m6_app_page_ms));
        THR_RF_F(native_app_transition)(30u /* CLEAR_REQUESTED_SCOPE */,0u,0u,0u,THR_RF_F(native_app_masks),THR_RF_F(native_app_times),THR_RF_F(native_app_phase),THR_RF_F(native_app_flags),THR_RF_F(main01_m6_app_page_ms));
        THR_RF_F(native_app_transition)(25u /* RECEIPT_EXPIRED */,0u,0u,0u,THR_RF_F(native_app_masks),THR_RF_F(native_app_times),THR_RF_F(native_app_phase),THR_RF_F(native_app_flags),THR_RF_F(main01_m6_app_page_ms));
#else
        THR_RF_F(native_app_event)(thermia_ctx.runtime.refresh,::thermia_clean::read_transaction::AppEvent::StopTx,0u,0u,0u);
        THR_RF_F(native_app_event)(thermia_ctx.runtime.refresh,::thermia_clean::read_transaction::AppEvent::ClearRequestedScope,0u,0u,0u);
        THR_RF_F(native_app_event)(thermia_ctx.runtime.refresh,::thermia_clean::read_transaction::AppEvent::ReceiptExpired,0u,0u,0u);
#endif
      }
#if defined(THERMIA_SERVICE_MIGRATION)
      if(qualified && ours && expired && THR_RF_O(svc28_refresh_enable).state)
        maintenance.fail(k,now,sent!=0u,THR_RF_F(svc28_failed));
      else if(qualified && THR_RF_O(svc28_refresh_enable).state && sent && int32_t(sent-THR_RF_F(svc28_arm_ms))>=0)
        THR_RF_F(svc28_failed)|=uint16_t(1u<<k); // uncertain ownership: no automatic retry
#else
      if(qualified && THR_RF_O(svc28_refresh_enable).state && sent && int32_t(sent-THR_RF_F(svc28_arm_ms))>=0)THR_RF_F(svc28_failed)|=uint16_t(1u<<k);
#endif
      THR_RF_F(svc28_last_end_ms)=now;THR_RF_F(svc28_index)=255u;THR_RF_F(svc28_ledger_index)=255u;
      ESP_LOGW("svc28","PAGE_INCOMPLETE %04X / generation closed; next independent page may proceed",unsigned(starts[k]));
    }
    return;
  }
#if defined(THERMIA_REFRESH_MIGRATION)
  if(!THR_RF_O(svc28_refresh_enable).state || !epoch || !THR_RF_F(write_active) || THR_RF_F(write_stage)!=40u ||
#else
  if((THR_RF_F(svc46_count) && !THR_RF_F(svc40_wait_ms)) || !THR_RF_O(svc28_refresh_enable).state || !epoch || !THR_RF_F(write_active) || THR_RF_F(write_stage)!=40u ||
#endif
     !THR_RF_F(write_config_synced) || THR_RF_F(main01_m6_session_state)!=5u || THR_RF_F(main01_m6_session_epoch)!=epoch ||
     THR_RF_F(main01_native_accepted_epoch)!=epoch || THR_RF_F(native_app_times)[0]!=epoch ||
     THR_RF_F(main01_cm930_shadow_epoch)!=epoch || THR_RF_F(main01_cm930_shadow_version)!=242u ||
     (THR_RF_F(main01_cm930_shadow_state)!=1u && THR_RF_F(main01_cm930_shadow_state)!=2u) ||
     THR_RF_F(w2r36_abort_latched) || !THR_RF_F(write_runtime_fc16_ack_count) || !THR_RF_F(write_runtime_0708_reply_count) ||
     !THR_RF_F(thermia_last_valid_frame_ms) || uint32_t(now-THR_RF_F(thermia_last_valid_frame_ms))>=2000u ||
     THR_RF_F(thermia_rx_buffer_drop_count)!=THR_RF_F(write_drop_baseline) || THR_RF_F(thermia_parser_resync_count)!=THR_RF_F(write_resync_baseline) ||
     THR_RF_F(s92_v5_crc_shadow_disagreements) || THR_RF_F(s92_v5_ambiguous_count) ||
     THR_RF_F(write_runtime_unknown_fc16_count) || THR_RF_F(write_runtime_unknown_fc03_count) ||
     THR_RF_F(write_peer_fc17_count) || THR_RF_F(write_peer_fc16_ack_count) ||
     THR_RF_F(native_app_times)[1] || THR_RF_F(native_app_flags)[0] || THR_RF_F(native_app_masks)[2] ||
     THR_RF_F(main01_m6_refresh_active) || THR_RF_F(main01_m3_refresh_armed_ms) || THR_RF_F(c5ds_cal_auto_waiting) || THR_RF_F(w104_paged_active) ||
     THR_RF_F(svc9_0410_auto_pending) || THR_RF_F(svcclk_auto_inflight) || THR_RF_F(svcclk_daily_pending) ||
#if !defined(THERMIA_REFRESH_MIGRATION) || defined(THERMIA_SERVICE_MIGRATION)
     THR_RF_F(native_service_transaction_busy)(THR_RF_F(svc13_state)) ||
#endif
     (THR_RF_F(svcclk_state)!=0u && THR_RF_F(svcclk_state)!=4u && THR_RF_F(svcclk_state)!=5u) ||
     THR_RF_F(write_write_state) || THR_RF_F(write_pending_valid) || THR_RF_F(write_dirty_mask) || THR_RF_F(write_delayed_refresh_pending) ||
     THR_RF_F(native_transaction_state)[0] || THR_RF_F(w1_curve_armed) || THR_RF_F(w2_curve_desired_pending) ||
     0u || THR_RF_F(exp452_state) || 0u || THR_RF_F(exp379_dirty_mask) || false || false ||
     THR_RF_F(write_recovery_in_progress) || THR_RF_F(write_hot_rejoin_in_progress) || THR_RF_F(write_hot_rejoin_wait_runtime) ||
     (THR_RF_F(write_resume_started) && !THR_RF_F(write_resume_done)))return;
#if defined(THERMIA_SERVICE_MIGRATION)
  if(manual_pending)return; // 0410 prerequisite is scheduled in its own lane above.
  maintenance.advance(now,THR_RF_F(svc28_failed));
#endif
  if(!admit_read(3u))return; // extended Service (active page handled above)
  // A due 0410 read gets the next free owner slot, not a preemption.
  if(!THR_RF_F(svc5_0410_lockout) &&
     ((!THR_RF_O(svc5_0410_auto_enabled).state && THR_RF_F(svc12_0410_bootstrap_epoch)!=epoch) ||
      (THR_RF_O(svc5_0410_auto_enabled).state && THR_RF_F(svc8_0410_continuity_epoch)==epoch)) &&
     (THR_RF_F(svc5_0410_request_epoch)!=epoch || !THR_RF_F(svc5_0410_last_request_ms) ||
#if defined(THERMIA_REFRESH_MIGRATION) && !defined(THERMIA_SERVICE_MIGRATION)
      uint32_t(now-THR_RF_F(svc5_0410_last_request_ms))>=150000u) &&
     (THR_RF_F(svc8_0410_owned_ack_epoch)!=epoch || !THR_RF_F(svc8_0410_owned_ack_ms) ||
#else
      uint32_t(now-THR_RF_F(svc5_0410_last_request_ms))>=(THR_RF_F(svc40_wait_ms)?30000u:150000u)) &&
     (THR_RF_F(svc40_wait_ms) || THR_RF_F(svc8_0410_owned_ack_epoch)!=epoch || !THR_RF_F(svc8_0410_owned_ack_ms) ||
#endif
      uint32_t(now-THR_RF_F(svc8_0410_owned_ack_ms))>=150000u || !THR_RF_F(svc5_0410_22_rx_ms) ||
      uint32_t(now-THR_RF_F(svc5_0410_22_rx_ms))>=150000u))return;
  // Leave time for ordinary write requests and the other proven read lanes.
  if(THR_RF_F(svc28_last_end_ms) && uint32_t(now-THR_RF_F(svc28_last_end_ms))<5000u)return;
  if(THR_RF_F(m6s_epoch)!=epoch || !THR_RF_F(m6s_oldest_ms) || uint32_t(now-THR_RF_F(m6s_oldest_ms))>=240000u)return;
#if defined(THERMIA_SERVICE_MIGRATION)
  const int selected=::thermia_clean::read_lifecycle::ServiceRefreshPolicy::oldest_due(THR_RF_F(svc28_cursor),THR_RF_F(svc28_failed),[&](unsigned k)->uint32_t {
    if(!source_fresh(k,0x7fffffffu,epoch))return 0xffffffffu;
    return uint32_t(now-THR_RF_F(native_register_metadata)[0][starts[k]-0x03E8u]);
  });
  if(selected>=0){const unsigned k=unsigned(selected),idx=indices[k];
#elif defined(THERMIA_REFRESH_MIGRATION)
  for(unsigned n=0;n<12u;++n){
    const unsigned k=(THR_RF_F(svc28_cursor)+n)%12u,idx=indices[k];
    if(THR_RF_F(svc28_failed)&(1u<<k))continue;
    if(source_fresh(k,210000u,epoch))continue;
#else
  const int selected=read_lifecycle::next_due(THR_RF_F(svc28_cursor),12u,THR_RF_F(svc28_failed),[&](unsigned k){return !source_fresh(k,210000u,epoch);});
  if(selected>=0){
    const unsigned k=unsigned(selected),idx=indices[k];
#endif
    const uint64_t scope=uint64_t(1)<<idx;
    THR_RF_F(svc28_index)=uint8_t(k);THR_RF_F(svc28_ledger_index)=uint8_t(idx);THR_RF_F(svc28_arm_ms)=now?now:1u;
    THR_RF_F(svc28_cursor)=uint8_t((k+1u)%12u);
#if defined(THERMIA_REFRESH_MIGRATION)
    THR_RF_F(native_app_transition)(0u /* PREPARE */,scope,0u,0u,THR_RF_F(native_app_masks),THR_RF_F(native_app_times),THR_RF_F(native_app_phase),THR_RF_F(native_app_flags),THR_RF_F(main01_m6_app_page_ms));
    THR_RF_F(native_app_transition)(1u /* ARM */,0u,epoch,THR_RF_F(svc28_arm_ms),THR_RF_F(native_app_masks),THR_RF_F(native_app_times),THR_RF_F(native_app_phase),THR_RF_F(native_app_flags),THR_RF_F(main01_m6_app_page_ms));
#else
    THR_RF_F(native_app_event)(thermia_ctx.runtime.refresh,::thermia_clean::read_transaction::AppEvent::Prepare,scope,0u,0u);
    THR_RF_F(native_app_event)(thermia_ctx.runtime.refresh,::thermia_clean::read_transaction::AppEvent::Arm,0u,epoch,THR_RF_F(svc28_arm_ms));
#endif
    ESP_LOGW("svc28","PAGE_ARM %04X/%u / exact native request / one physical poll / no setting TX",unsigned(starts[k]),unsigned(counts[k]));
    return;
  }
}();
#endif

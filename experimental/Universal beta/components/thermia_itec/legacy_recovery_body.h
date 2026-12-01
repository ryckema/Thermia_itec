// Private shared recovery statement body. Inactive at file scope; selected by the original profile.
#if defined(THERMIA_RECOVERY_ACTIVE)
// ===============================================================
// Thermia Write CONTROLLED CHANGE:
// Qualified retained stage40 -> existing fresh-session stage1 after
// >=5 s COMPLETE valid-bus silence. This block itself NEVER transmits.
// ===============================================================
// W2R52: true controller-only gap can occur while 0x0A continues.
// The ORIGINAL complete-bus-loss >=5s branch remains unchanged.
// Revoke stale owner even without an experiment arm; execute the
// original cold-return path only after explicit one-shot enable.
const bool w52_controller_only_gap=
  THR_RC_F(write_stage)==40 && THR_RC_F(write_active) &&
  THR_RC_F(main01_m6_session_state)==5u &&
  THR_RC_F(write_arm_ms)!=0u &&
  THR_RC_F(main01_native_accepted_epoch)==THR_RC_F(write_arm_ms) &&
  THR_RC_F(native_stamp_since_floor)(THR_RC_F(thermia_last_s02_ms),THR_RC_F(native_session_order_floor),now) &&
  (uint32_t)(now-THR_RC_F(thermia_last_s02_ms))>=5000UL &&
  THR_RC_F(thermia_last_s0a_ms)!=0u &&
  (uint32_t)(now-THR_RC_F(thermia_last_s0a_ms))<5000UL &&
  last!=0u && (uint32_t)(now-last)<5000UL &&
  THR_RC_F(write_runtime_last_service_ms)!=0u &&
  (uint32_t)(now-THR_RC_F(write_runtime_last_service_ms))>=5000UL;
if (w52_controller_only_gap &&
    !((THR_RC_F(svc16_auto_cold_armed) && !THR_RC_F(w2r36_abort_latched) && !THR_RC_F(svc32_peer_latched)) ||
      (THR_RC_O(w2r52_controller_gap_one_shot).state && THR_RC_F(w2r52_controller_gap_arm_ms)!=0u))) {
  // No new physical recovery path is authorized: stale owner and
  // cache must fail CLOSED immediately, leaving ordinary passive
  // RX and existing user manual rejoin available.
  m6_revoke_stop();
  THR_RC_O(thermia_write_active).publish_state(false);
  THR_RC_O(thermia_write_runtime_active_sensor).publish_state(false);
  THR_RC_O(thermia_write_status).publish_state("W2R52 / CONTROLLER 0x02 LOST / RX ONLY / ONE-SHOT NOT ARMED");
  THR_RC_O(thermia_write_stage_text).publish_state("stage 99 / controller-only gap / DE LOW");
  THR_RC_O(thermia_write_last_event).publish_state("0x02 and native DCM absent >=5s with room sensor active; owner revoked; no new TX");
  ESP_LOGE("thermia_write","\033[31m[W2R52] CONTROLLER_ONLY_GAP_OWNER_REVOKED no0x02=1 nativeIdle5s=1 room0AAlive=1 NO_TX DE_LOW\033[0m");
  return;
}
if (THR_RC_F(write_stage)==40 && last &&
    ((now-last)>=5000UL || w52_controller_only_gap)) {
  const uint8_t ws=THR_RC_F(write_write_state);
  const bool runtime_qualified=
    THR_RC_F(write_runtime_fc16_ack_count)>=1 &&
    THR_RC_F(write_runtime_0708_reply_count)>=1;
  // FIX31: ws=8 is *only* recoverable when it is the existing
  // manually armed four-CURRENT read; real setting transactions
  // still fail closed. Revoke that obsolete request before cold
  // controller return, with no physical TX or automatic retry.
  const bool read_only_refresh=ws==8 &&
    THR_RC_F(main01_m6_refresh_active) &&
    THR_RC_F(main01_m6_refresh_epoch)==THR_RC_F(write_arm_ms) &&
    THR_RC_F(write_arm_ms)!=0 && !THR_RC_F(write_pending_valid) &&
    THR_RC_F(write_dirty_mask)==0 && !THR_RC_F(write_delayed_refresh_pending) &&
    0u==0 && THR_RC_F(exp379_dirty_mask)==0 &&
    !false && !false &&
    THR_RC_F(native_transaction_state)[0]==0 && 0u==0 &&
    0u==0 && THR_RC_F(exp452_state)==0;
  const bool semantic_idle=(ws==0 || ws==4 || read_only_refresh);

  if (THR_RC_F(write_recovery_attempted)) {
    m6_revoke_stop();
    THR_RC_O(thermia_write_active).publish_state(false);
    THR_RC_O(thermia_write_runtime_active_sensor).publish_state(false);
    THR_RC_O(thermia_write_status).publish_state("COMPLETE / INCONCLUSIVE / second bus-loss event outside Thermia Write scope");
    THR_RC_O(thermia_write_stage_text).publish_state("stage 99 / stopped / DE LOW");
    THR_RC_O(thermia_write_last_event).publish_state("second >=5 s silence; no second recovery attempt permitted");
    ESP_LOGE("thermia_write","\033[31m[WRITE] ===== SECOND_BUS_LOSS_STOP recoverySuccess=%u TX=0 DE=LOW =====\033[0m",
      unsigned(THR_RC_F(write_recovery_success_count)));
    return;
  }

  // DCM bus-loss fix:
  // A semantic transaction in progress is still a hard stop.
  // However, an UNQUALIFIED stage-40 runtime is no longer refused
  // after >=5 s complete bus silence. That is exactly the case when
  // the ESP is already running and the Thermia controller is then
  // power-cycled before a native DCM runtime has qualified.
  //
  // In both qualified-idle and unqualified-idle cases, re-enter the
  // same existing stage-1 cold-start path. This block itself sends
  // nothing; DE remains LOW. The later exact 071C/0730 challenge is
  // still protected by the existing A80E=0000 / A80F=0005 guard.
  if (!semantic_idle) {
    m6_revoke_stop();
    THR_RC_O(thermia_write_active).publish_state(false);
    THR_RC_O(thermia_write_runtime_active_sensor).publish_state(false);
    THR_RC_O(thermia_write_status).publish_state("COMPLETE / INCONCLUSIVE / bus loss during semantic transaction");
    THR_RC_O(thermia_write_stage_text).publish_state("stage 99 / stopped / DE LOW");
    THR_RC_O(thermia_write_last_event).publish_state(">=5 s silence while semantic transaction active; recovery refused");
    ESP_LOGE("thermia_write","\033[31m[WRITE] ===== RECOVERY_REFUSED_SEMANTIC runtimeQualified=%u writeState=%u TX=0 DE=LOW =====\033[0m",
      unsigned(runtime_qualified),unsigned(ws));
    return;
  }

  // FIX31: only cancel the EXPLICIT CURRENT read transaction.
  // The existing cold R1/FC16 fallback remains the sole engine.
  if (read_only_refresh) {
    THR_RC_F(native_current_refresh_reset)(false, THR_RC_F(main01_m6_refresh_active), THR_RC_F(main01_m6_refresh_epoch), THR_RC_F(main01_m6_refresh_ack_mask), THR_RC_F(main01_m6_refresh_base_generation), THR_RC_F(main01_m6_refresh_attempts), THR_RC_F(main01_m6_refresh_last_tx_ms));
    THR_RC_F(main01_m3_refresh_armed_ms)=0;
    THR_RC_F(main01_m3_refresh_session_epoch)=0;
    THR_RC_F(write_refresh_request_ms)=0;
    THR_RC_F(write_write_state)=0;
    THR_RC_F(main01_refresh_last_result)="CANCELLED / BUS LOSS / CONTROLLER RESTART UNCONFIRMED / RX ONLY";
    ESP_LOGE("main01_m6","\033[38;5;130m[FIX31] CURRENT_READ_CANCELLED_ON_CONTROLLER_LOSS noRetry=1 NO_TX DE=LOW\033[0m");
  }
  // W2R52: consume the explicit controller-only experiment arm
  // BEFORE revoking the previous owner; ONE episode, no retries.
  if (w52_controller_only_gap) {
    THR_RC_O(w2r52_controller_gap_one_shot).turn_off();
    THR_RC_F(c5bu_controller_gap_seen)=true;
    THR_RC_F(c5ai_rearm_used)=true;
    ESP_LOGE("thermia_write","\033[31m[W2R52] CONTROLLER_ONLY_GAP_TO_EXISTING_COLD_WAIT source=0x02+noNative5s room0AAlive=1 oneShotConsumed=1 NO_TX DE_LOW\033[0m");
  } else THR_RC_F(c5bu_controller_gap_seen)=false;
  // Latch the one-shot recovery before changing state. No TX here.
  THR_RC_O(waveshare_rs485_direction).turn_off();
  THR_RC_F(write_recovery_attempted)=true;
  THR_RC_F(write_recovery_in_progress)=true;
  THR_RC_F(s92_recovery_runtime_epoch)=0;
  // FIX26: revoke same-tick permissions before the queued M6
  // transition, so RX dispatch cannot see previous owner tokens.
  THR_RC_F(s92_rejoin_approved)=false;
  THR_RC_F(write_resume_armed)=false;
  THR_RC_F(write_resume_started)=false;
  THR_RC_F(write_resume_done)=false;
  THR_RC_F(write_hot_rejoin_in_progress)=false;
  THR_RC_F(write_hot_rejoin_wait_runtime)=false;
  THR_RC_F(write_hot_rejoin_export_complete)=false;
  THR_RC_F(write_hot_rejoin_complete_ms)=0;
  THR_RC_F(main01_native_accepted_epoch)=0;
  THR_RC_F(main01_native_sync_needed)=false;
  // FIX27: revoke pending app read permission BEFORE queued event3.
#if defined(THERMIA_RECOVERY_MIGRATION)
  THR_RC_F(native_app_transition)(3u /* STOP_TX */,0u,0u,0u,THR_RC_F(native_app_masks),THR_RC_F(native_app_times),THR_RC_F(native_app_phase),THR_RC_F(native_app_flags),THR_RC_F(main01_m6_app_page_ms));
  THR_RC_F(native_app_transition)(33u /* REVOKE_SYNC_EPOCH */,0u,0u,0u,THR_RC_F(native_app_masks),THR_RC_F(native_app_times),THR_RC_F(native_app_phase),THR_RC_F(native_app_flags),THR_RC_F(main01_m6_app_page_ms));
#else
  THR_RC_F(native_app_event)(thermia_ctx.runtime.refresh,::thermia_clean::read_transaction::AppEvent::StopTx,0u,0u,0u);
  THR_RC_F(native_app_event)(thermia_ctx.runtime.refresh,::thermia_clean::read_transaction::AppEvent::RevokeSyncEpoch,0u,0u,0u);
#endif
  if(THR_RC_F(w104_paged_active)) THR_RC_O(w104_paged_resync_status).publish_state("ABORTED / native session reset / NO RETRY");
  THR_RC_F(w104_paged_active)=false; THR_RC_F(w104_paged_batch_mask)=0u; THR_RC_F(w104_paged_batch_started_ms)=0u;
  // FIX33: revoke pending package authority synchronously, BEFORE
  // the queued controller-loss transition can run. A later frame
  // must not clear a request belonging to the previous controller.
#if defined(THERMIA_RECOVERY_MIGRATION)
  THR_RC_F(native_app_transition)(31u /* INVALIDATE_GENERATION */,0u,0u,0u,THR_RC_F(native_app_masks),THR_RC_F(native_app_times),THR_RC_F(native_app_phase),THR_RC_F(native_app_flags),THR_RC_F(main01_m6_app_page_ms));
#else
  THR_RC_F(native_app_event)(thermia_ctx.runtime.refresh,::thermia_clean::read_transaction::AppEvent::InvalidateGeneration,0u,0u,0u);
#endif
  // FIX41 R1: controller loss is distinct from ESP reset and from
  // a single read timeout. Invalidate old controller's cache and
  // refresh tokens synchronously, before queued event3/cold return.
  // No TX here; only the existing manually armed R1 cold path can resume.
  THR_RC_F(main01_m6_session_epoch)=0;
  THR_RC_F(native_current_refresh_reset)(false, THR_RC_F(main01_m6_refresh_active), THR_RC_F(main01_m6_refresh_epoch), THR_RC_F(main01_m6_refresh_ack_mask), THR_RC_F(main01_m6_refresh_base_generation), THR_RC_F(main01_m6_refresh_attempts), THR_RC_F(main01_m6_refresh_last_tx_ms));
  // MAIN04-C: synchronous controller-loss fence before queued event3.
#if defined(THERMIA_RECOVERY_MIGRATION)
  THR_RC_F(native_app_transition)(27u /* RESET_RECEIPT_PHASE */,0u,0u,0u,THR_RC_F(native_app_masks),THR_RC_F(native_app_times),THR_RC_F(native_app_phase),THR_RC_F(native_app_flags),THR_RC_F(main01_m6_app_page_ms));
#else
  THR_RC_F(native_app_event)(thermia_ctx.runtime.refresh,::thermia_clean::read_transaction::AppEvent::ResetReceiptPhase,0u,0u,0u);
#endif
  THR_RC_F(native_read_intents_revoke)(THR_RC_F(c5dk_auto_current_pending_kind), THR_RC_F(c5dk_auto_current_pending_epoch), THR_RC_F(c5dk_auto_current_pending_generation), THR_RC_F(main04b_retry_pending_kind), THR_RC_F(main04b_retry_pending_epoch), THR_RC_F(main04b_retry_pending_generation), THR_RC_F(main04b_auto_inflight_kind), THR_RC_F(main04b_retry_consumed), THR_RC_F(c5ds_cal_auto_waiting), THR_RC_F(c5ds_cal_auto_arm_ms));
#if defined(THERMIA_RECOVERY_MIGRATION)
  THR_RC_F(native_app_transition)(36u /* CLEAR_PAGE_STAMPS */,0u,0u,0u,THR_RC_F(native_app_masks),THR_RC_F(native_app_times),THR_RC_F(native_app_phase),THR_RC_F(native_app_flags),THR_RC_F(main01_m6_app_page_ms));
#else
  THR_RC_F(native_app_event)(thermia_ctx.runtime.refresh,::thermia_clean::read_transaction::AppEvent::ClearPageStamps,0u,0u,0u);
#endif
  THR_RC_F(native_current_page_rx_ms).fill(0u); THR_RC_F(native_current_page_epoch).fill(0u);
  // FIX48: stage and accepted read-only snapshot share revocation.
  THR_RC_F(native_current_receipt_revoke)(THR_RC_F(m6s_stage_mask),THR_RC_F(m6s_stage_epoch),THR_RC_F(m6s_epoch),THR_RC_F(m6s_oldest_ms));
  THR_RC_O(main01_m6_transition).execute(3);
  THR_RC_F(main01_m3_refresh_armed_ms)=0;
  THR_RC_F(main01_m3_refresh_session_epoch)=0;
  THR_RC_F(main01_m7_0662_arm_ms)=0; THR_RC_F(main01_m7_0662_arm_epoch)=0;
  THR_RC_F(main01_m7_0662_retry_count)=0; THR_RC_F(main01_m7_0662_tail_active)=false;
  THR_RC_F(main01_m7_0662_used)=false;
  // MAIN01-M1/M2: a new controller startup is a new receipt epoch.
  // Old version/group evidence must never survive this transition.
  // This is passive bookkeeping; no UART, mailbox or TX operation.
  THR_RC_F(main01_cm930_shadow_epoch)=0;
  THR_RC_F(main01_cm930_shadow_state)=0;
  THR_RC_F(main01_cm930_shadow_version)=0;
  THR_RC_F(main01_cm930_shadow_received)=0;
  // MAIN01-M4: recovery invalidates both CURRENT-page caches and
  // the previous session's refresh accounting before cold bootstrap.
  THR_RC_F(write_page_cache_valid)=false;
  THR_RC_F(write_config_synced)=false;
  THR_RC_F(write_page_cache_ms)=0;
  THR_RC_F(native_rx_page_valid)[0]=false;
  THR_RC_F(native_rx_page_ms)[0]=0;
  THR_RC_F(write_refresh_request_ms)=0;
  THR_RC_F(write_refresh_request_count)=0;
  THR_RC_F(write_refresh_confirmed_count)=0;


  THR_RC_F(exp418_0870_token)=false;
  THR_RC_F(exp418_0870_token_source)=0;

  ESP_LOGE("thermia_write","\033[31m[WRITE] ===== BUS_LOSS_TO_COLD_START runtimeQualified=%u writeState=%u completeBusSilenceAge=%ums controllerOnly=%u TX=0 DE=LOW =====\033[0m",
    unsigned(runtime_qualified),unsigned(ws),unsigned(now-last),unsigned(w52_controller_only_gap));

  // Re-enter the EXISTING fresh-session state machine. For a full
  // bus outage any valid first frame qualifies; for 0x02-only
  // outage W2R52 requires the next VALID CONTROLLER 0x02 frame.
  THR_RC_F(write_stage)=1;
  // Cold controller return invalidates previous write intent before
  // a new native session is even considered.
  THR_RC_F(w1_curve_armed)=false;
  THR_RC_F(w1_curve_selector_sent)=false;
  THR_RC_F(w1_curve_session_epoch)=0u;
  THR_RC_F(w2_curve_desired_pending)=false;
  (void)0;
  THR_RC_F(w2_curve_page_tx_ms)=0u;
  // FIX3: do not dispatch BOOT_RETURN while still in stage 1.
  // Event 7 executes only on the first valid frame at stage 2.
#if !defined(THERMIA_RECOVERY_MIGRATION)
  const bool fix19_lease_across_cold_epoch =
    THR_RC_F(fix19_fc23_arm_ms)!=0u && !THR_RC_F(fix19_fc23_consumed) &&
    uint32_t(now-THR_RC_F(fix19_fc23_arm_ms))<=90000u &&
    !THR_RC_F(w2r36_abort_latched) && THR_RC_F(write_active) &&
    THR_RC_F(fix19_fc23_epoch)==THR_RC_F(write_arm_ms);
#endif
  THR_RC_F(write_arm_ms)=now;
  THR_RC_F(native_session_order_floor)=now;
  THR_RC_F(svc32_offer_epoch)=0u;
  THR_RC_F(svc32_auto_episode)=THR_RC_F(svc16_auto_cold_armed) && !THR_RC_F(w2r36_abort_latched);
#if defined(THERMIA_RECOVERY_MIGRATION)
  THR_RC_F(rc02_cold_geometry)=0u;
#else
  if(fix19_lease_across_cold_epoch) {
    THR_RC_F(fix19_fc23_epoch)=now;
    ESP_LOGE("thermia_write","[FIX19] FC23_LEASE_COLD_EPOCH_TRANSFER oneShot=1 lifetimeUnchanged=90s NO_TX");
  } else {
    THR_RC_F(fix19_fc23_arm_ms)=0u;THR_RC_F(fix19_fc23_epoch)=0u;
  }
  THR_RC_F(cold_profile_geometry)=0u;
#endif
  THR_RC_F(main01_cm930_shadow_epoch)=0;
  THR_RC_F(main01_cm930_shadow_state)=0;
  THR_RC_F(main01_cm930_shadow_version)=0;
  THR_RC_F(main01_cm930_shadow_received)=0;
  THR_RC_F(write_boot_ms)=0;
  THR_RC_F(write_tx_ms)=0;
  THR_RC_F(write_silence_seen)=true;
  THR_RC_F(write_tx_used)=false;
  THR_RC_F(write_first_challenge_crc)=0;
  THR_RC_F(write_challenge_count)=0;
  THR_RC_F(write_post_tx_challenge_count)=0;
  THR_RC_F(write_a80e_known)=false;
  THR_RC_F(write_a80f_known)=false;
  THR_RC_F(write_a80e)=0;
  THR_RC_F(write_a80f)=0;

  // Reset ordered fresh-session ACK latches/timestamps. Frame contents,
  // ordering and time guards below remain byte-for-byte unchanged.
  THR_RC_F(native_startup_ack_used)[0]=false; THR_RC_F(native_startup_ack_ms)[0]=0;
  THR_RC_F(native_startup_ack_used)[1]=false; THR_RC_F(native_startup_ack_ms)[1]=0;
  THR_RC_F(native_startup_ack_used)[2]=false; THR_RC_F(native_startup_ack_ms)[2]=0;
  THR_RC_F(native_startup_ack_used)[3]=false; THR_RC_F(native_startup_ack_ms)[3]=0;
  THR_RC_F(native_startup_ack_used)[4]=false; THR_RC_F(native_startup_ack_ms)[4]=0;
  THR_RC_F(native_startup_ack_used)[5]=false; THR_RC_F(native_startup_ack_ms)[5]=0;
  THR_RC_F(native_startup_ack_used)[6]=false; THR_RC_F(native_startup_ack_ms)[6]=0;
  THR_RC_F(native_startup_ack_used)[7]=false; THR_RC_F(native_startup_ack_ms)[7]=0;
  THR_RC_F(native_startup_ack_used)[8]=false; THR_RC_F(native_startup_ack_ms)[8]=0;
  THR_RC_F(native_startup_ack_used)[9]=false; THR_RC_F(native_startup_ack_ms)[9]=0;
  THR_RC_F(native_startup_ack_used)[10]=false; THR_RC_F(native_startup_ack_ms)[10]=0;
  THR_RC_F(native_startup_ack_used)[11]=false; THR_RC_F(native_startup_ack_ms)[11]=0;
  THR_RC_F(native_startup_ack_used)[12]=false; THR_RC_F(native_startup_ack_ms)[12]=0;
  THR_RC_F(native_startup_ack_used)[13]=false; THR_RC_F(native_startup_ack_ms)[13]=0;
  THR_RC_F(native_startup_ack_used)[14]=false; THR_RC_F(native_startup_ack_ms)[14]=0;
  THR_RC_F(native_startup_ack_used)[15]=false; THR_RC_F(native_startup_ack_ms)[15]=0;
  THR_RC_F(native_startup_ack_used)[16]=false; THR_RC_F(native_startup_ack_ms)[16]=0;
  THR_RC_F(native_startup_ack_used)[17]=false; THR_RC_F(native_startup_ack_ms)[17]=0;
  THR_RC_F(native_startup_ack_used)[18]=false; THR_RC_F(native_startup_ack_ms)[18]=0;
  THR_RC_F(native_startup_ack_used)[19]=false; THR_RC_F(native_startup_ack_ms)[19]=0;
  THR_RC_F(native_startup_ack_used)[20]=false; THR_RC_F(native_startup_ack_ms)[20]=0;
  THR_RC_F(native_startup_ack_used)[21]=false; THR_RC_F(native_startup_ack_ms)[21]=0;
  THR_RC_F(native_startup_ack_used)[22]=false; THR_RC_F(native_startup_ack_ms)[22]=0;
  THR_RC_F(native_startup_ack_used)[23]=false; THR_RC_F(native_startup_ack_ms)[23]=0;
  THR_RC_F(native_startup_ack_used)[24]=false; THR_RC_F(native_startup_ack_ms)[24]=0;
  THR_RC_F(native_startup_ack_used)[25]=false; THR_RC_F(native_startup_ack_ms)[25]=0;
  THR_RC_F(native_startup_ack_used)[26]=false; THR_RC_F(native_startup_ack_ms)[26]=0;
  THR_RC_F(native_startup_ack_used)[27]=false; THR_RC_F(native_startup_ack_ms)[27]=0;
  THR_RC_F(native_startup_ack_used)[28]=false; THR_RC_F(native_startup_ack_ms)[28]=0;
  THR_RC_F(native_startup_ack_used)[29]=false; THR_RC_F(native_startup_ack_ms)[29]=0;
  THR_RC_F(native_startup_ack_used)[30]=false; THR_RC_F(native_startup_ack_ms)[30]=0;
  THR_RC_F(native_startup_ack_used)[31]=false; THR_RC_F(native_startup_ack_ms)[31]=0;

  // The old controller-session page can NEVER seed a post-reboot write.
  // Configuration controls are also no longer authoritative until a
  // new controller-originated 03E8/count14 page is received.
  THR_RC_F(write_page_cache_valid)=false;
  THR_RC_F(write_config_synced)=false;
  THR_RC_F(write_page_cache_ms)=0;
  // S92 consolidated fix: this diagnostic cache belongs to the previous
  // session as well. Never report it fresh after a new manual START.
  THR_RC_F(native_rx_page_valid)[0]=false;
  THR_RC_F(native_rx_page_ms)[0]=0;
  THR_RC_F(native_heating_cache_words)[0]=0; THR_RC_F(native_heating_cache_words)[1]=0; THR_RC_F(native_heating_cache_words)[2]=0; THR_RC_F(native_heating_cache_words)[3]=0;
  THR_RC_F(native_heating_cache_words)[4]=0; THR_RC_F(native_heating_cache_words)[5]=0; THR_RC_F(native_heating_cache_words)[6]=0; THR_RC_F(native_heating_cache_words)[7]=0;
  THR_RC_F(native_heating_cache_words)[8]=0; THR_RC_F(native_heating_cache_words)[9]=0; THR_RC_F(native_heating_cache_words)[10]=0; THR_RC_F(native_heating_cache_words)[11]=0;
  THR_RC_F(native_heating_cache_words)[12]=0; THR_RC_F(native_heating_cache_words)[13]=0;
  THR_RC_F(write_write_state)=0;
  THR_RC_F(write_delayed_refresh_pending)=false;
  THR_RC_F(write_original_value)=0;
  THR_RC_F(write_target_value)=0;
  THR_RC_F(write_requested_target)=0; THR_RC_F(write_write_word_index)=0; THR_RC_F(write_write_register)=0x03E8;
  THR_RC_F(write_write_arm_ms)=0;
  THR_RC_F(write_selector_ms)=0;
  THR_RC_F(write_desired_ms)=0;
  THR_RC_F(write_refresh_request_ms)=0;
  // Refresh attempts are session-scoped, not firmware-uptime-scoped.
  // This resets bookkeeping only; physical TX remains behind the
  // existing user-initiated session and S92 TX-owner guards.
  THR_RC_F(write_refresh_request_count)=0;

  THR_RC_F(write_refresh_confirmed_count)=0;


  // Session-scoped diagnostics / qualification must be earned again.
  THR_RC_F(write_runtime_enter_ms)=0;
  THR_RC_F(write_runtime_last_service_ms)=0;
  THR_RC_F(write_runtime_fc16_ack_count)=0;
  THR_RC_F(write_runtime_0708_reply_count)=0;
  THR_RC_F(write_runtime_unknown_fc16_count)=0;
  THR_RC_F(write_runtime_unknown_fc03_count)=0;
  THR_RC_F(write_runtime_last_ack_ms)=0;
  THR_RC_F(write_runtime_last_ack_start)=0;
  THR_RC_F(write_runtime_last_ack_count)=0;
  THR_RC_F(write_runtime_self_echo_ack_count)=0;
  THR_RC_F(write_runtime_085f_acked)=0;
  THR_RC_F(write_runtime_04a6_acked)=0;
  THR_RC_F(exp419_085f_context_ack_count)=0;
  THR_RC_F(exp419_085f_no_context_count)=0;
  THR_RC_F(exp419_085f_zero_seen_count)=0;
  THR_RC_F(exp419_085f_0800_seen_count)=0;
  THR_RC_F(c5af_085f_first_ack_used)=false;
  THR_RC_F(c5af_085f_repeat_count)=0;
  THR_RC_F(c5af_085f_repeat_ms)=0;
  THR_RC_F(c5ae_085f_join_ack_used)=false;
  THR_RC_F(exp420_config_owned_ack_count)=0;
  THR_RC_F(exp420_config_no_owner_count)=0;
  THR_RC_F(exp420_config_autonomous_03e8_count)=0;
  THR_RC_F(exp421_generic_page_tx_count)=0;
  THR_RC_F(exp421_generic_build_fail_count)=0;
  THR_RC_F(exp421_generic_last_page)=0;
  THR_RC_F(exp426_0662_repeat_count)=0;
  THR_RC_F(exp426_0662_last_crc)=0;
  THR_RC_F(exp426_0662_last_ms)=0;
  THR_RC_F(exp426_0662_release_ack_count)=0;
  THR_RC_F(exp426_0662_released)=false;
  THR_RC_F(write_soak_15m_passed)=false;

  THR_RC_F(write_fc16_seen)=0;
  THR_RC_F(write_03e8_seen)=0;
  THR_RC_F(write_03fc_seen)=0;
  THR_RC_F(write_0410_seen)=0;
  THR_RC_F(write_042e_seen)=0;
  THR_RC_F(write_same_03e8_after_ack)=0;
  THR_RC_F(write_same_03fc_after_ack)=0;
  THR_RC_F(write_same_0410_after_ack)=0;
  THR_RC_F(write_peer_fc17_count)=0;
  THR_RC_F(write_peer_fc16_ack_count)=0;
  THR_RC_F(write_self_echo_count)=0;
  THR_RC_F(write_self_echo_ack_count)=0;
  THR_RC_F(write_self_echo_03fc_ack_count)=0;
  THR_RC_F(write_self_echo_0410_ack_count)=0;

  THR_RC_O(thermia_write_runtime_active_sensor).publish_state(false);
  THR_RC_O(thermia_write_runtime_fc16_ack_sensor).publish_state(0);
  THR_RC_O(thermia_write_runtime_0708_reply_sensor).publish_state(0);




  THR_RC_O(thermia_write_write_confirmed_sensor).publish_state(false);

  THR_RC_O(thermia_write_status).publish_state("RUNNING / Thermia Write controller power-loss detected / wait boot return");
  THR_RC_O(thermia_write_stage_text).publish_state("stage 1 / recovery armed / DE LOW");
  THR_RC_O(thermia_write_last_event).publish_state(">=5 s qualified idle bus silence; semantic cache invalidated; NO TX; wait first valid frame");
  ESP_LOGE("thermia_write","\033[31m[WRITE] ===== RECOVERY_ARMED busLastAge=%ums controllerOnly=%u runtimeQualified=1 writeState=%u cacheInvalidated=1 TX=0 DE=LOW =====\033[0m",
    unsigned(now-last),unsigned(w52_controller_only_gap),unsigned(ws));
  return;
}

// FIX21: transport-qualification is distinct from actual Online
// application acceptance. The existing FIX19 60s deadline remains
// a bounded *transport* qualification deadline, not proof of cloud
// profile/session semantics.
// FIX19: after a REAL controller cold start, the valid native
// startup FC23/FC16 sequence can enter stage40 without any 0708
// served or native owner accepted. The FIX18 retained-only 60s guard
// excludes write_tx_used=true, leaving this recovery indefinitely
// active and physically ACKing repeated FC16 (COLD01 live defect).
// Fail closed 60s AFTER runtime entry, not from manual START: never
// interrupt the already verified cold-start page exchange. FC16 ACK
// alone is NOT native accepted ownership. Once owned FC16+0708 are
// both physically served and accepted in the SAME manual epoch,
// normal persistent runtime remains unaffected.
if (THR_RC_F(write_stage)==40 && THR_RC_F(write_tx_used) &&
    THR_RC_F(write_runtime_enter_ms)!=0 &&
    (now-THR_RC_F(write_runtime_enter_ms))>=60000UL &&
    !(THR_RC_F(main01_native_accepted_epoch)==THR_RC_F(write_arm_ms) &&
      THR_RC_F(write_runtime_fc16_ack_count)>0 &&
      THR_RC_F(write_runtime_0708_reply_count)>0)) {
  const uint32_t runtime_age=now-THR_RC_F(write_runtime_enter_ms);
  const uint32_t tx_count=THR_RC_F(main01_m6_physical_tx_total)-THR_RC_F(main01_m6_physical_tx_at_start);
  const uint32_t fc16_ack=THR_RC_F(write_runtime_fc16_ack_count);
  const uint32_t served=THR_RC_F(write_runtime_0708_reply_count);
  const uint32_t blocked=THR_RC_F(main01_m6_0708_no_owner_count);
  m6_revoke_stop();
  THR_RC_F(write_recovery_in_progress)=false;
  THR_RC_O(thermia_write_active).publish_state(false);
  THR_RC_O(thermia_write_runtime_active_sensor).publish_state(false);

  THR_RC_O(thermia_write_status).publish_state(
    "ABORTED / cold-start runtime unqualified after 60s / RX ONLY");
  THR_RC_O(thermia_write_stage_text).publish_state(
    "stage 99 / cold-runtime unqualified / DE LOW");
  THR_RC_O(thermia_write_last_event).publish_state(
    "FIX20: no qualified 0708 native owner within 60s of cold-runtime entry");
  ESP_LOGE("thermia_write",
    "\033[31m[FIX20] COLD_RUNTIME_UNQUALIFIED_STOP runtimeAge=%ums FC16ACK=%u FC03SERVED=%u blocked0708=%u physicalTXthisSession=%u acceptedOwner=0 RX_ONLY DE=LOW\033[0m",
    unsigned(runtime_age),unsigned(fc16_ack),unsigned(served),
    unsigned(blocked),unsigned(tx_count));
  return;
}

// C5BE: do not abort a still-progressing real controller FC16
// sequence just because no 0708 appeared within the C5AL 15s
// candidate interval. C5BD LIVE received 0864->0870->0884->
// 07D0->07E4->07F8->080C->0820 with physical ACKs; the 15s
// timeout falsely interrupted that active sequence. For an idle
// candidate preserve original 12s/15s expiry; active sequences
// remain bounded by the EXISTING FIX18 60s session ceiling below,
// with zero extra TX/owner authorization.
const bool c5be_after_0870_fc16_progress =
    THR_RC_F(c5al_followup_0870_ms)!=0 &&
    THR_RC_F(write_runtime_last_ack_ms)>THR_RC_F(c5al_followup_0870_ms) &&
    THR_RC_F(write_runtime_fc16_ack_count)>2;
if (THR_RC_F(write_stage)==40 && THR_RC_F(c5al_entry_ack_ms)!=0 &&
    THR_RC_F(main01_native_accepted_epoch)!=THR_RC_F(write_arm_ms) &&
    ((THR_RC_F(c5al_followup_0870_ms)==0 &&
      now-THR_RC_F(c5al_entry_ack_ms)>12000UL) ||
     (THR_RC_F(c5al_followup_0870_ms)!=0 &&
      !c5be_after_0870_fc16_progress &&
      now-THR_RC_F(c5al_followup_0870_ms)>15000UL))) {
  // Capture evidence BEFORE revoke: m6_revoke_stop clears C5AL
  // state, which caused misleading got0870=0 in the live log.
  const bool had_0870=THR_RC_F(c5al_followup_0870_ms)!=0;
  const unsigned acked=unsigned(THR_RC_F(write_runtime_fc16_ack_count));
  const unsigned served=unsigned(THR_RC_F(write_runtime_0708_reply_count));
  m6_revoke_stop();
  THR_RC_O(thermia_write_status).publish_state("COMPLETE / INCONCLUSIVE / C5AL idle candidate expired before native qualification");
  THR_RC_O(thermia_write_last_event).publish_state("C5AL idle retained candidate stopped / DE LOW / owner unproven");
  ESP_LOGE("thermia_write","\033[31m[C5BE] IDLE_CANDIDATE_EXPIRED got0870=%u fc16ACK=%u served0708=%u RX_ONLY DE_LOW NO_MORE_TX\033[0m",
    unsigned(had_0870),acked,served);
  return;
}

// FIX16: a manually armed RETAINED_UNPROVEN session must not
// hold a possible future TX authorization forever on a healthy bus.
// FIX18: retained-unproven user START has an enforced 60s ceiling;
// the independent proven-cold-start stage1 120s budget is untouched.
// A genuine >=5s observed bus loss above takes the original guarded
// stage1->stage2 cold-start fallback BEFORE this timeout. Once R1
// was physically sent, write_tx_used=true and this gate cannot
// interrupt the known stage40 runtime path.
// C5AJ: a controller-driven, S92-ACKed 0662 export continuation
// is not idle. Allow its existing native tail up to 120s from the
// first successful response; if it stalls, fail closed as before.
const bool c5aj_tail_within_budget =
    THR_RC_F(main01_m7_0662_tail_active) &&
    THR_RC_F(write_resume_start_ms)!=0 &&
    (now-THR_RC_F(write_resume_start_ms))<120000UL;
// FIX12: retain the bounded physical second-0884 continuation window
// through the existing watchdog; no owner promotion or new TX path.
// FIX8: the initial 60s ceiling remains unchanged until a genuine,
// same-epoch physically ACKed first 0884. Then a strictly bounded
// user-initiated phase (<=35s to first 0708, <=45s after physical
// INFO-FIRST, hard <=125s from epoch) is still allowed to finish.
// No automatic entry, stale token, passive receipt or time alone
// extends the session. Existing cold-start path is untouched.
const uint32_t svc6f8_epoch=THR_RC_F(write_arm_ms);
const uint32_t svc6f8_first=THR_RC_F(svc6f4_first_0884_ms);
const uint32_t svc6f8_info=THR_RC_F(c5ax_info_request_ms);
const uint32_t svc6f12_second=THR_RC_F(svc6f12_second_0884_ms);
const bool svc6f8_watchdog_manual_proof=
  svc6f8_epoch!=0u && now>=svc6f8_epoch &&
  svc6f8_first!=0u && svc6f8_first>=svc6f8_epoch &&
  now>=svc6f8_first &&
  svc6f8_first-svc6f8_epoch<=105000UL &&
  now-svc6f8_epoch<=125000UL &&
  THR_RC_F(svc6_hj_used) && THR_RC_F(svc6_hj_monitoring) &&
  THR_RC_F(svc6_hj_epoch)==svc6f8_epoch &&
  THR_RC_F(svc6f5_entry_role)==2u &&
  THR_RC_F(svc6f5_entry_epoch)==svc6f8_epoch &&
  THR_RC_F(w2r33_trial_used) &&
  THR_RC_F(w2r33_trial_epoch)==svc6f8_epoch &&
  THR_RC_F(w2r33_trial_0884_sent) &&
  THR_RC_F(c5cg_first_0884_ack_epoch)==svc6f8_epoch &&
  THR_RC_F(c5an_oem_085f_first_ack_used) &&
  THR_RC_F(write_runtime_085f_acked)>=1u &&
  THR_RC_F(write_runtime_085f_acked)<=2u &&
  THR_RC_F(main01_m6_session_epoch)==svc6f8_epoch &&
  THR_RC_F(s92_rejoin_approved) && THR_RC_F(write_active) &&
  THR_RC_F(write_stage)==40u &&
  (THR_RC_F(main01_m6_session_state)==2u ||
   THR_RC_F(main01_m6_session_state)==4u);
const bool svc6f8_watchdog_phase_open=
  svc6f8_watchdog_manual_proof &&
  ((svc6f8_info!=0u && svc6f8_info>=svc6f8_first &&
    now>=svc6f8_info && now-svc6f8_info<=45000UL) ||
   (svc6f8_info==0u &&
    ((THR_RC_F(svc6f4_second_0884_epoch)==svc6f8_epoch &&
      svc6f12_second>=svc6f8_first && svc6f12_second!=0u &&
      now>=svc6f12_second && now-svc6f12_second<=45000UL) ||
     (now-svc6f8_first<=35000UL))));
// FIX11: preserve the real user-initiated epoch long enough
// for the *next* genuine 0884 offer after a late physical 085F.
// No blanket 105s AUTO extension, no synthetic ACK, and no permission
// without same-epoch C5AN receipt. Hard-stop at 110s absent first 0884.
const bool svc6f11_manual_085f_followup_wait =
  THR_RC_F(svc6_hj_used) && THR_RC_F(svc6_hj_monitoring) &&
  THR_RC_F(svc6_hj_epoch)==THR_RC_F(write_arm_ms) &&
  THR_RC_F(svc6f5_entry_role)==2u &&
  THR_RC_F(svc6f5_entry_epoch)==THR_RC_F(write_arm_ms) &&
  THR_RC_F(w2r33_trial_used) &&
  THR_RC_F(w2r33_trial_epoch)==THR_RC_F(write_arm_ms) &&
  THR_RC_F(c5an_oem_085f_first_ack_used) &&
  THR_RC_F(write_runtime_085f_acked)>=1u &&
  THR_RC_F(write_runtime_085f_acked)<=2u &&
  !THR_RC_F(w2r33_trial_0884_sent) &&
  THR_RC_F(write_runtime_last_ack_start)==0x085Fu &&
  THR_RC_F(native_stamp_since_floor)(THR_RC_F(write_runtime_last_ack_ms),THR_RC_F(native_session_order_floor),millis()) &&
  (THR_RC_F(write_runtime_fc16_ack_count)==THR_RC_F(write_runtime_085f_acked) ||
                 (THR_RC_F(svc6f13_pre085f_07d0_epoch)==THR_RC_F(write_arm_ms) &&
                  THR_RC_F(svc6f13_pre085f_07d0_count)>=1u &&
                  THR_RC_F(svc6f13_pre085f_07d0_count)<=8u &&
                  THR_RC_F(write_runtime_fc16_ack_count)==THR_RC_F(write_runtime_085f_acked)+
                  THR_RC_F(svc6f13_pre085f_07d0_count))) &&
  THR_RC_F(c5bo_peer_native_reply_seen)==0u &&
  THR_RC_F(s92_v5_crc_shadow_disagreements)==0u &&
  THR_RC_F(s92_v5_ambiguous_count)==0u &&
  THR_RC_F(write_peer_fc17_count)==0u &&
  THR_RC_F(write_peer_fc16_ack_count)==0u &&
  THR_RC_F(write_runtime_unknown_fc16_count)==0u &&
  THR_RC_F(write_runtime_unknown_fc03_count)==0u &&
  THR_RC_F(thermia_parser_resync_count)==THR_RC_F(write_resync_baseline) &&
  THR_RC_F(thermia_rx_buffer_drop_count)==THR_RC_F(write_drop_baseline) &&
  uint32_t(now-THR_RC_F(write_arm_ms))<110000UL;
if (THR_RC_F(write_stage)==40 && !THR_RC_F(write_tx_used) &&
    THR_RC_F(write_arm_ms)!=0 && (now-THR_RC_F(write_arm_ms))>=60000UL &&
    !svc6f11_manual_085f_followup_wait &&
    !svc6f8_watchdog_phase_open &&
    !c5aj_tail_within_budget &&
    !(THR_RC_F(write_runtime_fc16_ack_count)>0 &&
      THR_RC_F(write_runtime_0708_reply_count)>0 &&
      THR_RC_F(main01_native_accepted_epoch)==THR_RC_F(write_arm_ms))) {
  // C5AH: distinguish zero controller DCM requests (normal retained
  // idle after ESP OTA) from attempted-but-unqualified recovery.
  // This is a transition classification, NEVER TX authorization.
  // Preserve the existing observed bus-loss -> C5Y fallback above.
  const bool no_dcm_offer =
      THR_RC_F(c5ag_origin)==1u &&
      THR_RC_F(write_fc16_seen)==0 &&
      THR_RC_F(write_runtime_fc16_ack_count)==0 &&
      THR_RC_F(write_runtime_0708_reply_count)==0 &&
      THR_RC_F(main01_m6_physical_tx_total)==THR_RC_F(main01_m6_physical_tx_at_start) &&
      THR_RC_F(write_runtime_unknown_fc16_count)==0 &&
      THR_RC_F(write_runtime_unknown_fc03_count)==0;
  // DEV039: record only an actually expired, unqualified AUTO
  // alarm-first attempt. A new USER action must pass passive/idle
  // preflight; never transfer ACKs, owner or TX authority.
  const bool svc39_clean_auto_timeout=
    THR_RC_F(write_arm_ms)!=0u && THR_RC_F(main01_m6_session_state)==2u &&
    THR_RC_F(main01_native_accepted_epoch)==0u &&
    THR_RC_F(main01_m6_session_epoch)==THR_RC_F(write_arm_ms) &&
    THR_RC_F(w2r36_auto_candidate_epoch)==THR_RC_F(write_arm_ms) &&
    THR_RC_F(w2r36_auto_attempt_epoch)==THR_RC_F(write_arm_ms) &&
    THR_RC_F(w2r33_trial_used) && THR_RC_F(w2r33_trial_epoch)==THR_RC_F(write_arm_ms) &&
    THR_RC_F(svc6f5_entry_role)==2u && THR_RC_F(svc6f5_entry_epoch)==THR_RC_F(write_arm_ms) &&
    !THR_RC_F(svc6_hj_used) && !THR_RC_F(w2r36_abort_latched) && !THR_RC_F(svc32_peer_latched) &&
    THR_RC_F(write_write_state)==0u && !THR_RC_F(write_pending_valid) && THR_RC_F(write_dirty_mask)==0u &&
    0u==0u && THR_RC_F(exp379_dirty_mask)==0u &&
    !false && !false &&
    !THR_RC_F(main01_m6_refresh_active) && !THR_RC_F(native_app_flags)[0] &&
    THR_RC_F(s92_v5_crc_shadow_disagreements)==0u && THR_RC_F(s92_v5_ambiguous_count)==0u &&
    THR_RC_F(c5bo_peer_native_reply_seen)==0u && THR_RC_F(write_peer_fc17_count)==0u &&
    THR_RC_F(write_peer_fc16_ack_count)==0u && THR_RC_F(write_runtime_unknown_fc16_count)==0u &&
    THR_RC_F(write_runtime_unknown_fc03_count)==0u &&
    THR_RC_F(thermia_parser_resync_count)==THR_RC_F(write_resync_baseline) &&
    THR_RC_F(thermia_rx_buffer_drop_count)==THR_RC_F(write_drop_baseline);
  THR_RC_F(svc39_expired_auto_epoch)=svc39_clean_auto_timeout?THR_RC_F(write_arm_ms):0u;
  m6_revoke_stop();
  if(svc39_clean_auto_timeout)
    ESP_LOGW("thermia_write", "[SVC39] AUTO_TIMEOUT_RETIRED epoch=%u / explicit Start-Recover available once / NO TX",unsigned(THR_RC_F(svc39_expired_auto_epoch)));
  if (no_dcm_offer) THR_RC_F(c5ag_origin)=5u;

  THR_RC_O(thermia_write_active).publish_state(false);
  THR_RC_O(thermia_write_runtime_active_sensor).publish_state(false);
  const bool c5ak_tail_stalled = THR_RC_F(main01_m7_0662_tail_active) &&
      THR_RC_F(write_resume_started) && !THR_RC_F(write_resume_done);
  THR_RC_O(thermia_write_status).publish_state(no_dcm_offer ?
    "COMPLETE / INCONCLUSIVE / controller offered no DCM init; RX only" :
    (c5ak_tail_stalled ?
     "COMPLETE / INCONCLUSIVE / 0662 ACK sent; no 0683..06F4 continuation within 120s" :
     "COMPLETE / INCONCLUSIVE / retained session unqualified"));
  THR_RC_O(thermia_write_stage_text).publish_state(no_dcm_offer ?
    "stage 99 / retained idle / no DCM offer / DE LOW" :
    "stage 99 / retained owner unproven / DE LOW");
  THR_RC_O(thermia_write_last_event).publish_state(no_dcm_offer ?
    "C5AH: ESP restart, no DCM requests offered; no TX; remain passive" :
    (c5ak_tail_stalled ?
     "C5AK: 0662 transport ACK only; controller offered no subsequent ordered export; DE LOW" :
     "manual retained authority expired; no qualified native session; TX totals in event log"));
  if (no_dcm_offer) ESP_LOGE("thermia_write","[C5AH] RETAINED_NO_DCM_OFFER 60s RX_ONLY no fake controller reset DE=LOW");
  ESP_LOGE("thermia_write",
    "\033[38;5;130m[FIX18] RETAINED_UNPROVEN_EXPIRED age=%ums FC16ACK=%u FC03SERVED=%u FC03_WITHHELD=%u physicalTXthisSession=%u physicalTXtotal=%u startupR1Sent=%u DE=LOW\033[0m",
    unsigned(now-THR_RC_F(write_arm_ms)),unsigned(THR_RC_F(write_runtime_fc16_ack_count)),
    unsigned(THR_RC_F(write_runtime_0708_reply_count)),unsigned(THR_RC_F(main01_m6_0708_no_owner_count)),
    unsigned(THR_RC_F(main01_m6_physical_tx_total)-THR_RC_F(main01_m6_physical_tx_at_start)),
    unsigned(THR_RC_F(main01_m6_physical_tx_total)),unsigned(THR_RC_F(write_tx_used)));
  return;
}
#endif

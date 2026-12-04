// Private shared legacy FC16 statement body. Deliberately no include guard: included only
// by a profile wrapper within its existing frame callback. The inactive top-level include
// (ESPHome includes copies this header) emits no declarations.
#if defined(THERMIA_FC16_BODY_ACTIVE)
if (fc==0x10 && bytes.size()>=9) {
  const uint16_t st=(uint16_t(bytes[2])<<8)|bytes[3];
  const uint16_t ct=(uint16_t(bytes[4])<<8)|bytes[5];
  const uint8_t bc=bytes[6];
  const bool shape=(bc==ct*2 && bytes.size()==size_t(9+bc));
  if (shape) {
    // C5DN passive 0x0F/FC16 optional page mirror: V5 owner already CRC-validates frames.
    // No second reader, no separate bus writer, no ACK or session state changes.
    if (bytes[0]==0x0F) {
      const uint32_t rx_now=millis();
      if (st==0x03FCu && ct==11u) {
        for (unsigned i=0;i<11u;i++)
          THERMIA_FC16_FIELD(c5dn_shunt1_words)[i]=(uint16_t(bytes[7+2*i])<<8)|uint16_t(bytes[8+2*i]);
        THERMIA_FC16_FIELD(c5dn_shunt1_rx_ms)=rx_now ? rx_now : 1;
      }
      if (st==0x0410u && (ct==21u || ct==22u)) {
        // XTR native page is 0410/22; the 21-word mirror covers 0410..0424.
        // Copy only the shared register prefix, keeping index alignment intact.
        for (unsigned i=0;i<21u;i++)
          THERMIA_FC16_FIELD(c5dn_shunt2_dhw_pool_words)[i]=(uint16_t(bytes[7+2*i])<<8)|uint16_t(bytes[8+2*i]);
        THERMIA_FC16_FIELD(c5dn_shunt2_dhw_pool_rx_ms)=rx_now ? rx_now : 1;
        if(ct==22u) THERMIA_FC16_FIELD(svc5_0410_22_rx_ms)=rx_now ? rx_now : 1;
      }
      if (st==0x04A6u && ct==13u) {
        for (unsigned i=0;i<13u;i++)
          THERMIA_FC16_FIELD(c5dn_sg_words)[i]=(uint16_t(bytes[7+2*i])<<8)|uint16_t(bytes[8+2*i]);
        THERMIA_FC16_FIELD(c5dn_sg_rx_ms)=rx_now ? rx_now : 1;
      }
      if (st==0x0532u && ct==18u) {
        for (unsigned i=0;i<18u;i++)
          THERMIA_FC16_FIELD(c5dn_capabilities_words)[i]=(uint16_t(bytes[7+2*i])<<8)|uint16_t(bytes[8+2*i]);
        THERMIA_FC16_FIELD(c5dn_capabilities_rx_ms)=rx_now ? rx_now : 1;
      }
      if (st==0x07D0u && ct==19u) {
        for (unsigned i=0;i<19u;i++)
          THERMIA_FC16_FIELD(c5dn_hydraulic_words)[i]=(uint16_t(bytes[7+2*i])<<8)|uint16_t(bytes[8+2*i]);
        THERMIA_FC16_FIELD(c5dn_hydraulic_rx_ms)=rx_now ? rx_now : 1;
      }
      if (st==0x080Cu && ct==18u) {
        for (unsigned i=0;i<18u;i++)
          THERMIA_FC16_FIELD(c5dn_optional_actual_words)[i]=(uint16_t(bytes[7+2*i])<<8)|uint16_t(bytes[8+2*i]);
        THERMIA_FC16_FIELD(c5dn_optional_actual_rx_ms)=rx_now ? rx_now : 1;
      }
      // SVC62: OEM 2028/2029 are 07E4 words 8/9. Same parser; no TX.
      if (st==0x07E4u && ct==17u && bytes.size()==43u) {
        THERMIA_FC16_FIELD(svc62_fault_codes)[0]=(uint16_t(bytes[23])<<8)|uint16_t(bytes[24]);
        THERMIA_FC16_FIELD(svc62_fault_codes)[1]=(uint16_t(bytes[25])<<8)|uint16_t(bytes[26]);
        THERMIA_FC16_FIELD(svc62_fault_ms)=rx_now?rx_now:1u;
        const uint32_t e=THERMIA_FC16_FIELD(write_arm_ms);
        THERMIA_FC16_FIELD(svc62_fault_epoch)=(e && THERMIA_FC16_FIELD(write_active) && THERMIA_FC16_FIELD(write_stage)==40u &&
          THERMIA_FC16_FIELD(main01_m6_session_epoch)==e && THERMIA_FC16_FIELD(main01_native_accepted_epoch)==e &&
          THERMIA_FC16_FIELD(main01_m6_session_state)==5u && THERMIA_FC16_FIELD(main01_cm930_shadow_epoch)==e &&
          THERMIA_FC16_FIELD(main01_cm930_shadow_version)==242u)?e:0u;
      }
      // W2R65: OEM 2.4.2 runtime pages captured only after native CRC + exact shape.
      // 0870 remains unavailable unless actually received; no synthetic counters.
      if (st==0x0820u && ct==18u) {
        for (unsigned i=0;i<18u;i++) THERMIA_FC16_FIELD(w2r65_0820_words)[i]=(uint16_t(bytes[7+2*i])<<8)|uint16_t(bytes[8+2*i]);
        THERMIA_FC16_FIELD(w2r65_0820_ms)=rx_now?rx_now:1u;
        // DEV077: qualify the independent 082F.10 alarm at receipt.
        const uint32_t alarm_epoch=THERMIA_FC16_FIELD(write_arm_ms);
        THERMIA_FC16_FIELD(native_odu_comp_down_epoch)=(alarm_epoch && THERMIA_FC16_FIELD(write_active) && THERMIA_FC16_FIELD(write_stage)==40u &&
          (THERMIA_FC16_FIELD(main01_m6_session_state)==4u || THERMIA_FC16_FIELD(main01_m6_session_state)==5u) &&
          THERMIA_FC16_FIELD(native_session_identity)(alarm_epoch,THERMIA_FC16_FIELD(main01_m6_session_epoch),THERMIA_FC16_FIELD(main01_native_accepted_epoch),THERMIA_FC16_FIELD(main01_cm930_shadow_epoch),THERMIA_FC16_FIELD(main01_cm930_shadow_version)) &&
          (THERMIA_FC16_FIELD(main01_cm930_shadow_state)==1u || THERMIA_FC16_FIELD(main01_cm930_shadow_state)==2u))?alarm_epoch:0u;
        // DEV083_BEGIN OEM defrost observation (one sample per actual qualified receipt).
        {
          const auto wall=THERMIA_FC16_OBJECT(service_ha_time).now();
          const uint32_t day=(THERMIA_FC16_FIELD(service_ha_time_synced) && wall.is_valid() && wall.year>=2000u && wall.year<=2099u) ?
            uint32_t(wall.year)*10000u+uint32_t(wall.month)*100u+uint32_t(wall.day_of_month) : 0u;
          const bool same_day=day && day==THERMIA_FC16_FIELD(dev083_dday);
          if (day!=THERMIA_FC16_FIELD(dev083_dday)) {THERMIA_FC16_FIELD(dev083_dday)=day;THERMIA_FC16_FIELD(dev083_dday_stats).fill(0u);}
          const uint32_t now=THERMIA_FC16_FIELD(w2r65_0820_ms), prev=THERMIA_FC16_FIELD(dev083_d_prev);
          const uint32_t epoch=THERMIA_FC16_FIELD(native_odu_comp_down_epoch);
          const uint16_t word=THERMIA_FC16_FIELD(w2r65_0820_words)[15u];
          if (!epoch || word==0xFFFFu || !THERMIA_FC16_FIELD(native_stamp_since_floor)(now,THERMIA_FC16_FIELD(native_session_order_floor),now)) {
            THERMIA_FC16_FIELD(dev083_d_prev)=0u;THERMIA_FC16_FIELD(dev083_d_start)=0u;THERMIA_FC16_FIELD(dev083_d_epoch)=0u;
          } else {
            const bool active=(word&0x0004u)!=0u;
            const bool contiguous=prev && THERMIA_FC16_FIELD(dev083_d_epoch)==epoch &&
              uint32_t(now-prev)<=30000u && THERMIA_FC16_FIELD(native_stamp_since_floor)(prev,THERMIA_FC16_FIELD(native_session_order_floor),now);
            if (!contiguous) THERMIA_FC16_FIELD(dev083_d_start)=0u;
            else {
              const uint32_t dt=uint32_t(now-prev);
              THERMIA_FC16_FIELD(dev083_d_observed_ms)+=dt;
              if (THERMIA_FC16_FIELD(dev083_d_active)) THERMIA_FC16_FIELD(dev083_d_active_ms)+=dt;
              if (same_day) {
                auto &d=THERMIA_FC16_FIELD(dev083_dday_stats);d[0]+=dt;
                if (THERMIA_FC16_FIELD(dev083_d_active)) d[1]+=dt;
                if (active && !THERMIA_FC16_FIELD(dev083_d_active)) ++d[2];
              }
              if (active && !THERMIA_FC16_FIELD(dev083_d_active)) {++THERMIA_FC16_FIELD(dev083_d_starts);THERMIA_FC16_FIELD(dev083_d_start)=now;}
              else if (!active && THERMIA_FC16_FIELD(dev083_d_active)) {
                if (THERMIA_FC16_FIELD(dev083_d_start)) {
                  const uint32_t elapsed=uint32_t(now-THERMIA_FC16_FIELD(dev083_d_start));
                  THERMIA_FC16_FIELD(dev083_d_last_ms)=elapsed;THERMIA_FC16_FIELD(dev083_d_total_ms)+=elapsed;++THERMIA_FC16_FIELD(dev083_d_count);
                }
                THERMIA_FC16_FIELD(dev083_d_start)=0u;
              }
            }
            THERMIA_FC16_FIELD(dev083_d_prev)=now;THERMIA_FC16_FIELD(dev083_d_epoch)=epoch;THERMIA_FC16_FIELD(dev083_d_active)=active;
          }
        }
        // DEV083_END OEM defrost observation
      }
      if (st==0x0864u && ct==4u) {
        for (unsigned i=0;i<4u;i++) THERMIA_FC16_FIELD(w2r65_0864_words)[i]=(uint16_t(bytes[7+2*i])<<8)|uint16_t(bytes[8+2*i]);
        THERMIA_FC16_FIELD(w2r65_0864_ms)=rx_now?rx_now:1u;
        // This epoch belongs to the RX-qualified native controller session,
        // NOT to the legacy one-shot command word at 042E/15.
        const bool rc09f1_owned = THERMIA_FC16_FIELD(write_arm_ms)!=0u && THERMIA_FC16_FIELD(write_active) &&
          THERMIA_FC16_FIELD(write_stage)==40u && THERMIA_FC16_FIELD(main01_m6_session_state)==5u &&
          THERMIA_FC16_FIELD(main01_m6_session_epoch)==THERMIA_FC16_FIELD(write_arm_ms) &&
          THERMIA_FC16_FIELD(main01_native_accepted_epoch)==THERMIA_FC16_FIELD(write_arm_ms) &&
          THERMIA_FC16_FIELD(main01_cm930_shadow_epoch)==THERMIA_FC16_FIELD(write_arm_ms) &&
          THERMIA_FC16_FIELD(main01_cm930_shadow_version)==242u &&
          (THERMIA_FC16_FIELD(main01_cm930_shadow_state)==1u || THERMIA_FC16_FIELD(main01_cm930_shadow_state)==2u);
        THERMIA_FC16_FIELD(w2r65_0864_epoch)=rc09f1_owned?THERMIA_FC16_FIELD(write_arm_ms):0u;
        // DEV010: received-frame ordering only, never infer internal stop cause.
        if (rc09f1_owned) {
          const bool heat_now=(THERMIA_FC16_FIELD(w2r65_0864_words)[1u]&0x0001u)!=0u;
          const bool previously_same=THERMIA_FC16_FIELD(svc10_heat_seen) &&
            THERMIA_FC16_FIELD(svc10_heat_epoch)==THERMIA_FC16_FIELD(write_arm_ms);
          if (!previously_same || heat_now!=THERMIA_FC16_FIELD(svc10_heat_bit)) {
            THERMIA_FC16_FIELD(svc10_heat_change_ms)=rx_now?rx_now:1u;
          }
          THERMIA_FC16_FIELD(svc10_heat_seen)=true;
          THERMIA_FC16_FIELD(svc10_heat_bit)=heat_now;
          THERMIA_FC16_FIELD(svc10_heat_epoch)=THERMIA_FC16_FIELD(write_arm_ms);
        } else {
          THERMIA_FC16_FIELD(svc10_heat_seen)=false;
        }
        if (THERMIA_FC16_FIELD(w2r65_topup_observation)==1u) {
          const uint32_t elapsed=uint32_t(rx_now-THERMIA_FC16_FIELD(w2r65_topup_tx_ms));
          const bool same_pulse=THERMIA_FC16_FIELD(w2r65_topup_tx_ms)!=0u &&
            THERMIA_FC16_FIELD(w2r65_topup_tx_epoch)==THERMIA_FC16_FIELD(write_arm_ms) &&
            THERMIA_FC16_FIELD(oemw_descriptor)==25u && THERMIA_FC16_FIELD(oemw_page)==0x042Eu &&
            THERMIA_FC16_FIELD(oemw_word)==2u && THERMIA_FC16_FIELD(oemw_original)==0u &&
            THERMIA_FC16_FIELD(oemw_desired)==1u && THERMIA_FC16_FIELD(oemw_physical_attempts)==1u &&
            THERMIA_FC16_FIELD(oemw_delivery_ms)==THERMIA_FC16_FIELD(w2r65_topup_tx_ms);
          if (!rc09f1_owned || !same_pulse) {
            THERMIA_FC16_FIELD(w2r65_topup_observation)=4u; // no cross-epoch credit
            ESP_LOGW("thermia_topup","[RC09F1] TOPUP_STATUS_INVALIDATED owner_or_pulse_changed=1 NO_TX");
          } else if (elapsed>90000u) {
            THERMIA_FC16_FIELD(w2r65_topup_observation)=5u;
            ESP_LOGW("thermia_topup","[RC09F1] TOPUP_NATIVE_WINDOW_EXPIRED 90s=1 noRetry=1");
          } else if (elapsed>0u && (THERMIA_FC16_FIELD(w2r65_0864_words)[1u] & 0x0004u)!=0u) {
            // Independent controller-origin *runtime* assertion AFTER the TX;
            // the command word returning 0 does not negate a one-shot action.
            THERMIA_FC16_FIELD(w2r65_topup_observation)=2u;
            THERMIA_FC16_OBJECT(oemw_descriptor_preview_status).publish_state(
              "TOP-UP NATIVE ACTIVE OBSERVED / 0864 after ONE D25 pulse / thermal effect unproven / NO RETRY");
            ESP_LOGW("thermia_topup",
              "[RC09F1] TOPUP_NATIVE_ACTIVE_AFTER_ONESHOT epoch=%u elapsedMs=%u src=0864/4 bit=0004 controllerFC16=1 oneTX=1 noRetry=1",
              unsigned(THERMIA_FC16_FIELD(write_arm_ms)),unsigned(elapsed));
          }
        }
      }
      if (st==0x0870u && ct==17u) {
        for (unsigned i=0;i<17u;i++) THERMIA_FC16_FIELD(w2r65_0870_words)[i]=(uint16_t(bytes[7+2*i])<<8)|uint16_t(bytes[8+2*i]);
        THERMIA_FC16_FIELD(w2r65_0870_ms)=rx_now?rx_now:1u;
      }
      if (st==0x0848u && ct==23u) {
        for (unsigned i=0;i<23u;i++)
          THERMIA_FC16_FIELD(c5dn_targets_words)[i]=(uint16_t(bytes[7+2*i])<<8)|uint16_t(bytes[8+2*i]);
        THERMIA_FC16_FIELD(c5dn_targets_rx_ms)=rx_now ? rx_now : 1;
      }
    }
    // C5DO: passive mirror. Frame CRC and native FC16 geometry already validated above.
    if (bytes[0]==0x0F) {
      const uint32_t c5do_now=millis();
      if (st==0x055Au && ct==33u) {
        for (unsigned i=0;i<33u;i++) THERMIA_FC16_FIELD(native_cal_f1_words)[0u+i]=(uint16_t(bytes[7+2*i])<<8)|uint16_t(bytes[8+2*i]);
        THERMIA_FC16_FIELD(native_cal_f1_rx_ms)[0u]=c5do_now ? c5do_now : 1u;
      }
      if (st==0x057Bu && ct==33u) {
        for (unsigned i=0;i<33u;i++) THERMIA_FC16_FIELD(native_cal_f1_words)[33u+i]=(uint16_t(bytes[7+2*i])<<8)|uint16_t(bytes[8+2*i]);
        THERMIA_FC16_FIELD(native_cal_f1_rx_ms)[1u]=c5do_now ? c5do_now : 1u;
      }
      if (st==0x059Cu && ct==33u) {
        for (unsigned i=0;i<33u;i++) THERMIA_FC16_FIELD(native_cal_f1_words)[66u+i]=(uint16_t(bytes[7+2*i])<<8)|uint16_t(bytes[8+2*i]);
        THERMIA_FC16_FIELD(native_cal_f1_rx_ms)[2u]=c5do_now ? c5do_now : 1u;
      }
      if (st==0x05BDu && ct==33u) {
        for (unsigned i=0;i<33u;i++) THERMIA_FC16_FIELD(c5do_evu1_words)[i]=(uint16_t(bytes[7+2*i])<<8)|uint16_t(bytes[8+2*i]);
        THERMIA_FC16_FIELD(c5do_evu1_rx_ms)=c5do_now ? c5do_now : 1u;
      }
      if (st==0x05DEu && ct==33u) {
        for (unsigned i=0;i<33u;i++) THERMIA_FC16_FIELD(c5do_evu2_words)[i]=(uint16_t(bytes[7+2*i])<<8)|uint16_t(bytes[8+2*i]);
        THERMIA_FC16_FIELD(c5do_evu2_rx_ms)=c5do_now ? c5do_now : 1u;
      }
      if (st==0x05FFu && ct==33u) {
        for (unsigned i=0;i<33u;i++) THERMIA_FC16_FIELD(c5do_evu3_words)[i]=(uint16_t(bytes[7+2*i])<<8)|uint16_t(bytes[8+2*i]);
        THERMIA_FC16_FIELD(c5do_evu3_rx_ms)=c5do_now ? c5do_now : 1u;
      }
      if (st==0x0620u && ct==33u) {
        for (unsigned i=0;i<33u;i++) THERMIA_FC16_FIELD(c5do_silent1_words)[i]=(uint16_t(bytes[7+2*i])<<8)|uint16_t(bytes[8+2*i]);
        THERMIA_FC16_FIELD(c5do_silent1_rx_ms)=c5do_now ? c5do_now : 1u;
      }
      if (st==0x0641u && ct==33u) {
        for (unsigned i=0;i<33u;i++) THERMIA_FC16_FIELD(c5do_silent2_words)[i]=(uint16_t(bytes[7+2*i])<<8)|uint16_t(bytes[8+2*i]);
        THERMIA_FC16_FIELD(c5do_silent2_rx_ms)=c5do_now ? c5do_now : 1u;
      }
      if (st==0x0662u && ct==33u) {
        for (unsigned i=0;i<33u;i++) THERMIA_FC16_FIELD(c5do_silent3_words)[i]=(uint16_t(bytes[7+2*i])<<8)|uint16_t(bytes[8+2*i]);
        THERMIA_FC16_FIELD(c5do_silent3_rx_ms)=c5do_now ? c5do_now : 1u;
      }
      if (st==0x0683u && ct==33u) {
        for (unsigned i=0;i<33u;i++) THERMIA_FC16_FIELD(c5do_reduct1_words)[i]=(uint16_t(bytes[7+2*i])<<8)|uint16_t(bytes[8+2*i]);
        THERMIA_FC16_FIELD(c5do_reduct1_rx_ms)=c5do_now ? c5do_now : 1u;
      }
      if (st==0x06A4u && ct==33u) {
        for (unsigned i=0;i<33u;i++) THERMIA_FC16_FIELD(c5do_reduct2_words)[i]=(uint16_t(bytes[7+2*i])<<8)|uint16_t(bytes[8+2*i]);
        THERMIA_FC16_FIELD(c5do_reduct2_rx_ms)=c5do_now ? c5do_now : 1u;
      }
      if (st==0x06C5u && ct==33u) {
        for (unsigned i=0;i<33u;i++) THERMIA_FC16_FIELD(c5do_reduct3_words)[i]=(uint16_t(bytes[7+2*i])<<8)|uint16_t(bytes[8+2*i]);
        THERMIA_FC16_FIELD(c5do_reduct3_rx_ms)=c5do_now ? c5do_now : 1u;
      }
      if (st==0x085Fu && ct==5u) {
        for (unsigned i=0;i<5u;i++) THERMIA_FC16_FIELD(c5do_alarms_words)[i]=(uint16_t(bytes[7+2*i])<<8)|uint16_t(bytes[8+2*i]);
        THERMIA_FC16_FIELD(c5do_alarms_rx_ms)=c5do_now ? c5do_now : 1u;
        // WU11 RC04: receipt is passive evidence; the read completes only
        // after the matching response has been physically ACKed below.
      }
      if (st==0x0884u && ct==60u) {
        for (unsigned i=0;i<60u;i++) THERMIA_FC16_FIELD(c5do_history_words)[i]=(uint16_t(bytes[7+2*i])<<8)|uint16_t(bytes[8+2*i]);
        THERMIA_FC16_FIELD(c5do_history_rx_ms)=c5do_now ? c5do_now : 1u;
      }
    }
    // W2R16 — one native FC16 receipt discriminator for the
    // canonical 21-descriptor OEM ledger. NO UART/TX here.
    // A receipt is SEMANTIC only after a real desired-page
    // physical send (phase3, budget1, timestamp and epoch).
    // RAM-only previews (phase0) can NEVER confirm a write.
    // D1/Curve retains the locally verified W2/NATIVE_WRITE commit
    // adapter below, preventing a second state owner.
    const auto &oemw_geom=THERMIA_FC16_FIELD(w2r6_descriptor_geometry);
    const uint8_t oemw_d=THERMIA_FC16_FIELD(oemw_descriptor);
    const size_t oemw_off=oemw_d>=1u && oemw_d<=25u ?
      size_t(oemw_d-1u)*7u : 0u;
    const bool oemw_normal_geometry_ok=oemw_geom.size()==175u &&
      oemw_d>=1u && oemw_d<=25u &&
      oemw_geom[oemw_off]==THERMIA_FC16_FIELD(oemw_page) &&
      oemw_geom[oemw_off+1u]==THERMIA_FC16_FIELD(oemw_count) &&
      oemw_geom[oemw_off+2u]==THERMIA_FC16_FIELD(oemw_word) &&
      THERMIA_FC16_FIELD(oemw_alert_register)==(oemw_geom[oemw_off+5u]==0u?1800u:1801u) &&
      THERMIA_FC16_FIELD(oemw_alert_mask)==oemw_geom[oemw_off+6u] &&
      THERMIA_FC16_FIELD(oemw_read_register)==(oemw_geom[oemw_off+3u]==2u?1802u:1803u) &&
      THERMIA_FC16_FIELD(oemw_read_mask)==oemw_geom[oemw_off+4u];
    // W2R40: calendar field 0584 is descriptor 22 of the SAME
    // OEMW receipt state machine, not a second acceptor.
    // Existing parameter geometry (21 descriptors) is byte-identical.
    const bool oemw_calendar_geometry_ok=oemw_d==22u &&
      THERMIA_FC16_FIELD(w2r39_calendar_trial_used) &&
      THERMIA_FC16_FIELD(w2r39_calendar_trial_arm_ms)!=0u &&
      uint32_t(now_ms-THERMIA_FC16_FIELD(w2r39_calendar_trial_arm_ms))<=60000UL &&
      THERMIA_FC16_FIELD(oemw_page)==0x057Bu && THERMIA_FC16_FIELD(oemw_count)==33u &&
      THERMIA_FC16_FIELD(oemw_word)==9u &&
      THERMIA_FC16_FIELD(oemw_alert_register)==1800u && THERMIA_FC16_FIELD(oemw_alert_mask)==4u &&
      THERMIA_FC16_FIELD(oemw_read_register)==1802u && THERMIA_FC16_FIELD(oemw_read_mask)==4u &&
      THERMIA_FC16_FIELD(exp441_target_id)==22u &&
      THERMIA_FC16_FIELD(exp452_selected_program)==4u &&
      THERMIA_FC16_FIELD(w2r38_calendar_plan_count)==1u &&
      THERMIA_FC16_FIELD(w2r38_calendar_plan_program)==4u &&
      THERMIA_FC16_FIELD(w2r38_calendar_plan_epoch)==THERMIA_FC16_FIELD(write_arm_ms) &&
      THERMIA_FC16_FIELD(w2r38_calendar_field_plan)[0u]==0x0584u &&
      THERMIA_FC16_FIELD(w2r38_calendar_field_plan)[1u]==THERMIA_FC16_FIELD(oemw_original) &&
      THERMIA_FC16_FIELD(w2r38_calendar_field_plan)[2u]==THERMIA_FC16_FIELD(oemw_desired) &&
      THERMIA_FC16_FIELD(w2r38_calendar_field_plan)[3u]==0x057Bu &&
      THERMIA_FC16_FIELD(oemw_page_snapshot)[9u]==THERMIA_FC16_FIELD(oemw_original) &&
      THERMIA_FC16_FIELD(oemw_original)!=THERMIA_FC16_FIELD(oemw_desired) &&
      THERMIA_FC16_FIELD(oemw_desired)>=1u && THERMIA_FC16_FIELD(oemw_desired)<=59u &&
      (int(THERMIA_FC16_FIELD(oemw_desired))==int(THERMIA_FC16_FIELD(oemw_original))+1 ||
       int(THERMIA_FC16_FIELD(oemw_desired))==int(THERMIA_FC16_FIELD(oemw_original))-1) &&
      THERMIA_FC16_FIELD(w2r37_calendar_snapshot_epoch)==THERMIA_FC16_FIELD(write_arm_ms) &&
      THERMIA_FC16_FIELD(main01_cm930_shadow_epoch)==THERMIA_FC16_FIELD(write_arm_ms) &&
      THERMIA_FC16_FIELD(main01_cm930_shadow_version)==242u &&
      (THERMIA_FC16_FIELD(main01_cm930_shadow_state)==1u ||
       THERMIA_FC16_FIELD(main01_cm930_shadow_state)==2u) &&
      THERMIA_FC16_FIELD(s92_v5_crc_shadow_disagreements)==0u &&
      THERMIA_FC16_FIELD(s92_v5_ambiguous_count)==0u &&
      THERMIA_FC16_FIELD(write_peer_fc17_count)==0u &&
      THERMIA_FC16_FIELD(write_peer_fc16_ack_count)==0u &&
      THERMIA_FC16_FIELD(write_runtime_unknown_fc16_count)==0u &&
      THERMIA_FC16_FIELD(write_runtime_unknown_fc03_count)==0u;
    // W2R42: descriptor23 is ONE editable field of a previously
    // read existing weekly hot-water program. Same OEMW FC16
    // confirmer; same single field/33-word physical page.
    const uint16_t e42reg=THERMIA_FC16_FIELD(w2r42_editor_reg);
    const uint16_t e42page=THERMIA_FC16_FIELD(w2r42_editor_page);
    const uint8_t e42pagei=(e42page>=0x055Au &&
      e42page<=0x059Cu && (e42page-0x055Au)%33u==0u) ?
      uint8_t((e42page-0x055Au)/33u) : 255u;
    const uint16_t e42mask=e42pagei<3u ?
      uint16_t(2u<<e42pagei) : 0u;
    const bool oemw_editor_geometry_ok=oemw_d==23u &&
      THERMIA_FC16_FIELD(w2r42_editor_commit_ms)!=0u &&
      uint32_t(now_ms-THERMIA_FC16_FIELD(w2r42_editor_commit_ms))<=60000UL &&
      THERMIA_FC16_FIELD(w2r42_editor_program)>=1u && THERMIA_FC16_FIELD(w2r42_editor_program)<=8u &&
      THERMIA_FC16_FIELD(exp452_selected_program)==THERMIA_FC16_FIELD(w2r42_editor_program) &&
      THERMIA_FC16_FIELD(oemw_page)==e42page && THERMIA_FC16_FIELD(oemw_count)==33u &&
      e42reg>=e42page && e42reg<e42page+33u &&
      THERMIA_FC16_FIELD(oemw_word)==uint8_t(e42reg-e42page) &&
      THERMIA_FC16_FIELD(oemw_original)==THERMIA_FC16_FIELD(w2r42_editor_original) &&
      THERMIA_FC16_FIELD(oemw_desired)==THERMIA_FC16_FIELD(w2r42_editor_desired) &&
      THERMIA_FC16_FIELD(oemw_page_snapshot)[size_t(THERMIA_FC16_FIELD(oemw_word))]==THERMIA_FC16_FIELD(oemw_original) &&
      THERMIA_FC16_FIELD(oemw_original)!=THERMIA_FC16_FIELD(oemw_desired) &&
      THERMIA_FC16_FIELD(oemw_alert_register)==1800u && THERMIA_FC16_FIELD(oemw_read_register)==1802u &&
      THERMIA_FC16_FIELD(oemw_alert_mask)==e42mask && THERMIA_FC16_FIELD(oemw_read_mask)==e42mask &&
      THERMIA_FC16_FIELD(exp441_target_id)==23u &&
      THERMIA_FC16_FIELD(w2r37_calendar_snapshot_epoch)==THERMIA_FC16_FIELD(write_arm_ms) &&
      THERMIA_FC16_FIELD(main01_cm930_shadow_epoch)==THERMIA_FC16_FIELD(write_arm_ms) &&
      THERMIA_FC16_FIELD(main01_cm930_shadow_version)==242u &&
      (THERMIA_FC16_FIELD(main01_cm930_shadow_state)==1u || THERMIA_FC16_FIELD(main01_cm930_shadow_state)==2u) &&
      THERMIA_FC16_FIELD(s92_v5_crc_shadow_disagreements)==0u &&
      THERMIA_FC16_FIELD(s92_v5_ambiguous_count)==0u &&
      THERMIA_FC16_FIELD(write_peer_fc17_count)==0u &&
      THERMIA_FC16_FIELD(write_peer_fc16_ack_count)==0u &&
      THERMIA_FC16_FIELD(write_runtime_unknown_fc16_count)==0u &&
      THERMIA_FC16_FIELD(write_runtime_unknown_fc03_count)==0u;
                          const bool cal32_confirm_geometry_ok=[&]()->bool {
      const unsigned sel=THERMIA_FC16_FIELD(cal32_selected),epoch=THERMIA_FC16_FIELD(write_arm_ms);
      if(sel<=8u || sel>32u || !THERMIA_FC16_FIELD(cal32_batch_active) ||
         THERMIA_FC16_FIELD(cal32_batch_epoch)!=epoch || epoch==0u ||
         THERMIA_FC16_FIELD(cal32_batch_index)>=THERMIA_FC16_FIELD(cal32_batch_count) ||
         THERMIA_FC16_FIELD(cal32_batch_count)>5u || THERMIA_FC16_FIELD(cal32_batch_sends)>5u ||
         !THERMIA_FC16_FIELD(cal32_batch_wait) || THERMIA_FC16_FIELD(oemw_descriptor)!=23u ||
         THERMIA_FC16_FIELD(exp441_target_id)!=23u || THERMIA_FC16_FIELD(oemw_count)!=33u ||
         st!=THERMIA_FC16_FIELD(oemw_page) || ct!=33u || THERMIA_FC16_FIELD(oemw_word)>=33u ||
         THERMIA_FC16_FIELD(oemw_epoch)!=epoch || !THERMIA_FC16_FIELD(cal32_source_ms) ||
         uint32_t(now_ms-THERMIA_FC16_FIELD(cal32_source_ms))>=300000u ||
         THERMIA_FC16_FIELD(main01_cm930_shadow_epoch)!=epoch ||
         THERMIA_FC16_FIELD(main01_cm930_shadow_version)!=242u ||
         (THERMIA_FC16_FIELD(main01_cm930_shadow_state)!=1u && THERMIA_FC16_FIELD(main01_cm930_shadow_state)!=2u) ||
         st<0x05BDu || st>0x06C5u || ((st-0x055Au)%33u)!=0u)return false;
      const unsigned domain=(sel-1u)/8u,prog=(sel-1u)%8u+1u;
      const unsigned base=(domain==1u?0x05BCu:(domain==2u?0x061Eu:0x0680u))+12u*(prog-1u);
      static const unsigned off[5]={1u,2u,6u,7u,11u};
      const unsigned f=THERMIA_FC16_FIELD(cal32_batch_order)[THERMIA_FC16_FIELD(cal32_batch_index)];
      if(f>=5u || base+off[f]!=unsigned(st+THERMIA_FC16_FIELD(oemw_word)) ||
         THERMIA_FC16_FIELD(oemw_desired)!=THERMIA_FC16_FIELD(cal32_batch_target)[f] ||
         THERMIA_FC16_FIELD(oemw_alert_register)!=1800u || THERMIA_FC16_FIELD(oemw_read_register)!=1802u ||
         THERMIA_FC16_FIELD(oemw_alert_mask)!=uint16_t(2u<<((st-0x055Au)/33u)) ||
         THERMIA_FC16_FIELD(oemw_read_mask)!=THERMIA_FC16_FIELD(oemw_alert_mask) ||
         THERMIA_FC16_FIELD(oemw_page_snapshot)[THERMIA_FC16_FIELD(oemw_word)]!=THERMIA_FC16_FIELD(oemw_original) ||
         THERMIA_FC16_FIELD(w2r42_editor_page)!=st ||
         THERMIA_FC16_FIELD(w2r42_editor_reg)!=st+THERMIA_FC16_FIELD(oemw_word) ||
         THERMIA_FC16_FIELD(w2r42_editor_program)!=prog ||
         !THERMIA_FC16_FIELD(w2r42_editor_commit_ms) ||
         uint32_t(now_ms-THERMIA_FC16_FIELD(w2r42_editor_commit_ms))>60000u)return false;
      for(unsigned k=0;k<5u;k++)
        if(THERMIA_FC16_FIELD(cal32_stage)[k]!=THERMIA_FC16_FIELD(cal32_batch_target)[k])return false;
      return true;
    }();
    const bool cal26_confirm_geometry_ok=THERMIA_FC16_FIELD(svc22_delete_pending) && THERMIA_FC16_FIELD(svc25_delete_phase)==1u &&
      THERMIA_FC16_FIELD(svc22_delete_epoch)==THERMIA_FC16_FIELD(write_arm_ms) && THERMIA_FC16_FIELD(svc22_delete_slot)==THERMIA_FC16_FIELD(cal32_selected) &&
      THERMIA_FC16_FIELD(oemw_descriptor)==23u && THERMIA_FC16_FIELD(exp441_target_id)==23u &&
      THERMIA_FC16_FIELD(oemw_page)==st && ct==33u && st>=0x055Au && st<=0x06C5u && (st-0x055Au)%33u==0u &&
      THERMIA_FC16_FIELD(w2r42_editor_page)==st && THERMIA_FC16_FIELD(w2r42_editor_commit_ms)==THERMIA_FC16_FIELD(cal26_step_ms) &&
      THERMIA_FC16_FIELD(cal26_step_ms)!=0u && uint32_t(now_ms-THERMIA_FC16_FIELD(cal26_step_ms))<60000u;
    const bool oemw_geometry_ok=cal26_confirm_geometry_ok ||
      oemw_normal_geometry_ok || oemw_calendar_geometry_ok ||
      oemw_editor_geometry_ok || cal32_confirm_geometry_ok;
    const bool oemw_exact_fc16=bytes[0]==0x0Fu &&
      ct>0u && ct<=33u &&
      bc==uint16_t(ct*2u) && bytes.size()==size_t(9u+2u*ct) &&
      st==THERMIA_FC16_FIELD(oemw_page) && ct==THERMIA_FC16_FIELD(oemw_count) &&
      THERMIA_FC16_FIELD(oemw_word)<ct && oemw_geometry_ok;
    const bool oemw_confirm_eligible=oemw_exact_fc16 &&
      THERMIA_FC16_FIELD(native_transaction_state)[1]==3u && THERMIA_FC16_FIELD(oemw_alert_pending) &&
      THERMIA_FC16_FIELD(oemw_physical_attempts)==1u &&
      THERMIA_FC16_FIELD(oemw_delivery_ms)!=0u &&
      uint32_t(now_ms-THERMIA_FC16_FIELD(oemw_delivery_ms))<60000UL &&
      THERMIA_FC16_FIELD(oemw_epoch)==THERMIA_FC16_FIELD(write_arm_ms) &&
      THERMIA_FC16_FIELD(main01_m6_session_state)==5u &&
      THERMIA_FC16_FIELD(main01_native_accepted_epoch)==THERMIA_FC16_FIELD(write_arm_ms) &&
      THERMIA_FC16_FIELD(m6s_epoch)==THERMIA_FC16_FIELD(write_arm_ms) &&
      THERMIA_FC16_FIELD(thermia_parser_resync_count)==THERMIA_FC16_FIELD(write_resync_baseline) &&
      THERMIA_FC16_FIELD(thermia_rx_buffer_drop_count)==THERMIA_FC16_FIELD(write_drop_baseline);
    if(oemw_confirm_eligible) {
      const uint16_t actual=u16(bytes,7u+2u*THERMIA_FC16_FIELD(oemw_word));
      THERMIA_FC16_FIELD(oemw_last_controller_word)=actual;
      THERMIA_FC16_FIELD(oemw_last_controller_receipt_ms)=now_ms;
      if(THERMIA_FC16_FIELD(oemw_descriptor)!=1u) {
        // W2R19: D4 may now complete ONLY after genuine
        // physical desired-page delivery and controller FC16.
        // D2 + Cooling D15-D18/D20 now use bounded same-owner S92 write guards.
        if(THERMIA_FC16_FIELD(oemw_confirm_receipts)<255u) ++THERMIA_FC16_FIELD(oemw_confirm_receipts);
        THERMIA_FC16_FIELD(oemw_read_pending)=false;
         bool other_words_unchanged=THERMIA_FC16_FIELD(oemw_page_snapshot).size()>=size_t(ct);
         const bool fast=THERMIA_FC16_FIELD(oemw_descriptor)==23u &&
           THERMIA_FC16_FIELD(w2r68_fast_active) && THERMIA_FC16_FIELD(w2r56_batch_active) &&
           THERMIA_FC16_FIELD(w2r68_fast_page)==st && ct==33u &&
           THERMIA_FC16_FIELD(w2r68_fast_changes)>=2u &&
           THERMIA_FC16_FIELD(w2r68_fast_changes)<=5u;
         const unsigned fofs[5]={1u,2u,6u,7u,11u};
         const unsigned base=12u*(unsigned(THERMIA_FC16_FIELD(w2r67_batch_program))-1u);
         uint64_t actualmask=0ULL;
        if(THERMIA_FC16_FIELD(w2r68_fast_active) && !fast)other_words_unchanged=false;
        for (uint8_t wi=0u;wi<ct && other_words_unchanged;wi++) {
         if(THERMIA_FC16_FIELD(svc22_delete_pending) && THERMIA_FC16_FIELD(svc25_delete_phase)==1u && THERMIA_FC16_FIELD(oemw_descriptor)==23u) {
           const unsigned p=THERMIA_FC16_FIELD(svc22_delete_slot),d=(p-1u)/8u,slot=(p-1u)%8u;
           const unsigned db=98u*d+12u*slot,ix=unsigned(st-0x055Au)+wi;
           const uint16_t got=u16(bytes,7u+2u*wi);
           if(ix>=db && ix<db+12u) {
             if(got!=THERMIA_FC16_FIELD(cal26_target)[ix-db])other_words_unchanged=false;
           } else if(ix<392u && ix%98u==96u) {
             // Mask belongs to controller; selected domain may normalize empty holes only.
             const unsigned g=ix/98u;
             if(got>255u)other_words_unchanged=false;
             static constexpr uint16_t empty[12]={0,0,0,31,12,0,0,0,31,12,0,0};
             for(unsigned k=0;k<8u;k++){
               if(g==d && k==slot)continue;
               bool blank=true;for(unsigned w=0;w<12u;w++)if(THERMIA_FC16_FIELD(svc25_delete_baseline)[98u*g+12u*k+w]!=empty[w])blank=false;
               if((g!=d || !blank) && ((got^THERMIA_FC16_FIELD(oemw_page_snapshot)[wi])&(1u<<k)))other_words_unchanged=false;
             }
           } else if(ix<392u && ix%98u==97u) {
             if(got>255u)other_words_unchanged=false; // live status, not a setting
           } else if(ix<392u && got!=THERMIA_FC16_FIELD(oemw_page_snapshot)[wi])other_words_unchanged=false;
           // 392..395 opaque controller tail: preserved on TX, not an editable record.
         } else if(fast && (THERMIA_FC16_FIELD(w2r68_fast_mask)&(uint64_t(1)<<wi))) {
             bool found=false;
             for(unsigned k=0u;k<5u;k++) {
               const unsigned ix=base+fofs[k];
               if(ix<96u && ix/33u==unsigned((st-0x055Au)/33u) &&
                  ix%33u==wi &&
                  THERMIA_FC16_FIELD(w2r56_batch_original)[k]!=THERMIA_FC16_FIELD(w2r56_batch_target)[k]) {
                 found=u16(bytes,7u+2u*wi)==THERMIA_FC16_FIELD(w2r56_batch_target)[k];
                 break;
               }
             }
             if(found)actualmask|=uint64_t(1)<<wi;
             else other_words_unchanged=false;
           } else if(wi!=THERMIA_FC16_FIELD(oemw_word) &&
                   u16(bytes,7u+2u*wi)!=THERMIA_FC16_FIELD(oemw_page_snapshot)[wi]) {
            other_words_unchanged=false;
           }
         }
         if(fast && actualmask!=THERMIA_FC16_FIELD(w2r68_fast_mask))other_words_unchanged=false;
        if(actual==THERMIA_FC16_FIELD(oemw_desired) && other_words_unchanged) {
          native_transition(14u /* OEM_CLOSE_SINGLE */, 1u);
          THERMIA_FC16_FIELD(oemw_alert_pending)=false;
          if ((THERMIA_FC16_FIELD(oemw_descriptor)>=4u && THERMIA_FC16_FIELD(oemw_descriptor)<=18u) ||
#if defined(THERMIA_FC16_MIGRATION_BODY)
              (THERMIA_FC16_FIELD(oemw_descriptor)==3u || THERMIA_FC16_FIELD(oemw_descriptor)==24u || THERMIA_FC16_FIELD(oemw_descriptor)==25u)) {
#else
              (THERMIA_FC16_FIELD(oemw_descriptor)==20u || THERMIA_FC16_FIELD(oemw_descriptor)==2u || THERMIA_FC16_FIELD(oemw_descriptor)==3u || THERMIA_FC16_FIELD(oemw_descriptor)==24u || THERMIA_FC16_FIELD(oemw_descriptor)==25u)) {
#endif
            native_transition(2u /* SEMANTIC_IDLE_CLEAR_TIMES */);
            THERMIA_FC16_FIELD(w1_curve_armed)=false; THERMIA_FC16_FIELD(w1_curve_selector_sent)=false;
            THERMIA_FC16_FIELD(w1_curve_session_epoch)=0u;
            THERMIA_FC16_FIELD(w2_curve_desired_pending)=false;
            (void)0;
            THERMIA_FC16_OBJECT(oemw_descriptor_preview_status).publish_state(
              "COMPLETE / POSITIVE / controller confirmed exact selected register / no retry");
          }
          if(THERMIA_FC16_FIELD(oemw_descriptor)==23u && THERMIA_FC16_FIELD(cal32_batch_active)) {
            THERMIA_FC16_OBJECT(cal32_status).publish_state("NEW-DOMAIN CONTROLLER FC16 ACCEPTED / checking exact source before next field");
            ESP_LOGW("thermia_cal32","[W2R88] CAL32_FIELD_CONFIRMED reg=%04X actual=%u from=controllerFC16",unsigned(st+THERMIA_FC16_FIELD(oemw_word)),unsigned(actual));
          }
          if(THERMIA_FC16_FIELD(oemw_descriptor)==23u && THERMIA_FC16_FIELD(svc22_delete_pending) && THERMIA_FC16_FIELD(svc25_delete_phase)==1u) {
            THERMIA_FC16_OBJECT(cal32_status).publish_state("RUNNING / exact page confirmed; verifying record before next step");
          } else if(THERMIA_FC16_FIELD(oemw_descriptor)==23u && !THERMIA_FC16_FIELD(cal32_batch_active)) {
            // Controller-origin FC16 is the ONLY authority to
            // rebase the selected F1 page; staged HA changes
            // for OTHER fields are intentionally preserved.
            const size_t index=size_t(st-0x055Au)+size_t(THERMIA_FC16_FIELD(oemw_word));
            if(index<96u && THERMIA_FC16_FIELD(native_cal_f1_words).size()>=99u) {
              THERMIA_FC16_FIELD(native_cal_f1_words)[index]=actual;
               if(fast) {
                 for(unsigned k=0u;k<5u;k++) if(
                   THERMIA_FC16_FIELD(w2r56_batch_original)[k]!=THERMIA_FC16_FIELD(w2r56_batch_target)[k]) {
                   const unsigned ix=base+fofs[k];
                   if(ix<96u && ix/33u==unsigned((st-0x055Au)/33u))
                     THERMIA_FC16_FIELD(native_cal_f1_words)[ix]=THERMIA_FC16_FIELD(w2r56_batch_target)[k];
                 }
               }
              THERMIA_FC16_FIELD(w2r37_calendar_snapshot_ms)=now_ms ? now_ms : 1u;
              THERMIA_FC16_FIELD(w2r37_calendar_snapshot_epoch)=THERMIA_FC16_FIELD(write_arm_ms);
              THERMIA_FC16_FIELD(w2r38_calendar_plan_count)=0u;
              (void)0;
            }
            THERMIA_FC16_OBJECT(exp452_status).publish_state(
              "EDITOR FIELD CONFIRMED / actual controller FC16 / re-preview remaining edits; no auto-next");
            ESP_LOGW("thermia_oemw",
              "[W2R42] CAL_EDITOR_FIELD_CONFIRMED p=%u reg=%04X actual=%u attempts=1 NO_AUTO_NEXT=1",
              unsigned(THERMIA_FC16_FIELD(w2r42_editor_program)),unsigned(st+THERMIA_FC16_FIELD(oemw_word)),unsigned(actual));
          }
          if(THERMIA_FC16_FIELD(oemw_descriptor)==22u) {
            (void)0;
            THERMIA_FC16_FIELD(w2r39_calendar_trial_receipts)=THERMIA_FC16_FIELD(oemw_confirm_receipts);
            THERMIA_FC16_OBJECT(exp452_status).publish_state(
              "TRIAL CONTROLLER-CONFIRMED / genuine FC16 exact 33-word page / re-read to verify persistence");
            ESP_LOGW("thermia_oemw",
              "[W2R40] CALENDAR_CONFIRMED_WITH_COMMON_OEMW d=22 reg=0584 actual=%u changedWords=1 attempts=1 DE_LOW",
              unsigned(actual));
          }
          ESP_LOGW("thermia_oemw","[OEMW] CONTROLLER_ACCEPTED d=%u reg=%04X actual=%u physicalAttempts=%u receipts=%u TX_UNCHANGED",
            unsigned(THERMIA_FC16_FIELD(oemw_descriptor)),unsigned(st+THERMIA_FC16_FIELD(oemw_word)),unsigned(actual),
            unsigned(THERMIA_FC16_FIELD(oemw_physical_attempts)),unsigned(THERMIA_FC16_FIELD(oemw_confirm_receipts)));
          THERMIA_FC16_OBJECT(thermia_write_last_event).publish_state(
            "OEMW COMPLETE / controller confirmed exact register / NO NEW TX AUTH");
        } else {
          if(THERMIA_FC16_FIELD(oemw_descriptor)==23u && THERMIA_FC16_FIELD(cal32_batch_active)) {
            THERMIA_FC16_OBJECT(cal32_status).publish_state("INCONCLUSIVE / new-domain FC16 page differs; NO REPEAT");
            THERMIA_FC16_FIELD(cal32_batch_active)=false;
          }
          if(THERMIA_FC16_FIELD(oemw_descriptor)==23u && THERMIA_FC16_FIELD(svc22_delete_pending) && THERMIA_FC16_FIELD(svc25_delete_phase)==1u) {
            native_transition(11u /* OEM_CANCEL */);
          } else if(THERMIA_FC16_FIELD(oemw_descriptor)==23u && !THERMIA_FC16_FIELD(cal32_batch_active)) {
            THERMIA_FC16_OBJECT(exp452_status).publish_state(
              "EDITOR FIELD INCONCLUSIVE / controller value or other page words differ; NO AUTO RETRY");
            if(!other_words_unchanged) {
              native_transition(11u /* OEM_CANCEL */);
              if(THERMIA_FC16_FIELD(w2r68_fast_active) &&
                 THERMIA_FC16_FIELD(oemw_physical_attempts)==1u &&
                 THERMIA_FC16_FIELD(exp430_page)==st && THERMIA_FC16_FIELD(exp430_count)==ct) {
                native_transition(2u /* SEMANTIC_IDLE_CLEAR_TIMES */);
                THERMIA_FC16_OBJECT(exp452_status).publish_state(
                  "FAST PAGE INCONCLUSIVE / controller FC16 mismatch / batch halted, calendar unlocked, NO RETRY");
                ESP_LOGW("thermia_calendar",
                  "[W2R68] FAST_PAGE_FC16_MISMATCH_TERMINAL sharedLease=RELEASED noRetry=1");
              }
            }
          }
          if(THERMIA_FC16_FIELD(oemw_descriptor)==22u) {
            THERMIA_FC16_FIELD(w2r39_calendar_trial_receipts)=THERMIA_FC16_FIELD(oemw_confirm_receipts);
            if(!other_words_unchanged) {
              native_transition(11u /* OEM_CANCEL */);
              (void)0;
              THERMIA_FC16_OBJECT(exp452_status).publish_state(
                "TRIAL ABORT / controller calendar page changed outside selected field / no retry");
            } else {
              THERMIA_FC16_OBJECT(exp452_status).publish_state(
                "TRIAL INCONCLUSIVE / controller not yet at target / physical retry held");
            }
          }
          // OEM retries are documented, but physical retry
          // unvalidated descriptors remain blocked; D2 is now specifically bounded.
          ESP_LOGW("thermia_oemw","[OEMW] CONTROLLER_UNCONFIRMED d=%u reg=%04X actual=%u requested=%u otherWordsUnchanged=%u NO_AUTO_RETRY",
            unsigned(THERMIA_FC16_FIELD(oemw_descriptor)),unsigned(st+THERMIA_FC16_FIELD(oemw_word)),
            unsigned(actual),unsigned(THERMIA_FC16_FIELD(oemw_desired)),unsigned(other_words_unchanged));
          // W2R66: XTR LIVE W2R65 D25 one-shot: exact ONE desired page was
          // physically sent, but the next genuine controller FC16 returned
          // 0430=0 with all other 042E words unchanged. User physically
          // observed DHW start. For one-shot commands 0 is not a durable
          // semantic negative, nor does it prove the boost operation.
          // Keep result INCONCLUSIVE; NEVER retry or send a guessed reset.
          // Crucially, release the legacy NATIVE_WRITE and OEMW terminal leases
          // after this EXACT source-matched page, otherwise the native
          // calendar/CURRENT refresh stays blocked at native_write_state=6.
          // No other descriptor/failed confirmation gets this release.
          const bool w2r66_topup_terminal =
            THERMIA_FC16_FIELD(oemw_descriptor)==25u &&
            st==0x042Eu && ct==15u &&
            THERMIA_FC16_FIELD(oemw_page)==0x042Eu && THERMIA_FC16_FIELD(oemw_count)==15u &&
            THERMIA_FC16_FIELD(oemw_word)==2u &&
            THERMIA_FC16_FIELD(oemw_original)==0u && THERMIA_FC16_FIELD(oemw_desired)==1u &&
            actual==0u && other_words_unchanged &&
            THERMIA_FC16_FIELD(oemw_physical_attempts)==1u &&
            THERMIA_FC16_FIELD(native_transaction_state)[0]==5u && THERMIA_FC16_FIELD(exp430_page)==0x042Eu &&
            THERMIA_FC16_FIELD(exp430_word)==2u && THERMIA_FC16_FIELD(exp441_target_id)==25u &&
            THERMIA_FC16_FIELD(w2r65_trial_commit_descriptor)==25u &&
            THERMIA_FC16_FIELD(w2r65_trial_commit_epoch)==THERMIA_FC16_FIELD(write_arm_ms) &&
            THERMIA_FC16_FIELD(w2r65_trial_commit_ms)!=0u &&
            uint32_t(now_ms-THERMIA_FC16_FIELD(w2r65_trial_commit_ms))<=60000UL;
          if (w2r66_topup_terminal) {
            native_transition(11u /* OEM_CANCEL */);
            native_transition(2u /* SEMANTIC_IDLE_CLEAR_TIMES */);
            THERMIA_FC16_FIELD(w1_curve_armed)=false;
            THERMIA_FC16_FIELD(w1_curve_selector_sent)=false;
            THERMIA_FC16_FIELD(w1_curve_session_epoch)=0u;
            THERMIA_FC16_FIELD(w2_curve_desired_pending)=false;
            (void)0;
            THERMIA_FC16_FIELD(w2r65_trial_commit_ms)=0u;
            THERMIA_FC16_FIELD(w2r65_trial_commit_epoch)=0u;
            THERMIA_FC16_FIELD(w2r65_trial_commit_descriptor)=0u;
            THERMIA_FC16_OBJECT(oemw_descriptor_preview_status).publish_state(
              THERMIA_FC16_FIELD(w2r65_topup_observation)==2u ?
              "TOP-UP NATIVE ACTIVE OBSERVED / one pulse TX, 042E returned 0 / NO RETRY" :
              "TOP-UP PULSE SENT / 042E returned 0 / awaiting independent 0864 status / NO RETRY");
            THERMIA_FC16_OBJECT(thermia_write_last_event).publish_state(
              "W2R66 TOP-UP terminal released / DHW state separate / no retry / native refresh ready");
            ESP_LOGW("thermia_oemw",
              "[W2R66] TOPUP_ONESHOT_0_RETURN_TERMINAL d=25 reg=0430 actual=0 physical=1 otherWords=UNCHANGED result=INCONCLUSIVE NO_RETRY CALENDAR_UNLOCKED=1");
          }
          // A true, bounded negative is distinguishable from silence:
          // original selected value seen twice AFTER actual physical TX,
          // at least 5s elapsed, session/CRC/source already qualified.
          // Only then release this trial to allow a NEW explicit user edit.
          // Any unexpected value, no response, corruption or lost owner
          // remains pending/fail-closed, never a blind retransmission.
          if (((THERMIA_FC16_FIELD(oemw_descriptor)>=4u && THERMIA_FC16_FIELD(oemw_descriptor)<=18u) ||
#if defined(THERMIA_FC16_MIGRATION_BODY)
               (THERMIA_FC16_FIELD(oemw_descriptor)==3u || THERMIA_FC16_FIELD(oemw_descriptor)==24u || THERMIA_FC16_FIELD(oemw_descriptor)==25u)) &&
#else
               (THERMIA_FC16_FIELD(oemw_descriptor)==20u || THERMIA_FC16_FIELD(oemw_descriptor)==2u || THERMIA_FC16_FIELD(oemw_descriptor)==3u || THERMIA_FC16_FIELD(oemw_descriptor)==24u || THERMIA_FC16_FIELD(oemw_descriptor)==25u)) &&
#endif
              actual==THERMIA_FC16_FIELD(oemw_original) &&
              THERMIA_FC16_FIELD(oemw_confirm_receipts)>=2u &&
              uint32_t(now_ms-THERMIA_FC16_FIELD(oemw_delivery_ms))>=5000UL &&
              THERMIA_FC16_FIELD(native_transaction_state)[0]==5u &&
              THERMIA_FC16_FIELD(w2r25_heating_session_active) &&
              THERMIA_FC16_FIELD(w2r25_heating_session_epoch)==THERMIA_FC16_FIELD(write_arm_ms)) {
            bool other_words_unchanged=THERMIA_FC16_FIELD(oemw_page_snapshot).size()>=size_t(ct);
            for (uint8_t wi=0u;wi<ct && other_words_unchanged;wi++) {
              if (wi!=THERMIA_FC16_FIELD(oemw_word) &&
                  u16(bytes,7u+2u*wi)!=THERMIA_FC16_FIELD(oemw_page_snapshot)[wi])
                other_words_unchanged=false;
            }
            if (other_words_unchanged) {
              native_transition(11u /* OEM_CANCEL */);
              native_transition(2u /* SEMANTIC_IDLE_CLEAR_TIMES */);
              THERMIA_FC16_FIELD(w1_curve_armed)=false; THERMIA_FC16_FIELD(w1_curve_selector_sent)=false;
              THERMIA_FC16_FIELD(w1_curve_session_epoch)=0u;
              THERMIA_FC16_FIELD(w2_curve_desired_pending)=false;
              THERMIA_FC16_OBJECT(thermia_write_last_event).publish_state(
                "W2R27 / controller twice original after TX / retry via NEW HA edit only");
              ESP_LOGW("thermia_oemw","[W2R25] CONTROLLER_NEGATIVE_RELEASE d=%u original=%u requested=%u receipts=%u userRetryOnly=1 NO_TX",
                unsigned(THERMIA_FC16_FIELD(oemw_descriptor)),unsigned(actual),
                unsigned(THERMIA_FC16_FIELD(oemw_desired)),unsigned(THERMIA_FC16_FIELD(oemw_confirm_receipts)));
            }
          }
        }
      }
    }
    // W2R16: a newer controller-originated FC16 supersedes
    // RAM-only descriptor preview, never reports "write accepted".
    // No competing RX reader, no TX.
    if (bytes[0]==0x0Fu && THERMIA_FC16_FIELD(oemw_preview_valid) &&
        THERMIA_FC16_FIELD(native_transaction_state)[1]==0u && THERMIA_FC16_FIELD(oemw_epoch)==THERMIA_FC16_FIELD(write_arm_ms) &&
        st==THERMIA_FC16_FIELD(oemw_page) && ct==THERMIA_FC16_FIELD(oemw_count) &&
        THERMIA_FC16_FIELD(oemw_word)<ct && now_ms>=THERMIA_FC16_FIELD(oemw_preview_ms)) {
      const uint16_t actual=u16(bytes,7+2u*THERMIA_FC16_FIELD(oemw_word));
      if (actual!=THERMIA_FC16_FIELD(oemw_original)) {
        const uint8_t old_d=THERMIA_FC16_FIELD(oemw_descriptor);
        THERMIA_FC16_FIELD(oemw_preview_valid)=false; THERMIA_FC16_FIELD(oemw_descriptor)=0u;
        THERMIA_FC16_FIELD(oemw_result)=2u;
        THERMIA_FC16_OBJECT(oemw_descriptor_preview_status).publish_state(
          "CANCELLED / newer controller FC16 changed baseline / NO TX");
        ESP_LOGW("thermia_oemw","[W2R16] PREVIEW_REVOKED d=%u reg=%04X actual=%u old=%u requested=%u NO_TX",
          unsigned(old_d),unsigned(st+THERMIA_FC16_FIELD(oemw_word)),unsigned(actual),
          unsigned(THERMIA_FC16_FIELD(oemw_original)),unsigned(THERMIA_FC16_FIELD(oemw_desired)));
      }
    }
    THERMIA_FC16_FIELD(write_fc16_seen)++; THERMIA_FC16_OBJECT(thermia_write_fc16_seen_sensor).publish_state(float(THERMIA_FC16_FIELD(write_fc16_seen)));
#if defined(THERMIA_FC16_MIGRATION_BODY)
    do { if (private_diagnostics) { ESP_LOGV("thermia_write","[WRITE] FC16_CAPTURE stage=%u n=%u start=%04X count=%u afterR1=%ums afterACK=%ums RAW=%s",unsigned(THERMIA_FC16_FIELD(write_stage)),unsigned(THERMIA_FC16_FIELD(write_fc16_seen)),unsigned(st),unsigned(ct),unsigned(THERMIA_FC16_FIELD(write_tx_ms)?now_ms-THERMIA_FC16_FIELD(write_tx_ms):0),unsigned(THERMIA_FC16_FIELD(native_startup_ack_ms)[0]?now_ms-THERMIA_FC16_FIELD(native_startup_ack_ms)[0]:0),raw325); } } while (false);
#else
    ESP_LOGV("thermia_write","[WRITE] FC16_CAPTURE stage=%u n=%u start=%04X count=%u afterR1=%ums afterACK=%ums RAW=%s",unsigned(THERMIA_FC16_FIELD(write_stage)),unsigned(THERMIA_FC16_FIELD(write_fc16_seen)),unsigned(st),unsigned(ct),unsigned(THERMIA_FC16_FIELD(write_tx_ms)?now_ms-THERMIA_FC16_FIELD(write_tx_ms):0),unsigned(THERMIA_FC16_FIELD(native_startup_ack_ms)[0]?now_ms-THERMIA_FC16_FIELD(native_startup_ack_ms)[0]:0),raw325);
#endif

    // CONFIG_ACK — capture config ACK ownership BEFORE any page-specific
    // handler below is allowed to advance/close its state.
    const bool config_ack_config_shape =
      (st==0x03E8 && (ct==13u || ct==14u)) || (st==0x03FC && ct==11) ||
      (st==0x0410 && (ct==21u || ct==22u)) || (st==0x042E && ct==15) ||
      (st==0x0442 && ct==13) || (st==0x0456 && ct==12) ||
      (st==0x046A && ct==18) || (st==0x047E && ct==19) ||
      (st==0x0492 && (ct==9u || ct==11u)) ||
      (st==0x04BA && ct==22) || (st==0x04D8 && ct==27) ||
      (st==0x04F6 && ct==14) || (st==0x050A && ct==19) ||
      (st==0x051E && (ct==9u || ct==10u)) || (st==0x0532 && ct==18) ||
      (st==0x0546 && ct==20) ||
      (st==0x055A && ct==33) || (st==0x057B && ct==33) ||
      (st==0x059C && ct==33) || (st==0x05BD && ct==33) ||
      (st==0x05DE && ct==33) || (st==0x05FF && ct==33) ||
      (st==0x0620 && ct==33) || (st==0x0641 && ct==33) ||
      (st==0x0662 && ct==33) || (st==0x0683 && ct==33) ||
      (st==0x06A4 && ct==33) || (st==0x06C5 && ct==33) ||
      (st==0x06EA && ct==7)  || (st==0x06F1 && ct==3) ||
      (st==0x06F4 && ct==19);

    const uint8_t config_ack_ws_before=THERMIA_FC16_FIELD(write_write_state);
    const uint8_t config_ack_e378_before=THERMIA_FC16_FIELD(native_legacy_lifecycle_state)[0];
    const uint8_t config_ack_e379_before=THERMIA_FC16_FIELD(native_legacy_lifecycle_state)[1];
    const uint8_t config_ack_e380_before=THERMIA_FC16_FIELD(native_legacy_lifecycle_state)[2];
    const uint8_t legacy_dated_calendar_state_before=0u;
    const uint8_t calendar_reader_state_before=THERMIA_FC16_FIELD(exp452_state);

    // EXP431 — snapshot generic transaction ownership BEFORE
    // the page-specific parser may advance/close NATIVE_WRITE.
    const uint8_t exp431_e430_before=THERMIA_FC16_FIELD(native_transaction_state)[0];
    const uint16_t exp431_page_before=THERMIA_FC16_FIELD(exp430_page);
    const uint8_t exp431_count_before=THERMIA_FC16_FIELD(exp430_count);

    const bool config_ack_03e8_transaction_owner =
      st==0x03E8 && ct==14 &&
      (config_ack_ws_before==3 || config_ack_ws_before==6 || config_ack_ws_before==8);

    // Autonomous 03E8 is already locally observed. Keep this narrow:
    // only fully idle production state after Configuration has already
    // been synchronized.
    const bool config_ack_03e8_autonomous_owner =
      st==0x03E8 && ct==14 &&
      config_ack_ws_before==0 &&
      THERMIA_FC16_FIELD(write_config_synced) &&
      !THERMIA_FC16_FIELD(write_pending_valid) &&
      THERMIA_FC16_FIELD(write_dirty_mask)==0 &&
      (config_ack_e378_before==7 || config_ack_e378_before==5) &&
      0u==0 &&
      (config_ack_e379_before==7 || config_ack_e379_before==5) &&
      THERMIA_FC16_FIELD(exp379_dirty_mask)==0 &&
      (config_ack_e380_before==0 || config_ack_e380_before==7) &&
      !false && !false &&
      legacy_dated_calendar_state_before==0;

    const bool config_ack_042e_owner =
      st==0x042E && ct==15 &&
      (config_ack_e378_before==4 || config_ack_e378_before==6);

    const bool config_ack_0442_owner =
      st==0x0442 && ct==13 &&
      (config_ack_e379_before==6 ||
       (config_ack_e379_before==4 && THERMIA_FC16_FIELD(native_legacy_target_word)[1]!=11));

    const bool config_ack_0546_owner =
      st==0x0546 && ct==20 &&
      (config_ack_e380_before==6 ||
       (config_ack_e380_before==4 && THERMIA_FC16_FIELD(native_legacy_target_word)[2]!=13));

    // W2R10: OEM ledger owns the enabled Heating Curve receipt.
    // The generic NATIVE_WRITE receipt gate is only a compatibility
    // adapter for other, still-disabled descriptors.
    const bool oemw_curve_receipt_owner =
      THERMIA_FC16_FIELD(oemw_descriptor)==1u && THERMIA_FC16_FIELD(oemw_page)==st &&
      THERMIA_FC16_FIELD(oemw_count)==ct && THERMIA_FC16_FIELD(oemw_word)==0u &&
      THERMIA_FC16_FIELD(oemw_epoch)==THERMIA_FC16_FIELD(write_arm_ms) &&
      THERMIA_FC16_FIELD(oemw_alert_pending) &&
      ((THERMIA_FC16_FIELD(native_transaction_state)[1]==1u && exp431_e430_before==2u) ||
       (THERMIA_FC16_FIELD(native_transaction_state)[1]==3u && THERMIA_FC16_FIELD(oemw_physical_attempts)==1u));
    const bool exp431_generic_owner =
      (oemw_curve_receipt_owner ||
       (THERMIA_FC16_FIELD(exp441_target_id)!=1 &&
        (exp431_e430_before==2 || exp431_e430_before==5) &&
        st==exp431_page_before && ct==exp431_count_before)) &&
      (
       (THERMIA_FC16_FIELD(exp441_target_id)>=1 && THERMIA_FC16_FIELD(exp441_target_id)<=25 && THERMIA_FC16_FIELD(exp441_target_id)!=21u &&
        THERMIA_FC16_FIELD(w2r6_descriptor_geometry)[7*(THERMIA_FC16_FIELD(exp441_target_id)-1)+0]==st &&
        THERMIA_FC16_FIELD(w2r6_descriptor_geometry)[7*(THERMIA_FC16_FIELD(exp441_target_id)-1)+1]==ct &&
        THERMIA_FC16_FIELD(w2r6_descriptor_geometry)[7*(THERMIA_FC16_FIELD(exp441_target_id)-1)+2]==THERMIA_FC16_FIELD(exp430_word)));

    const bool calendar_reader_current_f1_owner =
      calendar_reader_state_before==2 && ct==33 &&
      (st==0x055A || st==0x057B || st==0x059C);

    const bool config_ack_calendar_owner =
      ((legacy_dated_calendar_state_before==2 || legacy_dated_calendar_state_before==12 || legacy_dated_calendar_state_before==21) &&
        ((st==0x055A && ct==33) || (st==0x057B && ct==33) || (st==0x059C && ct==33))) ||
      ((legacy_dated_calendar_state_before==5 || legacy_dated_calendar_state_before==24) &&
        st==0x055A && ct==33) ||
      ((legacy_dated_calendar_state_before==6 || legacy_dated_calendar_state_before==25) &&
        st==0x059C && ct==33);

    // Preserve the existing ordered resume checker. It still decides
    // whether the page is the exact expected next page.
    const bool config_ack_resume_owner =
      config_ack_config_shape &&
      THERMIA_FC16_FIELD(write_resume_started) && !THERMIA_FC16_FIELD(write_resume_done);

    // FIX15: the original CM930 W2/W3 CURRENT read bits are
    // requested only after the user pressed the existing M3
    // button in this qualified, same-epoch native session.
    // Never treat a passive or merely repeating page as owned.
    uint8_t m6_refresh_bit=0;
    if (st==0x03E8 && ct==14 && bc==28 && bytes.size()==37) m6_refresh_bit=1;
    else if (st==0x042E && ct==15 && bc==30 && bytes.size()==39) m6_refresh_bit=2;
    else if (st==0x0442 && ct==13 && bc==26 && bytes.size()==35) m6_refresh_bit=4;
    else if (st==0x0546 && ct==20 && bc==40 && bytes.size()==49) m6_refresh_bit=8;
    const bool config_ack_m6_refresh_owner =
      m6_refresh_bit!=0 && THERMIA_FC16_FIELD(main01_m6_refresh_active) &&
      THERMIA_FC16_FIELD(main01_m6_refresh_epoch)==THERMIA_FC16_FIELD(write_arm_ms) &&
      THERMIA_FC16_FIELD(write_write_state)==8 && THERMIA_FC16_FIELD(write_refresh_request_ms)!=0 &&
      now_ms>=THERMIA_FC16_FIELD(write_refresh_request_ms) &&
      (now_ms-THERMIA_FC16_FIELD(write_refresh_request_ms))<10000UL &&
      (THERMIA_FC16_FIELD(main01_m6_refresh_ack_mask)&m6_refresh_bit)==0 &&
      THERMIA_FC16_FIELD(write_active) && THERMIA_FC16_FIELD(write_stage)==40 &&
      THERMIA_FC16_FIELD(main01_native_accepted_epoch)==THERMIA_FC16_FIELD(write_arm_ms) &&
      !THERMIA_FC16_FIELD(write_pending_valid) && THERMIA_FC16_FIELD(write_dirty_mask)==0 &&
      THERMIA_FC16_FIELD(write_runtime_unknown_fc16_count)==0 &&
      THERMIA_FC16_FIELD(write_runtime_unknown_fc03_count)==0 &&
      THERMIA_FC16_FIELD(write_peer_fc17_count)==0 && THERMIA_FC16_FIELD(write_peer_fc16_ack_count)==0 &&
      THERMIA_FC16_FIELD(thermia_rx_buffer_drop_count)==THERMIA_FC16_FIELD(write_drop_baseline) &&
      THERMIA_FC16_FIELD(thermia_parser_resync_count)==THERMIA_FC16_FIELD(write_resync_baseline) &&
      !THERMIA_FC16_FIELD(write_recovery_in_progress) &&
      !(THERMIA_FC16_FIELD(write_resume_started) && !THERMIA_FC16_FIELD(write_resume_done));

    // CAL6: exact six previously source-mapped calendar pages ONLY.
    // No passive CRC alone earns TX: require physical app-read
    // request previously sent in this accepted session, the
    // original 120s receipt window, and still-pending page.
    static constexpr uint16_t cal6_starts[12]={0x055A,0x057B,0x059C,0x05BD,0x05DE,0x05FF,0x0620,0x0641,0x0662,0x0683,0x06A4,0x06C5};
    static constexpr uint8_t cal6_indices[12]={11,12,13,14,15,16,17,18,19,20,21,22};
    bool cal6_pending_exact=false;
    for (unsigned cal_i=0;cal_i<12;cal_i++) {
      if (st==cal6_starts[cal_i] && ct==33 && bc==66 && bytes.size()==75 &&
          (THERMIA_FC16_FIELD(native_app_masks)[2]&(uint64_t(1)<<cal6_indices[cal_i]))) {
        cal6_pending_exact=true; break;
      }
    }
    const bool cal6_scoped_owned_ack =
      cal6_pending_exact && THERMIA_FC16_FIELD(write_active) && THERMIA_FC16_FIELD(write_stage)==40 &&
      THERMIA_FC16_FIELD(write_arm_ms)!=0 &&
      THERMIA_FC16_FIELD(main01_native_accepted_epoch)==THERMIA_FC16_FIELD(write_arm_ms) &&
      THERMIA_FC16_FIELD(main01_m6_session_epoch)==THERMIA_FC16_FIELD(write_arm_ms) &&
      (THERMIA_FC16_FIELD(main01_m6_session_state)==4 || THERMIA_FC16_FIELD(main01_m6_session_state)==5) &&
      THERMIA_FC16_FIELD(native_app_times)[0]==THERMIA_FC16_FIELD(write_arm_ms) &&
      THERMIA_FC16_FIELD(native_app_times)[3]==THERMIA_FC16_FIELD(write_arm_ms) &&
      THERMIA_FC16_FIELD(native_app_phase)[0]==1u &&
      THERMIA_FC16_FIELD(native_app_times)[2]!=0 &&
      (now_ms-THERMIA_FC16_FIELD(native_app_times)[2])<=240000UL &&
      THERMIA_FC16_FIELD(main01_cm930_shadow_epoch)==THERMIA_FC16_FIELD(write_arm_ms) &&
      THERMIA_FC16_FIELD(main01_cm930_shadow_version)==242 &&
      (THERMIA_FC16_FIELD(main01_cm930_shadow_state)==1 || THERMIA_FC16_FIELD(main01_cm930_shadow_state)==2) &&
      THERMIA_FC16_FIELD(write_runtime_unknown_fc16_count)==0 &&
      THERMIA_FC16_FIELD(write_runtime_unknown_fc03_count)==0 &&
      THERMIA_FC16_FIELD(write_peer_fc17_count)==0 && THERMIA_FC16_FIELD(write_peer_fc16_ack_count)==0 &&
      THERMIA_FC16_FIELD(thermia_rx_buffer_drop_count)==THERMIA_FC16_FIELD(write_drop_baseline) &&
      THERMIA_FC16_FIELD(thermia_parser_resync_count)==THERMIA_FC16_FIELD(write_resync_baseline) &&
      !THERMIA_FC16_FIELD(write_pending_valid) && THERMIA_FC16_FIELD(write_dirty_mask)==0 &&
      !THERMIA_FC16_FIELD(write_recovery_in_progress) &&
      !(THERMIA_FC16_FIELD(write_resume_started) && !THERMIA_FC16_FIELD(write_resume_done));

    // SVC12: closed-loop ownership of existing-owner auto 0410/22
    // scoped READ. FIX1 returned 0410 data but had NO_OWNER/NO_ACK;
    // native W3b2 pending remained set and subsequent 0708 stopped.
    // This is not a generic configuration ACK or parameter write.
    // A CRC-valid exact controller frame must arrive within 15s
    // AFTER a physically served S92 APP request in the SAME epoch.
    // Sole S92 TX owner, bus-idle/DE and collision guards unchanged.
    const uint64_t svc5_0410_scope=uint64_t(1)<<2;
    const bool svc5_0410_scoped_ack_owner =
      st==0x0410u && ct==22u && bc==44u && bytes.size()==53u &&
      THERMIA_FC16_FIELD(native_app_masks)[0]==svc5_0410_scope &&
      (THERMIA_FC16_FIELD(native_app_masks)[2]&svc5_0410_scope)!=0u &&
      THERMIA_FC16_FIELD(native_app_flags)[0] &&
      THERMIA_FC16_FIELD(native_app_phase)[0]==1u &&
      THERMIA_FC16_FIELD(native_app_times)[2]!=0u &&
      int32_t(now_ms-THERMIA_FC16_FIELD(native_app_times)[2])>=0 &&
      uint32_t(now_ms-THERMIA_FC16_FIELD(native_app_times)[2])<=15000u &&
      THERMIA_FC16_FIELD(svc5_0410_last_request_ms)!=0u &&
      THERMIA_FC16_FIELD(svc5_0410_request_epoch)==THERMIA_FC16_FIELD(write_arm_ms) &&
      THERMIA_FC16_FIELD(native_app_times)[3]==THERMIA_FC16_FIELD(write_arm_ms) &&
      THERMIA_FC16_FIELD(native_app_times)[0]==THERMIA_FC16_FIELD(write_arm_ms) &&
      THERMIA_FC16_FIELD(main01_m6_session_epoch)==THERMIA_FC16_FIELD(write_arm_ms) &&
      THERMIA_FC16_FIELD(main01_native_accepted_epoch)==THERMIA_FC16_FIELD(write_arm_ms) &&
      THERMIA_FC16_FIELD(main01_cm930_shadow_epoch)==THERMIA_FC16_FIELD(write_arm_ms) &&
      THERMIA_FC16_FIELD(main01_cm930_shadow_version)==242u &&
      (THERMIA_FC16_FIELD(main01_cm930_shadow_state)==1u || THERMIA_FC16_FIELD(main01_cm930_shadow_state)==2u) &&
      THERMIA_FC16_FIELD(write_active) && THERMIA_FC16_FIELD(write_stage)==40u &&
      THERMIA_FC16_FIELD(main01_m6_session_state)==5u && THERMIA_FC16_FIELD(write_config_synced) &&
      THERMIA_FC16_FIELD(write_runtime_0708_reply_count)>0u &&
      THERMIA_FC16_FIELD(write_runtime_unknown_fc16_count)==0u &&
      THERMIA_FC16_FIELD(write_runtime_unknown_fc03_count)==0u &&
      THERMIA_FC16_FIELD(write_peer_fc17_count)==0u && THERMIA_FC16_FIELD(write_peer_fc16_ack_count)==0u &&
      THERMIA_FC16_FIELD(thermia_rx_buffer_drop_count)==THERMIA_FC16_FIELD(write_drop_baseline) &&
      THERMIA_FC16_FIELD(thermia_parser_resync_count)==THERMIA_FC16_FIELD(write_resync_baseline) &&
      THERMIA_FC16_FIELD(s92_v5_crc_shadow_disagreements)==0u &&
      !THERMIA_FC16_FIELD(write_pending_valid) && THERMIA_FC16_FIELD(write_dirty_mask)==0u &&
      !THERMIA_FC16_FIELD(write_recovery_in_progress) &&
      !THERMIA_FC16_FIELD(write_hot_rejoin_in_progress) &&
      !(THERMIA_FC16_FIELD(write_resume_started) && !THERMIA_FC16_FIELD(write_resume_done));

#if !defined(THERMIA_FC16_MIGRATION_BODY) || defined(THERMIA_SERVICE_MIGRATION)
    const bool svc13_041d_ack_owner=
      st==THERMIA_FC16_FIELD(svc43_page)(THERMIA_FC16_FIELD(svc36_offset)) && ct==THERMIA_FC16_FIELD(svc43_count)(THERMIA_FC16_FIELD(svc36_offset)) && bc==2u*ct && bytes.size()==9u+bc &&
      (THERMIA_FC16_FIELD(svc13_state)==3u) &&
      ((THERMIA_FC16_FIELD(svc36_offset)==13u && (THERMIA_FC16_OBJECT(svc36_stop_trial_enable).state && THERMIA_FC16_FIELD(svc40_permission_ms) && THERMIA_FC16_FIELD(svc40_permission_epoch)==THERMIA_FC16_FIELD(write_arm_ms))) || (THERMIA_FC16_FIELD(svc38_is_trial)(THERMIA_FC16_FIELD(svc36_offset)) && (THERMIA_FC16_OBJECT(svc36_stop_trial_enable).state && THERMIA_FC16_FIELD(svc40_permission_ms) && THERMIA_FC16_FIELD(svc40_permission_epoch)==THERMIA_FC16_FIELD(write_arm_ms)) && THERMIA_FC16_FIELD(main01_cm930_shadow_epoch)==THERMIA_FC16_FIELD(write_arm_ms) && THERMIA_FC16_FIELD(main01_cm930_shadow_version)==242u && THERMIA_FC16_FIELD(main01_cm930_info_product_epoch)==THERMIA_FC16_FIELD(write_arm_ms) && THERMIA_FC16_FIELD(main01_cm930_info_product_code)==23u && !THERMIA_FC16_FIELD(w2r79f_write_user_manual_lockout) && ((THERMIA_FC16_FIELD(svc36_offset)<15u || THERMIA_FC16_FIELD(svc36_offset)>17u) || ((THERMIA_FC16_FIELD(svc1_words).size()>0x6Eu && THERMIA_FC16_FIELD(native_register_metadata)[0].size()>0x6Eu && THERMIA_FC16_FIELD(native_register_metadata)[1].size()>0x6Eu && THERMIA_FC16_FIELD(native_register_metadata)[1][0x6Eu]==THERMIA_FC16_FIELD(write_arm_ms) && THERMIA_FC16_FIELD(native_register_metadata)[0][0x6Eu] && uint32_t(millis()-THERMIA_FC16_FIELD(native_register_metadata)[0][0x6Eu])<=210000u && THERMIA_FC16_FIELD(svc1_words)[0x6Eu]>=1u && THERMIA_FC16_FIELD(svc1_words)[0x6Eu]<=6u) && (THERMIA_FC16_FIELD(native_current_page_epoch)[3]==THERMIA_FC16_FIELD(write_arm_ms) && THERMIA_FC16_FIELD(native_current_page_rx_ms)[3] && uint32_t(millis()-THERMIA_FC16_FIELD(native_current_page_rx_ms)[3])<=300000u && THERMIA_FC16_FIELD(native_current_register_bank)[0][3].size()==20u && (THERMIA_FC16_FIELD(native_current_register_bank)[0][3][13u]==1u || THERMIA_FC16_FIELD(native_current_register_bank)[0][3][13u]==3u)))))) && THERMIA_FC16_FIELD(svc13_used) && THERMIA_FC16_FIELD(svc13_epoch)==THERMIA_FC16_FIELD(write_arm_ms) &&
      THERMIA_FC16_FIELD(svc13_tx_ms)!=0u &&
      uint32_t(now_ms-THERMIA_FC16_FIELD(svc13_tx_ms))<=60000u &&
      THERMIA_FC16_FIELD(svc13_tx_pages)==1u &&
      THERMIA_FC16_FIELD(write_active) && THERMIA_FC16_FIELD(write_stage)==40u &&
      THERMIA_FC16_FIELD(main01_m6_session_state)==5u &&
      THERMIA_FC16_FIELD(main01_m6_session_epoch)==THERMIA_FC16_FIELD(write_arm_ms) &&
      THERMIA_FC16_FIELD(main01_native_accepted_epoch)==THERMIA_FC16_FIELD(write_arm_ms) &&
      THERMIA_FC16_FIELD(native_bus_counters_clean)(THERMIA_FC16_FIELD(thermia_parser_resync_count),THERMIA_FC16_FIELD(write_resync_baseline),THERMIA_FC16_FIELD(thermia_rx_buffer_drop_count),THERMIA_FC16_FIELD(write_drop_baseline),THERMIA_FC16_FIELD(s92_v5_crc_shadow_disagreements),THERMIA_FC16_FIELD(s92_v5_ambiguous_count)) &&
      THERMIA_FC16_FIELD(write_runtime_unknown_fc16_count)==0u &&
      THERMIA_FC16_FIELD(write_runtime_unknown_fc03_count)==0u && !THERMIA_FC16_FIELD(w2r36_abort_latched) &&
      !THERMIA_FC16_FIELD(write_recovery_in_progress) && !THERMIA_FC16_FIELD(write_hot_rejoin_in_progress) &&
      !THERMIA_FC16_FIELD(write_peer_fc17_count) && !THERMIA_FC16_FIELD(write_peer_fc16_ack_count);
#endif

    // Dev028: exact page only, after a physically sent scoped request. No general config ACK grant.
    const bool svc28_ack_owner=[&]()->bool {
      const auto starts=[&](){ std::array<uint16_t,12> v{}; for(unsigned i=0;i<v.size();++i)v[i]=THERMIA_FC16_FIELD(native_app_page_starts)[THERMIA_FC16_FIELD(native_service_page_indices)[i]]; return v; }();
    const auto counts=[&](){ std::array<uint8_t,12> v{}; for(unsigned i=0;i<v.size();++i)v[i]=THERMIA_FC16_FIELD(native_app_page_counts)[THERMIA_FC16_FIELD(native_service_page_indices)[i]]; return v; }();
    const auto &indices=THERMIA_FC16_FIELD(native_service_page_indices);
      const unsigned k=THERMIA_FC16_FIELD(svc28_index);
      if(k>=12u || THERMIA_FC16_FIELD(svc28_ledger_index)!=indices[k])return false;
      const uint64_t scope=uint64_t(1)<<indices[k];
      const uint32_t epoch=THERMIA_FC16_FIELD(write_arm_ms),sent=THERMIA_FC16_FIELD(native_app_times)[2];
      return st==starts[k] && ct==counts[k] && bc==2u*ct && bytes.size()==9u+bc &&
        epoch && THERMIA_FC16_FIELD(svc28_epoch)==epoch && THERMIA_FC16_FIELD(native_app_times)[0]==epoch &&
        THERMIA_FC16_FIELD(native_app_times)[3]==epoch && THERMIA_FC16_FIELD(native_session_identity)(epoch,THERMIA_FC16_FIELD(main01_m6_session_epoch),THERMIA_FC16_FIELD(main01_native_accepted_epoch),THERMIA_FC16_FIELD(main01_cm930_shadow_epoch),THERMIA_FC16_FIELD(main01_cm930_shadow_version)) &&
        (THERMIA_FC16_FIELD(main01_cm930_shadow_state)==1u || THERMIA_FC16_FIELD(main01_cm930_shadow_state)==2u) &&
        THERMIA_FC16_FIELD(write_active) && THERMIA_FC16_FIELD(write_stage)==40u && THERMIA_FC16_FIELD(main01_m6_session_state)==5u &&
        THERMIA_FC16_FIELD(write_config_synced) && !THERMIA_FC16_FIELD(w2r36_abort_latched) &&
        THERMIA_FC16_FIELD(native_app_masks)[0]==scope && (THERMIA_FC16_FIELD(native_app_masks)[2]&scope) &&
        THERMIA_FC16_FIELD(native_app_phase)[0]==1u && THERMIA_FC16_FIELD(native_app_phase)[1]==1u &&
        sent && int32_t(sent-THERMIA_FC16_FIELD(svc28_arm_ms))>=0 && uint32_t(now_ms-sent)<=20000u &&
        THERMIA_FC16_FIELD(thermia_rx_buffer_drop_count)==THERMIA_FC16_FIELD(write_drop_baseline) &&
        THERMIA_FC16_FIELD(thermia_parser_resync_count)==THERMIA_FC16_FIELD(write_resync_baseline) &&
        !THERMIA_FC16_FIELD(s92_v5_crc_shadow_disagreements) && !THERMIA_FC16_FIELD(s92_v5_ambiguous_count) &&
        !THERMIA_FC16_FIELD(write_runtime_unknown_fc16_count) && !THERMIA_FC16_FIELD(write_runtime_unknown_fc03_count) &&
        !THERMIA_FC16_FIELD(write_peer_fc17_count) && !THERMIA_FC16_FIELD(write_peer_fc16_ack_count) &&
        !THERMIA_FC16_FIELD(write_recovery_in_progress) && !THERMIA_FC16_FIELD(write_hot_rejoin_in_progress) &&
        !(THERMIA_FC16_FIELD(write_resume_started) && !THERMIA_FC16_FIELD(write_resume_done));
    }();
    const bool config_ack_config_owned =
      svc28_ack_owner ||
#if !defined(THERMIA_FC16_MIGRATION_BODY) || defined(THERMIA_SERVICE_MIGRATION)
      svc13_041d_ack_owner ||
#endif
      svc5_0410_scoped_ack_owner ||
      cal6_scoped_owned_ack ||
      config_ack_m6_refresh_owner ||
      config_ack_03e8_transaction_owner ||
      config_ack_03e8_autonomous_owner ||
      exp431_generic_owner ||
      config_ack_042e_owner ||
      config_ack_0442_owner ||
      config_ack_0546_owner ||
      config_ack_calendar_owner ||
      calendar_reader_current_f1_owner ||
      config_ack_resume_owner;

    uint8_t config_ack_owner_code=0;
    if (svc28_ack_owner) config_ack_owner_code=15;
#if !defined(THERMIA_FC16_MIGRATION_BODY) || defined(THERMIA_SERVICE_MIGRATION)
    else if (svc13_041d_ack_owner) config_ack_owner_code=14;
#endif
    else if (svc5_0410_scoped_ack_owner) config_ack_owner_code=13;
    else if (cal6_scoped_owned_ack) config_ack_owner_code=12;
    else if (config_ack_m6_refresh_owner) config_ack_owner_code=11;
    else if (config_ack_03e8_transaction_owner) config_ack_owner_code=1;
    else if (exp431_generic_owner) config_ack_owner_code=8;
    else if (config_ack_03e8_autonomous_owner) config_ack_owner_code=2;
    else if (config_ack_042e_owner) config_ack_owner_code=3;
    else if (config_ack_0442_owner) config_ack_owner_code=4;
    else if (config_ack_0546_owner) config_ack_owner_code=5;
    else if (config_ack_calendar_owner) config_ack_owner_code=6;
    else if (config_ack_resume_owner) config_ack_owner_code=7;
    else if (calendar_reader_current_f1_owner)
      config_ack_owner_code=10;

    // MAIN01-M2: 2.1.105-source significant-package tracker.
    // FIX22 observation ledger: exact pages before recognized
    // version remain provisional until genuine cold export 06F4
    // and source-pinned 2.4.2; NEVER acceptance, TX or writes.
    if (THERMIA_FC16_FIELD(write_arm_ms)!=THERMIA_FC16_FIELD(main01_cm930_shadow_epoch)) {
      THERMIA_FC16_FIELD(main01_cm930_shadow_epoch)=THERMIA_FC16_FIELD(write_arm_ms);
      THERMIA_FC16_FIELD(main01_cm930_shadow_state)=0;
      THERMIA_FC16_FIELD(main01_cm930_shadow_version)=0;
      THERMIA_FC16_FIELD(main01_cm930_shadow_received)=0;
      THERMIA_FC16_FIELD(main01_cm930_cold_preversion_received)=0;
    }
    if (THERMIA_FC16_FIELD(write_active) && THERMIA_FC16_FIELD(write_stage)!=99) {
      static constexpr uint16_t required_pages[33]={0x03E8, 0x03FC, 0x0410, 0x042E, 0x0442, 0x0456, 0x046A, 0x04A6, 0x04BA, 0x0532, 0x0546, 0x055A, 0x057B, 0x059C, 0x05BD, 0x05DE, 0x05FF, 0x0620, 0x0641, 0x0662, 0x0683, 0x06A4, 0x06C5, 0x06EA, 0x06F4, 0x07D0, 0x07E4, 0x07F8, 0x080C, 0x0820, 0x0848, 0x0864, 0x0870};
      // Only count exact controller-originated FC16 geometry.
      // A matching start alone is never a full-page receipt or Online ACK.
      static constexpr uint16_t required_counts[33]={14,11,22,15,13,12,18,13,22,18,20,33,33,33,33,33,33,33,33,33,33,33,33,7,19,19,17,17,18,18,23,4,17};
      // FIX22: The original cold export precedes the 0864/0867
      // runtime identity message. Preserve same-session *observed*
      // page shapes, but do not credit them until full cold export
      // and profile 2.4.2 are both independently established.
      if (THERMIA_FC16_FIELD(main01_cm930_shadow_state)==0 &&
          THERMIA_FC16_FIELD(write_tx_used) && THERMIA_FC16_FIELD(write_silence_seen) &&
          THERMIA_FC16_FIELD(main01_m6_session_epoch)==THERMIA_FC16_FIELD(write_arm_ms) &&
          THERMIA_FC16_FIELD(write_arm_ms)!=0 && bc==uint16_t(ct*2U) &&
          bytes.size()==size_t(9U+bc)) {
        for (unsigned i=0;i<33;i++) {
          if (st==required_pages[i] && ct==required_counts[i]) {
            THERMIA_FC16_FIELD(main01_cm930_cold_preversion_received)|=(uint64_t(1)<<i);
            break;
          }
        }
      }
      if (st==0x0864 && ct==4) {
        const uint16_t observed_version=u16(bytes,7+2*3);
        // 242 is a source-pinned 2.4.2 case. No silent 31/33
        // release selection based on transport shape alone.
        if (THERMIA_FC16_FIELD(main01_cm930_shadow_state)==0) {
          THERMIA_FC16_FIELD(main01_cm930_shadow_version)=observed_version;
          THERMIA_FC16_FIELD(main01_cm930_shadow_state)= observed_version==242 ? 1 : 3;
          // Exact bootstrap receipts are still only observations.
          // Never merge from warm retained, partial resume or
          // uncompleted export, even when 0867 happens to be 242.
          if (observed_version==242 && THERMIA_FC16_FIELD(write_tx_used) &&
              THERMIA_FC16_FIELD(native_startup_ack_used)[31] && THERMIA_FC16_FIELD(write_runtime_enter_ms)!=0 &&
              THERMIA_FC16_FIELD(main01_m6_session_epoch)==THERMIA_FC16_FIELD(write_arm_ms) &&
              THERMIA_FC16_FIELD(main01_cm930_shadow_epoch)==THERMIA_FC16_FIELD(write_arm_ms)) {
            THERMIA_FC16_FIELD(main01_cm930_shadow_received)|=THERMIA_FC16_FIELD(main01_cm930_cold_preversion_received);
            ESP_LOGE("main01_m6","\033[38;5;130m[M6-FIX22] COLD_PREVERSION_OBSERVED adoptedAfterRealExport=1 profile=242 stillNOT_ONLINE=1\033[0m");
          }
        } else if (observed_version!=THERMIA_FC16_FIELD(main01_cm930_shadow_version)) {
          THERMIA_FC16_FIELD(main01_cm930_shadow_version)=observed_version;
          THERMIA_FC16_FIELD(main01_cm930_shadow_received)=0;
          THERMIA_FC16_FIELD(main01_cm930_cold_preversion_received)=0;
          THERMIA_FC16_FIELD(main01_cm930_shadow_state)=3; // drift -> UNKNOWN until new session
        }
      }
      if (THERMIA_FC16_FIELD(main01_cm930_shadow_state)==1 || THERMIA_FC16_FIELD(main01_cm930_shadow_state)==2) {
        for (unsigned i=0;i<33;i++) {
          if (st==required_pages[i] && ct==required_counts[i] &&
              bc==uint16_t(ct*2U) && bytes.size()==size_t(9U+bc)) {
            THERMIA_FC16_FIELD(main01_cm930_shadow_received)|=(uint64_t(1)<<i);
            break;
          }
        }
        const uint64_t all=(uint64_t(1)<<33)-1;
        if (THERMIA_FC16_FIELD(main01_cm930_shadow_received)==all)
          THERMIA_FC16_FIELD(main01_cm930_shadow_state)=2; // received-only, not Online
      }
    }
    // FIX27 CM930 APP SYNC: same CRC-checked 0x0F FC16 path,
    // same 33 exact XTR page geometries and SAME manual epoch.
    // Original DCM pattern: request bit stays pending until page
    // received; this is a logical ledger, not wire request bits.
    // 1802/1803/1804 physical mappings are not presumed for all 33.
    if (THERMIA_FC16_FIELD(write_active) && THERMIA_FC16_FIELD(write_stage)!=99 &&
        THERMIA_FC16_FIELD(write_arm_ms)!=0 &&
        THERMIA_FC16_FIELD(main01_m6_session_epoch)==THERMIA_FC16_FIELD(write_arm_ms)) {
      const uint32_t app_epoch=THERMIA_FC16_FIELD(write_arm_ms);
      constexpr uint64_t app_all=(uint64_t(1)<<33)-1;
      // FIX30: Original Connect CM930 request_read_all_registers()
      // intentionally skips the operations-data-package bit8.
      // Its XTR 33-group map corresponds to application index31.
      // Keep ALL 33 receipt observations in the separate shadow,
      // but do not await a page that generic READ ALL never asks.
      constexpr uint64_t app_generic_requestable=app_all & ~(uint64_t(1)<<31);
      if (THERMIA_FC16_FIELD(native_app_times)[0]!=app_epoch) {
#if defined(THERMIA_FC16_MIGRATION_BODY)
        THERMIA_FC16_FIELD(native_app_transition)(13u /* BEGIN_GENERATION */,app_generic_requestable,app_epoch,0u,THERMIA_FC16_FIELD(native_app_masks),THERMIA_FC16_FIELD(native_app_times),THERMIA_FC16_FIELD(native_app_phase),THERMIA_FC16_FIELD(native_app_flags),THERMIA_FC16_FIELD(main01_m6_app_page_ms));
#else
        THERMIA_FC16_FIELD(native_app_event)(thermia_ctx.runtime.refresh,::thermia_clean::read_transaction::AppEvent::BeginGeneration,app_generic_requestable,app_epoch,0u);
#endif
      }
      // Follow the SOURCE version gate, not a local FC16 ACK.
      const bool app_profile=THERMIA_FC16_FIELD(main01_cm930_shadow_epoch)==app_epoch &&
        THERMIA_FC16_FIELD(main01_cm930_shadow_version)==242 &&
        (THERMIA_FC16_FIELD(main01_cm930_shadow_state)==1 || THERMIA_FC16_FIELD(main01_cm930_shadow_state)==2);
      // FIX33: exact app geometries are credited ONLY in
      // m6_commit_owned_app_page() after successful owned ACK.
      // Do not touch page timestamps or request bits on RX.
      if (app_profile) {
        // FIX22 proven cold preversion merge. Preserve true
        // earlier RX timestamps, never synthesize freshness.
        const uint64_t observed=THERMIA_FC16_FIELD(main01_cm930_shadow_received)&app_all;
        for (unsigned i=0;i<33;i++) {
          const uint64_t bit=(uint64_t(1)<<i);
          if ((observed&bit) && THERMIA_FC16_FIELD(main01_m6_app_page_ms)[i])
#if defined(THERMIA_FC16_MIGRATION_BODY)
            THERMIA_FC16_FIELD(native_app_transition)(15u /* MERGE_COLD_RECEIPT */,bit,0u,0u,THERMIA_FC16_FIELD(native_app_masks),THERMIA_FC16_FIELD(native_app_times),THERMIA_FC16_FIELD(native_app_phase),THERMIA_FC16_FIELD(native_app_flags),THERMIA_FC16_FIELD(main01_m6_app_page_ms));
#else
            THERMIA_FC16_FIELD(native_app_event)(thermia_ctx.runtime.refresh,::thermia_clean::read_transaction::AppEvent::MergeColdReceipt,bit,0u,0u);
#endif
        }
        // MAIN03-C2: CM930 source clears pending on actual FC16
        // receipt; an ESP-local 300s cache TTL is NOT an
        // original new register request. The display cache
        // expires independently; only a NEW manual 0708
        // request (or a new session) re-sets request bits.
#if defined(THERMIA_FC16_MIGRATION_BODY)
        THERMIA_FC16_FIELD(native_app_transition)(16u /* RECONCILE_PENDING */,0u,0u,0u,THERMIA_FC16_FIELD(native_app_masks),THERMIA_FC16_FIELD(native_app_times),THERMIA_FC16_FIELD(native_app_phase),THERMIA_FC16_FIELD(native_app_flags),THERMIA_FC16_FIELD(main01_m6_app_page_ms));
#else
        THERMIA_FC16_FIELD(native_app_event)(thermia_ctx.runtime.refresh,::thermia_clean::read_transaction::AppEvent::ReconcilePending,0u,0u,0u);
#endif
      }
    }
    // EXP411 passive identity capture. No request/selector is emitted.
    if (st==0x0532 && ct>=8) {
      const uint16_t product_code=u16(bytes,7+2*7); // 0539
      ESP_LOGD("thermia_exp411","\033[38;5;130m[EXP411] IDENTITY_CAPTURE page=0532 reg=0539 configuredProductCode=%u hex=%04X xtrMap=22:XTR_M_1N,23:XTR_M_3N PASSIVE_ONLY=1\033[0m",
        unsigned(product_code),unsigned(product_code));
      // FIX49: source-derived Connect 930/2.4.2 read-only info.
      // Record ONLY complete, CRC-validated, source-observed XTR
      // FC16 0532/count18 geometry; no extra request or ACK.
      // Later HA display separately requires proved S92 session
      // ownership and the observed 0867 profile 2.4.2.
      if (ct==18 && bc==36 && bytes.size()==45 &&
          THERMIA_FC16_FIELD(write_arm_ms)!=0 && THERMIA_FC16_FIELD(write_active) &&
          THERMIA_FC16_FIELD(main01_m6_session_epoch)==THERMIA_FC16_FIELD(write_arm_ms)) {
        THERMIA_FC16_FIELD(main01_cm930_info_product_code)=product_code;
        THERMIA_FC16_FIELD(main01_cm930_info_product_epoch)=THERMIA_FC16_FIELD(write_arm_ms);
      }
    }
    // FIX52: OEM 2.4.2 original info descriptor firmware fields.
    // SOURCE 930/2.4.2: 2012 (hub), 2024/25 (comm kit),
    // 2026/27 (micom), 2070 (expansion). Observe exact
    // already-whitelisted XTR frames at sole CRC-valid RX
    // site. Does NOT influence ACK, owner, requests or TX.
    if (THERMIA_FC16_FIELD(write_arm_ms)!=0 && THERMIA_FC16_FIELD(write_active) &&
        THERMIA_FC16_FIELD(main01_m6_session_epoch)==THERMIA_FC16_FIELD(write_arm_ms)) {
      const uint32_t oem_epoch=THERMIA_FC16_FIELD(write_arm_ms);
      const bool fw_page_hub=st==0x07D0 && ct==19 && bc==38 && bytes.size()==47;
      const bool fw_page_comm=st==0x07E4 && ct==17 && bc==34 && bytes.size()==43;
      const bool fw_page_exp=st==0x080C && ct==18 && bc==36 && bytes.size()==45;
      if (fw_page_hub || fw_page_comm || fw_page_exp) {
        if (THERMIA_FC16_FIELD(main01_cm930_oem_fw_epoch)!=oem_epoch) {
          THERMIA_FC16_FIELD(main01_cm930_oem_fw_epoch)=oem_epoch;
          THERMIA_FC16_FIELD(main01_cm930_oem_fw_mask)=0;
        }
        if (fw_page_hub) {
          THERMIA_FC16_FIELD(main01_cm930_oem_fw_hub)=u16(bytes,7+2*(2012-2000));
          THERMIA_FC16_FIELD(main01_cm930_oem_fw_mask)|=0x01;
        }
        if (fw_page_comm) {
          // Original descriptor: 2024*10000+2025;
          // 2026*10000+2027. 32bit intermediate avoids overflow.
          THERMIA_FC16_FIELD(main01_cm930_oem_fw_comm)=
            uint32_t(u16(bytes,7+2*(2024-2020)))*10000UL+
            uint32_t(u16(bytes,7+2*(2025-2020)));
          THERMIA_FC16_FIELD(main01_cm930_oem_fw_micom)=
            uint32_t(u16(bytes,7+2*(2026-2020)))*10000UL+
            uint32_t(u16(bytes,7+2*(2027-2020)));
          // Preserve the original receipt bits and values for existing observers.
          // Independently qualify both decimal version pairs before presentation.
          // These upper bits are read-only metadata, never a native protocol gate.
          THERMIA_FC16_FIELD(main01_cm930_oem_fw_mask)&=uint8_t(~0x18u);
          if (::thermia_clean::publication::oem_version_pair(u16(bytes,7+2*(2024-2020)),u16(bytes,7+2*(2025-2020))) != ::thermia_clean::publication::oem_version_unknown)
            THERMIA_FC16_FIELD(main01_cm930_oem_fw_mask)|=0x08;
          if (::thermia_clean::publication::oem_version_pair(u16(bytes,7+2*(2026-2020)),u16(bytes,7+2*(2027-2020))) != ::thermia_clean::publication::oem_version_unknown)
            THERMIA_FC16_FIELD(main01_cm930_oem_fw_mask)|=0x10;
          THERMIA_FC16_FIELD(main01_cm930_oem_fw_mask)|=0x02;
        }
        if (fw_page_exp) {
          THERMIA_FC16_FIELD(main01_cm930_oem_fw_exp)=u16(bytes,7+2*(2070-2060));
          THERMIA_FC16_FIELD(main01_cm930_oem_fw_mask)|=0x04;
        }
      }
    }
    if (st==0x0864 && ct==4) {
      const uint16_t fw=u16(bytes,7+2*3); // 0867
      const unsigned major=(fw/100U)%10U;
      const unsigned minor=(fw/10U)%10U;
      const unsigned build=fw%10U;
#if defined(THERMIA_FC16_MIGRATION_BODY)
      do { if (private_diagnostics) { ESP_LOGD("thermia_exp411","\033[38;5;130m[EXP411] IDENTITY_CAPTURE page=0864 reg=0867 raw=%u hex=%04X decoded=%u.%u.%u PASSIVE_ONLY=1\033[0m",
        unsigned(fw),unsigned(fw),major,minor,build); } } while (false);
#else
      ESP_LOGD("thermia_exp411","\033[38;5;130m[EXP411] IDENTITY_CAPTURE page=0864 reg=0867 raw=%u hex=%04X decoded=%u.%u.%u PASSIVE_ONLY=1\033[0m",
        unsigned(fw),unsigned(fw),major,minor,build);
#endif
    }
    // CALENDAR_EDITOR — passive calendar snapshot support for HA staging.
    // This block never transmits and never changes ACK ownership.
    if (ct==33) {
      static const uint16_t cal_starts[12]={
        0x055A,0x057B,0x059C,0x05BD,0x05DE,0x05FF,
        0x0620,0x0641,0x0662,0x0683,0x06A4,0x06C5
      };
      int cal_idx=-1;
      for (int ci=0; ci<12; ci++) {
        if (st==cal_starts[ci]) { cal_idx=ci; break; }
      }
      if (cal_idx>=0 && bc==66 && bytes.size()==75) {
        static bool cal_seen[12]={false};
        static uint16_t cal_last[12][33]={{0}};

        uint16_t now_words[33];
        for (int wi=0; wi<33; wi++) now_words[wi]=u16(bytes,7+2*wi);

        // CALENDAR_READER — generic single-page Hot Water editor.
        if (THERMIA_FC16_FIELD(exp452_state)==2 && ct==33 &&
            (st==0x055A || st==0x057B || st==0x059C)) {
          int base=-1;
          uint8_t bit=0;
          if (st==0x055A) { base=0; bit=0x01; }
          if (st==0x057B) { base=33; bit=0x02; }
          if (st==0x059C) { base=66; bit=0x04; }
          if (base>=0) {
            // W2R43: C5DO already committed this CRC-valid
            // physical page to native_cal_f1_words above.
            // Ownership still needs all 3 genuine requested
            // receipts; a passive cache hit grants no session.
            THERMIA_FC16_FIELD(exp452_seen_mask)|=bit;
            ESP_LOGE("thermia_calendar_reader",
              "\033[38;5;130m[CALENDAR_READER] CURRENT_F1_PAGE_RX page=%04X count=33 bit=%02X seenMask=%02X action=%u ACK_OWNED=1\033[0m",
              unsigned(st),unsigned(bit),unsigned(THERMIA_FC16_FIELD(exp452_seen_mask)),
              unsigned(THERMIA_FC16_FIELD(exp452_action)));
          }

          if (THERMIA_FC16_FIELD(exp452_seen_mask)==0x07) {
            THERMIA_FC16_FIELD(exp452_snapshot_valid)=true;
            THERMIA_FC16_FIELD(w2r37_calendar_snapshot_ms)=millis();
            THERMIA_FC16_FIELD(w2r37_calendar_snapshot_epoch)=THERMIA_FC16_FIELD(write_arm_ms);
            THERMIA_FC16_FIELD(exp452_programmed_before)=THERMIA_FC16_FIELD(native_cal_f1_words)[96];
            THERMIA_FC16_FIELD(exp452_active_before)=THERMIA_FC16_FIELD(native_cal_f1_words)[97];

            const uint8_t p=THERMIA_FC16_FIELD(exp452_selected_program);
            const int slot_base=(int(p)-1)*12;
            if (p<1 || p>8 || slot_base<0 || slot_base+11>=96) {
              THERMIA_FC16_FIELD(exp452_state)=13;
              THERMIA_FC16_FIELD(exp452_phase_ms)=0;
              THERMIA_FC16_OBJECT(exp452_status).publish_state(
                "ABORT / selected program index invalid / NO write");
            } else {
              const uint16_t mode=THERMIA_FC16_FIELD(native_cal_f1_words)[slot_base+0];
              const uint16_t sm=THERMIA_FC16_FIELD(native_cal_f1_words)[slot_base+1];
              const uint16_t sh=THERMIA_FC16_FIELD(native_cal_f1_words)[slot_base+2];
              const uint16_t em=THERMIA_FC16_FIELD(native_cal_f1_words)[slot_base+6];
              const uint16_t eh=THERMIA_FC16_FIELD(native_cal_f1_words)[slot_base+7];
              const uint16_t days=THERMIA_FC16_FIELD(native_cal_f1_words)[slot_base+11];

              if (THERMIA_FC16_FIELD(exp452_action)==1) {
                // REFRESH hydrates HA staging for any Program 1..8.
                THERMIA_FC16_FIELD(exp394_start_minute)=sm;
                THERMIA_FC16_FIELD(exp394_start_hour)=sh;
                THERMIA_FC16_FIELD(exp394_stop_minute)=em;
                THERMIA_FC16_FIELD(exp394_stop_hour)=eh;
                THERMIA_FC16_FIELD(exp394_weekday_mask)=days & 0x007F;

                THERMIA_FC16_OBJECT(exp394_cal_start_minute_control).publish_state(float(sm));
                THERMIA_FC16_OBJECT(exp394_cal_start_hour_control).publish_state(float(sh));
                THERMIA_FC16_OBJECT(exp394_cal_stop_minute_control).publish_state(float(em));
                THERMIA_FC16_OBJECT(exp394_cal_stop_hour_control).publish_state(float(eh));
                THERMIA_FC16_OBJECT(exp394_cal_monday).publish_state((days&0x01)!=0);
                THERMIA_FC16_OBJECT(exp394_cal_tuesday).publish_state((days&0x02)!=0);
                THERMIA_FC16_OBJECT(exp394_cal_wednesday).publish_state((days&0x04)!=0);
                THERMIA_FC16_OBJECT(exp394_cal_thursday).publish_state((days&0x08)!=0);
                THERMIA_FC16_OBJECT(exp394_cal_friday).publish_state((days&0x10)!=0);
                THERMIA_FC16_OBJECT(exp394_cal_saturday).publish_state((days&0x20)!=0);
                THERMIA_FC16_OBJECT(exp394_cal_sunday).publish_state((days&0x40)!=0);

                static char msg[300]; // W2R84: loopTask RX-only formatted status
                snprintf(msg,sizeof(msg),
                  "REFRESHED / Program %u / modeRaw=%u / %02u:%02u-%02u:%02u / days=%02X / metadataRaw 05BA=%04X 05BB=%04X / read-only",
                  unsigned(p),unsigned(mode),unsigned(sh),unsigned(sm),
                  unsigned(eh),unsigned(em),unsigned(days&0x7F),
                  unsigned(THERMIA_FC16_FIELD(exp452_programmed_before)),unsigned(THERMIA_FC16_FIELD(exp452_active_before)));
                THERMIA_FC16_OBJECT(exp452_status).publish_state(msg);
                ESP_LOGE("thermia_calendar_reader",
                  "\033[38;5;130m[CALENDAR_READER] ===== REFRESH_COMPLETE program=%u slotBase=%u mode=%04X start=%02u:%02u stop=%02u:%02u days=%02X metadata05BA=%04X metadata05BB=%04X PER_SLOT_BITMAP_INFERENCE=0 VALUE_TX=0 =====\033[0m",
                  unsigned(p),unsigned(slot_base),unsigned(mode),
                  unsigned(sh),unsigned(sm),unsigned(eh),unsigned(em),
                  unsigned(days&0x7F),unsigned(THERMIA_FC16_FIELD(exp452_programmed_before)),
                  unsigned(THERMIA_FC16_FIELD(exp452_active_before)));
                THERMIA_FC16_FIELD(exp452_state)=0;
                THERMIA_FC16_FIELD(exp452_action)=0;
                THERMIA_FC16_FIELD(exp452_phase_ms)=0;
                // W2R41: a prior deliberate FIRST press of the
                // calendar trial can only prepare RAM staging.
                // No value page, selector or setting TX here.
                if (THERMIA_FC16_FIELD(w2r41_calendar_prepare_ms)!=0u) {
                  const uint32_t prep_age=uint32_t(millis()-THERMIA_FC16_FIELD(w2r41_calendar_prepare_ms));
                  THERMIA_FC16_FIELD(w2r41_calendar_prepare_ms)=0u;
                  const bool exact_p4=p==4u && mode==1u &&
                    (THERMIA_FC16_FIELD(exp452_programmed_before)&0x0008u)!=0u &&
                    em>=1u && em<=59u && sh<=23u && eh<=23u &&
                    sm<=59u && (days&~0x007Fu)==0u &&
                    (eh*60u+em)>(sh*60u+sm) &&
                    prep_age<=60000UL &&
                    THERMIA_FC16_FIELD(w2r37_calendar_snapshot_epoch)==THERMIA_FC16_FIELD(write_arm_ms) &&
                    THERMIA_FC16_FIELD(main01_m6_session_state)==5u;
                  if (exact_p4) {
                    // Existing bounded pilot allows +1, or -1 if
                    // stop minute is 59. Preserve the other 98
                    // controller-origin F1 values unmodified.
                    const uint16_t desired=uint16_t(em==59u?58u:em+1u);
                    THERMIA_FC16_FIELD(exp394_stop_minute)=desired;
                    THERMIA_FC16_OBJECT(exp394_cal_stop_minute_control).publish_state(float(desired));
                    THERMIA_FC16_FIELD(w2r38_calendar_field_plan)[0u]=0x0584u;
                    THERMIA_FC16_FIELD(w2r38_calendar_field_plan)[1u]=em;
                    THERMIA_FC16_FIELD(w2r38_calendar_field_plan)[2u]=desired;
                    THERMIA_FC16_FIELD(w2r38_calendar_field_plan)[3u]=0x057Bu;
                    THERMIA_FC16_FIELD(w2r38_calendar_plan_count)=1u;
                    THERMIA_FC16_FIELD(w2r38_calendar_plan_epoch)=THERMIA_FC16_FIELD(write_arm_ms);
                    THERMIA_FC16_FIELD(w2r38_calendar_plan_ms)=millis();
                    THERMIA_FC16_FIELD(w2r38_calendar_plan_program)=4u;
                    THERMIA_FC16_OBJECT(exp452_status).publish_state(
                      "TRIAL PREPARED / P4 stop minute +/-1 / RAM ONLY / press Trial AGAIN within 60s to request one controlled write");
                    ESP_LOGW("thermia_w2r41",
                      "CAL_TRIAL_PREPARED reg=0584 old=%u desired=%u sameEpoch=1 controllerF1=3/3 NO_SETTING_TX=1 SECOND_PRESS_REQUIRED=1",
                      unsigned(em),unsigned(desired));
                  } else {
                    THERMIA_FC16_OBJECT(exp452_status).publish_state(
                      "TRIAL PREP DENIED / P4 weekly record, owner, or freshness invalid / NO WRITE");
                    ESP_LOGW("thermia_w2r41",
                      "CAL_TRIAL_PREP_DENIED p=%u mode=%u stop=%u metadata=%04X age=%u NO_SETTING_TX=1",
                      unsigned(p),unsigned(mode),unsigned(em),
                      unsigned(THERMIA_FC16_FIELD(exp452_programmed_before)),unsigned(prep_age));
                  }
                }

              } else {
                THERMIA_FC16_FIELD(exp452_state)=13;
                THERMIA_FC16_FIELD(exp452_action)=0;
                THERMIA_FC16_FIELD(exp452_phase_ms)=0;
                THERMIA_FC16_OBJECT(exp452_status).publish_state(
                  "ABORT / editor supports read-only snapshots; calendar writes are OEMW-owned");
              }
            }
          }
        }

        if (!cal_seen[cal_idx]) {
          for (int wi=0; wi<33; wi++) cal_last[cal_idx][wi]=now_words[wi];
          cal_seen[cal_idx]=true;
#if defined(THERMIA_FC16_MIGRATION_BODY)
          do { if (private_diagnostics) { ESP_LOGE("thermia_calendar_editor",
            "\033[38;5;130m[CALENDAR_EDITOR] ===== CAL_PAGE_BASELINE page=%04X count=33 PASSIVE_ONLY=1 NO_CALENDAR_TX=1 RAW=%s =====\033[0m",
            unsigned(st),raw325); } } while (false);
#else
          ESP_LOGE("thermia_calendar_editor",
            "\033[38;5;130m[CALENDAR_EDITOR] ===== CAL_PAGE_BASELINE page=%04X count=33 PASSIVE_ONLY=1 NO_CALENDAR_TX=1 RAW=%s =====\033[0m",
            unsigned(st),raw325);
#endif
        } else {
          unsigned diff_count=0;
          for (int wi=0; wi<33; wi++) {
            if (now_words[wi]!=cal_last[cal_idx][wi]) diff_count++;
          }

          if (diff_count>0) {
#if defined(THERMIA_FC16_MIGRATION_BODY)
            do { if (private_diagnostics) { ESP_LOGE("thermia_calendar_editor",
              "\033[38;5;130m[CALENDAR_EDITOR] ===== CAL_PAGE_CHANGE page=%04X diffWords=%u PASSIVE_ONLY=1 NO_CALENDAR_TX=1 RAW=%s =====\033[0m",
              unsigned(st),diff_count,raw325); } } while (false);
#else
            ESP_LOGE("thermia_calendar_editor",
              "\033[38;5;130m[CALENDAR_EDITOR] ===== CAL_PAGE_CHANGE page=%04X diffWords=%u PASSIVE_ONLY=1 NO_CALENDAR_TX=1 RAW=%s =====\033[0m",
              unsigned(st),diff_count,raw325);
#endif

            for (int wi=0; wi<33; wi++) {
              const uint16_t oldv=cal_last[cal_idx][wi];
              const uint16_t newv=now_words[wi];
              if (oldv==newv) continue;

              const uint16_t reg=uint16_t(st+wi);
              if (reg>=0x055A && reg<=0x05BB) {
                const unsigned f1off=unsigned(reg-0x055A);
                if (f1off<96) {
                  const unsigned slot=f1off/12;
                  const unsigned field=f1off%12;
                  ESP_LOGE("thermia_calendar_editor",
                    "\033[38;5;130m[CALENDAR_EDITOR] CAL_F1_WORD_CHANGE reg=%04X offset=%u slot=%u field=%u old=%04X new=%04X PASSIVE_ONLY=1\033[0m",
                    unsigned(reg),f1off,slot,field,unsigned(oldv),unsigned(newv));
                } else if (reg==0x05BA) {
                  const uint16_t set_bits=uint16_t(newv & ~oldv);
                  const uint16_t clr_bits=uint16_t(oldv & ~newv);
                  ESP_LOGE("thermia_calendar_editor",
                    "\033[38;5;130m[CALENDAR_EDITOR] ===== CAL_F1_METADATA0_CHANGE reg=05BA old=%04X new=%04X setBits=%04X clearBits=%04X FIRMWARE=cal_hw_programmed LOCAL_BIT0_VALIDITY_PROVEN=1 PASSIVE_ONLY=1 =====\033[0m",
                    unsigned(oldv),unsigned(newv),unsigned(set_bits),unsigned(clr_bits));
                } else if (reg==0x05BB) {
                  ESP_LOGE("thermia_calendar_editor",
                    "\033[38;5;130m[CALENDAR_EDITOR] ===== CAL_F1_METADATA1_CHANGE reg=05BB old=%04X new=%04X FIRMWARE=cal_hw_active LOCAL_BIT_SEMANTICS_UNPROVEN=1 PASSIVE_ONLY=1 =====\033[0m",
                    unsigned(oldv),unsigned(newv));
                }
              } else {
                ESP_LOGE("thermia_calendar_editor",
                  "\033[38;5;130m[CALENDAR_EDITOR] CAL_OTHER_WORD_CHANGE reg=%04X page=%04X word=%u old=%04X new=%04X PASSIVE_ONLY=1\033[0m",
                  unsigned(reg),unsigned(st),unsigned(wi),unsigned(oldv),unsigned(newv));
              }
              cal_last[cal_idx][wi]=newv;
            }
          }
        }
      }
    }
    // FIX31: one CURRENT cache commit function inside the EXISTING
    // CRC-validated FC16 callback. A merely observed controller
    // page does NOT make HA data fresh; call only AFTER a valid
    // response was accepted and sent by the SAME S92 UART owner.
    // The native application read ledger remains separate.
    const auto m6_commit_owned_current_page = [&]() {
#if defined(THERMIA_FC16_MIGRATION_BODY)
      if (!THERMIA_FC16_FIELD(write_active) || THERMIA_FC16_FIELD(write_arm_ms)==0 ||
          THERMIA_FC16_FIELD(write_stage)==99 || bytes[0]!=0x0F ||
          bytes[1]!=0x10 || bc!=uint16_t(ct*2U) ||
          bytes.size()!=size_t(9U+bc)) return;
      const uint32_t commit_ms=millis();
      // FIX48: local staging group begins only in this manual
      // session; never restore old RAM/cache across an ESP boot.
      if (THERMIA_FC16_FIELD(m6s_stage_epoch)!=THERMIA_FC16_FIELD(write_arm_ms)) {
        THERMIA_FC16_FIELD(m6s_stage_epoch)=THERMIA_FC16_FIELD(write_arm_ms);
        THERMIA_FC16_FIELD(m6s_stage_mask)=0;
      }
      const int slot=THERMIA_FC16_FIELD(native_current_page_slot)(st,ct,bc,bytes.size());
      uint8_t accepted_bit=0;
      if (slot>=0) {
        const unsigned p=unsigned(slot);
        accepted_bit=uint8_t(1u<<p);
        for (unsigned i=0;i<ct;i++)
          THERMIA_FC16_FIELD(native_current_register_bank)[0][p][i]=uint16_t((uint16_t(bytes[7+2*i])<<8)|bytes[8+2*i]);
        THERMIA_FC16_FIELD(native_current_page_rx_ms)[p]=commit_ms;
        THERMIA_FC16_FIELD(native_current_page_epoch)[p]=THERMIA_FC16_FIELD(write_arm_ms);
      }
      if (!accepted_bit) return;
      THERMIA_FC16_FIELD(m6s_stage_mask) |= accepted_bit;
      // No partial or mixed-buffer native HA promotion: all
      // four source frames must have received an owned ACK,
      // match this session, and be younger than the existing
      // 300s CURRENT TTL. This is an ESP-local grouping,
      // NOT a claim about a controller-side refresh cycle.
      if (THERMIA_FC16_FIELD(m6s_stage_mask)==0x0F &&
          THERMIA_FC16_FIELD(native_current_page_rx_ms)[0]!=0 && THERMIA_FC16_FIELD(native_current_page_epoch)[0]==THERMIA_FC16_FIELD(write_arm_ms) &&
          THERMIA_FC16_FIELD(native_current_page_rx_ms)[1]!=0 && THERMIA_FC16_FIELD(native_current_page_epoch)[1]==THERMIA_FC16_FIELD(write_arm_ms) &&
          THERMIA_FC16_FIELD(native_current_page_rx_ms)[2]!=0 && THERMIA_FC16_FIELD(native_current_page_epoch)[2]==THERMIA_FC16_FIELD(write_arm_ms) &&
          THERMIA_FC16_FIELD(native_current_page_rx_ms)[3]!=0 && THERMIA_FC16_FIELD(native_current_page_epoch)[3]==THERMIA_FC16_FIELD(write_arm_ms)) {
        const uint32_t a=commit_ms-THERMIA_FC16_FIELD(native_current_page_rx_ms)[0];
        const uint32_t b=commit_ms-THERMIA_FC16_FIELD(native_current_page_rx_ms)[1];
        const uint32_t c=commit_ms-THERMIA_FC16_FIELD(native_current_page_rx_ms)[2];
        const uint32_t d=commit_ms-THERMIA_FC16_FIELD(native_current_page_rx_ms)[3];
        const uint32_t max_age=std::max(std::max(a,b),std::max(c,d));
        if (max_age<300000UL) {
          THERMIA_FC16_FIELD(native_current_register_bank)[1]=THERMIA_FC16_FIELD(native_current_register_bank)[0];
          THERMIA_FC16_FIELD(m6s_epoch)=THERMIA_FC16_FIELD(write_arm_ms);
          THERMIA_FC16_FIELD(m6s_oldest_ms)=commit_ms-max_age;
          ++THERMIA_FC16_FIELD(m6s_generation);
        }
        // A next local group MUST receive all four pages
        // again; single subsequent pages cannot mutate the
        // already accepted read-only snapshot.
        THERMIA_FC16_FIELD(m6s_stage_mask)=0;
      }
#else
      ::thermia_clean::xtr_read_receipts::commit_current(thermia_ctx,bytes,st,ct,bc);
#endif
    };
#if defined(THERMIA_FC16_MIGRATION_BODY)
    // FIX33: one *owned* CM930 application receipt ledger.
    // The original passive CM930 shadow stays observational;
    // this request ledger credits ONLY after a real FC16 ACK
    // from the existing sole S92 UART/DE TX owner.
#endif
    const auto m6_commit_owned_app_page = [&]() {
#if defined(THERMIA_FC16_MIGRATION_BODY)
      if (!THERMIA_FC16_FIELD(write_active) || THERMIA_FC16_FIELD(write_arm_ms)==0 ||
          THERMIA_FC16_FIELD(main01_m6_session_epoch)!=THERMIA_FC16_FIELD(write_arm_ms) ||
          THERMIA_FC16_FIELD(native_app_times)[0]!=THERMIA_FC16_FIELD(write_arm_ms) ||
          THERMIA_FC16_FIELD(main01_m6_app_page_ms).size()!=39 ||
          bytes[0]!=0x0F || bytes[1]!=0x10 ||
          bc!=uint16_t(ct*2U) ||
          bytes.size()!=size_t(9U+bc)) return;
      const auto &starts=THERMIA_FC16_FIELD(native_app_page_starts);
      const auto &counts=THERMIA_FC16_FIELD(native_app_page_counts);
      for (unsigned i=0;i<39;i++) {
        if (st!=starts[i] || ct!=counts[i]) continue;
        if(i>=33u && (!svc28_ack_owner || THERMIA_FC16_FIELD(svc28_ledger_index)!=i))continue;
        THERMIA_FC16_FIELD(native_app_transition)(34u /* STAMP_OWNED_PAGE */,i,0u,millis(),THERMIA_FC16_FIELD(native_app_masks),THERMIA_FC16_FIELD(native_app_times),THERMIA_FC16_FIELD(native_app_phase),THERMIA_FC16_FIELD(native_app_flags),THERMIA_FC16_FIELD(main01_m6_app_page_ms));
        const bool verified_profile=
          THERMIA_FC16_FIELD(main01_cm930_shadow_epoch)==THERMIA_FC16_FIELD(write_arm_ms) &&
          THERMIA_FC16_FIELD(main01_cm930_shadow_version)==242 &&
          (THERMIA_FC16_FIELD(main01_cm930_shadow_state)==1 ||
           THERMIA_FC16_FIELD(main01_cm930_shadow_state)==2);
        if (verified_profile) {
          THERMIA_FC16_FIELD(native_app_transition)(14u /* CREDIT_OWNED_PAGE */,(uint64_t(1)<<i),0u,0u,THERMIA_FC16_FIELD(native_app_masks),THERMIA_FC16_FIELD(native_app_times),THERMIA_FC16_FIELD(native_app_phase),THERMIA_FC16_FIELD(native_app_flags),THERMIA_FC16_FIELD(main01_m6_app_page_ms));
          // MAIN04-D: the native FC16 ACK really happened.
          // Closing a requested group no longer depends on
          // the 60s TX lease still being active. Late owned
          // ACKs in <=240s may close the *same* read cycle.
          if (THERMIA_FC16_FIELD(native_app_masks)[0]!=0 &&
              THERMIA_FC16_FIELD(native_app_masks)[2]==0 &&
              m04_inline_main04d_receipt_within_window(
                THERMIA_FC16_FIELD(native_app_phase)[0],
                THERMIA_FC16_FIELD(native_app_times)[3],THERMIA_FC16_FIELD(write_arm_ms),
                THERMIA_FC16_FIELD(native_app_times)[2],millis())) {
            THERMIA_FC16_FIELD(native_app_transition)(17u /* RECEIPT_COMPLETE */,0u,0u,0u,THERMIA_FC16_FIELD(native_app_masks),THERMIA_FC16_FIELD(native_app_times),THERMIA_FC16_FIELD(native_app_phase),THERMIA_FC16_FIELD(native_app_flags),THERMIA_FC16_FIELD(main01_m6_app_page_ms));
            if(THERMIA_FC16_FIELD(w104_paged_active)) THERMIA_FC16_OBJECT(w104_paged_resync_status).publish_state("COMPLETE / 24/24 owned pages");
            THERMIA_FC16_FIELD(w104_paged_active)=false;
            THERMIA_FC16_FIELD(w104_paged_batch_mask)=0u;
            THERMIA_FC16_FIELD(w104_paged_batch_started_ms)=0u;
            THERMIA_FC16_FIELD(native_app_transition)(3u /* STOP_TX */,0u,0u,0u,THERMIA_FC16_FIELD(native_app_masks),THERMIA_FC16_FIELD(native_app_times),THERMIA_FC16_FIELD(native_app_phase),THERMIA_FC16_FIELD(native_app_flags),THERMIA_FC16_FIELD(main01_m6_app_page_ms));
            ESP_LOGW("main01_m6",
              "[MAIN04-D] APP_READ_OWNED_RECEIPT_COMPLETE requested=%u pages epoch=%u pollTX=%u within240s=1 lateAfter60s=%u NOT_ONLINE=1",
              unsigned(__builtin_popcountll(THERMIA_FC16_FIELD(native_app_masks)[0])),
              unsigned(THERMIA_FC16_FIELD(write_arm_ms)),unsigned(THERMIA_FC16_FIELD(native_app_phase)[1]),
              unsigned(millis()-THERMIA_FC16_FIELD(native_app_times)[2]>60000UL));
          }
        }
        break;
      }
#else
      ::thermia_clean::xtr_read_receipts::commit_app(thermia_ctx,bytes,st,ct,bc,svc28_ack_owner,m04_inline_main04d_receipt_within_window);
#endif
    };
    // Thermia Write observation-only discriminator: exact address/count
    // shapes from the known 32-page config family, seen before
    // the first 0708 reply. This adds no TX and does not change
    // the existing runtime handler decision below.
    const bool cfg_shape_before_0708 = THERMIA_FC16_FIELD(write_stage)==40 &&
      THERMIA_FC16_FIELD(write_runtime_0708_reply_count)==0 &&
      THERMIA_FC16_FIELD(write_runtime_enter_ms)!=0 &&
      (now_ms-THERMIA_FC16_FIELD(write_runtime_enter_ms))<=45000UL && (
        (st==0x03E8 && ct==14) || (st==0x03FC && ct==11) || (st==0x0410 && ct==22) ||
        (st==0x042E && ct==15) || (st==0x0442 && ct==13) || (st==0x0456 && ct==12) ||
        (st==0x046A && ct==18) || (st==0x047E && ct==19) || (st==0x0492 && ct==11) ||
        (st==0x04A6 && ct==13) || (st==0x04BA && ct==22) || (st==0x04D8 && ct==27) ||
        (st==0x04F6 && ct==14) || (st==0x050A && ct==19) || (st==0x051E && ct==10) ||
        (st==0x0532 && ct==18) || (st==0x0546 && ct==20) || (st==0x055A && ct==33) ||
        (st==0x057B && ct==33) || (st==0x059C && ct==33) || (st==0x05BD && ct==33) ||
        (st==0x05DE && ct==33) || (st==0x05FF && ct==33) || (st==0x0620 && ct==33) ||
        (st==0x0641 && ct==33) || (st==0x0662 && ct==33) || (st==0x0683 && ct==33) ||
        (st==0x06A4 && ct==33) || (st==0x06C5 && ct==33) || (st==0x06EA && ct==7) ||
        (st==0x06F1 && ct==3) || (st==0x06F4 && ct==19));
    if (cfg_shape_before_0708) {
#if defined(THERMIA_FC16_MIGRATION_BODY)
      do { if (private_diagnostics) { ESP_LOGE("thermia_write","\033[38;5;130m[WRITE] FRESH_BOOT_CONFIG_SHAPE beforeFirst0708=1 start=%04X count=%u age=%ums CAPTURE_MARKER_ONLY=1 BROAD_TX=0 R1=0 RAW=%s\033[0m",
        unsigned(st),unsigned(ct),unsigned(now_ms-THERMIA_FC16_FIELD(write_runtime_enter_ms)),raw325); } } while (false);
#else
      ESP_LOGE("thermia_write","\033[38;5;130m[WRITE] FRESH_BOOT_CONFIG_SHAPE beforeFirst0708=1 start=%04X count=%u age=%ums CAPTURE_MARKER_ONLY=1 BROAD_TX=0 R1=0 RAW=%s\033[0m",
        unsigned(st),unsigned(ct),unsigned(now_ms-THERMIA_FC16_FIELD(write_runtime_enter_ms)),raw325);
#endif
    }
    // FIX19: deterministic FC16 ACK generated from the
    // already CRC/shape validated controller page. Same S92
    // TX owner; no new UART/DE access path.
#if defined(THERMIA_FC16_MIGRATION_BODY)
    auto rc02_cold_ack=[&](uint16_t pg,uint16_t count)->bool {
#else
    auto cold_page_ack=[&](uint16_t pg,uint16_t count)->bool {
#endif
      uint8_t a[8]={0x0F,0x10,uint8_t(pg>>8),uint8_t(pg),uint8_t(count>>8),uint8_t(count),0u,0u};
      uint16_t crc=crc16_modbus(a,6u);
      a[6]=uint8_t(crc);a[7]=uint8_t(crc>>8);
      return s92_tx_owner_send(a,sizeof(a));
    };
#if defined(THERMIA_FC16_MIGRATION_BODY)
    const auto startup_decision = ::thermia_clean::ordered_startup::classify(THERMIA_FC16_FIELD(write_stage),THERMIA_FC16_FIELD(rc02_cold_geometry),st,ct,bc,bytes.size(),now_ms,THERMIA_FC16_FIELD(write_tx_ms),THERMIA_FC16_FIELD(write_post_tx_challenge_count),THERMIA_FC16_FIELD(native_startup_ack_used),THERMIA_FC16_FIELD(native_startup_ack_ms));
#else
    const auto startup_decision = ::thermia_clean::ordered_startup::classify(THERMIA_FC16_FIELD(write_stage),THERMIA_FC16_FIELD(cold_profile_geometry),st,ct,bc,bytes.size(),now_ms,THERMIA_FC16_FIELD(write_tx_ms),THERMIA_FC16_FIELD(write_post_tx_challenge_count),THERMIA_FC16_FIELD(native_startup_ack_used),THERMIA_FC16_FIELD(native_startup_ack_ms));
#endif
    if (THERMIA_FC16_FIELD(write_stage)==3) {
      if (startup_decision == ::thermia_clean::ordered_startup::Decision::Expected) {
        // Same-session source page for the later guarded semantic action.
        THERMIA_FC16_FIELD(native_heating_cache_words)[0]=u16(bytes,7);  THERMIA_FC16_FIELD(native_heating_cache_words)[1]=u16(bytes,9);
        THERMIA_FC16_FIELD(native_heating_cache_words)[2]=u16(bytes,11); THERMIA_FC16_FIELD(native_heating_cache_words)[3]=u16(bytes,13);
        THERMIA_FC16_FIELD(native_heating_cache_words)[4]=u16(bytes,15); THERMIA_FC16_FIELD(native_heating_cache_words)[5]=u16(bytes,17);
        THERMIA_FC16_FIELD(native_heating_cache_words)[6]=u16(bytes,19); THERMIA_FC16_FIELD(native_heating_cache_words)[7]=u16(bytes,21);
        THERMIA_FC16_FIELD(native_heating_cache_words)[8]=u16(bytes,23); THERMIA_FC16_FIELD(native_heating_cache_words)[9]=u16(bytes,25);
        THERMIA_FC16_FIELD(native_heating_cache_words)[10]=u16(bytes,27); THERMIA_FC16_FIELD(native_heating_cache_words)[11]=u16(bytes,29);
        THERMIA_FC16_FIELD(native_heating_cache_words)[12]=u16(bytes,31);
        // 03E8/13 has no word13. Reading it would copy CRC.
        THERMIA_FC16_FIELD(native_heating_cache_words)[13]=(ct==14u)?u16(bytes,33):0u;
#if defined(THERMIA_FC16_MIGRATION_BODY)
        THERMIA_FC16_FIELD(rc02_cold_geometry)=(ct==13u)?1u:2u;
        ESP_LOGE("thermia_write","[FIX19] COLD_PROFILE_SELECT n03E8=%u profile=%u",unsigned(ct),unsigned(THERMIA_FC16_FIELD(rc02_cold_geometry)));
#else
        THERMIA_FC16_FIELD(cold_profile_geometry)=(ct==13u)?1u:2u;
        ESP_LOGE("thermia_write","[FIX19] COLD_PROFILE_SELECT n03E8=%u profile=%u",unsigned(ct),unsigned(THERMIA_FC16_FIELD(cold_profile_geometry)));
#endif
        THERMIA_FC16_FIELD(write_page_cache_valid)=true;
        THERMIA_FC16_FIELD(write_page_cache_ms)=now_ms;
        ([&](){ if (!ha_oemw_value_pending(0x03E8u,0u)) THERMIA_FC16_OBJECT(thermia_write_heating_curve_target_control).publish_state(float(THERMIA_FC16_FIELD(native_heating_cache_words)[0])); }());
        ([&](){ if (!ha_oemw_value_pending(0x03E8u,1u)) THERMIA_FC16_OBJECT(thermia_write_heating_min_target_control).publish_state(float(THERMIA_FC16_FIELD(native_heating_cache_words)[1])); }());
        ([&](){ if (!ha_oemw_value_pending(0x03E8u,2u)) THERMIA_FC16_OBJECT(thermia_write_heating_max_target_control).publish_state(float(THERMIA_FC16_FIELD(native_heating_cache_words)[2])); }());
        ([&](){ if (!ha_oemw_value_pending(0x03E8u,3u)) THERMIA_FC16_OBJECT(thermia_write_curve_plus5_target_control).publish_state(float(int16_t(THERMIA_FC16_FIELD(native_heating_cache_words)[3]))); }());
        ([&](){ if (!ha_oemw_value_pending(0x03E8u,4u)) THERMIA_FC16_OBJECT(thermia_write_curve_zero_target_control).publish_state(float(int16_t(THERMIA_FC16_FIELD(native_heating_cache_words)[4]))); }());
        ([&](){ if (!ha_oemw_value_pending(0x03E8u,5u)) THERMIA_FC16_OBJECT(thermia_write_curve_minus5_target_control).publish_state(float(int16_t(THERMIA_FC16_FIELD(native_heating_cache_words)[5]))); }());
        ([&](){ if (!ha_oemw_value_pending(0x03E8u,6u)) THERMIA_FC16_OBJECT(thermia_write_heating_stop_target_control).publish_state(float(THERMIA_FC16_FIELD(native_heating_cache_words)[6])); }());
        ([&](){ if (!ha_oemw_value_pending(0x03E8u,7u)) THERMIA_FC16_OBJECT(thermia_write_reduced_temperature_target_control).publish_state(float(THERMIA_FC16_FIELD(native_heating_cache_words)[7])); }());
        ([&](){ if (!ha_oemw_value_pending(0x03E8u,8u)) THERMIA_FC16_OBJECT(thermia_write_room_factor_target_control).publish_state(float(THERMIA_FC16_FIELD(native_heating_cache_words)[8])); }());
        ([&](){ if (!ha_oemw_value_pending(0x03E8u,12u)) THERMIA_FC16_OBJECT(thermia_write_room_setpoint_target_control).publish_state(float(THERMIA_FC16_FIELD(native_heating_cache_words)[12])); }());
        THERMIA_FC16_FIELD(write_config_synced)=true;
        THERMIA_FC16_FIELD(main01_native_sync_needed)=false; // authoritative 03E8 only
        THERMIA_FC16_OBJECT(main01_m6_transition).execute(5);
        ESP_LOGE("thermia_write","\033[38;5;130m[WRITE] ===== CONFIG_SYNCED source=controller_FC16_same_session curve=%u min=%u max=%u corrP5=%d corr0=%d corrM5=%d stop=%u reduced=%u roomFactor=%u room=%u =====\033[0m",
          unsigned(THERMIA_FC16_FIELD(native_heating_cache_words)[0]),unsigned(THERMIA_FC16_FIELD(native_heating_cache_words)[1]),unsigned(THERMIA_FC16_FIELD(native_heating_cache_words)[2]),
          int(int16_t(THERMIA_FC16_FIELD(native_heating_cache_words)[3])),int(int16_t(THERMIA_FC16_FIELD(native_heating_cache_words)[4])),int(int16_t(THERMIA_FC16_FIELD(native_heating_cache_words)[5])),
          unsigned(THERMIA_FC16_FIELD(native_heating_cache_words)[6]),unsigned(THERMIA_FC16_FIELD(native_heating_cache_words)[7]),unsigned(THERMIA_FC16_FIELD(native_heating_cache_words)[8]),unsigned(THERMIA_FC16_FIELD(native_heating_cache_words)[12]));
        ESP_LOGE("thermia_write","\033[38;5;130m[WRITE] 03E8_CACHE_INITIAL room=%u cacheAge=0ms source=controller_FC16_same_session\033[0m",
          unsigned(THERMIA_FC16_FIELD(native_heating_cache_words)[12]));
        THERMIA_FC16_FIELD(write_03e8_seen)++; 
        ::thermia_clean::ordered_startup::consume_and_advance(0u,THERMIA_FC16_FIELD(write_stage),THERMIA_FC16_FIELD(native_startup_ack_used),THERMIA_FC16_FIELD(native_startup_ack_ms),[](){return millis();});

        THERMIA_FC16_OBJECT(thermia_write_status).publish_state("CAPTURE / one 03E8 ACK sent / wait next 0x0F FC16-FC03");
        THERMIA_FC16_OBJECT(thermia_write_stage_text).publish_state("stage 4 / 03E8 ACK sent / wait 03FC");
#if defined(THERMIA_FC16_MIGRATION_BODY)
        do { if (private_diagnostics) { ESP_LOGE("thermia_write","\033[31m[WRITE] ===== 03E8_ACK_TX_INTENT frame=PROFILED_03E8 latch=CLOSED =====\033[0m"); } } while (false);
        /* S92: DE owned centrally */ delay_microseconds_safe(1000); if (!::thermia_clean::read_transaction::dispatch_owned_response([&](){return rc02_cold_ack(st,ct);},[&](){m6_commit_owned_app_page(); m6_commit_owned_current_page();},[&](){write_stop("ABORTED / native TX owner refused response", "S92 guarded native send refused; no next stage");})) return; /* S92: owner already flushed */ delay_microseconds_safe(1000); THERMIA_FC16_OBJECT(waveshare_rs485_direction).turn_off();
        do { if (private_diagnostics) { ESP_LOGE("thermia_write","\033[31m[WRITE] ===== 03E8_ACK_TX_EXECUTED frame=PROFILED_03E8 DE=LOW =====\033[0m"); } } while (false);
#else
        ESP_LOGE("thermia_write","\033[31m[WRITE] ===== 03E8_ACK_TX_INTENT frame=PROFILED_03E8 latch=CLOSED =====\033[0m");
        /* S92: DE owned centrally */ delay_microseconds_safe(1000); if (!::thermia_clean::read_transaction::dispatch_owned_response([&](){return cold_page_ack(st,ct);},[&](){m6_commit_owned_app_page(); m6_commit_owned_current_page();},[&](){write_stop("ABORTED / native TX owner refused response", "S92 guarded native send refused; no next stage");})) return; /* S92: owner already flushed */ delay_microseconds_safe(1000); THERMIA_FC16_OBJECT(waveshare_rs485_direction).turn_off();
        ESP_LOGE("thermia_write","\033[31m[WRITE] ===== 03E8_ACK_TX_EXECUTED frame=PROFILED_03E8 DE=LOW =====\033[0m");
#endif
      } else {
        write_stop("COMPLETE / INCONCLUSIVE / first post-R1 FC16 was not safely ACKable 03E8 count13-or-14","no 03E8 ACK transmitted");
      }
    } else if (THERMIA_FC16_FIELD(write_stage)==4) {
      if (startup_decision == ::thermia_clean::ordered_startup::Decision::Previous) {
        THERMIA_FC16_FIELD(write_same_03e8_after_ack)++;

      } else if (startup_decision == ::thermia_clean::ordered_startup::Decision::Expected) {
        THERMIA_FC16_FIELD(write_03fc_seen)++;

        ::thermia_clean::ordered_startup::consume_and_advance(1u,THERMIA_FC16_FIELD(write_stage),THERMIA_FC16_FIELD(native_startup_ack_used),THERMIA_FC16_FIELD(native_startup_ack_ms),[](){return millis();}); // latch before DE HIGH

        THERMIA_FC16_OBJECT(thermia_write_status).publish_state("CAPTURE / one 03FC ACK sent / wait next 0x0F FC16-FC03");
        THERMIA_FC16_OBJECT(thermia_write_stage_text).publish_state("stage 5 / 03FC ACK sent / wait 0410");
        THERMIA_FC16_OBJECT(thermia_write_last_event).publish_state("one standard 03FC/count11 address-count ACK transmitted");
#if defined(THERMIA_FC16_MIGRATION_BODY)
        do { if (private_diagnostics) { ESP_LOGE("thermia_write","\033[31m[WRITE] ===== 03FC_ACK_TX_INTENT since03E8ACK=%ums frame=0F1003FC000B4094 latch=CLOSED =====\033[0m",
          unsigned(now_ms-THERMIA_FC16_FIELD(native_startup_ack_ms)[0])); } } while (false);
#else
        ESP_LOGE("thermia_write","\033[31m[WRITE] ===== 03FC_ACK_TX_INTENT since03E8ACK=%ums frame=0F1003FC000B4094 latch=CLOSED =====\033[0m",
          unsigned(now_ms-THERMIA_FC16_FIELD(native_startup_ack_ms)[0]));
#endif
        static const uint8_t a03fc[8]={0x0F,0x10,0x03,0xFC,0x00,0x0B,0x40,0x94};
        /* S92: DE owned centrally */ delay_microseconds_safe(1000);
        if (!::thermia_clean::read_transaction::dispatch_owned_response([&](){return s92_tx_owner_send(a03fc,sizeof(a03fc));},[&](){m6_commit_owned_app_page();},[&](){write_stop("ABORTED / native TX owner refused response", "S92 guarded native send refused; no next stage");})) return; /* S92: owner already flushed */
        delay_microseconds_safe(1000); THERMIA_FC16_OBJECT(waveshare_rs485_direction).turn_off();
#if defined(THERMIA_FC16_MIGRATION_BODY)
        do { if (private_diagnostics) { ESP_LOGE("thermia_write","\033[31m[WRITE] ===== 03FC_ACK_TX_EXECUTED frame=0F1003FC000B4094 DE=LOW =====\033[0m"); } } while (false);
#else
        ESP_LOGE("thermia_write","\033[31m[WRITE] ===== 03FC_ACK_TX_EXECUTED frame=0F1003FC000B4094 DE=LOW =====\033[0m");
#endif
      } else {
#if defined(THERMIA_FC16_MIGRATION_BODY)
        do { if (private_diagnostics) { ESP_LOGE("thermia_write","\033[31m[WRITE] ===== FIRST_POST_03E8_ACK_FC16_UNEXPECTED start=%04X count=%u bc=%u len=%u sinceACK=%ums NO_TX RAW=%s =====\033[0m",
          unsigned(st),unsigned(ct),unsigned(bc),unsigned(bytes.size()),unsigned(now_ms-THERMIA_FC16_FIELD(native_startup_ack_ms)[0]),raw325); } } while (false);
#else
        ESP_LOGE("thermia_write","\033[31m[WRITE] ===== FIRST_POST_03E8_ACK_FC16_UNEXPECTED start=%04X count=%u bc=%u len=%u sinceACK=%ums NO_TX RAW=%s =====\033[0m",
          unsigned(st),unsigned(ct),unsigned(bc),unsigned(bytes.size()),unsigned(now_ms-THERMIA_FC16_FIELD(native_startup_ack_ms)[0]),raw325);
#endif
        write_stop("COMPLETE / INCONCLUSIVE / first post-03E8-ACK FC16 not safe exact 03FC-count11","03FC ACK withheld");
      }
    } else if (THERMIA_FC16_FIELD(write_stage)==5) {
      if (startup_decision == ::thermia_clean::ordered_startup::Decision::Previous) {
        THERMIA_FC16_FIELD(write_same_03fc_after_ack)++;

#if defined(THERMIA_FC16_MIGRATION_BODY)
        do { if (private_diagnostics) { ESP_LOGE("thermia_write","\033[38;5;130m[WRITE] SAME_03FC_AFTER_ACK n=%u sinceACK=%ums NO_TX RAW=%s\033[0m",
          unsigned(THERMIA_FC16_FIELD(write_same_03fc_after_ack)),unsigned(now_ms-THERMIA_FC16_FIELD(native_startup_ack_ms)[1]),raw325); } } while (false);
#else
        ESP_LOGE("thermia_write","\033[38;5;130m[WRITE] SAME_03FC_AFTER_ACK n=%u sinceACK=%ums NO_TX RAW=%s\033[0m",
          unsigned(THERMIA_FC16_FIELD(write_same_03fc_after_ack)),unsigned(now_ms-THERMIA_FC16_FIELD(native_startup_ack_ms)[1]),raw325);
#endif
      } else if (startup_decision == ::thermia_clean::ordered_startup::Decision::Expected) {
        THERMIA_FC16_FIELD(write_0410_seen)++;

        ::thermia_clean::ordered_startup::consume_and_advance(2u,THERMIA_FC16_FIELD(write_stage),THERMIA_FC16_FIELD(native_startup_ack_used),THERMIA_FC16_FIELD(native_startup_ack_ms),[](){return millis();}); // latch before DE HIGH

        THERMIA_FC16_OBJECT(thermia_write_status).publish_state("CAPTURE / one 0410 ACK sent / wait next 0x0F FC16-FC03");
        THERMIA_FC16_OBJECT(thermia_write_stage_text).publish_state("stage 6 / 0410 ACK sent / wait 042E");
        THERMIA_FC16_OBJECT(thermia_write_last_event).publish_state("one controller-shaped 0410 address-count ACK transmitted");
#if defined(THERMIA_FC16_MIGRATION_BODY)
        do { if (private_diagnostics) { ESP_LOGE("thermia_write","\033[31m[WRITE] ===== 0410_ACK_TX_INTENT since03FCACK=%ums frame=PROFILED_0410 latch=CLOSED =====\033[0m",
          unsigned(now_ms-THERMIA_FC16_FIELD(native_startup_ack_ms)[1])); } } while (false);
#else
        ESP_LOGE("thermia_write","\033[31m[WRITE] ===== 0410_ACK_TX_INTENT since03FCACK=%ums frame=PROFILED_0410 latch=CLOSED =====\033[0m",
          unsigned(now_ms-THERMIA_FC16_FIELD(native_startup_ack_ms)[1]));
#endif
        /* S92: DE owned centrally */ delay_microseconds_safe(1000);
#if defined(THERMIA_FC16_MIGRATION_BODY)
        if (!::thermia_clean::read_transaction::dispatch_owned_response([&](){return rc02_cold_ack(st,ct);},[&](){m6_commit_owned_app_page();},[&](){write_stop("ABORTED / native TX owner refused response", "S92 guarded native send refused; no next stage");})) return; /* S92: owner already flushed */
#else
        if (!::thermia_clean::read_transaction::dispatch_owned_response([&](){return cold_page_ack(st,ct);},[&](){m6_commit_owned_app_page();},[&](){write_stop("ABORTED / native TX owner refused response", "S92 guarded native send refused; no next stage");})) return; /* S92: owner already flushed */
#endif
        delay_microseconds_safe(1000); THERMIA_FC16_OBJECT(waveshare_rs485_direction).turn_off();
#if defined(THERMIA_FC16_MIGRATION_BODY)
        do { if (private_diagnostics) { ESP_LOGE("thermia_write","\033[31m[WRITE] ===== 0410_ACK_TX_EXECUTED frame=PROFILED_0410 DE=LOW =====\033[0m"); } } while (false);
#else
        ESP_LOGE("thermia_write","\033[31m[WRITE] ===== 0410_ACK_TX_EXECUTED frame=PROFILED_0410 DE=LOW =====\033[0m");
#endif
      } else {
#if defined(THERMIA_FC16_MIGRATION_BODY)
        do { if (private_diagnostics) { ESP_LOGE("thermia_write","\033[31m[WRITE] ===== FIRST_POST_03FC_ACK_FC16_UNEXPECTED start=%04X count=%u bc=%u len=%u sinceACK=%ums NO_TX RAW=%s =====\033[0m",
          unsigned(st),unsigned(ct),unsigned(bc),unsigned(bytes.size()),unsigned(now_ms-THERMIA_FC16_FIELD(native_startup_ack_ms)[1]),raw325); } } while (false);
#else
        ESP_LOGE("thermia_write","\033[31m[WRITE] ===== FIRST_POST_03FC_ACK_FC16_UNEXPECTED start=%04X count=%u bc=%u len=%u sinceACK=%ums NO_TX RAW=%s =====\033[0m",
          unsigned(st),unsigned(ct),unsigned(bc),unsigned(bytes.size()),unsigned(now_ms-THERMIA_FC16_FIELD(native_startup_ack_ms)[1]),raw325);
#endif
        write_stop("COMPLETE / INCONCLUSIVE / first post-03FC-ACK FC16 not safe 0410 matching profile","0410 ACK withheld");
      }
    } else if (THERMIA_FC16_FIELD(write_stage)==6) {
      if (startup_decision == ::thermia_clean::ordered_startup::Decision::Previous) {
        THERMIA_FC16_FIELD(write_same_0410_after_ack)++;

#if defined(THERMIA_FC16_MIGRATION_BODY)
        do { if (private_diagnostics) { ESP_LOGE("thermia_write","\033[38;5;130m[WRITE] SAME_0410_AFTER_ACK n=%u NO_TX RAW=%s\033[0m",unsigned(THERMIA_FC16_FIELD(write_same_0410_after_ack)),raw325); } } while (false);
#else
        ESP_LOGE("thermia_write","\033[38;5;130m[WRITE] SAME_0410_AFTER_ACK n=%u NO_TX RAW=%s\033[0m",unsigned(THERMIA_FC16_FIELD(write_same_0410_after_ack)),raw325);
#endif
      } else if (startup_decision == ::thermia_clean::ordered_startup::Decision::Expected) {
        THERMIA_FC16_FIELD(write_042e_seen)++; 
        ::thermia_clean::ordered_startup::consume_and_advance(3u,THERMIA_FC16_FIELD(write_stage),THERMIA_FC16_FIELD(native_startup_ack_used),THERMIA_FC16_FIELD(native_startup_ack_ms),[](){return millis();});

        THERMIA_FC16_OBJECT(thermia_write_status).publish_state("RUNNING / 042E ACK sent / wait 0442-count13");
        THERMIA_FC16_OBJECT(thermia_write_stage_text).publish_state("stage 7 / 042E ACK sent / wait 0442");
#if defined(THERMIA_FC16_MIGRATION_BODY)
        do { if (private_diagnostics) { ESP_LOGE("thermia_write","\033[31m[WRITE] ===== 042E_ACK_TX_INTENT frame=0F10042E000FE01A latch=CLOSED RAW=%s =====\033[0m",raw325); } } while (false);
#else
        ESP_LOGE("thermia_write","\033[31m[WRITE] ===== 042E_ACK_TX_INTENT frame=0F10042E000FE01A latch=CLOSED RAW=%s =====\033[0m",raw325);
#endif
        static const uint8_t a042e[8]={0x0F,0x10,0x04,0x2E,0x00,0x0F,0xE0,0x1A};
        /* S92: DE owned centrally */ delay_microseconds_safe(1000);
        if (!::thermia_clean::read_transaction::dispatch_owned_response([&](){return s92_tx_owner_send(a042e,sizeof(a042e));},[&](){m6_commit_owned_app_page(); m6_commit_owned_current_page();},[&](){write_stop("ABORTED / native TX owner refused response", "S92 guarded native send refused; no next stage");})) return; /* S92: owner already flushed */
        delay_microseconds_safe(1000); THERMIA_FC16_OBJECT(waveshare_rs485_direction).turn_off();
        ESP_LOGE("thermia_write","\033[31m[WRITE] ===== 042E_ACK_TX_EXECUTED DE=LOW =====\033[0m");
      } else {
        write_stop("COMPLETE / INCONCLUSIVE / expected exact 042E not obtained","042E ACK withheld");
      }

    } else if (THERMIA_FC16_FIELD(write_stage)==7) {
      if (startup_decision == ::thermia_clean::ordered_startup::Decision::Previous) {
        write_stop("COMPLETE / INCONCLUSIVE / 042E retry after ACK","0442 ACK withheld");
      } else if (startup_decision == ::thermia_clean::ordered_startup::Decision::Expected) {
        ::thermia_clean::ordered_startup::consume_and_advance(4u,THERMIA_FC16_FIELD(write_stage),THERMIA_FC16_FIELD(native_startup_ack_used),THERMIA_FC16_FIELD(native_startup_ack_ms),[](){return millis();});

        THERMIA_FC16_OBJECT(thermia_write_status).publish_state("RUNNING / 0442 ACK sent / wait 0456-count12");
        THERMIA_FC16_OBJECT(thermia_write_stage_text).publish_state("stage 8 / 0442 ACK sent / wait 0456");
#if defined(THERMIA_FC16_MIGRATION_BODY)
        do { if (private_diagnostics) { ESP_LOGE("thermia_write","\033[31m[WRITE] ===== 0442_ACK_TX_INTENT frame=0F100442000DA1C6 latch=CLOSED RAW=%s =====\033[0m",raw325); } } while (false);
#else
        ESP_LOGE("thermia_write","\033[31m[WRITE] ===== 0442_ACK_TX_INTENT frame=0F100442000DA1C6 latch=CLOSED RAW=%s =====\033[0m",raw325);
#endif
        static const uint8_t a0442[8]={0x0F,0x10,0x04,0x42,0x00,0x0D,0xA1,0xC6};
        /* S92: DE owned centrally */ delay_microseconds_safe(1000);
        if (!::thermia_clean::read_transaction::dispatch_owned_response([&](){return s92_tx_owner_send(a0442,sizeof(a0442));},[&](){m6_commit_owned_app_page(); m6_commit_owned_current_page();},[&](){write_stop("ABORTED / native TX owner refused response", "S92 guarded native send refused; no next stage");})) return; /* S92: owner already flushed */
        delay_microseconds_safe(1000); THERMIA_FC16_OBJECT(waveshare_rs485_direction).turn_off();
        ESP_LOGE("thermia_write","\033[31m[WRITE] ===== 0442_ACK_TX_EXECUTED DE=LOW =====\033[0m");
      } else {
        write_stop("COMPLETE / INCONCLUSIVE / expected exact 0442 not obtained","0442 ACK withheld");
      }

    } else if (THERMIA_FC16_FIELD(write_stage)==8) {
      if (startup_decision == ::thermia_clean::ordered_startup::Decision::Previous) {
        write_stop("COMPLETE / INCONCLUSIVE / 0442 retry after ACK","0456 ACK withheld");
      } else if (startup_decision == ::thermia_clean::ordered_startup::Decision::Expected) {
        ::thermia_clean::ordered_startup::consume_and_advance(5u,THERMIA_FC16_FIELD(write_stage),THERMIA_FC16_FIELD(native_startup_ack_used),THERMIA_FC16_FIELD(native_startup_ack_ms),[](){return millis();});

        THERMIA_FC16_OBJECT(thermia_write_status).publish_state("CAPTURE / 0456 ACK sent / wait next FC16-FC03");
        THERMIA_FC16_OBJECT(thermia_write_stage_text).publish_state("stage 9 / 0456 ACK sent / wait 046A");
#if defined(THERMIA_FC16_MIGRATION_BODY)
        do { if (private_diagnostics) { ESP_LOGE("thermia_write","\033[31m[WRITE] ===== 0456_ACK_TX_INTENT frame=0F100456000C2002 latch=CLOSED RAW=%s =====\033[0m",raw325); } } while (false);
#else
        ESP_LOGE("thermia_write","\033[31m[WRITE] ===== 0456_ACK_TX_INTENT frame=0F100456000C2002 latch=CLOSED RAW=%s =====\033[0m",raw325);
#endif
        static const uint8_t a0456[8]={0x0F,0x10,0x04,0x56,0x00,0x0C,0x20,0x02};
        /* S92: DE owned centrally */ delay_microseconds_safe(1000);
        if (!::thermia_clean::read_transaction::dispatch_owned_response([&](){return s92_tx_owner_send(a0456,sizeof(a0456));},[&](){m6_commit_owned_app_page();},[&](){write_stop("ABORTED / native TX owner refused response", "S92 guarded native send refused; no next stage");})) return; /* S92: owner already flushed */
        delay_microseconds_safe(1000); THERMIA_FC16_OBJECT(waveshare_rs485_direction).turn_off();
        ESP_LOGE("thermia_write","\033[31m[WRITE] ===== 0456_ACK_TX_EXECUTED DE=LOW =====\033[0m");
      } else {
        write_stop("COMPLETE / INCONCLUSIVE / expected exact 0456 not obtained","0456 ACK withheld");
      }

    } else if (THERMIA_FC16_FIELD(write_stage)==9) {
      if (startup_decision == ::thermia_clean::ordered_startup::Decision::Previous) {
        write_stop("COMPLETE / INCONCLUSIVE / 0456 retry after ACK","046A ACK withheld");
      } else if (startup_decision == ::thermia_clean::ordered_startup::Decision::Expected) {
        ::thermia_clean::ordered_startup::consume_and_advance(6u,THERMIA_FC16_FIELD(write_stage),THERMIA_FC16_FIELD(native_startup_ack_used),THERMIA_FC16_FIELD(native_startup_ack_ms),[](){return millis();});

        THERMIA_FC16_OBJECT(thermia_write_status).publish_state("RUNNING / 046A ACK sent / wait 047E-count19");
        THERMIA_FC16_OBJECT(thermia_write_stage_text).publish_state("stage 10 / 046A ACK sent / wait 047E");
#if defined(THERMIA_FC16_MIGRATION_BODY)
        do { if (private_diagnostics) { ESP_LOGE("thermia_write","\033[31m[WRITE] ===== 046A_ACK_TX_INTENT frame=0F10046A00126006 latch=CLOSED RAW=%s =====\033[0m",raw325); } } while (false);
#else
        ESP_LOGE("thermia_write","\033[31m[WRITE] ===== 046A_ACK_TX_INTENT frame=0F10046A00126006 latch=CLOSED RAW=%s =====\033[0m",raw325);
#endif
        static const uint8_t a046a[8]={0x0F,0x10,0x04,0x6A,0x00,0x12,0x60,0x06};
        /* S92: DE owned centrally */ delay_microseconds_safe(1000);
        if (!::thermia_clean::read_transaction::dispatch_owned_response([&](){return s92_tx_owner_send(a046a,sizeof(a046a));},[&](){m6_commit_owned_app_page();},[&](){write_stop("ABORTED / native TX owner refused response", "S92 guarded native send refused; no next stage");})) return; /* S92: owner already flushed */
        delay_microseconds_safe(1000); THERMIA_FC16_OBJECT(waveshare_rs485_direction).turn_off();
        ESP_LOGE("thermia_write","\033[31m[WRITE] ===== 046A_ACK_TX_EXECUTED DE=LOW =====\033[0m");
      } else {
        write_stop("COMPLETE / INCONCLUSIVE / expected exact 046A not obtained","046A ACK withheld");
      }

    } else if (THERMIA_FC16_FIELD(write_stage)==10) {
      if (startup_decision == ::thermia_clean::ordered_startup::Decision::Previous) {
        write_stop("COMPLETE / INCONCLUSIVE / 046A retry after ACK","047E ACK withheld");
      } else if (startup_decision == ::thermia_clean::ordered_startup::Decision::Expected) {
        ::thermia_clean::ordered_startup::consume_and_advance(7u,THERMIA_FC16_FIELD(write_stage),THERMIA_FC16_FIELD(native_startup_ack_used),THERMIA_FC16_FIELD(native_startup_ack_ms),[](){return millis();});

        THERMIA_FC16_OBJECT(thermia_write_status).publish_state("RUNNING / 047E ACK sent / wait 0492-count11");
        THERMIA_FC16_OBJECT(thermia_write_stage_text).publish_state("stage 11 / 047E ACK sent / wait 0492");
#if defined(THERMIA_FC16_MIGRATION_BODY)
        do { if (private_diagnostics) { ESP_LOGE("thermia_write","\033[31m[WRITE] ===== 047E_ACK_TX_INTENT frame=0F10047E0013E1C2 latch=CLOSED RAW=%s =====\033[0m",raw325); } } while (false);
#else
        ESP_LOGE("thermia_write","\033[31m[WRITE] ===== 047E_ACK_TX_INTENT frame=0F10047E0013E1C2 latch=CLOSED RAW=%s =====\033[0m",raw325);
#endif
        static const uint8_t a047e[8]={0x0F,0x10,0x04,0x7E,0x00,0x13,0xE1,0xC2};
        /* S92: DE owned centrally */ delay_microseconds_safe(1000);
        if (!::thermia_clean::read_transaction::dispatch_owned_response([&](){return s92_tx_owner_send(a047e,sizeof(a047e));},[&](){m6_commit_owned_app_page();},[&](){write_stop("ABORTED / native TX owner refused response", "S92 guarded native send refused; no next stage");})) return; /* S92: owner already flushed */
        delay_microseconds_safe(1000); THERMIA_FC16_OBJECT(waveshare_rs485_direction).turn_off();
        ESP_LOGE("thermia_write","\033[31m[WRITE] ===== 047E_ACK_TX_EXECUTED DE=LOW =====\033[0m");
      } else {
        write_stop("COMPLETE / INCONCLUSIVE / expected exact 047E not obtained","047E ACK withheld");
      }

    } else if (THERMIA_FC16_FIELD(write_stage)==11) {
      if (startup_decision == ::thermia_clean::ordered_startup::Decision::Previous) {
        write_stop("COMPLETE / INCONCLUSIVE / 047E retry after ACK","0492 ACK withheld");
      } else if (startup_decision == ::thermia_clean::ordered_startup::Decision::Expected) {
        ::thermia_clean::ordered_startup::consume_and_advance(8u,THERMIA_FC16_FIELD(write_stage),THERMIA_FC16_FIELD(native_startup_ack_used),THERMIA_FC16_FIELD(native_startup_ack_ms),[](){return millis();});

        THERMIA_FC16_OBJECT(thermia_write_status).publish_state("RUNNING / 0492 ACK sent / wait exact 04A6-count13");
        THERMIA_FC16_OBJECT(thermia_write_stage_text).publish_state("stage 12 / 0492 ACK sent / wait 04A6");
#if defined(THERMIA_FC16_MIGRATION_BODY)
        do { if (private_diagnostics) { ESP_LOGE("thermia_write","\033[31m[WRITE] ===== 0492_ACK_TX_INTENT frame=PROFILED_0492 latch=CLOSED RAW=%s =====\033[0m",raw325); } } while (false);
#else
        ESP_LOGE("thermia_write","\033[31m[WRITE] ===== 0492_ACK_TX_INTENT frame=PROFILED_0492 latch=CLOSED RAW=%s =====\033[0m",raw325);
#endif
        /* S92: DE owned centrally */ delay_microseconds_safe(1000);
#if defined(THERMIA_FC16_MIGRATION_BODY)
        if (!::thermia_clean::read_transaction::dispatch_owned_response([&](){return rc02_cold_ack(st,ct);},[&](){m6_commit_owned_app_page();},[&](){write_stop("ABORTED / native TX owner refused response", "S92 guarded native send refused; no next stage");})) return; /* S92: owner already flushed */
#else
        if (!::thermia_clean::read_transaction::dispatch_owned_response([&](){return cold_page_ack(st,ct);},[&](){m6_commit_owned_app_page();},[&](){write_stop("ABORTED / native TX owner refused response", "S92 guarded native send refused; no next stage");})) return; /* S92: owner already flushed */
#endif
        delay_microseconds_safe(1000); THERMIA_FC16_OBJECT(waveshare_rs485_direction).turn_off();
        ESP_LOGE("thermia_write","\033[31m[WRITE] ===== 0492_ACK_TX_EXECUTED DE=LOW =====\033[0m");
      } else {
        write_stop("COMPLETE / INCONCLUSIVE / expected exact 0492 not obtained","0492 ACK withheld");
      }

    } else if (THERMIA_FC16_FIELD(write_stage)==12) {
      if (startup_decision == ::thermia_clean::ordered_startup::Decision::Previous) {
        write_stop("COMPLETE / INCONCLUSIVE / previous page retried after ACK","04A6 ACK withheld");
      } else if (startup_decision == ::thermia_clean::ordered_startup::Decision::Expected) {
        ::thermia_clean::ordered_startup::consume_and_advance(9u,THERMIA_FC16_FIELD(write_stage),THERMIA_FC16_FIELD(native_startup_ack_used),THERMIA_FC16_FIELD(native_startup_ack_ms),[](){return millis();});

        THERMIA_FC16_OBJECT(thermia_write_status).publish_state("RUNNING / 04A6 ACK sent / wait 04BA-count22");
        THERMIA_FC16_OBJECT(thermia_write_stage_text).publish_state("stage 13 / 04A6 ACK sent / wait 04BA");
#if defined(THERMIA_FC16_MIGRATION_BODY)
        do { if (private_diagnostics) { ESP_LOGE("thermia_write","\033[31m[WRITE] ===== 04A6_ACK_TX_INTENT frame=0F1004A6000DE1F1 latch=CLOSED RAW=%s =====\033[0m",raw325); } } while (false);
#else
        ESP_LOGE("thermia_write","\033[31m[WRITE] ===== 04A6_ACK_TX_INTENT frame=0F1004A6000DE1F1 latch=CLOSED RAW=%s =====\033[0m",raw325);
#endif
        static const uint8_t a04a6[8]={0x0F,0x10,0x04,0xA6,0x00,0x0D,0xE1,0xF1};
        /* S92: DE owned centrally */ delay_microseconds_safe(1000);
        if (!::thermia_clean::read_transaction::dispatch_owned_response([&](){return s92_tx_owner_send(a04a6,sizeof(a04a6));},[&](){m6_commit_owned_app_page();},[&](){write_stop("ABORTED / native TX owner refused response", "S92 guarded native send refused; no next stage");})) return; /* S92: owner already flushed */
        delay_microseconds_safe(1000); THERMIA_FC16_OBJECT(waveshare_rs485_direction).turn_off();
        ESP_LOGE("thermia_write","\033[31m[WRITE] ===== 04A6_ACK_TX_EXECUTED DE=LOW =====\033[0m");
      } else {
        write_stop("COMPLETE / INCONCLUSIVE / expected exact 04A6 not obtained","04A6 ACK withheld");
      }

    } else if (THERMIA_FC16_FIELD(write_stage)==13) {
      if (startup_decision == ::thermia_clean::ordered_startup::Decision::Previous) {
        write_stop("COMPLETE / INCONCLUSIVE / previous page retried after ACK","04BA ACK withheld");
      } else if (startup_decision == ::thermia_clean::ordered_startup::Decision::Expected) {
        ::thermia_clean::ordered_startup::consume_and_advance(10u,THERMIA_FC16_FIELD(write_stage),THERMIA_FC16_FIELD(native_startup_ack_used),THERMIA_FC16_FIELD(native_startup_ack_ms),[](){return millis();});

        THERMIA_FC16_OBJECT(thermia_write_status).publish_state("RUNNING / 04BA ACK sent / wait 04D8-count27");
        THERMIA_FC16_OBJECT(thermia_write_stage_text).publish_state("stage 14 / 04BA ACK sent / wait 04D8");
#if defined(THERMIA_FC16_MIGRATION_BODY)
        do { if (private_diagnostics) { ESP_LOGE("thermia_write","\033[31m[WRITE] ===== 04BA_ACK_TX_INTENT frame=0F1004BA0016603C latch=CLOSED RAW=%s =====\033[0m",raw325); } } while (false);
#else
        ESP_LOGE("thermia_write","\033[31m[WRITE] ===== 04BA_ACK_TX_INTENT frame=0F1004BA0016603C latch=CLOSED RAW=%s =====\033[0m",raw325);
#endif
        static const uint8_t a04ba[8]={0x0F,0x10,0x04,0xBA,0x00,0x16,0x60,0x3C};
        /* S92: DE owned centrally */ delay_microseconds_safe(1000);
        if (!::thermia_clean::read_transaction::dispatch_owned_response([&](){return s92_tx_owner_send(a04ba,sizeof(a04ba));},[&](){m6_commit_owned_app_page();},[&](){write_stop("ABORTED / native TX owner refused response", "S92 guarded native send refused; no next stage");})) return; /* S92: owner already flushed */
        delay_microseconds_safe(1000); THERMIA_FC16_OBJECT(waveshare_rs485_direction).turn_off();
        ESP_LOGE("thermia_write","\033[31m[WRITE] ===== 04BA_ACK_TX_EXECUTED DE=LOW =====\033[0m");
      } else {
        write_stop("COMPLETE / INCONCLUSIVE / expected exact 04BA not obtained","04BA ACK withheld");
      }

    } else if (THERMIA_FC16_FIELD(write_stage)==14) {
      if (startup_decision == ::thermia_clean::ordered_startup::Decision::Previous) {
        write_stop("COMPLETE / INCONCLUSIVE / previous page retried after ACK","04D8 ACK withheld");
      } else if (startup_decision == ::thermia_clean::ordered_startup::Decision::Expected) {
        ::thermia_clean::ordered_startup::consume_and_advance(11u,THERMIA_FC16_FIELD(write_stage),THERMIA_FC16_FIELD(native_startup_ack_used),THERMIA_FC16_FIELD(native_startup_ack_ms),[](){return millis();});

        THERMIA_FC16_OBJECT(thermia_write_status).publish_state("RUNNING / 04D8 ACK sent / wait 04F6-count14");
        THERMIA_FC16_OBJECT(thermia_write_stage_text).publish_state("stage 15 / 04D8 ACK sent / wait 04F6");
#if defined(THERMIA_FC16_MIGRATION_BODY)
        do { if (private_diagnostics) { ESP_LOGE("thermia_write","\033[31m[WRITE] ===== 04D8_ACK_TX_INTENT frame=0F1004D8001B0027 latch=CLOSED RAW=%s =====\033[0m",raw325); } } while (false);
#else
        ESP_LOGE("thermia_write","\033[31m[WRITE] ===== 04D8_ACK_TX_INTENT frame=0F1004D8001B0027 latch=CLOSED RAW=%s =====\033[0m",raw325);
#endif
        static const uint8_t a04d8[8]={0x0F,0x10,0x04,0xD8,0x00,0x1B,0x00,0x27};
        /* S92: DE owned centrally */ delay_microseconds_safe(1000);
        if (!::thermia_clean::read_transaction::dispatch_owned_response([&](){return s92_tx_owner_send(a04d8,sizeof(a04d8));},[&](){m6_commit_owned_app_page();},[&](){write_stop("ABORTED / native TX owner refused response", "S92 guarded native send refused; no next stage");})) return; /* S92: owner already flushed */
        delay_microseconds_safe(1000); THERMIA_FC16_OBJECT(waveshare_rs485_direction).turn_off();
        ESP_LOGE("thermia_write","\033[31m[WRITE] ===== 04D8_ACK_TX_EXECUTED DE=LOW =====\033[0m");
      } else {
        write_stop("COMPLETE / INCONCLUSIVE / expected exact 04D8 not obtained","04D8 ACK withheld");
      }

    } else if (THERMIA_FC16_FIELD(write_stage)==15) {
      if (startup_decision == ::thermia_clean::ordered_startup::Decision::Previous) {
        write_stop("COMPLETE / INCONCLUSIVE / previous page retried after ACK","04F6 ACK withheld");
      } else if (startup_decision == ::thermia_clean::ordered_startup::Decision::Expected) {
        ::thermia_clean::ordered_startup::consume_and_advance(12u,THERMIA_FC16_FIELD(write_stage),THERMIA_FC16_FIELD(native_startup_ack_used),THERMIA_FC16_FIELD(native_startup_ack_ms),[](){return millis();});

        THERMIA_FC16_OBJECT(thermia_write_status).publish_state("RUNNING / 04F6 ACK sent / wait 050A-count19");
        THERMIA_FC16_OBJECT(thermia_write_stage_text).publish_state("stage 16 / 04F6 ACK sent / wait 050A");
#if defined(THERMIA_FC16_MIGRATION_BODY)
        do { if (private_diagnostics) { ESP_LOGE("thermia_write","\033[31m[WRITE] ===== 04F6_ACK_TX_INTENT frame=0F1004F6000EA1E1 latch=CLOSED RAW=%s =====\033[0m",raw325); } } while (false);
#else
        ESP_LOGE("thermia_write","\033[31m[WRITE] ===== 04F6_ACK_TX_INTENT frame=0F1004F6000EA1E1 latch=CLOSED RAW=%s =====\033[0m",raw325);
#endif
        static const uint8_t a04f6[8]={0x0F,0x10,0x04,0xF6,0x00,0x0E,0xA1,0xE1};
        /* S92: DE owned centrally */ delay_microseconds_safe(1000);
        if (!::thermia_clean::read_transaction::dispatch_owned_response([&](){return s92_tx_owner_send(a04f6,sizeof(a04f6));},[&](){m6_commit_owned_app_page();},[&](){write_stop("ABORTED / native TX owner refused response", "S92 guarded native send refused; no next stage");})) return; /* S92: owner already flushed */
        delay_microseconds_safe(1000); THERMIA_FC16_OBJECT(waveshare_rs485_direction).turn_off();
        ESP_LOGE("thermia_write","\033[31m[WRITE] ===== 04F6_ACK_TX_EXECUTED DE=LOW =====\033[0m");
      } else {
        write_stop("COMPLETE / INCONCLUSIVE / expected exact 04F6 not obtained","04F6 ACK withheld");
      }

    } else if (THERMIA_FC16_FIELD(write_stage)==16) {
      if (startup_decision == ::thermia_clean::ordered_startup::Decision::Previous) {
        write_stop("COMPLETE / INCONCLUSIVE / previous page retried after ACK","050A ACK withheld");
      } else if (startup_decision == ::thermia_clean::ordered_startup::Decision::Expected) {
        ::thermia_clean::ordered_startup::consume_and_advance(13u,THERMIA_FC16_FIELD(write_stage),THERMIA_FC16_FIELD(native_startup_ack_used),THERMIA_FC16_FIELD(native_startup_ack_ms),[](){return millis();});

        THERMIA_FC16_OBJECT(thermia_write_status).publish_state("RUNNING / 050A ACK sent / wait 051E-count10");
        THERMIA_FC16_OBJECT(thermia_write_stage_text).publish_state("stage 17 / 050A ACK sent / wait 051E");
#if defined(THERMIA_FC16_MIGRATION_BODY)
        do { if (private_diagnostics) { ESP_LOGE("thermia_write","\033[31m[WRITE] ===== 050A_ACK_TX_INTENT frame=0F10050A0013A024 latch=CLOSED RAW=%s =====\033[0m",raw325); } } while (false);
#else
        ESP_LOGE("thermia_write","\033[31m[WRITE] ===== 050A_ACK_TX_INTENT frame=0F10050A0013A024 latch=CLOSED RAW=%s =====\033[0m",raw325);
#endif
        static const uint8_t a050a[8]={0x0F,0x10,0x05,0x0A,0x00,0x13,0xA0,0x24};
        /* S92: DE owned centrally */ delay_microseconds_safe(1000);
        if (!::thermia_clean::read_transaction::dispatch_owned_response([&](){return s92_tx_owner_send(a050a,sizeof(a050a));},[&](){m6_commit_owned_app_page();},[&](){write_stop("ABORTED / native TX owner refused response", "S92 guarded native send refused; no next stage");})) return; /* S92: owner already flushed */
        delay_microseconds_safe(1000); THERMIA_FC16_OBJECT(waveshare_rs485_direction).turn_off();
        ESP_LOGE("thermia_write","\033[31m[WRITE] ===== 050A_ACK_TX_EXECUTED DE=LOW =====\033[0m");
      } else {
        write_stop("COMPLETE / INCONCLUSIVE / expected exact 050A not obtained","050A ACK withheld");
      }

    } else if (THERMIA_FC16_FIELD(write_stage)==17) {
      if (startup_decision == ::thermia_clean::ordered_startup::Decision::Previous) {
        write_stop("COMPLETE / INCONCLUSIVE / previous page retried after ACK","051E ACK withheld");
      } else if (startup_decision == ::thermia_clean::ordered_startup::Decision::Expected) {
        ::thermia_clean::ordered_startup::consume_and_advance(14u,THERMIA_FC16_FIELD(write_stage),THERMIA_FC16_FIELD(native_startup_ack_used),THERMIA_FC16_FIELD(native_startup_ack_ms),[](){return millis();});

        THERMIA_FC16_OBJECT(thermia_write_status).publish_state("RUNNING / 051E ACK sent / wait 0532-count18");
        THERMIA_FC16_OBJECT(thermia_write_stage_text).publish_state("stage 18 / 051E ACK sent / wait 0532");
#if defined(THERMIA_FC16_MIGRATION_BODY)
        do { if (private_diagnostics) { ESP_LOGE("thermia_write","\033[31m[WRITE] ===== 051E_ACK_TX_INTENT frame=PROFILED_051E latch=CLOSED RAW=%s =====\033[0m",raw325); } } while (false);
#else
        ESP_LOGE("thermia_write","\033[31m[WRITE] ===== 051E_ACK_TX_INTENT frame=PROFILED_051E latch=CLOSED RAW=%s =====\033[0m",raw325);
#endif
        /* S92: DE owned centrally */ delay_microseconds_safe(1000);
#if defined(THERMIA_FC16_MIGRATION_BODY)
        if (!::thermia_clean::read_transaction::dispatch_owned_response([&](){return rc02_cold_ack(st,ct);},[&](){m6_commit_owned_app_page();},[&](){write_stop("ABORTED / native TX owner refused response", "S92 guarded native send refused; no next stage");})) return; /* S92: owner already flushed */
#else
        if (!::thermia_clean::read_transaction::dispatch_owned_response([&](){return cold_page_ack(st,ct);},[&](){m6_commit_owned_app_page();},[&](){write_stop("ABORTED / native TX owner refused response", "S92 guarded native send refused; no next stage");})) return; /* S92: owner already flushed */
#endif
        delay_microseconds_safe(1000); THERMIA_FC16_OBJECT(waveshare_rs485_direction).turn_off();
        ESP_LOGE("thermia_write","\033[31m[WRITE] ===== 051E_ACK_TX_EXECUTED DE=LOW =====\033[0m");
      } else {
        write_stop("COMPLETE / INCONCLUSIVE / expected exact 051E not obtained","051E ACK withheld");
      }

    } else if (THERMIA_FC16_FIELD(write_stage)==18) {
      if (startup_decision == ::thermia_clean::ordered_startup::Decision::Previous) {
        write_stop("COMPLETE / INCONCLUSIVE / previous page retried after ACK","0532 ACK withheld");
      } else if (startup_decision == ::thermia_clean::ordered_startup::Decision::Expected) {
        ::thermia_clean::ordered_startup::consume_and_advance(15u,THERMIA_FC16_FIELD(write_stage),THERMIA_FC16_FIELD(native_startup_ack_used),THERMIA_FC16_FIELD(native_startup_ack_ms),[](){return millis();});

        THERMIA_FC16_OBJECT(thermia_write_status).publish_state("RUNNING / 0532 ACK sent / wait 0546-count20");
        THERMIA_FC16_OBJECT(thermia_write_stage_text).publish_state("stage 19 / 0532 ACK sent / wait 0546");
#if defined(THERMIA_FC16_MIGRATION_BODY)
        do { if (private_diagnostics) { ESP_LOGE("thermia_write","\033[31m[WRITE] ===== 0532_ACK_TX_INTENT frame=0F1005320012E029 latch=CLOSED RAW=%s =====\033[0m",raw325); } } while (false);
#else
        ESP_LOGE("thermia_write","\033[31m[WRITE] ===== 0532_ACK_TX_INTENT frame=0F1005320012E029 latch=CLOSED RAW=%s =====\033[0m",raw325);
#endif
        static const uint8_t a0532[8]={0x0F,0x10,0x05,0x32,0x00,0x12,0xE0,0x29};
        /* S92: DE owned centrally */ delay_microseconds_safe(1000);
        if (!::thermia_clean::read_transaction::dispatch_owned_response([&](){return s92_tx_owner_send(a0532,sizeof(a0532));},[&](){m6_commit_owned_app_page();},[&](){write_stop("ABORTED / native TX owner refused response", "S92 guarded native send refused; no next stage");})) return; /* S92: owner already flushed */
        delay_microseconds_safe(1000); THERMIA_FC16_OBJECT(waveshare_rs485_direction).turn_off();
        ESP_LOGE("thermia_write","\033[31m[WRITE] ===== 0532_ACK_TX_EXECUTED DE=LOW =====\033[0m");
      } else {
        write_stop("COMPLETE / INCONCLUSIVE / expected exact 0532 not obtained","0532 ACK withheld");
      }

    } else if (THERMIA_FC16_FIELD(write_stage)==19) {
      if (startup_decision == ::thermia_clean::ordered_startup::Decision::Previous) {
        write_stop("COMPLETE / INCONCLUSIVE / previous page retried after ACK","0546 ACK withheld");
      } else if (startup_decision == ::thermia_clean::ordered_startup::Decision::Expected) {
        ::thermia_clean::ordered_startup::consume_and_advance(16u,THERMIA_FC16_FIELD(write_stage),THERMIA_FC16_FIELD(native_startup_ack_used),THERMIA_FC16_FIELD(native_startup_ack_ms),[](){return millis();});

        THERMIA_FC16_OBJECT(thermia_write_status).publish_state("RUNNING / 0546 ACK sent / wait 055A-count33");
        THERMIA_FC16_OBJECT(thermia_write_stage_text).publish_state("stage 20 / 0546 ACK sent / wait 055A");
#if defined(THERMIA_FC16_MIGRATION_BODY)
        do { if (private_diagnostics) { ESP_LOGE("thermia_write","\033[31m[WRITE] ===== 0546_ACK_TX_INTENT frame=0F10054600142031 latch=CLOSED RAW=%s =====\033[0m",raw325); } } while (false);
#else
        ESP_LOGE("thermia_write","\033[31m[WRITE] ===== 0546_ACK_TX_INTENT frame=0F10054600142031 latch=CLOSED RAW=%s =====\033[0m",raw325);
#endif
        static const uint8_t a0546[8]={0x0F,0x10,0x05,0x46,0x00,0x14,0x20,0x31};
        /* S92: DE owned centrally */ delay_microseconds_safe(1000);
        if (!::thermia_clean::read_transaction::dispatch_owned_response([&](){return s92_tx_owner_send(a0546,sizeof(a0546));},[&](){m6_commit_owned_app_page(); m6_commit_owned_current_page();},[&](){write_stop("ABORTED / native TX owner refused response", "S92 guarded native send refused; no next stage");})) return; /* S92: owner already flushed */
        delay_microseconds_safe(1000); THERMIA_FC16_OBJECT(waveshare_rs485_direction).turn_off();
        ESP_LOGE("thermia_write","\033[31m[WRITE] ===== 0546_ACK_TX_EXECUTED DE=LOW =====\033[0m");
      } else {
        write_stop("COMPLETE / INCONCLUSIVE / expected exact 0546 not obtained","0546 ACK withheld");
      }

    } else if (THERMIA_FC16_FIELD(write_stage)==20) {
      if (startup_decision == ::thermia_clean::ordered_startup::Decision::Previous) {
        write_stop("COMPLETE / INCONCLUSIVE / previous page retried after ACK","055A ACK withheld");
      } else if (startup_decision == ::thermia_clean::ordered_startup::Decision::Expected) {
        ::thermia_clean::ordered_startup::consume_and_advance(17u,THERMIA_FC16_FIELD(write_stage),THERMIA_FC16_FIELD(native_startup_ack_used),THERMIA_FC16_FIELD(native_startup_ack_ms),[](){return millis();});

        THERMIA_FC16_OBJECT(thermia_write_status).publish_state("RUNNING / 055A ACK sent / wait 057B-count33");
        THERMIA_FC16_OBJECT(thermia_write_stage_text).publish_state("stage 21 / 055A ACK sent / wait 057B");
#if defined(THERMIA_FC16_MIGRATION_BODY)
        do { if (private_diagnostics) { ESP_LOGE("thermia_write","\033[31m[WRITE] ===== 055A_ACK_TX_INTENT frame=0F10055A002121E0 latch=CLOSED RAW=%s =====\033[0m",raw325); } } while (false);
#else
        ESP_LOGE("thermia_write","\033[31m[WRITE] ===== 055A_ACK_TX_INTENT frame=0F10055A002121E0 latch=CLOSED RAW=%s =====\033[0m",raw325);
#endif
        static const uint8_t a055a[8]={0x0F,0x10,0x05,0x5A,0x00,0x21,0x21,0xE0};
        /* S92: DE owned centrally */ delay_microseconds_safe(1000);
        if (!::thermia_clean::read_transaction::dispatch_owned_response([&](){return s92_tx_owner_send(a055a,sizeof(a055a));},[&](){m6_commit_owned_app_page();},[&](){write_stop("ABORTED / native TX owner refused response", "S92 guarded native send refused; no next stage");})) return; /* S92: owner already flushed */
        delay_microseconds_safe(1000); THERMIA_FC16_OBJECT(waveshare_rs485_direction).turn_off();
        ESP_LOGE("thermia_write","\033[31m[WRITE] ===== 055A_ACK_TX_EXECUTED DE=LOW =====\033[0m");
      } else {
#if defined(THERMIA_FC16_MIGRATION_BODY)
        do { if (private_diagnostics) { ESP_LOGE("thermia_write","\033[31m[WRITE] ===== EXPECTED_055A_FAILED start=%04X count=%u bc=%u len=%u NO_TX RAW=%s =====\033[0m",
          unsigned(st),unsigned(ct),unsigned(bc),unsigned(bytes.size()),raw325); } else { ESP_LOGW("cm930_beta", "Protocol guard or timeout event (private details withheld); inspect Native Session and Recovery Status"); } } while (false);
#else
        ESP_LOGE("thermia_write","\033[31m[WRITE] ===== EXPECTED_055A_FAILED start=%04X count=%u bc=%u len=%u NO_TX RAW=%s =====\033[0m",
          unsigned(st),unsigned(ct),unsigned(bc),unsigned(bytes.size()),raw325);
#endif
        write_stop("COMPLETE / INCONCLUSIVE / expected exact 055A not obtained","055A ACK withheld");
      }

    } else if (THERMIA_FC16_FIELD(write_stage)==21) {
      if (startup_decision == ::thermia_clean::ordered_startup::Decision::Previous) {
        write_stop("COMPLETE / INCONCLUSIVE / previous page retried after ACK","057B ACK withheld");
      } else if (startup_decision == ::thermia_clean::ordered_startup::Decision::Expected) {
        ::thermia_clean::ordered_startup::consume_and_advance(18u,THERMIA_FC16_FIELD(write_stage),THERMIA_FC16_FIELD(native_startup_ack_used),THERMIA_FC16_FIELD(native_startup_ack_ms),[](){return millis();});

        THERMIA_FC16_OBJECT(thermia_write_status).publish_state("RUNNING / 057B ACK sent / wait 059C-count33");
        THERMIA_FC16_OBJECT(thermia_write_stage_text).publish_state("stage 22 / 057B ACK sent / wait 059C");
#if defined(THERMIA_FC16_MIGRATION_BODY)
        do { if (private_diagnostics) { ESP_LOGE("thermia_write","\033[31m[WRITE] ===== 057B_ACK_TX_INTENT frame=0F10057B002171EA latch=CLOSED RAW=%s =====\033[0m",raw325); } } while (false);
#else
        ESP_LOGE("thermia_write","\033[31m[WRITE] ===== 057B_ACK_TX_INTENT frame=0F10057B002171EA latch=CLOSED RAW=%s =====\033[0m",raw325);
#endif
        static const uint8_t a057b[8]={0x0F,0x10,0x05,0x7B,0x00,0x21,0x71,0xEA};
        /* S92: DE owned centrally */ delay_microseconds_safe(1000);
        if (!::thermia_clean::read_transaction::dispatch_owned_response([&](){return s92_tx_owner_send(a057b,sizeof(a057b));},[&](){m6_commit_owned_app_page();},[&](){write_stop("ABORTED / native TX owner refused response", "S92 guarded native send refused; no next stage");})) return; /* S92: owner already flushed */
        delay_microseconds_safe(1000); THERMIA_FC16_OBJECT(waveshare_rs485_direction).turn_off();
        ESP_LOGE("thermia_write","\033[31m[WRITE] ===== 057B_ACK_TX_EXECUTED DE=LOW =====\033[0m");
      } else {
#if defined(THERMIA_FC16_MIGRATION_BODY)
        do { if (private_diagnostics) { ESP_LOGE("thermia_write","\033[31m[WRITE] ===== EXPECTED_057B_FAILED start=%04X count=%u bc=%u len=%u NO_TX RAW=%s =====\033[0m",
          unsigned(st),unsigned(ct),unsigned(bc),unsigned(bytes.size()),raw325); } else { ESP_LOGW("cm930_beta", "Protocol guard or timeout event (private details withheld); inspect Native Session and Recovery Status"); } } while (false);
#else
        ESP_LOGE("thermia_write","\033[31m[WRITE] ===== EXPECTED_057B_FAILED start=%04X count=%u bc=%u len=%u NO_TX RAW=%s =====\033[0m",
          unsigned(st),unsigned(ct),unsigned(bc),unsigned(bytes.size()),raw325);
#endif
        write_stop("COMPLETE / INCONCLUSIVE / expected exact 057B not obtained","057B ACK withheld");
      }

    } else if (THERMIA_FC16_FIELD(write_stage)==22) {
      if (startup_decision == ::thermia_clean::ordered_startup::Decision::Previous) {
        write_stop("COMPLETE / INCONCLUSIVE / previous page retried after ACK","059C ACK withheld");
      } else if (startup_decision == ::thermia_clean::ordered_startup::Decision::Expected) {
        ::thermia_clean::ordered_startup::consume_and_advance(19u,THERMIA_FC16_FIELD(write_stage),THERMIA_FC16_FIELD(native_startup_ack_used),THERMIA_FC16_FIELD(native_startup_ack_ms),[](){return millis();});

        THERMIA_FC16_OBJECT(thermia_write_status).publish_state("RUNNING / 059C ACK sent / wait 05BD-count33");
        THERMIA_FC16_OBJECT(thermia_write_stage_text).publish_state("stage 23 / 059C ACK sent / wait 05BD");
#if defined(THERMIA_FC16_MIGRATION_BODY)
        do { if (private_diagnostics) { ESP_LOGE("thermia_write","\033[31m[WRITE] ===== 059C_ACK_TX_INTENT frame=0F10059C0021C1DD latch=CLOSED RAW=%s =====\033[0m",raw325); } } while (false);
#else
        ESP_LOGE("thermia_write","\033[31m[WRITE] ===== 059C_ACK_TX_INTENT frame=0F10059C0021C1DD latch=CLOSED RAW=%s =====\033[0m",raw325);
#endif
        static const uint8_t a059c[8]={0x0F,0x10,0x05,0x9C,0x00,0x21,0xC1,0xDD};
        /* S92: DE owned centrally */ delay_microseconds_safe(1000);
        if (!::thermia_clean::read_transaction::dispatch_owned_response([&](){return s92_tx_owner_send(a059c,sizeof(a059c));},[&](){m6_commit_owned_app_page();},[&](){write_stop("ABORTED / native TX owner refused response", "S92 guarded native send refused; no next stage");})) return; /* S92: owner already flushed */
        delay_microseconds_safe(1000); THERMIA_FC16_OBJECT(waveshare_rs485_direction).turn_off();
        ESP_LOGE("thermia_write","\033[31m[WRITE] ===== 059C_ACK_TX_EXECUTED DE=LOW =====\033[0m");
      } else {
#if defined(THERMIA_FC16_MIGRATION_BODY)
        do { if (private_diagnostics) { ESP_LOGE("thermia_write","\033[31m[WRITE] ===== EXPECTED_059C_FAILED start=%04X count=%u bc=%u len=%u NO_TX RAW=%s =====\033[0m",
          unsigned(st),unsigned(ct),unsigned(bc),unsigned(bytes.size()),raw325); } else { ESP_LOGW("cm930_beta", "Protocol guard or timeout event (private details withheld); inspect Native Session and Recovery Status"); } } while (false);
#else
        ESP_LOGE("thermia_write","\033[31m[WRITE] ===== EXPECTED_059C_FAILED start=%04X count=%u bc=%u len=%u NO_TX RAW=%s =====\033[0m",
          unsigned(st),unsigned(ct),unsigned(bc),unsigned(bytes.size()),raw325);
#endif
        write_stop("COMPLETE / INCONCLUSIVE / expected exact 059C not obtained","059C ACK withheld");
      }

    } else if (THERMIA_FC16_FIELD(write_stage)==23) {
      if (startup_decision == ::thermia_clean::ordered_startup::Decision::Previous) {
        write_stop("COMPLETE / INCONCLUSIVE / previous page retried after ACK","05BD ACK withheld");
      } else if (startup_decision == ::thermia_clean::ordered_startup::Decision::Expected) {
        ::thermia_clean::ordered_startup::consume_and_advance(20u,THERMIA_FC16_FIELD(write_stage),THERMIA_FC16_FIELD(native_startup_ack_used),THERMIA_FC16_FIELD(native_startup_ack_ms),[](){return millis();});

        THERMIA_FC16_OBJECT(thermia_write_status).publish_state("RUNNING / 05BD ACK sent / wait 05DE-count33");
        THERMIA_FC16_OBJECT(thermia_write_stage_text).publish_state("stage 24 / 05BD ACK sent / wait 05DE");
#if defined(THERMIA_FC16_MIGRATION_BODY)
        do { if (private_diagnostics) { ESP_LOGE("thermia_write","\033[31m[WRITE] ===== 05BD_ACK_TX_INTENT frame=0F1005BD002191D7 latch=CLOSED RAW=%s =====\033[0m",raw325); } } while (false);
#else
        ESP_LOGE("thermia_write","\033[31m[WRITE] ===== 05BD_ACK_TX_INTENT frame=0F1005BD002191D7 latch=CLOSED RAW=%s =====\033[0m",raw325);
#endif
        static const uint8_t a05bd[8]={0x0F,0x10,0x05,0xBD,0x00,0x21,0x91,0xD7};
        /* S92: DE owned centrally */ delay_microseconds_safe(1000);
        if (!::thermia_clean::read_transaction::dispatch_owned_response([&](){return s92_tx_owner_send(a05bd,sizeof(a05bd));},[&](){m6_commit_owned_app_page();},[&](){write_stop("ABORTED / native TX owner refused response", "S92 guarded native send refused; no next stage");})) return; /* S92: owner already flushed */
        delay_microseconds_safe(1000); THERMIA_FC16_OBJECT(waveshare_rs485_direction).turn_off();
        ESP_LOGE("thermia_write","\033[31m[WRITE] ===== 05BD_ACK_TX_EXECUTED DE=LOW =====\033[0m");
      } else {
#if defined(THERMIA_FC16_MIGRATION_BODY)
        do { if (private_diagnostics) { ESP_LOGE("thermia_write","\033[31m[WRITE] ===== EXPECTED_05BD_FAILED start=%04X count=%u bc=%u len=%u NO_TX RAW=%s =====\033[0m",
          unsigned(st),unsigned(ct),unsigned(bc),unsigned(bytes.size()),raw325); } else { ESP_LOGW("cm930_beta", "Protocol guard or timeout event (private details withheld); inspect Native Session and Recovery Status"); } } while (false);
#else
        ESP_LOGE("thermia_write","\033[31m[WRITE] ===== EXPECTED_05BD_FAILED start=%04X count=%u bc=%u len=%u NO_TX RAW=%s =====\033[0m",
          unsigned(st),unsigned(ct),unsigned(bc),unsigned(bytes.size()),raw325);
#endif
        write_stop("COMPLETE / INCONCLUSIVE / expected exact 05BD not obtained","05BD ACK withheld");
      }

    } else if (THERMIA_FC16_FIELD(write_stage)==24) {
      if (startup_decision == ::thermia_clean::ordered_startup::Decision::Previous) {
        write_stop("COMPLETE / INCONCLUSIVE / previous page retried after ACK","05DE ACK withheld");
      } else if (startup_decision == ::thermia_clean::ordered_startup::Decision::Expected) {
        ::thermia_clean::ordered_startup::consume_and_advance(21u,THERMIA_FC16_FIELD(write_stage),THERMIA_FC16_FIELD(native_startup_ack_used),THERMIA_FC16_FIELD(native_startup_ack_ms),[](){return millis();});

        THERMIA_FC16_OBJECT(thermia_write_status).publish_state("RUNNING / 05DE ACK sent / wait 05FF-count33");
        THERMIA_FC16_OBJECT(thermia_write_stage_text).publish_state("stage 25 / 05DE ACK sent / wait 05FF");
#if defined(THERMIA_FC16_MIGRATION_BODY)
        do { if (private_diagnostics) { ESP_LOGE("thermia_write","\033[31m[WRITE] ===== 05DE_ACK_TX_INTENT frame=0F1005DE002161C9 latch=CLOSED RAW=%s =====\033[0m",raw325); } } while (false);
#else
        ESP_LOGE("thermia_write","\033[31m[WRITE] ===== 05DE_ACK_TX_INTENT frame=0F1005DE002161C9 latch=CLOSED RAW=%s =====\033[0m",raw325);
#endif
        static const uint8_t a05de[8]={0x0F,0x10,0x05,0xDE,0x00,0x21,0x61,0xC9};
        /* S92: DE owned centrally */ delay_microseconds_safe(1000);
        if (!::thermia_clean::read_transaction::dispatch_owned_response([&](){return s92_tx_owner_send(a05de,sizeof(a05de));},[&](){m6_commit_owned_app_page();},[&](){write_stop("ABORTED / native TX owner refused response", "S92 guarded native send refused; no next stage");})) return; /* S92: owner already flushed */
        delay_microseconds_safe(1000); THERMIA_FC16_OBJECT(waveshare_rs485_direction).turn_off();
        ESP_LOGE("thermia_write","\033[31m[WRITE] ===== 05DE_ACK_TX_EXECUTED DE=LOW =====\033[0m");
      } else {
#if defined(THERMIA_FC16_MIGRATION_BODY)
        do { if (private_diagnostics) { ESP_LOGE("thermia_write","\033[31m[WRITE] ===== EXPECTED_05DE_FAILED start=%04X count=%u bc=%u len=%u NO_TX RAW=%s =====\033[0m",
          unsigned(st),unsigned(ct),unsigned(bc),unsigned(bytes.size()),raw325); } else { ESP_LOGW("cm930_beta", "Protocol guard or timeout event (private details withheld); inspect Native Session and Recovery Status"); } } while (false);
#else
        ESP_LOGE("thermia_write","\033[31m[WRITE] ===== EXPECTED_05DE_FAILED start=%04X count=%u bc=%u len=%u NO_TX RAW=%s =====\033[0m",
          unsigned(st),unsigned(ct),unsigned(bc),unsigned(bytes.size()),raw325);
#endif
        write_stop("COMPLETE / INCONCLUSIVE / expected exact 05DE not obtained","05DE ACK withheld");
      }

    } else if (THERMIA_FC16_FIELD(write_stage)==25) {
      if (startup_decision == ::thermia_clean::ordered_startup::Decision::Previous) {
        write_stop("COMPLETE / INCONCLUSIVE / previous page retried after ACK","05FF ACK withheld");
      } else if (startup_decision == ::thermia_clean::ordered_startup::Decision::Expected) {
        ::thermia_clean::ordered_startup::consume_and_advance(22u,THERMIA_FC16_FIELD(write_stage),THERMIA_FC16_FIELD(native_startup_ack_used),THERMIA_FC16_FIELD(native_startup_ack_ms),[](){return millis();});

        THERMIA_FC16_OBJECT(thermia_write_status).publish_state("RUNNING / 05FF ACK sent / wait 0620-count33");
        THERMIA_FC16_OBJECT(thermia_write_stage_text).publish_state("stage 26 / 05FF ACK sent / wait 0620");
#if defined(THERMIA_FC16_MIGRATION_BODY)
        do { if (private_diagnostics) { ESP_LOGE("thermia_write","\033[31m[WRITE] ===== 05FF_ACK_TX_INTENT frame=0F1005FF002131C3 latch=CLOSED RAW=%s =====\033[0m",raw325); } } while (false);
#else
        ESP_LOGE("thermia_write","\033[31m[WRITE] ===== 05FF_ACK_TX_INTENT frame=0F1005FF002131C3 latch=CLOSED RAW=%s =====\033[0m",raw325);
#endif
        static const uint8_t a05ff[8]={0x0F,0x10,0x05,0xFF,0x00,0x21,0x31,0xC3};
        /* S92: DE owned centrally */ delay_microseconds_safe(1000);
        if (!::thermia_clean::read_transaction::dispatch_owned_response([&](){return s92_tx_owner_send(a05ff,sizeof(a05ff));},[&](){m6_commit_owned_app_page();},[&](){write_stop("ABORTED / native TX owner refused response", "S92 guarded native send refused; no next stage");})) return; /* S92: owner already flushed */
        delay_microseconds_safe(1000); THERMIA_FC16_OBJECT(waveshare_rs485_direction).turn_off();
        ESP_LOGE("thermia_write","\033[31m[WRITE] ===== 05FF_ACK_TX_EXECUTED DE=LOW =====\033[0m");
      } else {
#if defined(THERMIA_FC16_MIGRATION_BODY)
        do { if (private_diagnostics) { ESP_LOGE("thermia_write","\033[31m[WRITE] ===== EXPECTED_05FF_FAILED start=%04X count=%u bc=%u len=%u NO_TX RAW=%s =====\033[0m",
          unsigned(st),unsigned(ct),unsigned(bc),unsigned(bytes.size()),raw325); } else { ESP_LOGW("cm930_beta", "Protocol guard or timeout event (private details withheld); inspect Native Session and Recovery Status"); } } while (false);
#else
        ESP_LOGE("thermia_write","\033[31m[WRITE] ===== EXPECTED_05FF_FAILED start=%04X count=%u bc=%u len=%u NO_TX RAW=%s =====\033[0m",
          unsigned(st),unsigned(ct),unsigned(bc),unsigned(bytes.size()),raw325);
#endif
        write_stop("COMPLETE / INCONCLUSIVE / expected exact 05FF not obtained","05FF ACK withheld");
      }

    } else if (THERMIA_FC16_FIELD(write_stage)==26) {
      if (startup_decision == ::thermia_clean::ordered_startup::Decision::Previous) {
        write_stop("COMPLETE / INCONCLUSIVE / previous page retried after ACK","0620 ACK withheld");
      } else if (startup_decision == ::thermia_clean::ordered_startup::Decision::Expected) {
        ::thermia_clean::ordered_startup::consume_and_advance(23u,THERMIA_FC16_FIELD(write_stage),THERMIA_FC16_FIELD(native_startup_ack_used),THERMIA_FC16_FIELD(native_startup_ack_ms),[](){return millis();});

        THERMIA_FC16_OBJECT(thermia_write_status).publish_state("RUNNING / 0620 ACK sent / wait 0641-count33");
        THERMIA_FC16_OBJECT(thermia_write_stage_text).publish_state("stage 27 / 0620 ACK sent / wait 0641");
#if defined(THERMIA_FC16_MIGRATION_BODY)
        do { if (private_diagnostics) { ESP_LOGE("thermia_write","\033[31m[WRITE] ===== 0620_ACK_TX_INTENT frame=0F1006200021007D latch=CLOSED RAW=%s =====\033[0m",raw325); } } while (false);
#else
        ESP_LOGE("thermia_write","\033[31m[WRITE] ===== 0620_ACK_TX_INTENT frame=0F1006200021007D latch=CLOSED RAW=%s =====\033[0m",raw325);
#endif
        static const uint8_t a0620[8]={0x0F,0x10,0x06,0x20,0x00,0x21,0x00,0x7D};
        /* S92: DE owned centrally */ delay_microseconds_safe(1000);
        if (!::thermia_clean::read_transaction::dispatch_owned_response([&](){return s92_tx_owner_send(a0620,sizeof(a0620));},[&](){m6_commit_owned_app_page();},[&](){write_stop("ABORTED / native TX owner refused response", "S92 guarded native send refused; no next stage");})) return; /* S92: owner already flushed */
        delay_microseconds_safe(1000); THERMIA_FC16_OBJECT(waveshare_rs485_direction).turn_off();
        ESP_LOGE("thermia_write","\033[31m[WRITE] ===== 0620_ACK_TX_EXECUTED DE=LOW =====\033[0m");
      } else {
#if defined(THERMIA_FC16_MIGRATION_BODY)
        do { if (private_diagnostics) { ESP_LOGE("thermia_write","\033[31m[WRITE] ===== EXPECTED_0620_FAILED start=%04X count=%u bc=%u len=%u NO_TX RAW=%s =====\033[0m",
          unsigned(st),unsigned(ct),unsigned(bc),unsigned(bytes.size()),raw325); } else { ESP_LOGW("cm930_beta", "Protocol guard or timeout event (private details withheld); inspect Native Session and Recovery Status"); } } while (false);
#else
        ESP_LOGE("thermia_write","\033[31m[WRITE] ===== EXPECTED_0620_FAILED start=%04X count=%u bc=%u len=%u NO_TX RAW=%s =====\033[0m",
          unsigned(st),unsigned(ct),unsigned(bc),unsigned(bytes.size()),raw325);
#endif
        write_stop("COMPLETE / INCONCLUSIVE / expected exact 0620 not obtained","0620 ACK withheld");
      }

    } else if (THERMIA_FC16_FIELD(write_stage)==27) {
      if (startup_decision == ::thermia_clean::ordered_startup::Decision::Previous) {
        write_stop("COMPLETE / INCONCLUSIVE / previous page retried after ACK","0641 ACK withheld");
      } else if (startup_decision == ::thermia_clean::ordered_startup::Decision::Expected) {
        ::thermia_clean::ordered_startup::consume_and_advance(24u,THERMIA_FC16_FIELD(write_stage),THERMIA_FC16_FIELD(native_startup_ack_used),THERMIA_FC16_FIELD(native_startup_ack_ms),[](){return millis();});

        THERMIA_FC16_OBJECT(thermia_write_status).publish_state("RUNNING / 0641 ACK sent / wait 0662-count33");
        THERMIA_FC16_OBJECT(thermia_write_stage_text).publish_state("stage 28 / 0641 ACK sent / wait 0662");
#if defined(THERMIA_FC16_MIGRATION_BODY)
        do { if (private_diagnostics) { ESP_LOGE("thermia_write","\033[31m[WRITE] ===== 0641_ACK_TX_INTENT frame=0F100641002151A3 latch=CLOSED RAW=%s =====\033[0m",raw325); } } while (false);
#else
        ESP_LOGE("thermia_write","\033[31m[WRITE] ===== 0641_ACK_TX_INTENT frame=0F100641002151A3 latch=CLOSED RAW=%s =====\033[0m",raw325);
#endif
        static const uint8_t a0641[8]={0x0F,0x10,0x06,0x41,0x00,0x21,0x51,0xA3};
        /* S92: DE owned centrally */ delay_microseconds_safe(1000);
        if (!::thermia_clean::read_transaction::dispatch_owned_response([&](){return s92_tx_owner_send(a0641,sizeof(a0641));},[&](){m6_commit_owned_app_page();},[&](){write_stop("ABORTED / native TX owner refused response", "S92 guarded native send refused; no next stage");})) return; /* S92: owner already flushed */
        delay_microseconds_safe(1000); THERMIA_FC16_OBJECT(waveshare_rs485_direction).turn_off();
        ESP_LOGE("thermia_write","\033[31m[WRITE] ===== 0641_ACK_TX_EXECUTED DE=LOW =====\033[0m");
      } else {
#if defined(THERMIA_FC16_MIGRATION_BODY)
        do { if (private_diagnostics) { ESP_LOGE("thermia_write","\033[31m[WRITE] ===== EXPECTED_0641_FAILED start=%04X count=%u bc=%u len=%u NO_TX RAW=%s =====\033[0m",
          unsigned(st),unsigned(ct),unsigned(bc),unsigned(bytes.size()),raw325); } else { ESP_LOGW("cm930_beta", "Protocol guard or timeout event (private details withheld); inspect Native Session and Recovery Status"); } } while (false);
#else
        ESP_LOGE("thermia_write","\033[31m[WRITE] ===== EXPECTED_0641_FAILED start=%04X count=%u bc=%u len=%u NO_TX RAW=%s =====\033[0m",
          unsigned(st),unsigned(ct),unsigned(bc),unsigned(bytes.size()),raw325);
#endif
        write_stop("COMPLETE / INCONCLUSIVE / expected exact 0641 not obtained","0641 ACK withheld");
      }

    } else if (THERMIA_FC16_FIELD(write_stage)==28) {
      if (startup_decision == ::thermia_clean::ordered_startup::Decision::Previous) {
        write_stop("COMPLETE / INCONCLUSIVE / previous page retried after ACK","0662 ACK withheld");
      } else if (startup_decision == ::thermia_clean::ordered_startup::Decision::Expected) {
        ::thermia_clean::ordered_startup::consume_and_advance(25u,THERMIA_FC16_FIELD(write_stage),THERMIA_FC16_FIELD(native_startup_ack_used),THERMIA_FC16_FIELD(native_startup_ack_ms),[](){return millis();});

        THERMIA_FC16_OBJECT(thermia_write_status).publish_state("RUNNING / 0662 ACK sent / wait 0683-count33");
        THERMIA_FC16_OBJECT(thermia_write_stage_text).publish_state("stage 29 / 0662 ACK sent / wait 0683");
#if defined(THERMIA_FC16_MIGRATION_BODY)
        do { if (private_diagnostics) { ESP_LOGE("thermia_write","\033[31m[WRITE] ===== 0662_ACK_TX_INTENT frame=0F1006620021A069 latch=CLOSED RAW=%s =====\033[0m",raw325); } } while (false);
#else
        ESP_LOGE("thermia_write","\033[31m[WRITE] ===== 0662_ACK_TX_INTENT frame=0F1006620021A069 latch=CLOSED RAW=%s =====\033[0m",raw325);
#endif
        static const uint8_t a0662[8]={0x0F,0x10,0x06,0x62,0x00,0x21,0xA0,0x69};
        /* S92: DE owned centrally */ delay_microseconds_safe(1000);
        if (!::thermia_clean::read_transaction::dispatch_owned_response([&](){return s92_tx_owner_send(a0662,sizeof(a0662));},[&](){m6_commit_owned_app_page();},[&](){write_stop("ABORTED / native TX owner refused response", "S92 guarded native send refused; no next stage");})) return; /* S92: owner already flushed */
        delay_microseconds_safe(1000); THERMIA_FC16_OBJECT(waveshare_rs485_direction).turn_off();
        ESP_LOGE("thermia_write","\033[31m[WRITE] ===== 0662_ACK_TX_EXECUTED DE=LOW =====\033[0m");
      } else {
#if defined(THERMIA_FC16_MIGRATION_BODY)
        do { if (private_diagnostics) { ESP_LOGE("thermia_write","\033[31m[WRITE] ===== EXPECTED_0662_FAILED start=%04X count=%u bc=%u len=%u NO_TX RAW=%s =====\033[0m",
          unsigned(st),unsigned(ct),unsigned(bc),unsigned(bytes.size()),raw325); } else { ESP_LOGW("cm930_beta", "Protocol guard or timeout event (private details withheld); inspect Native Session and Recovery Status"); } } while (false);
#else
        ESP_LOGE("thermia_write","\033[31m[WRITE] ===== EXPECTED_0662_FAILED start=%04X count=%u bc=%u len=%u NO_TX RAW=%s =====\033[0m",
          unsigned(st),unsigned(ct),unsigned(bc),unsigned(bytes.size()),raw325);
#endif
        write_stop("COMPLETE / INCONCLUSIVE / expected exact 0662 not obtained","0662 ACK withheld");
      }

    } else if (THERMIA_FC16_FIELD(write_stage)==29) {
      if (startup_decision == ::thermia_clean::ordered_startup::Decision::Previous) {
        write_stop("COMPLETE / INCONCLUSIVE / previous page retried after ACK","0683 ACK withheld");
      } else if (startup_decision == ::thermia_clean::ordered_startup::Decision::Expected) {
        ::thermia_clean::ordered_startup::consume_and_advance(26u,THERMIA_FC16_FIELD(write_stage),THERMIA_FC16_FIELD(native_startup_ack_used),THERMIA_FC16_FIELD(native_startup_ack_ms),[](){return millis();});

        THERMIA_FC16_OBJECT(thermia_write_status).publish_state("RUNNING / 0683 ACK sent / wait 06A4-count33");
        THERMIA_FC16_OBJECT(thermia_write_stage_text).publish_state("stage 30 / 0683 ACK sent / wait 06A4");
#if defined(THERMIA_FC16_MIGRATION_BODY)
        do { if (private_diagnostics) { ESP_LOGE("thermia_write","\033[31m[WRITE] ===== 0683_ACK_TX_INTENT frame=0F1006830021F05F latch=CLOSED RAW=%s =====\033[0m",raw325); } } while (false);
#else
        ESP_LOGE("thermia_write","\033[31m[WRITE] ===== 0683_ACK_TX_INTENT frame=0F1006830021F05F latch=CLOSED RAW=%s =====\033[0m",raw325);
#endif
        static const uint8_t a0683[8]={0x0F,0x10,0x06,0x83,0x00,0x21,0xF0,0x5F};
        /* S92: DE owned centrally */ delay_microseconds_safe(1000);
        if (!::thermia_clean::read_transaction::dispatch_owned_response([&](){return s92_tx_owner_send(a0683,sizeof(a0683));},[&](){m6_commit_owned_app_page();},[&](){write_stop("ABORTED / native TX owner refused response", "S92 guarded native send refused; no next stage");})) return; /* S92: owner already flushed */
        delay_microseconds_safe(1000); THERMIA_FC16_OBJECT(waveshare_rs485_direction).turn_off();
        ESP_LOGE("thermia_write","\033[31m[WRITE] ===== 0683_ACK_TX_EXECUTED DE=LOW =====\033[0m");
      } else {
#if defined(THERMIA_FC16_MIGRATION_BODY)
        do { if (private_diagnostics) { ESP_LOGE("thermia_write","\033[31m[WRITE] ===== EXPECTED_0683_FAILED start=%04X count=%u bc=%u len=%u NO_TX RAW=%s =====\033[0m",
          unsigned(st),unsigned(ct),unsigned(bc),unsigned(bytes.size()),raw325); } else { ESP_LOGW("cm930_beta", "Protocol guard or timeout event (private details withheld); inspect Native Session and Recovery Status"); } } while (false);
#else
        ESP_LOGE("thermia_write","\033[31m[WRITE] ===== EXPECTED_0683_FAILED start=%04X count=%u bc=%u len=%u NO_TX RAW=%s =====\033[0m",
          unsigned(st),unsigned(ct),unsigned(bc),unsigned(bytes.size()),raw325);
#endif
        write_stop("COMPLETE / INCONCLUSIVE / expected exact 0683 not obtained","0683 ACK withheld");                        }

    } else if (THERMIA_FC16_FIELD(write_stage)==30) {
      if (startup_decision == ::thermia_clean::ordered_startup::Decision::Previous) {
        write_stop("COMPLETE / INCONCLUSIVE / previous page retried after ACK","06A4 ACK withheld");
      } else if (startup_decision == ::thermia_clean::ordered_startup::Decision::Expected) {
        ::thermia_clean::ordered_startup::consume_and_advance(27u,THERMIA_FC16_FIELD(write_stage),THERMIA_FC16_FIELD(native_startup_ack_used),THERMIA_FC16_FIELD(native_startup_ack_ms),[](){return millis();});

        THERMIA_FC16_OBJECT(thermia_write_status).publish_state("RUNNING / 06A4 ACK sent / wait 06C5-count33");
        THERMIA_FC16_OBJECT(thermia_write_stage_text).publish_state("stage 31 / 06A4 ACK sent / wait 06C5");
#if defined(THERMIA_FC16_MIGRATION_BODY)
        do { if (private_diagnostics) { ESP_LOGE("thermia_write","\033[31m[WRITE] ===== 06A4_ACK_TX_INTENT frame=0F1006A400214054 latch=CLOSED RAW=%s =====\033[0m",raw325); } } while (false);
#else
        ESP_LOGE("thermia_write","\033[31m[WRITE] ===== 06A4_ACK_TX_INTENT frame=0F1006A400214054 latch=CLOSED RAW=%s =====\033[0m",raw325);
#endif
        static const uint8_t a06a4[8]={0x0F,0x10,0x06,0xA4,0x00,0x21,0x40,0x54};
        /* S92: DE owned centrally */ delay_microseconds_safe(1000);
        if (!::thermia_clean::read_transaction::dispatch_owned_response([&](){return s92_tx_owner_send(a06a4,sizeof(a06a4));},[&](){m6_commit_owned_app_page();},[&](){write_stop("ABORTED / native TX owner refused response", "S92 guarded native send refused; no next stage");})) return; /* S92: owner already flushed */
        delay_microseconds_safe(1000); THERMIA_FC16_OBJECT(waveshare_rs485_direction).turn_off();
        ESP_LOGE("thermia_write","\033[31m[WRITE] ===== 06A4_ACK_TX_EXECUTED DE=LOW =====\033[0m");
      } else {
#if defined(THERMIA_FC16_MIGRATION_BODY)
        do { if (private_diagnostics) { ESP_LOGE("thermia_write","\033[31m[WRITE] ===== EXPECTED_06A4_FAILED start=%04X count=%u bc=%u len=%u NO_TX RAW=%s =====\033[0m",
          unsigned(st),unsigned(ct),unsigned(bc),unsigned(bytes.size()),raw325); } else { ESP_LOGW("cm930_beta", "Protocol guard or timeout event (private details withheld); inspect Native Session and Recovery Status"); } } while (false);
#else
        ESP_LOGE("thermia_write","\033[31m[WRITE] ===== EXPECTED_06A4_FAILED start=%04X count=%u bc=%u len=%u NO_TX RAW=%s =====\033[0m",
          unsigned(st),unsigned(ct),unsigned(bc),unsigned(bytes.size()),raw325);
#endif
        write_stop("COMPLETE / INCONCLUSIVE / expected exact 06A4 not obtained","06A4 ACK withheld");
      }

    } else if (THERMIA_FC16_FIELD(write_stage)==31) {
      if (startup_decision == ::thermia_clean::ordered_startup::Decision::Previous) {
        write_stop("COMPLETE / INCONCLUSIVE / previous page retried after ACK","06C5 ACK withheld");
      } else if (startup_decision == ::thermia_clean::ordered_startup::Decision::Expected) {
        ::thermia_clean::ordered_startup::consume_and_advance(28u,THERMIA_FC16_FIELD(write_stage),THERMIA_FC16_FIELD(native_startup_ack_used),THERMIA_FC16_FIELD(native_startup_ack_ms),[](){return millis();});

        THERMIA_FC16_OBJECT(thermia_write_status).publish_state("RUNNING / 06C5 ACK sent / wait 06EA-count7");
        THERMIA_FC16_OBJECT(thermia_write_stage_text).publish_state("stage 32 / 06C5 ACK sent / wait 06EA");
#if defined(THERMIA_FC16_MIGRATION_BODY)
        do { if (private_diagnostics) { ESP_LOGE("thermia_write","\033[31m[WRITE] ===== 06C5_ACK_TX_INTENT frame=0F1006C50021118A latch=CLOSED RAW=%s =====\033[0m",raw325); } } while (false);
#else
        ESP_LOGE("thermia_write","\033[31m[WRITE] ===== 06C5_ACK_TX_INTENT frame=0F1006C50021118A latch=CLOSED RAW=%s =====\033[0m",raw325);
#endif
        static const uint8_t a06c5[8]={0x0F,0x10,0x06,0xC5,0x00,0x21,0x11,0x8A};
        /* S92: DE owned centrally */ delay_microseconds_safe(1000);
        if (!::thermia_clean::read_transaction::dispatch_owned_response([&](){return s92_tx_owner_send(a06c5,sizeof(a06c5));},[&](){m6_commit_owned_app_page();},[&](){write_stop("ABORTED / native TX owner refused response", "S92 guarded native send refused; no next stage");})) return; /* S92: owner already flushed */
        delay_microseconds_safe(1000); THERMIA_FC16_OBJECT(waveshare_rs485_direction).turn_off();
        ESP_LOGE("thermia_write","\033[31m[WRITE] ===== 06C5_ACK_TX_EXECUTED DE=LOW =====\033[0m");
      } else {
#if defined(THERMIA_FC16_MIGRATION_BODY)
        do { if (private_diagnostics) { ESP_LOGE("thermia_write","\033[31m[WRITE] ===== EXPECTED_06C5_FAILED start=%04X count=%u bc=%u len=%u NO_TX RAW=%s =====\033[0m",
          unsigned(st),unsigned(ct),unsigned(bc),unsigned(bytes.size()),raw325); } else { ESP_LOGW("cm930_beta", "Protocol guard or timeout event (private details withheld); inspect Native Session and Recovery Status"); } } while (false);
#else
        ESP_LOGE("thermia_write","\033[31m[WRITE] ===== EXPECTED_06C5_FAILED start=%04X count=%u bc=%u len=%u NO_TX RAW=%s =====\033[0m",
          unsigned(st),unsigned(ct),unsigned(bc),unsigned(bytes.size()),raw325);
#endif
        write_stop("COMPLETE / INCONCLUSIVE / expected exact 06C5 not obtained","06C5 ACK withheld");
      }

    } else if (THERMIA_FC16_FIELD(write_stage)==32) {
      if (startup_decision == ::thermia_clean::ordered_startup::Decision::Previous) {
        write_stop("COMPLETE / INCONCLUSIVE / 06C5 retry after ACK","06EA ACK withheld");
      } else if (startup_decision == ::thermia_clean::ordered_startup::Decision::Expected) {
        ::thermia_clean::ordered_startup::consume_and_advance(29u,THERMIA_FC16_FIELD(write_stage),THERMIA_FC16_FIELD(native_startup_ack_used),THERMIA_FC16_FIELD(native_startup_ack_ms),[](){return millis();});

        THERMIA_FC16_OBJECT(thermia_write_status).publish_state("RUNNING / 06EA ACK sent / wait exact 06F1-count3");
        THERMIA_FC16_OBJECT(thermia_write_stage_text).publish_state("stage 33 / 06EA ACK sent / wait 06F1");
#if defined(THERMIA_FC16_MIGRATION_BODY)
        do { if (private_diagnostics) { ESP_LOGE("thermia_write","\033[31m[WRITE] ===== 06EA_ACK_TX_INTENT frame=0F1006EA0007A199 latch=CLOSED RAW=%s =====\033[0m",raw325); } } while (false);
#else
        ESP_LOGE("thermia_write","\033[31m[WRITE] ===== 06EA_ACK_TX_INTENT frame=0F1006EA0007A199 latch=CLOSED RAW=%s =====\033[0m",raw325);
#endif
        static const uint8_t a06ea[8]={0x0F,0x10,0x06,0xEA,0x00,0x07,0xA1,0x99};
        /* S92: DE owned centrally */ delay_microseconds_safe(1000);
        if (!::thermia_clean::read_transaction::dispatch_owned_response([&](){return s92_tx_owner_send(a06ea,sizeof(a06ea));},[&](){m6_commit_owned_app_page();},[&](){write_stop("ABORTED / native TX owner refused response", "S92 guarded native send refused; no next stage");})) return; /* S92: owner already flushed */
        delay_microseconds_safe(1000); THERMIA_FC16_OBJECT(waveshare_rs485_direction).turn_off();
        ESP_LOGE("thermia_write","\033[31m[WRITE] ===== 06EA_ACK_TX_EXECUTED DE=LOW =====\033[0m");
      } else {
        write_stop("COMPLETE / INCONCLUSIVE / expected exact 06EA not obtained","06EA ACK withheld");
      }

    } else if (THERMIA_FC16_FIELD(write_stage)==33) {
      if (startup_decision == ::thermia_clean::ordered_startup::Decision::Previous) {
        write_stop("COMPLETE / INCONCLUSIVE / 06EA retry after ACK","06F1 ACK withheld");
      } else if (startup_decision == ::thermia_clean::ordered_startup::Decision::Expected) {
        ::thermia_clean::ordered_startup::consume(30u,THERMIA_FC16_FIELD(native_startup_ack_used),THERMIA_FC16_FIELD(native_startup_ack_ms),[](){return millis();});

#if defined(THERMIA_FC16_MIGRATION_BODY)
        do { if (private_diagnostics) { ESP_LOGE("thermia_write","\033[31m[WRITE] ===== 06F1_ACK_TX_INTENT frame=0F1006F10003D05D latch=CLOSED RAW=%s =====\033[0m",raw325); } } while (false);
#else
        ESP_LOGE("thermia_write","\033[31m[WRITE] ===== 06F1_ACK_TX_INTENT frame=0F1006F10003D05D latch=CLOSED RAW=%s =====\033[0m",raw325);
#endif
        static const uint8_t a06f1[8]={0x0F,0x10,0x06,0xF1,0x00,0x03,0xD0,0x5D};
        /* S92: DE owned centrally */ delay_microseconds_safe(1000);
        if (!::thermia_clean::read_transaction::dispatch_owned_response([&](){return s92_tx_owner_send(a06f1,sizeof(a06f1));},[&](){m6_commit_owned_app_page();},[&](){write_stop("ABORTED / native TX owner refused response", "S92 guarded native send refused; no next stage");})) return; /* S92: owner already flushed */
        delay_microseconds_safe(1000); THERMIA_FC16_OBJECT(waveshare_rs485_direction).turn_off();
        ESP_LOGE("thermia_write","\033[31m[WRITE] ===== 06F1_ACK_TX_EXECUTED DE=LOW =====\033[0m");

        if (THERMIA_FC16_FIELD(write_hot_rejoin_in_progress)) {
          THERMIA_FC16_FIELD(write_hot_rejoin_in_progress)=false;
          THERMIA_FC16_FIELD(write_hot_rejoin_export_complete)=true;
          THERMIA_FC16_FIELD(write_hot_rejoin_wait_runtime)=true;
          THERMIA_FC16_FIELD(write_hot_rejoin_complete_ms)=millis();
          THERMIA_FC16_FIELD(write_stage)=40;
          THERMIA_FC16_FIELD(write_runtime_enter_ms)=millis();
          THERMIA_FC16_FIELD(write_runtime_last_service_ms)=0;
          THERMIA_FC16_FIELD(write_runtime_fc16_ack_count)=0; THERMIA_FC16_FIELD(write_runtime_0708_reply_count)=0;
          THERMIA_FC16_FIELD(write_runtime_unknown_fc16_count)=0; THERMIA_FC16_FIELD(write_runtime_unknown_fc03_count)=0;
          THERMIA_FC16_FIELD(write_runtime_self_echo_ack_count)=0; THERMIA_FC16_FIELD(write_runtime_last_ack_ms)=0;
          THERMIA_FC16_FIELD(write_resync_baseline)=THERMIA_FC16_FIELD(thermia_parser_resync_count);
          THERMIA_FC16_FIELD(write_drop_baseline)=THERMIA_FC16_FIELD(thermia_rx_buffer_drop_count);
          THERMIA_FC16_OBJECT(thermia_write_runtime_fc16_ack_sensor).publish_state(0);
          THERMIA_FC16_OBJECT(thermia_write_runtime_0708_reply_sensor).publish_state(0);



          THERMIA_FC16_OBJECT(thermia_write_runtime_active_sensor).publish_state(false);
          THERMIA_FC16_OBJECT(thermia_write_status).publish_state("RUNNING / 31 requested pages exported through 06F1 / requalifying runtime");
          THERMIA_FC16_OBJECT(thermia_write_stage_text).publish_state("stage 40 / post-hot-rejoin runtime qualification");
          THERMIA_FC16_OBJECT(thermia_write_last_event).publish_state("HOT_REJOIN_EXPORT_COMPLETE: 03E8..06F1; wait fresh runtime FC16 + 0708");
          ESP_LOGW("thermia_write","\033[31m[WRITE] ===== HOT_REJOIN_EXPORT_COMPLETE requestedPages=31 final=06F1 noR1=%u ENTER_STAGE40=1 NEXT=fresh_runtime_FC16_plus_0708 DE=LOW =====\033[0m",
            unsigned(!THERMIA_FC16_FIELD(write_tx_used)));
        } else {
          THERMIA_FC16_FIELD(write_stage)=34;
          THERMIA_FC16_OBJECT(thermia_write_status).publish_state("RUNNING / 06F1 ACK sent / wait exact 06F4-count19");
          THERMIA_FC16_OBJECT(thermia_write_stage_text).publish_state("stage 34 / 06F1 ACK sent / wait 06F4");
        }
      } else {
        write_stop("COMPLETE / INCONCLUSIVE / expected exact 06F1 not obtained","06F1 ACK withheld");
      }

    } else if (THERMIA_FC16_FIELD(write_stage)==34) {
      if (startup_decision == ::thermia_clean::ordered_startup::Decision::Previous) {
        write_stop("COMPLETE / INCONCLUSIVE / 06F1 retry after ACK","06F4 ACK withheld");
      } else if (startup_decision == ::thermia_clean::ordered_startup::Decision::Expected) {
        if (THERMIA_FC16_FIELD(write_recovery_in_progress) &&
            (!THERMIA_FC16_FIELD(write_recovery_attempted) || !THERMIA_FC16_FIELD(write_active) ||
             THERMIA_FC16_FIELD(write_stage)!=34 || !THERMIA_FC16_FIELD(write_silence_seen) ||
             THERMIA_FC16_FIELD(write_arm_ms)==0 ||
             THERMIA_FC16_FIELD(main01_m6_session_epoch)!=THERMIA_FC16_FIELD(write_arm_ms))) {
          write_stop("ABORTED / FIX28 recovery owner invalid / RX ONLY",
                     "FIX28: recovery origin/epoch invalid BEFORE final 06F4 ACK; no TX");
          return;
        }
#if defined(THERMIA_FC16_MIGRATION_BODY)
        do { if (private_diagnostics) { ESP_LOGE("thermia_write","\033[31m[WRITE] ===== 06F4_ACK_TX_INTENT frame=0F1006F40013C190 latch=CLOSED RAW=%s =====\033[0m",raw325); } } while (false);
#else
        ESP_LOGE("thermia_write","\033[31m[WRITE] ===== 06F4_ACK_TX_INTENT frame=0F1006F40013C190 latch=CLOSED RAW=%s =====\033[0m",raw325);
#endif
        static const uint8_t a06f4[8]={0x0F,0x10,0x06,0xF4,0x00,0x13,0xC1,0x90};
        /* S92: DE owned centrally */ delay_microseconds_safe(1000);
        if (!::thermia_clean::read_transaction::dispatch_owned_response([&](){return s92_tx_owner_send(a06f4,sizeof(a06f4));},[&](){m6_commit_owned_app_page();},[&](){write_stop("ABORTED / native TX owner refused response", "S92 guarded native send refused; no next stage");})) return; /* S92: owner already flushed */
        delay_microseconds_safe(1000); THERMIA_FC16_OBJECT(waveshare_rs485_direction).turn_off();
        // FIX11: only a UART-owner accepted ACK can advance cold-start into runtime.
        ::thermia_clean::ordered_startup::consume(31u,THERMIA_FC16_FIELD(native_startup_ack_used),THERMIA_FC16_FIELD(native_startup_ack_ms),[](){return millis();});
        THERMIA_FC16_FIELD(write_runtime_enter_ms)=THERMIA_FC16_FIELD(native_startup_ack_ms)[31];
        THERMIA_FC16_FIELD(write_runtime_last_service_ms)=THERMIA_FC16_FIELD(native_startup_ack_ms)[31];
        THERMIA_FC16_FIELD(write_stage)=40;
        // FIX28: the recovery path intentionally revoked the generic
        // s92_rejoin_approved latch at controller loss. Its subsequent
        // cold-return event7 owns the NEW write_arm_ms epoch instead.
        // Validate this separate one-shot recovery provenance BEFORE
        // the final ACK, not after physical transmission. Never
        // grant generic retained/hot-rejoin permission on return.

        THERMIA_FC16_OBJECT(thermia_write_runtime_active_sensor).publish_state(false);
        if (THERMIA_FC16_FIELD(write_recovery_in_progress)) {
          THERMIA_FC16_OBJECT(thermia_write_status).publish_state("RUNNING / Thermia Write initial sync complete / wait fresh runtime FC16 + 0708");
          THERMIA_FC16_OBJECT(thermia_write_stage_text).publish_state("stage 40 / recovery runtime qualification");
          THERMIA_FC16_OBJECT(thermia_write_last_event).publish_state("06F4/count19 ACK complete; pre-reboot page cache remains invalid until new controller data arrives");
          ESP_LOGW("thermia_write","\033[31m[WRITE] ===== INITIAL_SYNC_COMPLETE final=06F4/count19 ENTER_STAGE40=1 cacheValid=%u NEXT=fresh_runtime_qualification =====\033[0m",
            unsigned(THERMIA_FC16_FIELD(write_page_cache_valid)));
        } else {
          THERMIA_FC16_OBJECT(thermia_write_status).publish_state("RUNNING / initial export ACKed; await native FC16 ACK and actually served 0708 / no settings TX");
          THERMIA_FC16_OBJECT(thermia_write_stage_text).publish_state("stage 40 / persistent runtime service");
        }
        ESP_LOGE("thermia_write","\033[31m[WRITE] ===== 06F4_ACK_TX_EXECUTED DE=LOW ENTER_PERSISTENT_RUNTIME_SERVICE =====\033[0m");
      } else {
        write_stop("COMPLETE / INCONCLUSIVE / expected exact 06F4 not obtained","06F4 ACK withheld");
      }

    } else if (THERMIA_FC16_FIELD(write_stage)==40) {
      // W2R7: one read-only descriptor provenance/FC16 comparison engine.
      // No authorization is granted here: S92 native physical TX guards
      // and the sole user-armed Heating Curve scope remain untouched.
      auto w2r7_geometry_matches = [&](uint16_t page, uint8_t count, uint8_t word) -> bool {
        return ::thermia_clean::native_engine::descriptor_geometry_matches(THERMIA_FC16_FIELD(w2r6_descriptor_geometry), THERMIA_FC16_FIELD(exp441_target_id), THERMIA_FC16_FIELD(exp430_page), THERMIA_FC16_FIELD(exp430_count),page,count,word);
      };
      auto w2r7_fc16_matches = [&](const uint16_t *actual, uint8_t count, uint8_t word,uint8_t *other_changes) -> bool {
        return ::thermia_clean::native_engine::descriptor_readback_matches(THERMIA_FC16_FIELD(oemw_page_snapshot), THERMIA_FC16_FIELD(exp430_page), THERMIA_FC16_FIELD(exp430_target),actual,count,word,other_changes,w2r7_geometry_matches);
      };
      // Guarded Thermia Write selected-word republish verification / cache refresh.
      if (st==0x03E8 && ct==14 && bc==28 && bytes.size()==37) {
        uint16_t got[14];
        for (uint8_t i=0;i<14;i++) got[i]=u16(bytes,7+size_t(i)*2);
        // CONFIG_CACHE: every valid controller 03E8/count14 is an authoritative full-page cache image.
        for (uint8_t i=0;i<14;i++) THERMIA_FC16_FIELD(exp442_cache_03e8)[i]=got[i];
        THERMIA_FC16_FIELD(native_rx_page_ms)[0]=now_ms;
        THERMIA_FC16_FIELD(native_rx_page_valid)[0]=true;
        const uint8_t ws=THERMIA_FC16_FIELD(write_write_state);
        const uint8_t wi=THERMIA_FC16_FIELD(write_write_word_index);
        const uint16_t reg=THERMIA_FC16_FIELD(write_write_register);

        // CACHED_WRITE — generic descriptor transaction on proven 03E8 words.
        if (THERMIA_FC16_FIELD(exp430_page)==0x03E8 && THERMIA_FC16_FIELD(exp430_count)==14) {
          const uint8_t d=THERMIA_FC16_FIELD(exp441_target_id), tw=THERMIA_FC16_FIELD(exp430_word);
          const bool match = w2r7_geometry_matches(0x03E8, 14, tw);
          if (match && THERMIA_FC16_FIELD(native_transaction_state)[0]==2) {
            for (uint8_t i=0;i<14;i++) THERMIA_FC16_FIELD(oemw_page_snapshot)[i]=got[i];
            const uint16_t cur=got[tw], target=THERMIA_FC16_FIELD(exp430_target);
            THERMIA_FC16_FIELD(exp430_original)=cur; THERMIA_FC16_FIELD(exp430_cache_ms)=now_ms;
            bool source_ok=true,target_ok=true;
            if (d==1) { source_ok=cur>=22&&cur<=56; target_ok=target>=22&&target<=56; }
            else if (d==4) { source_ok=cur>=10&&cur<=50; target_ok=target>=10&&target<=50 && THERMIA_FC16_FIELD(svc61_heat_cool_pair)(4u,target,THERMIA_FC16_FIELD(write_arm_ms),millis(),THERMIA_FC16_FIELD(native_session_order_floor),THERMIA_FC16_FIELD(svc1_words),THERMIA_FC16_FIELD(native_register_metadata)[0],THERMIA_FC16_FIELD(native_register_metadata)[1]); }
            else if (d==5) { source_ok=cur>=40&&cur<=85; target_ok=target>=40&&target<=85 && THERMIA_FC16_FIELD(svc61_heat_cool_pair)(5u,target,THERMIA_FC16_FIELD(write_arm_ms),millis(),THERMIA_FC16_FIELD(native_session_order_floor),THERMIA_FC16_FIELD(svc1_words),THERMIA_FC16_FIELD(native_register_metadata)[0],THERMIA_FC16_FIELD(native_register_metadata)[1]); }
            else if (d==6||d==7||d==8) {
              const int16_t sc=int16_t(cur), stv=int16_t(target);
              source_ok=sc>=-5&&sc<=5; target_ok=stv>=-5&&stv<=5;
            } else if (d==9) { source_ok=cur<=30; target_ok=target<=30 && THERMIA_FC16_FIELD(svc61_heat_cool_pair)(9u,target,THERMIA_FC16_FIELD(write_arm_ms),millis(),THERMIA_FC16_FIELD(native_session_order_floor),THERMIA_FC16_FIELD(svc1_words),THERMIA_FC16_FIELD(native_register_metadata)[0],THERMIA_FC16_FIELD(native_register_metadata)[1]); }
            else if (d==10||d==12) { source_ok=cur>=10&&cur<=30; target_ok=target>=10&&target<=30; }
            else if (d==11) { source_ok=cur<=4; target_ok=target<=4; }

            // W2R21: a controller-origin FC16 can supersede the staged
            // one-shot before any desired-page TX. Release the ONE OEM
            // ledger for every scoped heating descriptor, not only D1.
            const bool w2r21_active_heating =
              (d==1u || (d>=4u && d<=12u)) &&
              THERMIA_FC16_FIELD(w1_curve_armed) && THERMIA_FC16_FIELD(native_transaction_state)[1]>=1u && THERMIA_FC16_FIELD(native_transaction_state)[1]<=2u &&
              THERMIA_FC16_FIELD(oemw_descriptor)==d && THERMIA_FC16_FIELD(oemw_page)==0x03E8u &&
              THERMIA_FC16_FIELD(oemw_word)==tw && THERMIA_FC16_FIELD(oemw_physical_attempts)==0u &&
              THERMIA_FC16_FIELD(oemw_epoch)==THERMIA_FC16_FIELD(write_arm_ms);
            auto w2r21_clear_pre_tx_lease = [&]() {
              THERMIA_FC16_FIELD(w1_curve_armed)=false; THERMIA_FC16_FIELD(w1_curve_selector_sent)=false;
              THERMIA_FC16_FIELD(w1_curve_session_epoch)=0u;
              THERMIA_FC16_FIELD(w2_curve_desired_pending)=false;
              native_transition(11u /* OEM_CANCEL */);
            };
            if (!source_ok || !target_ok) {
              native_transition(5u /* SEMANTIC_ABORT_THEN_COUNT */);
              if (w2r21_active_heating) {
                w2r21_clear_pre_tx_lease();
                THERMIA_FC16_OBJECT(thermia_write_last_event).publish_state(
                  "W2R21 ABORT / controller range changed / no desired TX");
              }
              ESP_LOGE("thermia_cached_write",
                "\033[31m[CACHED_WRITE] ===== ABORT_RANGE page=03E8 reg=%04X word=%u id=%u original=%u target=%u NO_DESIRED_TX=1 =====\033[0m",
                unsigned(0x03E8+tw),unsigned(tw),unsigned(d),unsigned(cur),unsigned(target));
            } else if (cur==target) {
              native_transition(2u /* SEMANTIC_IDLE_CLEAR_TIMES */);
              if (w2r21_active_heating) {
                w2r21_clear_pre_tx_lease();
                THERMIA_FC16_OBJECT(thermia_write_last_event).publish_state(
                  "W2R21 NOOP / controller already at target / no desired page sent");
                THERMIA_FC16_OBJECT(oemw_descriptor_preview_status).publish_state(
                  "NOOP / controller value reached before desired TX / no physical attempt");
                ESP_LOGW("thermia_oemw","[W2R21] CONTROLLER_ALREADY_TARGET d=%u reg=%04X noWriteTX=1",
                  unsigned(d),unsigned(0x03E8+tw));
              }
              ESP_LOGE("thermia_cached_write",
                "\033[38;5;130m[CACHED_WRITE] ===== NOOP page=03E8 reg=%04X word=%u id=%u value=%u =====\033[0m",
                unsigned(0x03E8+tw),unsigned(tw),unsigned(d),unsigned(cur));
            } else {
              if ((d==1 || (d>=4 && d<=12)) && THERMIA_FC16_FIELD(w1_curve_armed) &&
                  cur!=THERMIA_FC16_FIELD(w1_curve_original_at_arm)) {
                // A controller-originated intervening value invalidates the
                // user's originally staged +/-1 intention before any desired TX.
                THERMIA_FC16_FIELD(w1_curve_armed)=false;
                THERMIA_FC16_FIELD(w1_curve_selector_sent)=false;
                THERMIA_FC16_FIELD(w1_curve_session_epoch)=0u;
                THERMIA_FC16_FIELD(w2_curve_desired_pending)=false;
                native_transition(4u /* SEMANTIC_ABORT_COUNTED */);
                THERMIA_FC16_OBJECT(thermia_write_last_event).publish_state(
                  "W2 ABORT / controller curve changed after ARM / no desired TX");
                ESP_LOGE("main04_e","[W1R1] ARM_BASELINE_CHANGED originalAtArm=%u current=%u noDesiredTX=1",
                  unsigned(THERMIA_FC16_FIELD(w1_curve_original_at_arm)),unsigned(cur));
              } else {
                native_transition(6u /* SEMANTIC_SOURCE_READY */, now_ms);
              }
              ESP_LOGE("thermia_cached_write",
                "\033[38;5;130m[CACHED_WRITE] ===== CURRENT_CACHED page=03E8 count=14 reg=%04X word=%u id=%u original=%u target=%u =====\033[0m",
                unsigned(0x03E8+tw),unsigned(tw),unsigned(d),unsigned(cur),unsigned(target));
            }
          } else if (match && THERMIA_FC16_FIELD(native_transaction_state)[0]==5) {
            uint8_t extra=0;
            const bool exact_fc16 = w2r7_fc16_matches(got, 14, tw, &extra);
            const uint16_t observed=got[tw];
            const bool w2_this_trial = d==1 && THERMIA_FC16_FIELD(oemw_alert_pending) &&
              THERMIA_FC16_FIELD(native_transaction_state)[1]==3u && THERMIA_FC16_FIELD(oemw_descriptor)==1u &&
              THERMIA_FC16_FIELD(oemw_original)==THERMIA_FC16_FIELD(w1_curve_original_at_arm) &&
              THERMIA_FC16_FIELD(oemw_page)==st && THERMIA_FC16_FIELD(oemw_count)==ct && THERMIA_FC16_FIELD(oemw_word)==tw &&
              THERMIA_FC16_FIELD(oemw_desired)==THERMIA_FC16_FIELD(exp430_target) &&
              THERMIA_FC16_FIELD(oemw_epoch)==THERMIA_FC16_FIELD(write_arm_ms) && THERMIA_FC16_FIELD(oemw_physical_attempts)==1u &&
              THERMIA_FC16_FIELD(w1_curve_page_sent_count)==1u &&
              THERMIA_FC16_FIELD(w2_curve_page_tx_ms)!=0u &&
              now_ms>=THERMIA_FC16_FIELD(w2_curve_page_tx_ms) &&
              THERMIA_FC16_FIELD(w1_curve_session_epoch)==THERMIA_FC16_FIELD(write_arm_ms);
            if (w2_this_trial) {
              // Experimental Heating acceptance requires exact selected register
              // plus unchanged other 13 words. Other controller changes
              // leave the result inconclusive, never trigger a retry.
              THERMIA_FC16_FIELD(w2_curve_controller_readbacks)++;
              if (THERMIA_FC16_FIELD(oemw_confirm_receipts)<255u) THERMIA_FC16_FIELD(oemw_confirm_receipts)++;
              THERMIA_FC16_FIELD(oemw_read_pending)=false; // OEM resets read request on genuine FC16 receipt.
              if (observed==THERMIA_FC16_FIELD(oemw_desired) && extra==0u) {
                native_transition(1u /* SEMANTIC_CONFIRMED */);
                THERMIA_FC16_FIELD(w2_curve_desired_pending)=false;
                (void)0;
                native_transition(13u /* OEM_ACCEPT_RESULT_ONLY */); // OEM alert cleared on actual match.
                THERMIA_FC16_FIELD(oemw_alert_pending)=false;
                ESP_LOGW("thermia_oemw", "[OEMW] CONTROLLER_ACCEPTED reg=%04X actual=%u attempts=%u readbacks=%u alertCleared=1",
                  unsigned(THERMIA_FC16_FIELD(oemw_page)+THERMIA_FC16_FIELD(oemw_word)),unsigned(observed),
                  unsigned(THERMIA_FC16_FIELD(oemw_physical_attempts)),unsigned(THERMIA_FC16_FIELD(oemw_confirm_receipts)));
                // UI-only: controller-originated semantic readback beats
                // the prior 4/4 snapshot until the next 4/4 arrives.
                THERMIA_FC16_FIELD(w2_curve_verified_value)=observed;
                THERMIA_FC16_FIELD(w2_curve_verified_ms)=now_ms;
                THERMIA_FC16_FIELD(w2_curve_verified_epoch)=THERMIA_FC16_FIELD(write_arm_ms);
                THERMIA_FC16_FIELD(w1_curve_session_epoch)=0u;
                THERMIA_FC16_OBJECT(thermia_write_last_event).publish_state(
                  "W2 COMPLETE / POSITIVE / controller confirmed target register");
                ESP_LOGW("main04_e","[W2] CONTROLLER_REGISTER_CONFIRMED original=%u target=%u otherWordsChanged=%u FC16readbacks=%u physicalAttempts=1",
                  unsigned(THERMIA_FC16_FIELD(exp430_original)),unsigned(observed),unsigned(extra),
                  unsigned(THERMIA_FC16_FIELD(w2_curve_controller_readbacks)));
              } else {
                // A still-original/mismatching controller value is not an ACK.
                // The OEM would re-offer the desired value up to three tries.
                // No second unvalidated physical TX is authorized here.
                (void)0;
                // Original Connect can reoffer up to 3 tries. That is OEM
                // behaviour, NOT automatic XTR physical retry authorization.
                // Preserve pending alert through the current bounded window.
                ESP_LOGW("thermia_oemw",
                  "[OEMW] CONTROLLER_UNCONFIRMED reg=%04X observed=%u target=%u otherChanged=%u readbacks=%u physicalRetry=HOLD",
                  unsigned(THERMIA_FC16_FIELD(oemw_page)+THERMIA_FC16_FIELD(oemw_word)),unsigned(observed),
                  unsigned(THERMIA_FC16_FIELD(oemw_desired)),unsigned(extra),unsigned(THERMIA_FC16_FIELD(oemw_confirm_receipts)));
                if (THERMIA_FC16_FIELD(w2_curve_controller_readbacks)==1u)
                  THERMIA_FC16_OBJECT(thermia_write_last_event).publish_state(
                    "W2 PENDING / controller not at target / OEM retry eligible, physical retry held");
                ESP_LOGW("main04_e","[W2] CONTROLLER_VALUE_NOT_ACCEPTED requested=%u observed=%u otherWordsChanged=%u OEMRetryEligible=1 physicalRetryHeld=1",
                  unsigned(THERMIA_FC16_FIELD(exp430_target)),unsigned(observed),unsigned(extra));
                if (observed==THERMIA_FC16_FIELD(oemw_original) && extra==0u &&
                    THERMIA_FC16_FIELD(oemw_confirm_receipts)>=2u &&
                    uint32_t(now_ms-THERMIA_FC16_FIELD(oemw_delivery_ms))>=5000UL &&
                    THERMIA_FC16_FIELD(w2r25_heating_session_active) &&
                    THERMIA_FC16_FIELD(w2r25_heating_session_epoch)==THERMIA_FC16_FIELD(write_arm_ms)) {
                  native_transition(11u /* OEM_CANCEL */);
                  native_transition(2u /* SEMANTIC_IDLE_CLEAR_TIMES */);
                  THERMIA_FC16_FIELD(w1_curve_armed)=false; THERMIA_FC16_FIELD(w1_curve_selector_sent)=false;
                  THERMIA_FC16_FIELD(w1_curve_session_epoch)=0u;
                  THERMIA_FC16_FIELD(w2_curve_desired_pending)=false;
                  THERMIA_FC16_OBJECT(thermia_write_last_event).publish_state(
                    "W2R25 / D1 controller twice original after TX / NEW user edit required");
                  ESP_LOGW("thermia_oemw","[W2R25] CONTROLLER_NEGATIVE_RELEASE d=1 original=%u target=%u receipts=%u userRetryOnly=1 NO_TX",
                    unsigned(observed),unsigned(THERMIA_FC16_FIELD(oemw_desired)),unsigned(THERMIA_FC16_FIELD(oemw_confirm_receipts)));
                }
              }
            } else if (d==4u && exact_fc16 &&
                       THERMIA_FC16_FIELD(native_transaction_state)[1]==3u && THERMIA_FC16_FIELD(oemw_physical_attempts)==1u) {
              // W2R19: NEVER count a mere controller FC16 receipt as
              // D4 success: the OEM ledger compares word1 against 21.
              ESP_LOGW("thermia_oemw","[W2R19] D4_RECEIPT_NOT_SEMANTIC_SUCCESS actual=%u target=%u NO_RETRY",
                unsigned(observed),unsigned(THERMIA_FC16_FIELD(oemw_desired)));
            } else if (d>=5u && d<=12u &&
                       THERMIA_FC16_FIELD(native_transaction_state)[1]==3u && THERMIA_FC16_FIELD(oemw_physical_attempts)==1u) {
              // W2R25: D5-D12 are owned exclusively by the single OEMW
              // controller-origin semantic verifier. A mere FC16 offer,
              // even if geometrically correct, NEVER clears NATIVE_WRITE here.
              ESP_LOGW("thermia_oemw","[W2R25] HEATING_RECEIPT_LEDGER_OWNS d=%u actual=%u target=%u state=%u",
                unsigned(d),unsigned(observed),unsigned(THERMIA_FC16_FIELD(oemw_desired)),unsigned(THERMIA_FC16_FIELD(native_transaction_state)[0]));
            } else if (d!=1 && d!=4 && exact_fc16) {
              // Non-heating legacy descriptors remain physically TX-held.
              const uint16_t old=THERMIA_FC16_FIELD(exp430_original), target=THERMIA_FC16_FIELD(exp430_target);
              native_transition(1u /* SEMANTIC_CONFIRMED */);
              ESP_LOGE("thermia_cached_write","[CACHED_WRITE] WRITE_CONFIRMED page=03E8 reg=%04X original=%u target=%u",
                unsigned(0x03E8+tw),unsigned(old),unsigned(target));
            } else {
              native_transition(4u /* SEMANTIC_ABORT_COUNTED */);
              ESP_LOGE("thermia_cached_write","[CACHED_WRITE] CONFIRM_MISMATCH page=03E8 reg=%04X expected=%u observed=%u",
                unsigned(0x03E8+tw),unsigned(THERMIA_FC16_FIELD(exp430_target)),unsigned(observed));
            }
          }
        }
        auto cache_page = [&]() {
          THERMIA_FC16_FIELD(native_heating_cache_words)[0]=got[0]; THERMIA_FC16_FIELD(native_heating_cache_words)[1]=got[1]; THERMIA_FC16_FIELD(native_heating_cache_words)[2]=got[2]; THERMIA_FC16_FIELD(native_heating_cache_words)[3]=got[3];
          THERMIA_FC16_FIELD(native_heating_cache_words)[4]=got[4]; THERMIA_FC16_FIELD(native_heating_cache_words)[5]=got[5]; THERMIA_FC16_FIELD(native_heating_cache_words)[6]=got[6]; THERMIA_FC16_FIELD(native_heating_cache_words)[7]=got[7];
          THERMIA_FC16_FIELD(native_heating_cache_words)[8]=got[8]; THERMIA_FC16_FIELD(native_heating_cache_words)[9]=got[9]; THERMIA_FC16_FIELD(native_heating_cache_words)[10]=got[10]; THERMIA_FC16_FIELD(native_heating_cache_words)[11]=got[11];
          THERMIA_FC16_FIELD(native_heating_cache_words)[12]=got[12]; THERMIA_FC16_FIELD(native_heating_cache_words)[13]=got[13];
          THERMIA_FC16_FIELD(write_page_cache_valid)=true; THERMIA_FC16_FIELD(write_page_cache_ms)=now_ms;
          // Controller FC16 remains authoritative for the SOURCE CACHE.
          // The Configuration UI, however, represents EFFECTIVE USER INTENT:
          // active transaction target > pending dirty target > controller value.
          // publish_state() changes HA presentation only and never calls set_action.
          const uint8_t active_ws=THERMIA_FC16_FIELD(write_write_state);
          const uint8_t active_wi=THERMIA_FC16_FIELD(write_write_word_index);
          const bool active_semantic =
            active_ws==1 || active_ws==2 || active_ws==3 ||
            active_ws==5 || active_ws==6;

          auto effective_u16 = [&](uint8_t word, uint16_t controller, uint16_t dirty)->uint16_t {
            if (active_semantic && active_wi==word) return THERMIA_FC16_FIELD(write_requested_target);
            if (THERMIA_FC16_FIELD(write_dirty_mask) & uint16_t(1u<<word)) return dirty;
            return controller;
          };

          // W2R12: present pending controller write from the one OEM
          // register ledger, never from NATIVE_WRITE's compatibility shadow.
          // This is publication only, not a physical TX permission.
          // UI-FIX1 (prior): a pending OEMW desired value is not yet accepted.
          // Retain the last displayed HA field until real semantic FC16.
          auto heating_ui_word = [&](uint8_t word, uint16_t controller, uint16_t dirty)->uint16_t {
            return effective_u16(word,controller,dirty);
          };
          const uint16_t ui_w00=heating_ui_word(0,got[0],THERMIA_FC16_FIELD(native_heating_dirty_words)[0]);
          const uint16_t ui_w01=heating_ui_word(1,got[1],THERMIA_FC16_FIELD(native_heating_dirty_words)[1]);
          const uint16_t ui_w02=heating_ui_word(2,got[2],THERMIA_FC16_FIELD(native_heating_dirty_words)[2]);
          const uint16_t ui_w03=heating_ui_word(3,got[3],THERMIA_FC16_FIELD(native_heating_dirty_words)[3]);
          const uint16_t ui_w04=heating_ui_word(4,got[4],THERMIA_FC16_FIELD(native_heating_dirty_words)[4]);
          const uint16_t ui_w05=heating_ui_word(5,got[5],THERMIA_FC16_FIELD(native_heating_dirty_words)[5]);
          const uint16_t ui_w06=heating_ui_word(6,got[6],THERMIA_FC16_FIELD(native_heating_dirty_words)[6]);
          const uint16_t ui_w07=heating_ui_word(7,got[7],THERMIA_FC16_FIELD(native_heating_dirty_words)[7]);
          const uint16_t ui_w08=heating_ui_word(8,got[8],THERMIA_FC16_FIELD(native_heating_dirty_words)[8]);
          const uint16_t ui_w12=heating_ui_word(12,got[12],THERMIA_FC16_FIELD(native_heating_dirty_words)[12]);

          ([&](){ if (!ha_oemw_value_pending(0x03E8u,0u)) THERMIA_FC16_OBJECT(thermia_write_heating_curve_target_control).publish_state(float(ui_w00)); }());
          ([&](){ if (!ha_oemw_value_pending(0x03E8u,1u)) THERMIA_FC16_OBJECT(thermia_write_heating_min_target_control).publish_state(float(ui_w01)); }());
          ([&](){ if (!ha_oemw_value_pending(0x03E8u,2u)) THERMIA_FC16_OBJECT(thermia_write_heating_max_target_control).publish_state(float(ui_w02)); }());
          ([&](){ if (!ha_oemw_value_pending(0x03E8u,3u)) THERMIA_FC16_OBJECT(thermia_write_curve_plus5_target_control).publish_state(float(int16_t(ui_w03))); }());
          ([&](){ if (!ha_oemw_value_pending(0x03E8u,4u)) THERMIA_FC16_OBJECT(thermia_write_curve_zero_target_control).publish_state(float(int16_t(ui_w04))); }());
          ([&](){ if (!ha_oemw_value_pending(0x03E8u,5u)) THERMIA_FC16_OBJECT(thermia_write_curve_minus5_target_control).publish_state(float(int16_t(ui_w05))); }());
          ([&](){ if (!ha_oemw_value_pending(0x03E8u,6u)) THERMIA_FC16_OBJECT(thermia_write_heating_stop_target_control).publish_state(float(ui_w06)); }());
          ([&](){ if (!ha_oemw_value_pending(0x03E8u,7u)) THERMIA_FC16_OBJECT(thermia_write_reduced_temperature_target_control).publish_state(float(ui_w07)); }());
          ([&](){ if (!ha_oemw_value_pending(0x03E8u,8u)) THERMIA_FC16_OBJECT(thermia_write_room_factor_target_control).publish_state(float(ui_w08)); }());
          ([&](){ if (!ha_oemw_value_pending(0x03E8u,12u)) THERMIA_FC16_OBJECT(thermia_write_room_setpoint_target_control).publish_state(float(ui_w12)); }());
          THERMIA_FC16_FIELD(write_config_synced)=true;
          THERMIA_FC16_FIELD(main01_native_sync_needed)=false; // authoritative controller page
        THERMIA_FC16_OBJECT(main01_m6_transition).execute(5);

          ESP_LOGE("thermia_write",
            "\033[38;5;130m[WRITE] UI_EFFECTIVE_INTENT activeState=%u activeWord=%u dirtyMask=%04X "
            "controllerCorr=[%d,%d,%d] uiCorr=[%d,%d,%d] NO_TX\033[0m",
            unsigned(active_ws),unsigned(active_wi),unsigned(THERMIA_FC16_FIELD(write_dirty_mask)),
            int(int16_t(got[3])),int(int16_t(got[4])),int(int16_t(got[5])),
            int(int16_t(ui_w03)),int(int16_t(ui_w04)),int(int16_t(ui_w05)));
          ESP_LOGE("thermia_write","\033[38;5;130m[WRITE] ===== CONFIG_SYNCED source=controller_FC16_03E8 curve=%u min=%u max=%u corrP5=%d corr0=%d corrM5=%d stop=%u reduced=%u roomFactor=%u room=%u writeState=%u =====\033[0m",
            unsigned(got[0]),unsigned(got[1]),unsigned(got[2]),
            int(int16_t(got[3])),int(int16_t(got[4])),int(int16_t(got[5])),
            unsigned(got[6]),unsigned(got[7]),unsigned(got[8]),unsigned(got[12]),unsigned(THERMIA_FC16_FIELD(write_write_state)));
        };
        auto selected_valid = [&](uint16_t current, uint16_t target)->bool {
          if (wi==0) return current>=22 && current<=56 && target>=22 && target<=56;
          if (wi==12) return current>=10 && current<=30 && target>=10 && target<=30;
          if (wi==1) return current>=10 && current<=50 && target>=10 && target<=50 && THERMIA_FC16_FIELD(svc61_heat_cool_pair)(4u,target,THERMIA_FC16_FIELD(write_arm_ms),millis(),THERMIA_FC16_FIELD(native_session_order_floor),THERMIA_FC16_FIELD(svc1_words),THERMIA_FC16_FIELD(native_register_metadata)[0],THERMIA_FC16_FIELD(native_register_metadata)[1]);
          if (wi==2) return current>=40 && current<=85 && target>=40 && target<=85 && THERMIA_FC16_FIELD(svc61_heat_cool_pair)(5u,target,THERMIA_FC16_FIELD(write_arm_ms),millis(),THERMIA_FC16_FIELD(native_session_order_floor),THERMIA_FC16_FIELD(svc1_words),THERMIA_FC16_FIELD(native_register_metadata)[0],THERMIA_FC16_FIELD(native_register_metadata)[1]);
          if (wi==3 || wi==4 || wi==5) {
            const int16_t cs=int16_t(current);
            const int16_t ts=int16_t(target);
            return cs>=-5 && cs<=5 && ts>=-5 && ts<=5;
          }
          if (wi==6) return current<=30 && target<=30 && THERMIA_FC16_FIELD(svc61_heat_cool_pair)(9u,target,THERMIA_FC16_FIELD(write_arm_ms),millis(),THERMIA_FC16_FIELD(native_session_order_floor),THERMIA_FC16_FIELD(svc1_words),THERMIA_FC16_FIELD(native_register_metadata)[0],THERMIA_FC16_FIELD(native_register_metadata)[1]);
          if (wi==7) return current>=10 && current<=30 && target>=10 && target<=30;
          if (wi==8) return current<=4 && target<=4;
          return false;
        };

        if (ws==1 || ws==5 || ws==6) {
          cache_page();
          if (wi>=14 || !(wi==0 || wi==1 || wi==2 || wi==3 || wi==4 || wi==5 || wi==6 || wi==7 || wi==8 || wi==12)) {
            write_stop("COMPLETE / INCONCLUSIVE / invalid selected 03E8-page word", "selected write index invalid; no semantic TX");
            return;
          }
          THERMIA_FC16_FIELD(write_original_value)=got[wi];
          const uint16_t derived_target=THERMIA_FC16_FIELD(write_requested_target);
          THERMIA_FC16_FIELD(write_target_value)=derived_target;
          if (!selected_valid(got[wi],THERMIA_FC16_FIELD(write_target_value))) {
            write_stop("COMPLETE / INCONCLUSIVE / selected value guard failed", "source/target bounds guard failed; no semantic TX");
            return;
          }
          if (ws==6) {
            THERMIA_FC16_FIELD(write_refresh_confirmed_count)++;

            const uint32_t refresh_latency=THERMIA_FC16_FIELD(write_refresh_request_ms)?now_ms-THERMIA_FC16_FIELD(write_refresh_request_ms):0;
            THERMIA_FC16_FIELD(write_refresh_request_ms)=0;
            ESP_LOGE("thermia_write","\033[31m[WRITE] ===== REFRESH_CONFIRMED refreshNo=%u reg=%04X word=%u current=%u target=%u latency=%ums source=controller_FC16_03E8_14 NO_DESIRED_PULL=1 CACHE_FRESH=1 =====\033[0m",
              unsigned(THERMIA_FC16_FIELD(write_refresh_confirmed_count)),unsigned(reg),unsigned(wi),unsigned(got[wi]),unsigned(THERMIA_FC16_FIELD(write_target_value)),unsigned(refresh_latency));
          } else if (ws==5) {
            THERMIA_FC16_FIELD(write_refresh_request_ms)=0;
            ESP_LOGE("thermia_write","\033[38;5;130m[WRITE] ===== CACHE_RESOLVED_PASSIVELY reg=%04X word=%u current=%u target=%u NO_REFRESH_TX =====\033[0m",
              unsigned(reg),unsigned(wi),unsigned(got[wi]),unsigned(THERMIA_FC16_FIELD(write_target_value)));
          } else {
            ESP_LOGE("thermia_write","\033[38;5;130m[WRITE] WRITE_ARM_CACHE_REFRESH reg=%04X word=%u current=%u target=%u source=fresh_controller_FC16 beforeSelector=1\033[0m",
              unsigned(reg),unsigned(wi),unsigned(got[wi]),unsigned(THERMIA_FC16_FIELD(write_target_value)));
          }
          THERMIA_FC16_FIELD(write_delayed_refresh_pending)=false;
          if (THERMIA_FC16_FIELD(write_target_value)==got[wi]) {
            THERMIA_FC16_FIELD(write_write_state)=0;
                THERMIA_FC16_FIELD(write_queue_not_before_ms)=now_ms; // W2R69Q: previous transaction ended; let idle guards decide next dispatch
            THERMIA_FC16_OBJECT(thermia_write_write_confirmed_sensor).publish_state(true);
            THERMIA_FC16_OBJECT(thermia_write_status).publish_state("READY / selected value already current / no semantic TX required");
            THERMIA_FC16_OBJECT(thermia_write_last_event).publish_state("WRITE NOT NEEDED: fresh controller page already equals slider target; READY");
          } else {
            THERMIA_FC16_FIELD(write_write_state)=1;
            THERMIA_FC16_FIELD(write_write_arm_ms)=now_ms;
            THERMIA_FC16_OBJECT(thermia_write_status).publish_state("RUNNING / fresh 03E8 cached / selected one-word write queued");
            THERMIA_FC16_OBJECT(thermia_write_last_event).publish_state("fresh page confirmed; wait next 0708 for semantic selector");
          }
        } else if (ws==3) {
          const uint16_t target=THERMIA_FC16_FIELD(write_target_value);
          const uint16_t cached[14]={
            THERMIA_FC16_FIELD(native_heating_cache_words)[0],THERMIA_FC16_FIELD(native_heating_cache_words)[1],THERMIA_FC16_FIELD(native_heating_cache_words)[2],THERMIA_FC16_FIELD(native_heating_cache_words)[3],
            THERMIA_FC16_FIELD(native_heating_cache_words)[4],THERMIA_FC16_FIELD(native_heating_cache_words)[5],THERMIA_FC16_FIELD(native_heating_cache_words)[6],THERMIA_FC16_FIELD(native_heating_cache_words)[7],
            THERMIA_FC16_FIELD(native_heating_cache_words)[8],THERMIA_FC16_FIELD(native_heating_cache_words)[9],THERMIA_FC16_FIELD(native_heating_cache_words)[10],THERMIA_FC16_FIELD(native_heating_cache_words)[11],
            THERMIA_FC16_FIELD(native_heating_cache_words)[12],THERMIA_FC16_FIELD(native_heating_cache_words)[13]
          };
          uint8_t extra=0; bool expected_match=true;
          for (uint8_t i=0;i<14;i++) {
            const uint16_t exp=(i==wi)?target:cached[i];
            if (got[i]!=exp) { expected_match=false; if (i!=wi) extra++; }
          }
            if (expected_match && extra==0) {
            cache_page();
            THERMIA_FC16_FIELD(write_confirmed_write_count)++;
            THERMIA_FC16_FIELD(write_delayed_refresh_pending)=false;
            THERMIA_FC16_FIELD(write_write_state)=0;
                THERMIA_FC16_FIELD(write_queue_not_before_ms)=now_ms; // W2R69Q: previous transaction ended; let idle guards decide next dispatch
            THERMIA_FC16_OBJECT(thermia_write_write_confirmed_sensor).publish_state(true);

            if (wi==0) ([&](){ if (!ha_oemw_value_pending(0x03E8u,0u)) THERMIA_FC16_OBJECT(thermia_write_heating_curve_target_control).publish_state(got[wi]); }());
            else if (wi==1) ([&](){ if (!ha_oemw_value_pending(0x03E8u,1u)) THERMIA_FC16_OBJECT(thermia_write_heating_min_target_control).publish_state(got[wi]); }());
            else if (wi==2) ([&](){ if (!ha_oemw_value_pending(0x03E8u,2u)) THERMIA_FC16_OBJECT(thermia_write_heating_max_target_control).publish_state(got[wi]); }());
            else if (wi==3) ([&](){ if (!ha_oemw_value_pending(0x03E8u,3u)) THERMIA_FC16_OBJECT(thermia_write_curve_plus5_target_control).publish_state(float(int16_t(got[wi]))); }());
            else if (wi==4) ([&](){ if (!ha_oemw_value_pending(0x03E8u,4u)) THERMIA_FC16_OBJECT(thermia_write_curve_zero_target_control).publish_state(float(int16_t(got[wi]))); }());
            else if (wi==5) ([&](){ if (!ha_oemw_value_pending(0x03E8u,5u)) THERMIA_FC16_OBJECT(thermia_write_curve_minus5_target_control).publish_state(float(int16_t(got[wi]))); }());
            else if (wi==6) ([&](){ if (!ha_oemw_value_pending(0x03E8u,6u)) THERMIA_FC16_OBJECT(thermia_write_heating_stop_target_control).publish_state(got[wi]); }());
            else if (wi==7) ([&](){ if (!ha_oemw_value_pending(0x03E8u,7u)) THERMIA_FC16_OBJECT(thermia_write_reduced_temperature_target_control).publish_state(got[wi]); }());
            else if (wi==8) ([&](){ if (!ha_oemw_value_pending(0x03E8u,8u)) THERMIA_FC16_OBJECT(thermia_write_room_factor_target_control).publish_state(got[wi]); }());
            else if (wi==12) ([&](){ if (!ha_oemw_value_pending(0x03E8u,12u)) THERMIA_FC16_OBJECT(thermia_write_room_setpoint_target_control).publish_state(got[wi]); }());
            THERMIA_FC16_OBJECT(thermia_write_status).publish_state("READY / last selected one-word write confirmed / reusable");
            THERMIA_FC16_OBJECT(thermia_write_last_event).publish_state("WRITE_CONFIRMED exact 03E8 republish; transaction closed; READY");
            ESP_LOGE("thermia_write","\033[31m[WRITE] ===== WRITE_CONFIRMED writeNo=%u reg=%04X word=%u original=%u target=%u observed=%u extraDeltaWords=0 semanticResponsesThisTx=%u TRANSACTION_CLOSED_READY=1 =====\033[0m",
              unsigned(THERMIA_FC16_FIELD(write_confirmed_write_count)),unsigned(reg),unsigned(wi),unsigned(THERMIA_FC16_FIELD(write_original_value)),unsigned(target),unsigned(got[wi]),unsigned(THERMIA_FC16_FIELD(write_semantic_response_count)));
          } else {
            THERMIA_FC16_FIELD(write_pending_valid)=false; THERMIA_FC16_FIELD(write_queue_not_before_ms)=0; THERMIA_FC16_FIELD(write_dirty_mask)=0; THERMIA_FC16_FIELD(write_dirty_queue_ms)=0;
#if defined(THERMIA_FC16_MIGRATION_BODY)
            do { if (private_diagnostics) { ESP_LOGE("thermia_write","\033[31m[WRITE] ===== REPUBLISH_MISMATCH reg=%04X word=%u expected=%u observed=%u original=%u extraDeltaWords=%u NO_MORE_SEMANTIC_TX RAW=%s =====\033[0m",
              unsigned(reg),unsigned(wi),unsigned(target),unsigned(got[wi]),unsigned(THERMIA_FC16_FIELD(write_original_value)),unsigned(extra),raw325); } } while (false);
#else
            ESP_LOGE("thermia_write","\033[31m[WRITE] ===== REPUBLISH_MISMATCH reg=%04X word=%u expected=%u observed=%u original=%u extraDeltaWords=%u NO_MORE_SEMANTIC_TX RAW=%s =====\033[0m",
              unsigned(reg),unsigned(wi),unsigned(target),unsigned(got[wi]),unsigned(THERMIA_FC16_FIELD(write_original_value)),unsigned(extra),raw325);
#endif
            if (extra==0 && got[wi]==THERMIA_FC16_FIELD(write_original_value)) {
              write_stop("COMPLETE / NEGATIVE / selected desired value not applied", "controller republished original selected value unchanged");
            } else {
              write_stop("COMPLETE / INCONCLUSIVE / 03E8 republish mismatch or extra delta", "semantic republish did not exactly match desired page");
            }
            return;
          }
        } else if (ws==0 || ws==4 || ws==7 || ws==8) {
          cache_page();
          if (ws==8 && THERMIA_FC16_FIELD(main01_m6_refresh_active)) {
            // FIX15: heating is just one of four CURRENT receipts.
            // Final success is ONLY credited after all four FC16
            // replies have been transmitted via the owner.
            THERMIA_FC16_FIELD(main01_refresh_last_result)="PARTIAL / WAIT FOUR CURRENT PAGES";
          } else if (ws==8) {
            // Legacy single 03E8 confirmation path is untouched
            // outside an explicitly user-armed four-page cycle.
            THERMIA_FC16_FIELD(write_refresh_confirmed_count)++;

            THERMIA_FC16_FIELD(write_refresh_request_ms)=0;
            THERMIA_FC16_FIELD(write_write_state)=0;
            THERMIA_FC16_FIELD(write_queue_not_before_ms)=now_ms; // W2R69Q: previous transaction ended; let idle guards decide next dispatch
            THERMIA_FC16_FIELD(main01_refresh_last_result)="CONFIRMED / CONTROLLER FC16 03E8";
            THERMIA_FC16_OBJECT(thermia_write_status).publish_state("RUNTIME / Configuration synchronized from controller / parameter writes ON HOLD");
            THERMIA_FC16_OBJECT(thermia_write_last_event).publish_state("MAIN01-M3_REFRESH_CONFIRMED: controller 03E8 page received; parameter writes ON HOLD");
            ESP_LOGW("thermia_write","\033[31m[WRITE] ===== CONFIG_AUTOSYNC_CONFIRMED refreshOK=%u curve=%u min=%u max=%u corrP5=%d corr0=%d corrM5=%d stop=%u reduced=%u roomFactor=%u room=%u writeState=0 READY=1 =====\033[0m",
              unsigned(THERMIA_FC16_FIELD(write_refresh_confirmed_count)),
              unsigned(got[0]),unsigned(got[1]),unsigned(got[2]),
              int(int16_t(got[3])),int(int16_t(got[4])),int(int16_t(got[5])),
              unsigned(got[6]),unsigned(got[7]),unsigned(got[8]),unsigned(got[12]));
          } else if (ws==0) {
            THERMIA_FC16_OBJECT(thermia_write_status).publish_state("READY / Configuration synchronized from controller");
            THERMIA_FC16_OBJECT(thermia_write_last_event).publish_state("CONFIG_SYNCED: authoritative controller 03E8 page published to all controls");
          }
          ESP_LOGE("thermia_write","\033[38;5;130m[WRITE] 03E8_CACHE_REFRESH curve=%u min=%u max=%u room=%u source=runtime_controller_FC16\033[0m",
            unsigned(got[0]),unsigned(got[1]),unsigned(got[2]),unsigned(got[12]));
        }
      }

      // W2R50: ONE native legacy FC16 transaction core for 042E/0442/0546.
      // Invoked INSIDE the existing S92 RX owner.  These helpers NEVER send TX.
      // Page-specific target ranges, OEMW descriptors, HA rollback and log
      // branches deliberately remain at their original callsites.
#if defined(THERMIA_FC16_MIGRATION_BODY)
      ::thermia_clean::native_engine::legacy_semantic_readback<false>(
#else
      ::thermia_clean::native_engine::legacy_semantic_readback<true>(
#endif
        ::thermia_clean::native_engine::LegacyReadbackState{
          THERMIA_FC16_FIELD(exp378_arm_ms),
          THERMIA_FC16_FIELD(exp378_cache_ms),
          THERMIA_FC16_FIELD(exp378_refresh_for_write),
          THERMIA_FC16_FIELD(exp379_arm_ms),
          THERMIA_FC16_FIELD(exp379_cache_ms),
          THERMIA_FC16_FIELD(exp379_dirty_mask),
          THERMIA_FC16_FIELD(exp379_refresh_for_write),
          THERMIA_FC16_FIELD(exp380_arm_ms),
          THERMIA_FC16_FIELD(exp380_cache_ms),
          THERMIA_FC16_FIELD(exp380_confirmed_mode),
          THERMIA_FC16_FIELD(exp380_refresh_for_write),
          THERMIA_FC16_FIELD(exp383_confirmed_link),
          THERMIA_FC16_FIELD(exp430_cache_ms),
          THERMIA_FC16_FIELD(exp430_confirmed_count),
          THERMIA_FC16_FIELD(exp430_count),
          THERMIA_FC16_FIELD(exp430_original),
          THERMIA_FC16_FIELD(exp430_page),
          THERMIA_FC16_FIELD(exp430_target),
          THERMIA_FC16_FIELD(exp430_word),
          THERMIA_FC16_FIELD(exp441_target_id),
          THERMIA_FC16_FIELD(exp442_cache_0442),
          THERMIA_FC16_FIELD(exp442_cache_0546),
          THERMIA_FC16_FIELD(exp444_cache_042e),
          THERMIA_FC16_FIELD(native_current_042e_confirmed_words),
          THERMIA_FC16_FIELD(native_current_042e_words),
          THERMIA_FC16_FIELD(native_current_0442_confirmed_words),
          THERMIA_FC16_FIELD(native_current_0442_words),
          THERMIA_FC16_FIELD(native_current_0546_words),
          THERMIA_FC16_FIELD(native_heating_cache_words),
          THERMIA_FC16_FIELD(native_legacy_desired_ms),
          THERMIA_FC16_FIELD(native_legacy_lifecycle_queue_ms),
          THERMIA_FC16_FIELD(native_legacy_lifecycle_state),
          THERMIA_FC16_FIELD(native_legacy_lifecycle_sync_valid),
          THERMIA_FC16_FIELD(native_legacy_original_value),
          THERMIA_FC16_FIELD(native_legacy_selector_ms),
          THERMIA_FC16_FIELD(native_legacy_target_value),
          THERMIA_FC16_FIELD(native_legacy_target_word),
          THERMIA_FC16_FIELD(native_rx_page_ms),
          THERMIA_FC16_FIELD(native_rx_page_valid),
          THERMIA_FC16_FIELD(native_transaction_state),
          THERMIA_FC16_FIELD(oemw_page_snapshot),
          THERMIA_FC16_FIELD(w2r26_hw_mode_pending),
          THERMIA_FC16_FIELD(write_config_synced)
        },
        ::thermia_clean::native_engine::LegacyReadbackActions{
          [&](auto&&... args){THERMIA_FC16_OBJECT(exp378_current_mode).publish_state(args...);},
#if defined(THERMIA_FC16_MIGRATION_BODY)
          [](auto&&...){},
#else
          [&](auto&&... args){THERMIA_FC16_OBJECT(exp378_opstart_ht_control).publish_state(args...);},
#endif
          [&](auto&&... args){THERMIA_FC16_OBJECT(exp378_status).publish_state(args...);},
          [&](auto&&... args){THERMIA_FC16_OBJECT(exp378_sww_enabled_control).publish_state(args...);},
          [&](auto&&... args){THERMIA_FC16_OBJECT(exp378_sww_mode_control).publish_state(args...);},
#if defined(THERMIA_FC16_MIGRATION_BODY)
          [](auto&&...){},
#else
          [&](auto&&... args){THERMIA_FC16_OBJECT(exp378_verwarmingstijd_control).publish_state(args...);},
#endif
          [&](auto&&... args){THERMIA_FC16_OBJECT(exp379_cooling_active_control).publish_state(args...);},
          [&](auto&&... args){THERMIA_FC16_OBJECT(exp379_cooling_enabled_control).publish_state(args...);},
          [&](auto&&... args){THERMIA_FC16_OBJECT(exp379_cooling_temp_control).publish_state(args...);},
#if defined(THERMIA_FC16_MIGRATION_BODY)
          [](auto&&...){},
          [](auto&&...){},
          [](auto&&...){},
          [](auto&&...){},
#else
          [&](auto&&... args){THERMIA_FC16_OBJECT(exp379_cooling_time_control).publish_state(args...);},
          [&](auto&&... args){THERMIA_FC16_OBJECT(exp379_hyst_high_control).publish_state(args...);},
          [&](auto&&... args){THERMIA_FC16_OBJECT(exp379_hyst_low_control).publish_state(args...);},
          [&](auto&&... args){THERMIA_FC16_OBJECT(exp379_room_sensor_control).publish_state(args...);},
#endif
          [&](auto&&... args){THERMIA_FC16_OBJECT(exp379_status).publish_state(args...);},
          [&](auto&&... args){THERMIA_FC16_OBJECT(exp380_operation_mode_control).publish_state(args...);},
          [&](auto&&... args){THERMIA_FC16_OBJECT(exp380_status).publish_state(args...);}
        }, bytes,st,ct,bc,now_ms,u16,native_transition,w2r7_geometry_matches,w2r7_fc16_matches,ha_oemw_value_pending);

      const bool runtime_04a6_capture_only=(st==0x04A6 && ct==13 && !svc28_ack_owner);
      const bool runtime_0834_unsupported=(st==0x0834 && ct==18);

      const bool local_config=config_ack_config_shape || svc28_ack_owner;
      // One native session engine, one common proven XTR export
      // geometry table. FIRST FC16 config offers are acknowledged
      // like OEM Connect, without a duplicate-request protocol stage.
      // Unknown page geometries remain outside this experiment.
      static const uint16_t c5ao_cfg_st[22]={
        0x04BA,0x04D8,0x04F6,0x050A,0x051E,0x0532,
        0x0546,0x055A,0x057B,0x059C,0x05BD,0x05DE,
        0x05FF,0x0620,0x0641,0x0662,0x0683,0x06A4,
        0x06C5,0x06EA,0x06F1,0x06F4};
      static const uint16_t c5ao_cfg_ct[22]={
        22,27,14,19,10,18,20,33,33,33,33,33,
        33,33,33,33,33,33,33,7,3,19};
      int c5ao_first_cfg_idx=-1;
      if (local_config) {
        for (uint8_t i=0;i<22;i++) {
          if (st==c5ao_cfg_st[i] && ct==c5ao_cfg_ct[i]) {
            c5ao_first_cfg_idx=i;
            break;
          }
        }
      }

      // EXP426 — isolated release discriminator for the exact
      // retained 0662 retry condition observed in EXP423/425.
      const uint32_t exp426_resync_delta =
        THERMIA_FC16_FIELD(thermia_parser_resync_count)-THERMIA_FC16_FIELD(write_resync_baseline);
      const uint32_t exp426_drop_delta =
        THERMIA_FC16_FIELD(thermia_rx_buffer_drop_count)-THERMIA_FC16_FIELD(write_drop_baseline);

      const bool exp426_integrity_clean =
        THERMIA_FC16_FIELD(write_runtime_unknown_fc16_count)==0 &&
        THERMIA_FC16_FIELD(write_runtime_unknown_fc03_count)==0 &&
        THERMIA_FC16_FIELD(write_peer_fc17_count)==0 &&
        THERMIA_FC16_FIELD(write_peer_fc16_ack_count)==0 &&
        exp426_resync_delta==0 &&
        exp426_drop_delta==0;

      const bool exp426_0662_base =
        st==0x0662 && ct==33 && bc==66 && bytes.size()==75 &&
        THERMIA_FC16_FIELD(write_runtime_0708_reply_count)==0 &&
        !THERMIA_FC16_FIELD(write_config_synced) &&
        config_ack_ws_before==0 &&
        !THERMIA_FC16_FIELD(write_pending_valid) &&
        THERMIA_FC16_FIELD(write_dirty_mask)==0 &&
        config_ack_e378_before==7 &&
        config_ack_e379_before==7 &&
        config_ack_e380_before==7 &&
        legacy_dated_calendar_state_before==0 &&
        !THERMIA_FC16_FIELD(write_resume_started) &&
        !THERMIA_FC16_FIELD(write_recovery_in_progress) &&
        !THERMIA_FC16_FIELD(write_hot_rejoin_in_progress) &&
        !THERMIA_FC16_FIELD(write_hot_rejoin_wait_runtime) &&
        !THERMIA_FC16_FIELD(write_tx_used) &&
        exp426_integrity_clean;

      if (exp426_0662_base && !THERMIA_FC16_FIELD(exp426_0662_released)) {
        const uint16_t rx_crc =
          uint16_t(bytes[bytes.size()-2]) |
          (uint16_t(bytes[bytes.size()-1])<<8);
        const bool same_retry =
          THERMIA_FC16_FIELD(exp426_0662_repeat_count)>0 &&
          THERMIA_FC16_FIELD(exp426_0662_last_crc)==rx_crc &&
          THERMIA_FC16_FIELD(exp426_0662_last_ms)!=0 &&
          (now_ms-THERMIA_FC16_FIELD(exp426_0662_last_ms))<=5000UL;

        if (same_retry) THERMIA_FC16_FIELD(exp426_0662_repeat_count)++;
        else THERMIA_FC16_FIELD(exp426_0662_repeat_count)=1;

        THERMIA_FC16_FIELD(exp426_0662_last_crc)=rx_crc;
        THERMIA_FC16_FIELD(exp426_0662_last_ms)=now_ms;

#if defined(THERMIA_FC16_MIGRATION_BODY)
        do { if (private_diagnostics) { ESP_LOGE("thermia_exp426",
          "\033[38;5;130m[EXP426] ===== 0662_RELEASE_CANDIDATE "
          "repeat=%u rxCRC=%04X first0708=0 configSynced=0 "
          "states=%u/%u/%u e410=%u integrityClean=1 TX=0 RAW=%s =====\033[0m",
          unsigned(THERMIA_FC16_FIELD(exp426_0662_repeat_count)),unsigned(rx_crc),
          unsigned(config_ack_e378_before),unsigned(config_ack_e379_before),
          unsigned(config_ack_e380_before),unsigned(legacy_dated_calendar_state_before),raw325); } } while (false);
#else
        ESP_LOGE("thermia_exp426",
          "\033[38;5;130m[EXP426] ===== 0662_RELEASE_CANDIDATE "
          "repeat=%u rxCRC=%04X first0708=0 configSynced=0 "
          "states=%u/%u/%u e410=%u integrityClean=1 TX=0 RAW=%s =====\033[0m",
          unsigned(THERMIA_FC16_FIELD(exp426_0662_repeat_count)),unsigned(rx_crc),
          unsigned(config_ack_e378_before),unsigned(config_ack_e379_before),
          unsigned(config_ack_e380_before),unsigned(legacy_dated_calendar_state_before),raw325);
#endif
      }

      // MAIN01-M7: manual retained-0662 candidate classifier.
      // The owner's original V5 parser already passed CRC. NO TX here.
      // Re-check authority at BOTH button and consumption; this tracker
      // cannot raise DE or use a prior-session retry counter.
      const uint32_t m7_arm=THERMIA_FC16_FIELD(main01_m7_0662_arm_ms);
      const bool m7_in_window=m7_arm && now_ms>=m7_arm &&
        (now_ms-m7_arm)<=12000UL &&
        THERMIA_FC16_FIELD(main01_m7_0662_arm_epoch)==THERMIA_FC16_FIELD(write_arm_ms) &&
        !THERMIA_FC16_FIELD(main01_m7_0662_used);
      if (m7_arm && !m7_in_window) {
        THERMIA_FC16_FIELD(main01_m7_0662_arm_ms)=0;
        THERMIA_FC16_FIELD(main01_m7_0662_arm_epoch)=0;
        THERMIA_FC16_FIELD(main01_m7_0662_retry_count)=0;
        THERMIA_FC16_FIELD(main01_m7_0662_last_crc)=0;
        THERMIA_FC16_FIELD(main01_m7_0662_last_ms)=0;
        ESP_LOGE("main01_m7","\033[38;5;130m[M7] 0662_ARM_EXPIRED_OR_REVOKED NO_TX=1\033[0m");
      }
      if (m7_in_window && st==0x0662 && ct==33 && bc==66 && bytes.size()==75) {
        const uint16_t wire_crc=uint16_t(bytes[bytes.size()-2]) |
          (uint16_t(bytes[bytes.size()-1])<<8);
        // Byte-for-byte retry identity, not CRC equality alone.
        static std::array<uint8_t,75> m7_last_0662_frame{};
        bool same_bytes=true;
        if (THERMIA_FC16_FIELD(main01_m7_0662_retry_count)>0) {
          for (size_t k=0;k<75;k++) {
            if (bytes[k]!=m7_last_0662_frame[k]) { same_bytes=false; break; }
          }
        } else same_bytes=false;
        const bool matching=same_bytes &&
          THERMIA_FC16_FIELD(main01_m7_0662_last_crc)==wire_crc &&
          THERMIA_FC16_FIELD(main01_m7_0662_last_ms)!=0 &&
          (now_ms-THERMIA_FC16_FIELD(main01_m7_0662_last_ms))<=5000UL;
        for (size_t k=0;k<75;k++) m7_last_0662_frame[k]=bytes[k];
        const unsigned next_retry=unsigned(THERMIA_FC16_FIELD(main01_m7_0662_retry_count))+1U;
        THERMIA_FC16_FIELD(main01_m7_0662_retry_count)=matching?
          uint8_t(next_retry>=3U ? 3U : next_retry):uint8_t(1);
        THERMIA_FC16_FIELD(main01_m7_0662_last_crc)=wire_crc;
        THERMIA_FC16_FIELD(main01_m7_0662_last_ms)=now_ms;
      }
      // Owner is not inferred from identical frames: user-initiated
      // scope, semantic idleness, version and accepted epoch matter.
      const bool m7_verified_accepted=
        THERMIA_FC16_FIELD(main01_native_accepted_epoch)!=0 &&
        THERMIA_FC16_FIELD(main01_native_accepted_epoch)==THERMIA_FC16_FIELD(write_arm_ms) &&
        (THERMIA_FC16_FIELD(main01_m6_session_state)==4 || THERMIA_FC16_FIELD(main01_m6_session_state)==5) &&
        THERMIA_FC16_FIELD(main01_cm930_shadow_epoch)==THERMIA_FC16_FIELD(write_arm_ms) &&
        THERMIA_FC16_FIELD(main01_cm930_shadow_version)==242 &&
        (THERMIA_FC16_FIELD(main01_cm930_shadow_state)==1 || THERMIA_FC16_FIELD(main01_cm930_shadow_state)==2);
      // A fresh ESP OTA can encounter the controller already stuck
      // at 0662, before 0864 and 0708 are obtainable. This is NOT
      // an accepted session. Only the EXTRA explicit M7 button,
      // clean local manual stage40 and three exact retries permit
      // one bounded physical probe; success is NOT pre-assumed.
      // C5AJ: the existing S92 manual START is already the
      // user-initiated session scope. The controller requests
      // this exact, CRC-validated OEM FC16 page; no additional
      // M7 button or speculative retry count is a protocol step.
      // Physical TX still runs through the sole guarded S92 owner.
      const bool m7_unqualified_retained=
        THERMIA_FC16_FIELD(main01_m6_session_state)==2 &&
        THERMIA_FC16_FIELD(s92_rejoin_approved) &&
        THERMIA_FC16_FIELD(write_arm_ms)!=0 &&
        THERMIA_FC16_FIELD(main01_m6_session_epoch)==THERMIA_FC16_FIELD(write_arm_ms) &&
        !THERMIA_FC16_FIELD(write_tx_used) &&
        THERMIA_FC16_FIELD(write_fc16_seen)>=1 &&
        THERMIA_FC16_FIELD(write_runtime_fc16_ack_count)==0 &&
        !THERMIA_FC16_FIELD(write_config_synced) &&
        !THERMIA_FC16_FIELD(write_resume_started);
      const bool m7_manual_0662_owner=
        (m7_unqualified_retained || (m7_in_window && m7_verified_accepted)) &&
        st==0x0662 && ct==33 && bc==66 && bytes.size()==75 &&
        !THERMIA_FC16_FIELD(exp426_0662_released) &&
        THERMIA_FC16_FIELD(exp426_0662_release_ack_count)==0 &&
        (m7_verified_accepted || m7_unqualified_retained) &&
        THERMIA_FC16_FIELD(write_active) && THERMIA_FC16_FIELD(write_stage)==40 &&
        !THERMIA_FC16_FIELD(write_config_synced) &&
        !THERMIA_FC16_FIELD(write_recovery_in_progress) &&
        !THERMIA_FC16_FIELD(write_hot_rejoin_in_progress) &&
        !THERMIA_FC16_FIELD(write_hot_rejoin_wait_runtime) &&
        !THERMIA_FC16_FIELD(write_resume_started) && !THERMIA_FC16_FIELD(write_resume_armed) &&
        !THERMIA_FC16_FIELD(write_pending_valid) && THERMIA_FC16_FIELD(write_dirty_mask)==0 &&
        THERMIA_FC16_FIELD(write_write_state)==0 && !THERMIA_FC16_FIELD(write_delayed_refresh_pending) &&
        (THERMIA_FC16_FIELD(native_legacy_lifecycle_state)[0]==0 || THERMIA_FC16_FIELD(native_legacy_lifecycle_state)[0]==7) && 0u==0 &&
        (THERMIA_FC16_FIELD(native_legacy_lifecycle_state)[1]==0 || THERMIA_FC16_FIELD(native_legacy_lifecycle_state)[1]==7) && THERMIA_FC16_FIELD(exp379_dirty_mask)==0 &&
        (THERMIA_FC16_FIELD(native_legacy_lifecycle_state)[2]==0 || THERMIA_FC16_FIELD(native_legacy_lifecycle_state)[2]==7) &&
        !false && !false &&
        THERMIA_FC16_FIELD(native_transaction_state)[0]==0 && 0u==0 &&
        0u==0 && THERMIA_FC16_FIELD(exp452_state)==0 &&
        THERMIA_FC16_FIELD(write_runtime_unknown_fc16_count)==0 &&
        THERMIA_FC16_FIELD(write_runtime_unknown_fc03_count)==0 &&
        THERMIA_FC16_FIELD(write_peer_fc17_count)==0 && THERMIA_FC16_FIELD(write_peer_fc16_ack_count)==0 &&
        THERMIA_FC16_FIELD(thermia_rx_buffer_drop_count)==THERMIA_FC16_FIELD(write_drop_baseline) &&
        THERMIA_FC16_FIELD(thermia_parser_resync_count)==THERMIA_FC16_FIELD(write_resync_baseline) &&
        THERMIA_FC16_FIELD(thermia_last_valid_frame_ms) &&
        (now_ms-THERMIA_FC16_FIELD(thermia_last_valid_frame_ms))<2000UL;
      // EXP432 — detect ONLY the exact retained 0442/count13
      // startup retry observed in EXP431. Capture first; ACK
      // only after >=3 identical retries under strict guards.
      const bool local_085f_zero =
        st==0x085F && ct==5 && bc==10 && bytes.size()==19 &&
        u16(bytes,7)==0x0000 && u16(bytes,9)==0x0000 &&
        u16(bytes,11)==0x0000 && u16(bytes,13)==0x0000 && u16(bytes,15)==0x0000;
      const bool local_085f_0800 =
        st==0x085F && ct==5 && bc==10 && bytes.size()==19 &&
        u16(bytes,7)==0x0000 && u16(bytes,9)==0x0000 &&
        u16(bytes,11)==0x0800 && u16(bytes,13)==0x0000 && u16(bytes,15)==0x0000;
      const bool local_085f_known=local_085f_zero || local_085f_0800;
      // FIX50: OEM 2.4.2 alarm bit 2145.11 (0x0861 bit11).
      // The locally verified 085F/5 images have 2143=2144=0,
      // and 2145 either 0000 or 0800. Observe at the sole
      // existing CRC-validated RX site, WITHOUT granting ACK,
      // changing the original 085F fail-close or touching TX.
      if (local_085f_known && THERMIA_FC16_FIELD(write_active) &&
          THERMIA_FC16_FIELD(write_arm_ms)!=0 &&
          THERMIA_FC16_FIELD(main01_m6_session_epoch)==THERMIA_FC16_FIELD(write_arm_ms)) {
        THERMIA_FC16_FIELD(main01_cm930_oem_085f_word2145)=u16(bytes,11);
        THERMIA_FC16_FIELD(main01_cm930_oem_085f_epoch)=THERMIA_FC16_FIELD(write_arm_ms);
        THERMIA_FC16_FIELD(main01_cm930_oem_085f_ms)=now_ms ? now_ms : 1;
      }

      // C5DB: OEM alarm FC16 is transport, not session acceptance.
      // The retained responder has already PHYSICALLY ACKed an
      // ordinary current-epoch native page. Preserve all shared
      // native scope / collision / CRC / stage / timeout guards.
      // A received alarm frame alone NEVER authorizes TX.
      const bool c5db_retained_alarm_transport =
        local_085f_known &&
        THERMIA_FC16_FIELD(c5bo_auto_rejoin_attempted) &&
        THERMIA_FC16_FIELD(c5aw_runtime_first_ack_used) &&
        THERMIA_FC16_FIELD(write_runtime_fc16_ack_count)>=1u &&
        THERMIA_FC16_FIELD(native_stamp_since_floor)(THERMIA_FC16_FIELD(write_runtime_last_ack_ms),THERMIA_FC16_FIELD(native_session_order_floor),millis()) &&
        THERMIA_FC16_FIELD(write_arm_ms)!=0u &&
        THERMIA_FC16_FIELD(main01_m6_session_epoch)==THERMIA_FC16_FIELD(write_arm_ms) &&
        c5cp_retained_transport_scope();
      const bool c5df_alarm_transport =
        local_085f_known && c5df_alarm_transport_lease();


      // C5AF: observe repeated exact zero-payload 085F independently
      // of sparse join, without accepting any session or authorizing TX.
      if (local_085f_zero && THERMIA_FC16_FIELD(write_active) && THERMIA_FC16_FIELD(write_stage)==40 &&
          THERMIA_FC16_FIELD(write_arm_ms)!=0 && THERMIA_FC16_FIELD(main01_m6_session_epoch)==THERMIA_FC16_FIELD(write_arm_ms) &&
          !THERMIA_FC16_FIELD(c5af_085f_first_ack_used)) {
        if (THERMIA_FC16_FIELD(c5af_085f_repeat_ms)==0 ||
            now_ms-THERMIA_FC16_FIELD(c5af_085f_repeat_ms)>5000UL) {
          THERMIA_FC16_FIELD(c5af_085f_repeat_count)=1;
        } else if (THERMIA_FC16_FIELD(c5af_085f_repeat_count)<3) {
          THERMIA_FC16_FIELD(c5af_085f_repeat_count)++;
        }
        THERMIA_FC16_FIELD(c5af_085f_repeat_ms)=now_ms ? now_ms : 1;
      }
      if (local_085f_zero) THERMIA_FC16_FIELD(exp419_085f_zero_seen_count)++;
      if (local_085f_0800) THERMIA_FC16_FIELD(exp419_085f_0800_seen_count)++;

      // RUNTIME_ACK — 0870 ownership is contextual, not page-shape-only.
      const bool runtime_ack_is_0870=(st==0x0870 && ct==17);
      const bool runtime_ack_0870_recovery_passthrough =
        runtime_ack_is_0870 &&
        (THERMIA_FC16_FIELD(write_recovery_in_progress) ||
         THERMIA_FC16_FIELD(write_hot_rejoin_wait_runtime) ||
         (THERMIA_FC16_FIELD(write_resume_started) && !THERMIA_FC16_FIELD(write_resume_done)));
      // C5CO: normal INFO path already physically ACKed 0864.
      // A controller retransmission of our actually ACKed 0870
      // remains a continuation, not a fresh ownership grant.
      const bool c5co_0870_retransmit = runtime_ack_is_0870 &&
        THERMIA_FC16_FIELD(c5al_handoff_epoch)!=0 &&
        THERMIA_FC16_FIELD(c5al_handoff_epoch)==THERMIA_FC16_FIELD(write_arm_ms) &&
        THERMIA_FC16_FIELD(c5al_followup_0870_ms)!=0 &&
        THERMIA_FC16_FIELD(write_runtime_last_ack_start)==0x0870u &&
        THERMIA_FC16_FIELD(write_runtime_last_ack_count)==17u;
      const bool runtime_ack_0870_owned =
        runtime_ack_is_0870 &&
        (THERMIA_FC16_FIELD(exp418_0870_token) || runtime_ack_0870_recovery_passthrough ||
         c5co_0870_retransmit);

      // EXP435 — exact retained 0870/count17 retry observed
      // after OTA in EXP434. This is a release discriminator,
      // not a new general 0870 ownership rule.
      // FIX32: a manually armed RETAINED_UNPROVEN session
      // is NOT a native owner. Reuse the SAME full-export and
      // current-epoch prerequisites as the guarded 0708 reply;
      // merely matching a known FC16 page must not send ACK.
      // Cold bootstrap and separately authorized one-shots are
      // handled by their existing independent guarded branches.
      // C5V: EXP315 direct retained 07E4/17 entry, ONE explicitly
      // user-armed ACK after two exact qualified controller pages.
      // First request is observation-only; no invented frames.
      const uint32_t c5v_arm=THERMIA_FC16_FIELD(c5v_07e4_arm_ms);
      const bool c5v_window=c5v_arm && now_ms>=c5v_arm &&
        (now_ms-c5v_arm)<=60000UL;
      const bool c5v_clean=THERMIA_FC16_FIELD(write_active) && THERMIA_FC16_FIELD(write_stage)==40 &&
        THERMIA_FC16_FIELD(write_arm_ms)!=0 &&
        THERMIA_FC16_FIELD(main01_m6_session_epoch)==THERMIA_FC16_FIELD(write_arm_ms) &&
        THERMIA_FC16_FIELD(write_write_state)==0 && !THERMIA_FC16_FIELD(write_pending_valid) &&
        THERMIA_FC16_FIELD(write_dirty_mask)==0 &&
        !THERMIA_FC16_FIELD(write_recovery_in_progress) && !THERMIA_FC16_FIELD(write_resume_started) &&
        !THERMIA_FC16_FIELD(write_resume_armed) &&
        THERMIA_FC16_FIELD(write_runtime_unknown_fc16_count)==0 &&
        THERMIA_FC16_FIELD(write_runtime_unknown_fc03_count)==0 &&
        THERMIA_FC16_FIELD(write_peer_fc17_count)==0 && THERMIA_FC16_FIELD(write_peer_fc16_ack_count)==0 &&
        THERMIA_FC16_FIELD(thermia_parser_resync_count)==THERMIA_FC16_FIELD(write_resync_baseline) &&
        THERMIA_FC16_FIELD(thermia_rx_buffer_drop_count)==THERMIA_FC16_FIELD(write_drop_baseline);
      bool c5v_direct_07e4_ack=false;
      if (c5v_window && c5v_clean && st==0x07E4 && ct==17 && bc==34 && bytes.size()==43) {
        if (THERMIA_FC16_FIELD(c5v_07e4_last_ms) && now_ms-THERMIA_FC16_FIELD(c5v_07e4_last_ms)<=5000UL)
          THERMIA_FC16_FIELD(c5v_07e4_repeat)++;
        else THERMIA_FC16_FIELD(c5v_07e4_repeat)=1;
        THERMIA_FC16_FIELD(c5v_07e4_last_ms)=now_ms;
        if (THERMIA_FC16_FIELD(c5v_07e4_repeat)>=2) {
          c5v_direct_07e4_ack=true;
          THERMIA_FC16_FIELD(c5v_07e4_arm_ms)=0; // consume before physical TX
        }
      } else if (c5v_arm && (!c5v_window || !c5v_clean)) {
        THERMIA_FC16_FIELD(c5v_07e4_arm_ms)=0; THERMIA_FC16_FIELD(c5v_07e4_repeat)=0;
        ESP_LOGE("thermia_write","[C5V] 07E4_ARM_REVOKED NO_TX DE_LOW");
      }
      // C5AP: OEM-equivalent native retained entry.  Original
      // Connect's Modbus slave ACKs the FIRST valid controller
      // FC16; XTR OEM trace 2026-10-03 confirms first 0864/4
      // ACK, then 0870/17.  One S92 manual session already
      // authorizes bounded, controller-offered transport replies:
      // no separate PREARM, second 0864, 0708-before-0864 or
      // guessed fixed data payload.  CRC/framing are verified
      // by the sole V5 RX owner.  All real bus, epoch, peer,
      // collision, DE and ABORT protections remain.
      const bool c5ap_0864_clean =
        THERMIA_FC16_FIELD(write_active) && THERMIA_FC16_FIELD(write_stage)==40 &&
        THERMIA_FC16_FIELD(write_arm_ms)!=0 &&
        THERMIA_FC16_FIELD(main01_m6_session_epoch)==THERMIA_FC16_FIELD(write_arm_ms) &&
        THERMIA_FC16_FIELD(s92_rejoin_approved) && !THERMIA_FC16_FIELD(write_tx_used) &&
        !THERMIA_FC16_FIELD(c5al_used) && !THERMIA_FC16_FIELD(c5al_entry_ack_ms) &&
        THERMIA_FC16_FIELD(write_runtime_0708_reply_count)==0 &&
        THERMIA_FC16_FIELD(write_write_state)==0 && !THERMIA_FC16_FIELD(write_pending_valid) &&
        THERMIA_FC16_FIELD(write_dirty_mask)==0 && !THERMIA_FC16_FIELD(write_resume_armed) &&
        !THERMIA_FC16_FIELD(write_recovery_in_progress) &&
        !THERMIA_FC16_FIELD(write_hot_rejoin_in_progress) &&
        !THERMIA_FC16_FIELD(write_hot_rejoin_wait_runtime) &&
        THERMIA_FC16_FIELD(write_runtime_unknown_fc16_count)==0 &&
        THERMIA_FC16_FIELD(write_runtime_unknown_fc03_count)==0 &&
        THERMIA_FC16_FIELD(write_peer_fc17_count)==0 &&
        THERMIA_FC16_FIELD(write_peer_fc16_ack_count)==0 &&
        THERMIA_FC16_FIELD(thermia_parser_resync_count)==THERMIA_FC16_FIELD(write_resync_baseline) &&
        THERMIA_FC16_FIELD(thermia_rx_buffer_drop_count)==THERMIA_FC16_FIELD(write_drop_baseline);
      const bool c5al_0864_entry_ready = c5ap_0864_clean &&
        st==0x0864 && ct==4 && bc==8 && bytes.size()==17;
      // A first 0864 transport ACK records only a current-epoch
      // candidate for controller-offered 0870.  The existing
      // user-started session bounds it; no extra OEM-unproven
      // 12-second protocol deadline.  NOT owner acceptance.
      const bool c5al_0870_candidate=st==0x0870 && ct==17 &&
        THERMIA_FC16_FIELD(c5al_entry_ack_ms)!=0 &&
        THERMIA_FC16_FIELD(c5al_entry_ack_ms)>=THERMIA_FC16_FIELD(write_arm_ms) &&
        THERMIA_FC16_FIELD(c5al_arm_epoch)==THERMIA_FC16_FIELD(write_arm_ms) &&
        THERMIA_FC16_FIELD(exp418_0870_token) &&
        THERMIA_FC16_FIELD(write_active) && THERMIA_FC16_FIELD(write_stage)==40 &&
        THERMIA_FC16_FIELD(write_write_state)==0 && !THERMIA_FC16_FIELD(write_pending_valid) &&
        THERMIA_FC16_FIELD(write_dirty_mask)==0 &&
        THERMIA_FC16_FIELD(thermia_parser_resync_count)==THERMIA_FC16_FIELD(write_resync_baseline) &&
        THERMIA_FC16_FIELD(thermia_rx_buffer_drop_count)==THERMIA_FC16_FIELD(write_drop_baseline) &&
        THERMIA_FC16_FIELD(write_peer_fc17_count)==0 && THERMIA_FC16_FIELD(write_peer_fc16_ack_count)==0;
      // C5CO: authoritative receipt is the actual 0864 INFO
      // ACK from the sole S92 TX owner, not an unearned token.
      // Preserve strict same-epoch/session, exact-geometry and
      // clean bus constraints; identity is NOT semantic acceptance.
      const bool c5co_0870_info_followup =
        st==0x0870 && ct==17 && bc==34 && bytes.size()==43 &&
        THERMIA_FC16_FIELD(exp418_0870_token) && THERMIA_FC16_FIELD(exp418_0870_token_source)==2 &&
        THERMIA_FC16_FIELD(c5aw_runtime_first_ack_used) &&
        THERMIA_FC16_FIELD(c5ax_info_request_ms)!=0 &&
        THERMIA_FC16_FIELD(c5ax_info_request_ms)>=THERMIA_FC16_FIELD(write_arm_ms) &&
        (THERMIA_FC16_FIELD(c5ax_info_acked_mask)&0x03u)==0x03u &&
        THERMIA_FC16_FIELD(write_runtime_last_ack_start)==0x0864u &&
        THERMIA_FC16_FIELD(write_runtime_last_ack_count)==4u &&
        THERMIA_FC16_FIELD(write_runtime_0708_reply_count)>=1 &&
        THERMIA_FC16_FIELD(write_active) && THERMIA_FC16_FIELD(write_stage)==40 &&
        THERMIA_FC16_FIELD(main01_m6_session_state)==2 &&
        THERMIA_FC16_FIELD(s92_rejoin_approved) &&
        THERMIA_FC16_FIELD(write_arm_ms)!=0 &&
        THERMIA_FC16_FIELD(main01_m6_session_epoch)==THERMIA_FC16_FIELD(write_arm_ms) &&
        (now_ms-THERMIA_FC16_FIELD(write_arm_ms))<=55000UL &&
        !THERMIA_FC16_FIELD(write_resume_started) && !THERMIA_FC16_FIELD(write_recovery_in_progress) &&
        !THERMIA_FC16_FIELD(write_hot_rejoin_in_progress) &&
        THERMIA_FC16_FIELD(write_write_state)==0 && !THERMIA_FC16_FIELD(write_pending_valid) &&
        THERMIA_FC16_FIELD(write_dirty_mask)==0 &&
        THERMIA_FC16_FIELD(write_runtime_unknown_fc16_count)==0 &&
        THERMIA_FC16_FIELD(write_runtime_unknown_fc03_count)==0 &&
        THERMIA_FC16_FIELD(write_peer_fc17_count)==0 && THERMIA_FC16_FIELD(write_peer_fc16_ack_count)==0 &&
        THERMIA_FC16_FIELD(thermia_parser_resync_count)==THERMIA_FC16_FIELD(write_resync_baseline) &&
        THERMIA_FC16_FIELD(thermia_rx_buffer_drop_count)==THERMIA_FC16_FIELD(write_drop_baseline);
      const bool c5al_controller_followup=
        THERMIA_FC16_FIELD(c5al_handoff_epoch)!=0 &&
        THERMIA_FC16_FIELD(c5al_handoff_epoch)==THERMIA_FC16_FIELD(write_arm_ms) &&
        THERMIA_FC16_FIELD(c5al_followup_0870_ms)!=0 &&
        THERMIA_FC16_FIELD(write_active) && THERMIA_FC16_FIELD(write_stage)==40;
      const bool s92_runtime_full_export =
        (THERMIA_FC16_FIELD(write_tx_used) && THERMIA_FC16_FIELD(native_startup_ack_used)[31] &&
         THERMIA_FC16_FIELD(write_runtime_enter_ms)!=0) ||
        (THERMIA_FC16_FIELD(write_hot_rejoin_export_complete) &&
         THERMIA_FC16_FIELD(write_hot_rejoin_complete_ms)!=0 &&
         THERMIA_FC16_FIELD(write_hot_rejoin_complete_ms)>=THERMIA_FC16_FIELD(write_arm_ms)) ||
        (THERMIA_FC16_FIELD(write_resume_started) && THERMIA_FC16_FIELD(write_resume_done) &&
         THERMIA_FC16_FIELD(write_resume_pages_acked)>=22) ||
        (THERMIA_FC16_FIELD(c5v_07e4_handoff_epoch)!=0 && THERMIA_FC16_FIELD(c5v_07e4_handoff_epoch)==THERMIA_FC16_FIELD(write_arm_ms)) ||
        c5al_controller_followup;
      // C5CE: the response engine already passed exact 0870,
      // 0708, INFO and 0884 through the sole physical TX owner.
      // M6 transport-qualified state permits NORMAL subsequent
      // controller-offered FC16 without demanding cold export.
      const bool c5ce_retained_transport_owner =
        THERMIA_FC16_FIELD(c5bo_auto_rejoin_attempted) &&
        THERMIA_FC16_FIELD(c5ce_retained_0884_ack_epoch)!=0 &&
        THERMIA_FC16_FIELD(c5ce_retained_0884_ack_epoch)==THERMIA_FC16_FIELD(write_arm_ms) &&
        THERMIA_FC16_FIELD(main01_native_accepted_epoch)==THERMIA_FC16_FIELD(write_arm_ms) &&
        (THERMIA_FC16_FIELD(main01_m6_session_state)==4 || THERMIA_FC16_FIELD(main01_m6_session_state)==5) &&
        c5di_setup_or_qualified_runtime() && !THERMIA_FC16_FIELD(write_tx_used);
      const bool s92_runtime_fc16_owner =
        (s92_runtime_full_export || c5v_direct_07e4_ack ||
         c5ce_retained_transport_owner) &&
        THERMIA_FC16_FIELD(write_active) && THERMIA_FC16_FIELD(write_stage)==40 &&
        THERMIA_FC16_FIELD(write_arm_ms)!=0 &&
        THERMIA_FC16_FIELD(main01_m6_session_epoch)==THERMIA_FC16_FIELD(write_arm_ms) &&
        (c5v_direct_07e4_ack || THERMIA_FC16_FIELD(s92_rejoin_approved) ||
         (THERMIA_FC16_FIELD(write_recovery_in_progress) &&
          THERMIA_FC16_FIELD(write_recovery_attempted) && THERMIA_FC16_FIELD(write_silence_seen)) ||
         (THERMIA_FC16_FIELD(s92_recovery_runtime_epoch)!=0 &&
          THERMIA_FC16_FIELD(s92_recovery_runtime_epoch)==THERMIA_FC16_FIELD(write_arm_ms) &&
          THERMIA_FC16_FIELD(main01_native_accepted_epoch)==THERMIA_FC16_FIELD(write_arm_ms))) &&
        THERMIA_FC16_FIELD(write_runtime_unknown_fc16_count)==0 &&
        THERMIA_FC16_FIELD(write_runtime_unknown_fc03_count)==0 &&
        THERMIA_FC16_FIELD(write_peer_fc17_count)==0 &&
        THERMIA_FC16_FIELD(write_peer_fc16_ack_count)==0 &&
        THERMIA_FC16_FIELD(thermia_parser_resync_count)==THERMIA_FC16_FIELD(write_resync_baseline) &&
        THERMIA_FC16_FIELD(thermia_rx_buffer_drop_count)==THERMIA_FC16_FIELD(write_drop_baseline);
      // C5CN consolidated protocol roles: exact shapes only.
      // Group bits reflect ONLY physically ACKed INFO groups.
      // Continuation/identity pages never inflate that bitmap.
      const uint8_t c5cn_info_bit =
        st==0x0532 && ct==18 ? 0x01u :
        st==0x06F1 && ct==3  ? 0x02u :
        st==0x07D0 && ct==19 ? 0x04u :
        st==0x07E4 && ct==17 ? 0x08u :
        st==0x080C && ct==18 ? 0x10u : 0u;
      const bool c5cn_0820 = st==0x0820 && ct==18 &&
        (THERMIA_FC16_FIELD(write_runtime_last_ack_start)==0x080Cu ||
         THERMIA_FC16_FIELD(write_runtime_last_ack_start)==0x0820u) &&
        (THERMIA_FC16_FIELD(c5ax_info_acked_mask)==0x1Fu ||
         (THERMIA_FC16_FIELD(c5az_first_normal_ack_ms)!=0 &&
          THERMIA_FC16_FIELD(c5ay_prefix_epoch)==THERMIA_FC16_FIELD(write_arm_ms) &&
          THERMIA_FC16_FIELD(c5cf_042e_ack_epoch)!=0 &&
          THERMIA_FC16_FIELD(c5cf_042e_ack_epoch)==THERMIA_FC16_FIELD(write_arm_ms) &&
          (THERMIA_FC16_FIELD(c5ax_info_acked_mask)&0x10u)!=0));
      const bool c5cn_0848 = st==0x0848 && ct==23 &&
        THERMIA_FC16_FIELD(c5ax_info_acked_mask)==0x1Fu &&
        (THERMIA_FC16_FIELD(write_runtime_last_ack_start)==0x0820u ||
         THERMIA_FC16_FIELD(write_runtime_last_ack_start)==0x0848u);
      const bool c5cn_07f8 = st==0x07F8 && ct==17 &&
        (THERMIA_FC16_FIELD(c5ax_info_acked_mask)&0x0Bu)==0x0Bu;
      // C5CM XTR LIVE: 0848 first physical ACK, real 0708,
      // then physically ACKed 0532+06F1 followed by genuine
      // repeating identity/version FC16 0864/4. 0864 cannot
      // be counted as INFO freshness or owner acceptance.
      const bool c5cn_0864 = st==0x0864 && ct==4 &&
        THERMIA_FC16_FIELD(c5aw_runtime_first_ack_used) &&
        (THERMIA_FC16_FIELD(c5ax_info_acked_mask)&0x03u)==0x03u &&
        THERMIA_FC16_FIELD(write_runtime_fc16_ack_count)>=3 &&
        THERMIA_FC16_FIELD(write_runtime_0708_reply_count)>=1;
      const bool c5cn_allowed_info_shape =
        c5cn_info_bit!=0 || c5cn_0820 || c5cn_0848 ||
        c5cn_07f8 || c5cn_0864;
      // SVC6 FIX3: exact manually armed controller-offered
      // 0884/60-before-0708 can follow 1..2 real 085F ACKs.
      // c5bb_alarm_read_used is set only AFTER serving 0708;
      // requiring it in this pre-0708 path made FIX2 unreachable.
      // No inferred owner, no first-0884 without prior real 085F,
      // no automatic-only exception and no parameter write.
      const bool svc6f3_user_0884_pre0708 =
        st==0x0884u && ct==60u &&
        THERMIA_FC16_FIELD(svc6_hj_used) && THERMIA_FC16_FIELD(svc6_hj_monitoring) &&
        THERMIA_FC16_FIELD(svc6_hj_epoch)==THERMIA_FC16_FIELD(write_arm_ms) &&
        THERMIA_FC16_FIELD(svc6f5_entry_role)==2u &&
        THERMIA_FC16_FIELD(svc6f5_entry_epoch)==THERMIA_FC16_FIELD(write_arm_ms) &&
        THERMIA_FC16_FIELD(w2r33_trial_used) &&
        THERMIA_FC16_FIELD(w2r33_trial_epoch)==THERMIA_FC16_FIELD(write_arm_ms) &&
        THERMIA_FC16_FIELD(c5bx_0708_poll_seen)==0u &&
        !THERMIA_FC16_FIELD(c5bb_alarm_read_used) &&
        !THERMIA_FC16_FIELD(w2r33_trial_0884_sent) &&
        THERMIA_FC16_FIELD(c5an_oem_085f_first_ack_used) &&
        THERMIA_FC16_FIELD(write_runtime_085f_acked)>=1u &&
        THERMIA_FC16_FIELD(write_runtime_085f_acked)<=2u &&
        THERMIA_FC16_FIELD(write_runtime_last_ack_start)==0x085Fu &&
        THERMIA_FC16_FIELD(native_stamp_since_floor)(THERMIA_FC16_FIELD(write_runtime_last_ack_ms),THERMIA_FC16_FIELD(native_session_order_floor),millis()) &&
        (THERMIA_FC16_FIELD(write_runtime_fc16_ack_count)==THERMIA_FC16_FIELD(write_runtime_085f_acked) ||
         (THERMIA_FC16_FIELD(svc6f13_pre085f_07d0_epoch)==THERMIA_FC16_FIELD(write_arm_ms) &&
          THERMIA_FC16_FIELD(svc6f13_pre085f_07d0_count)>=1u &&
          THERMIA_FC16_FIELD(svc6f13_pre085f_07d0_count)<=8u &&
          THERMIA_FC16_FIELD(write_runtime_fc16_ack_count)==THERMIA_FC16_FIELD(write_runtime_085f_acked)+
          THERMIA_FC16_FIELD(svc6f13_pre085f_07d0_count)));
      // FIX5: separate two XTR LIVE routes. This typed
      // decision is consumed by the ONE existing C5CG ACK
      // dispatcher. Zero counters/setup equality alone
      // are no longer sufficient for a physical first 0884.
      const bool svc6f5_same_entry =
        THERMIA_FC16_FIELD(svc6f5_entry_epoch)!=0u &&
        THERMIA_FC16_FIELD(svc6f5_entry_epoch)==THERMIA_FC16_FIELD(write_arm_ms) &&
        THERMIA_FC16_FIELD(write_arm_ms)!=0u &&
        THERMIA_FC16_FIELD(c5cd_auto_entry_epoch)==THERMIA_FC16_FIELD(write_arm_ms) &&
        THERMIA_FC16_FIELD(c5bo_auto_rejoin_attempted) &&
        THERMIA_FC16_FIELD(s92_rejoin_approved) &&
        THERMIA_FC16_FIELD(main01_m6_session_epoch)==THERMIA_FC16_FIELD(write_arm_ms);
      const bool svc6f5_retained_first =
        svc6f5_same_entry &&
        THERMIA_FC16_FIELD(svc6f5_entry_role)==1u &&
        THERMIA_FC16_FIELD(c5bx_runtime_fc16_seen)>=3u &&
        THERMIA_FC16_FIELD(c5bx_0708_poll_seen)>=1u &&
        THERMIA_FC16_FIELD(write_runtime_fc16_ack_count)==0u &&
        THERMIA_FC16_FIELD(write_runtime_085f_acked)==0u &&
        !THERMIA_FC16_FIELD(c5an_oem_085f_first_ack_used);
      // FIX9: a physically ACKed 0864/4 is a permissible
      // identity interleave after a genuine 085F in the
      // SAME user-scoped alarm epoch. It is transport proof,
      // never semantic controller acceptance. A bare ACK
      // counter or a passive FC16 cannot mint this marker.
      // DEV039: AUTO alarm-first on local XTR (22:22:22)
      // physically ACKed 085F and 0864, then offered 0884.
      // Reuse the exact existing identity interleave proof,
      // only inside its original AUTO epoch/55s lease.
      // No manual lease extension, no inferred owner, no new sender.
      const bool svc39_auto_alarm_identity_scope =
        svc6f5_same_entry && THERMIA_FC16_FIELD(svc6f5_entry_role)==2u &&
        THERMIA_FC16_FIELD(w2r36_auto_candidate_epoch)==THERMIA_FC16_FIELD(write_arm_ms) &&
        THERMIA_FC16_FIELD(w2r36_auto_attempt_epoch)==THERMIA_FC16_FIELD(write_arm_ms) &&
        !THERMIA_FC16_FIELD(w2r36_abort_latched) && !THERMIA_FC16_FIELD(svc32_peer_latched) &&
        c5df_alarm_transport_lease();
      const bool svc6f9_physical_identity_before_first_0884 =
        ((THERMIA_FC16_FIELD(svc6_hj_used) && THERMIA_FC16_FIELD(svc6_hj_monitoring) &&
          THERMIA_FC16_FIELD(svc6_hj_epoch)==THERMIA_FC16_FIELD(write_arm_ms)) ||
         svc39_auto_alarm_identity_scope) &&
        THERMIA_FC16_FIELD(svc6f5_entry_role)==2u &&
        THERMIA_FC16_FIELD(svc6f5_entry_epoch)==THERMIA_FC16_FIELD(write_arm_ms) &&
        THERMIA_FC16_FIELD(w2r33_trial_used) &&
        THERMIA_FC16_FIELD(w2r33_trial_epoch)==THERMIA_FC16_FIELD(write_arm_ms) &&
        !THERMIA_FC16_FIELD(w2r33_trial_0884_sent) &&
        THERMIA_FC16_FIELD(c5dg_alarm_identity_ack_epoch)==THERMIA_FC16_FIELD(write_arm_ms) &&
        THERMIA_FC16_FIELD(svc6f4_identity_ack_ms)>=THERMIA_FC16_FIELD(write_arm_ms) &&
        THERMIA_FC16_FIELD(c5cg_first_0884_ack_epoch)!=THERMIA_FC16_FIELD(write_arm_ms) &&
        THERMIA_FC16_FIELD(c5an_oem_085f_first_ack_used) &&
        THERMIA_FC16_FIELD(write_runtime_085f_acked)>=1u &&
        THERMIA_FC16_FIELD(write_runtime_085f_acked)<=2u;
      const bool svc6f5_alarm_first =
        svc6f5_same_entry &&
        THERMIA_FC16_FIELD(svc6f5_entry_role)==2u &&
        THERMIA_FC16_FIELD(w2r33_trial_used) &&
        THERMIA_FC16_FIELD(w2r33_trial_epoch)==THERMIA_FC16_FIELD(write_arm_ms) &&
        !THERMIA_FC16_FIELD(w2r33_trial_0884_sent) &&
        THERMIA_FC16_FIELD(c5an_oem_085f_first_ack_used) &&
        THERMIA_FC16_FIELD(write_runtime_085f_acked)>=1u &&
        THERMIA_FC16_FIELD(write_runtime_085f_acked)<=2u &&
        // The original direct 085F->0884 route remains.
        // The alternative requires a physically ACKed same-
        // epoch 0864 identity. Do not equate total FC16 ACKs
        // with 085F ACKs when valid interleaves occurred.
        ((THERMIA_FC16_FIELD(write_runtime_last_ack_start)==0x085Fu &&
          THERMIA_FC16_FIELD(native_stamp_since_floor)(THERMIA_FC16_FIELD(write_runtime_last_ack_ms),THERMIA_FC16_FIELD(native_session_order_floor),millis()) &&
          (THERMIA_FC16_FIELD(write_runtime_fc16_ack_count)==THERMIA_FC16_FIELD(write_runtime_085f_acked) ||
         (THERMIA_FC16_FIELD(svc6f13_pre085f_07d0_epoch)==THERMIA_FC16_FIELD(write_arm_ms) &&
          THERMIA_FC16_FIELD(svc6f13_pre085f_07d0_count)>=1u &&
          THERMIA_FC16_FIELD(svc6f13_pre085f_07d0_count)<=8u &&
          THERMIA_FC16_FIELD(write_runtime_fc16_ack_count)==THERMIA_FC16_FIELD(write_runtime_085f_acked)+
          THERMIA_FC16_FIELD(svc6f13_pre085f_07d0_count)))) ||
         svc6f9_physical_identity_before_first_0884) &&
        THERMIA_FC16_FIELD(c5bx_setup_fc16_seen)>=THERMIA_FC16_FIELD(w2r33_trial_setup_base) &&
        ((THERMIA_FC16_FIELD(c5bx_setup_fc16_seen)-THERMIA_FC16_FIELD(w2r33_trial_setup_base))<=2u ||
         svc6f9_physical_identity_before_first_0884) &&
        (THERMIA_FC16_FIELD(c5bx_0708_poll_seen)>=1u ||
         (THERMIA_FC16_FIELD(svc6_hj_epoch)==THERMIA_FC16_FIELD(write_arm_ms) &&
          (svc6f3_user_0884_pre0708 ||
           svc6f9_physical_identity_before_first_0884)));
      // FIX11: XTR FIX10 LIVE manual epoch received the first
      // REAL 085F only at +54s, after two earlier 0884 offers.
      // The next controller 0884 may therefore be AFTER the
      // generic 55/60s timeout. This exact one-shot manual
      // continuation is permitted ONLY after the existing
      // C5AN sender has physically ACKed a controller 085F
      // in this same user-initiated epoch. It does not mint
      // an owner, permit arbitrary runtime FC16, or grant HA writes.
      const bool svc6f11_late_manual_alarm_first =
        st==0x0884u && ct==60u &&
        THERMIA_FC16_FIELD(svc6_hj_used) && THERMIA_FC16_FIELD(svc6_hj_monitoring) &&
        THERMIA_FC16_FIELD(svc6_hj_epoch)==THERMIA_FC16_FIELD(write_arm_ms) &&
        THERMIA_FC16_FIELD(svc6f5_entry_role)==2u &&
        THERMIA_FC16_FIELD(svc6f5_entry_epoch)==THERMIA_FC16_FIELD(write_arm_ms) &&
        THERMIA_FC16_FIELD(w2r33_trial_used) &&
        THERMIA_FC16_FIELD(w2r33_trial_epoch)==THERMIA_FC16_FIELD(write_arm_ms) &&
        !THERMIA_FC16_FIELD(w2r33_trial_0884_sent) &&
        THERMIA_FC16_FIELD(c5cg_first_0884_ack_epoch)!=THERMIA_FC16_FIELD(write_arm_ms) &&
        THERMIA_FC16_FIELD(c5an_oem_085f_first_ack_used) &&
        THERMIA_FC16_FIELD(write_runtime_085f_acked)>=1u &&
        THERMIA_FC16_FIELD(write_runtime_085f_acked)<=2u &&
        THERMIA_FC16_FIELD(write_runtime_last_ack_start)==0x085Fu &&
        THERMIA_FC16_FIELD(native_stamp_since_floor)(THERMIA_FC16_FIELD(write_runtime_last_ack_ms),THERMIA_FC16_FIELD(native_session_order_floor),millis()) &&
        (THERMIA_FC16_FIELD(write_runtime_fc16_ack_count)==THERMIA_FC16_FIELD(write_runtime_085f_acked) ||
         (THERMIA_FC16_FIELD(svc6f13_pre085f_07d0_epoch)==THERMIA_FC16_FIELD(write_arm_ms) &&
          THERMIA_FC16_FIELD(svc6f13_pre085f_07d0_count)>=1u &&
          THERMIA_FC16_FIELD(svc6f13_pre085f_07d0_count)<=8u &&
          THERMIA_FC16_FIELD(write_runtime_fc16_ack_count)==THERMIA_FC16_FIELD(write_runtime_085f_acked)+
          THERMIA_FC16_FIELD(svc6f13_pre085f_07d0_count))) &&
        THERMIA_FC16_FIELD(c5bx_0708_poll_seen)==0u &&
        !THERMIA_FC16_FIELD(c5bb_alarm_read_used) &&
        uint32_t(now_ms-THERMIA_FC16_FIELD(write_arm_ms))<=105000UL &&
        THERMIA_FC16_FIELD(main01_m6_session_state)==2u &&
        THERMIA_FC16_FIELD(main01_m6_session_epoch)==THERMIA_FC16_FIELD(write_arm_ms) &&
        THERMIA_FC16_FIELD(write_active) && THERMIA_FC16_FIELD(write_stage)==40u &&
        THERMIA_FC16_FIELD(s92_rejoin_approved) &&
        THERMIA_FC16_FIELD(c5bo_peer_native_reply_seen)==0u &&
        THERMIA_FC16_FIELD(s92_v5_crc_shadow_disagreements)==0u &&
        THERMIA_FC16_FIELD(s92_v5_ambiguous_count)==0u &&
        THERMIA_FC16_FIELD(write_runtime_unknown_fc16_count)==0u &&
        THERMIA_FC16_FIELD(write_runtime_unknown_fc03_count)==0u &&
        THERMIA_FC16_FIELD(write_peer_fc17_count)==0u &&
        THERMIA_FC16_FIELD(write_peer_fc16_ack_count)==0u &&
        THERMIA_FC16_FIELD(thermia_parser_resync_count)==THERMIA_FC16_FIELD(write_resync_baseline) &&
        THERMIA_FC16_FIELD(thermia_rx_buffer_drop_count)==THERMIA_FC16_FIELD(write_drop_baseline);
      // WU11 RC04: owned alarm refresh is independent of the startup route.
      // A single real selector TX, the same accepted M6 epoch, known payload,
      // and the original runtime owner are required. No passive RX grant.
      const uint32_t alarm_ack_epoch=THERMIA_FC16_FIELD(write_arm_ms);
      const bool w2r97_owned_alarm_ack =
        local_085f_known && s92_runtime_fc16_owner &&
        THERMIA_FC16_FIELD(w2r97_alarm_read_state)==2u && alarm_ack_epoch!=0u &&
        THERMIA_FC16_FIELD(w2r97_alarm_read_epoch)==alarm_ack_epoch &&
        THERMIA_FC16_FIELD(w2r97_alarm_read_attempt_epoch)==alarm_ack_epoch &&
        THERMIA_FC16_FIELD(w2r97_alarm_read_tx_ms)!=0u &&
        uint32_t(now_ms-THERMIA_FC16_FIELD(w2r97_alarm_read_tx_ms))<=15000u &&
        THERMIA_FC16_FIELD(native_stamp_since_floor)(THERMIA_FC16_FIELD(w2r97_alarm_read_tx_ms),THERMIA_FC16_FIELD(native_session_order_floor),now_ms) &&
        THERMIA_FC16_FIELD(main01_m6_session_state)==5u && THERMIA_FC16_FIELD(write_config_synced) &&
        THERMIA_FC16_FIELD(native_session_identity)(alarm_ack_epoch,THERMIA_FC16_FIELD(main01_m6_session_epoch),THERMIA_FC16_FIELD(main01_native_accepted_epoch),THERMIA_FC16_FIELD(main01_cm930_shadow_epoch),THERMIA_FC16_FIELD(main01_cm930_shadow_version)) &&
        (THERMIA_FC16_FIELD(main01_cm930_shadow_state)==1u || THERMIA_FC16_FIELD(main01_cm930_shadow_state)==2u) &&
        !THERMIA_FC16_FIELD(w2r36_abort_latched) && !THERMIA_FC16_FIELD(svc32_peer_latched) &&
        !THERMIA_FC16_FIELD(write_recovery_in_progress) && !THERMIA_FC16_FIELD(write_hot_rejoin_in_progress) &&
        !THERMIA_FC16_FIELD(write_hot_rejoin_wait_runtime) &&
        !(THERMIA_FC16_FIELD(write_resume_started) && !THERMIA_FC16_FIELD(write_resume_done)) &&
        THERMIA_FC16_FIELD(c5bo_peer_native_reply_seen)==0u &&
        THERMIA_FC16_FIELD(native_bus_counters_clean)(THERMIA_FC16_FIELD(thermia_parser_resync_count),THERMIA_FC16_FIELD(write_resync_baseline),THERMIA_FC16_FIELD(thermia_rx_buffer_drop_count),THERMIA_FC16_FIELD(write_drop_baseline),THERMIA_FC16_FIELD(s92_v5_crc_shadow_disagreements),THERMIA_FC16_FIELD(s92_v5_ambiguous_count));
      // NATIVE_ALARM: preserve legacy explicit contexts; additionally
      // permit only the physically anchored bounded retained path.
      const bool native_alarm_085f_explicit_context =
        local_085f_known &&
        (w2r97_owned_alarm_ack || c5db_retained_alarm_transport || c5df_alarm_transport ||
         THERMIA_FC16_FIELD(write_tx_used) ||
         THERMIA_FC16_FIELD(write_recovery_in_progress) ||
         THERMIA_FC16_FIELD(write_hot_rejoin_in_progress) ||
         THERMIA_FC16_FIELD(write_hot_rejoin_wait_runtime) ||
         (THERMIA_FC16_FIELD(write_resume_started) && !THERMIA_FC16_FIELD(write_resume_done)));

      const bool native_alarm_085f_stable_retained_no_context =
        local_085f_known && !native_alarm_085f_explicit_context;
      const bool s92_runtime_known_shape =
        native_alarm_085f_explicit_context ||
        (st==0x07D0 && ct==19) ||
        (st==0x07E4 && ct==17) ||
        (st==0x07F8 && ct==17) ||
        (st==0x080C && ct==18) ||
        (st==0x0820 && ct==18) ||
        (st==0x0848 && ct==23) ||
        (st==0x0864 && ct==4) ||
        runtime_ack_0870_owned ||
        (st==0x0884 && ct==60);
      const bool local_runtime_ack_proven =
        c5db_retained_alarm_transport || c5df_alarm_transport ||
        (s92_runtime_fc16_owner && s92_runtime_known_shape) ||
        c5al_0870_candidate || c5co_0870_info_followup ||
        (c5co_0870_retransmit && THERMIA_FC16_FIELD(write_active) &&
         THERMIA_FC16_FIELD(write_stage)==40 && THERMIA_FC16_FIELD(s92_rejoin_approved) &&
         THERMIA_FC16_FIELD(main01_m6_session_epoch)==THERMIA_FC16_FIELD(write_arm_ms) &&
         (now_ms-THERMIA_FC16_FIELD(write_arm_ms))<=55000UL &&
         THERMIA_FC16_FIELD(write_write_state)==0 && !THERMIA_FC16_FIELD(write_pending_valid) &&
         THERMIA_FC16_FIELD(write_dirty_mask)==0 &&
         THERMIA_FC16_FIELD(write_peer_fc17_count)==0 && THERMIA_FC16_FIELD(write_peer_fc16_ack_count)==0 &&
         THERMIA_FC16_FIELD(thermia_parser_resync_count)==THERMIA_FC16_FIELD(write_resync_baseline) &&
         THERMIA_FC16_FIELD(thermia_rx_buffer_drop_count)==THERMIA_FC16_FIELD(write_drop_baseline));
       if (st==0x0884u && ct==60u && !s92_runtime_fc16_owner &&
           THERMIA_FC16_FIELD(main01_m6_session_state)==2u &&
           THERMIA_FC16_FIELD(write_active) && THERMIA_FC16_FIELD(write_stage)==40u &&
           (THERMIA_FC16_FIELD(write_fc16_seen)==1u || (THERMIA_FC16_FIELD(write_fc16_seen)%16u)==0u))
         ESP_LOGW("thermia_write",
            "[SVC6F5] 0884_OFFER_ROLE_DENIED role=%u roleEpochOK=%u retainedProof=%u alarmProof=%u poll0708=%u 085fAck=%u trialUsed=%u trialEpochOK=%u userScoped=%u peer=%u resyncDelta=%u NO_TX",
            unsigned(THERMIA_FC16_FIELD(svc6f5_entry_role)),unsigned(THERMIA_FC16_FIELD(svc6f5_entry_epoch)==THERMIA_FC16_FIELD(write_arm_ms)),
            unsigned(svc6f5_retained_first),unsigned(svc6f5_alarm_first),
           unsigned(THERMIA_FC16_FIELD(c5bx_0708_poll_seen)),unsigned(THERMIA_FC16_FIELD(write_runtime_085f_acked)),
           unsigned(THERMIA_FC16_FIELD(w2r33_trial_used)),unsigned(THERMIA_FC16_FIELD(w2r33_trial_epoch)==THERMIA_FC16_FIELD(write_arm_ms)),
           unsigned(THERMIA_FC16_FIELD(svc6_hj_monitoring) && THERMIA_FC16_FIELD(svc6_hj_epoch)==THERMIA_FC16_FIELD(write_arm_ms)),
           unsigned(THERMIA_FC16_FIELD(c5bo_peer_native_reply_seen)),
           unsigned(THERMIA_FC16_FIELD(thermia_parser_resync_count)-THERMIA_FC16_FIELD(write_resync_baseline)));
       if (s92_runtime_known_shape && !s92_runtime_fc16_owner &&
           (THERMIA_FC16_FIELD(write_fc16_seen)==1 || (THERMIA_FC16_FIELD(write_fc16_seen)%16U)==0)) {
        ESP_LOGE("thermia_write",
          "\033[38;5;130m[FIX32] RUNTIME_FC16_NO_OWNER start=%04X count=%u "
          "coldExport=%u m6state=%u stage=%u rxOnly=1 NO_ACK DE_LOW\033[0m",
          unsigned(st),unsigned(ct),unsigned(s92_runtime_full_export),
          unsigned(THERMIA_FC16_FIELD(main01_m6_session_state)),unsigned(THERMIA_FC16_FIELD(write_stage)));
      }

      // C5CP: one bounded, order-independent transport decision for
      // ordinary, actually controller-offered native runtime FC16.
      // INFO/identity never imply M6 ownership or CURRENT freshness.
      // Special 0884/60, 085F and cold/config phase paths retain
      // their original guards. No new UART/DE owner exists.
      // C5CV: one shared TX owner for a verified OEM export
      // *response slot*, never an unsolicited request or a
      // controller-authentication substitute. Default disabled.
      const bool c5cv_export_reply_shape =
        (st==0x042Eu && ct==15u) ||
          (st==0x0442u && ct==13u) ||
          (st==0x0456u && ct==12u) ||
          (st==0x046Au && ct==18u) ||
          (st==0x047Eu && ct==19u) ||
          (st==0x0492u && (ct==9u || ct==11u)) ||
          (st==0x04A6u && ct==13u) ||
          (st==0x04BAu && ct==22u) ||
          (st==0x04D8u && ct==27u) ||
          (st==0x04F6u && ct==14u) ||
          (st==0x050Au && ct==19u) ||
          (st==0x051Eu && (ct==9u || ct==10u)) ||
          (st==0x0532u && ct==18u) ||
          (st==0x0546u && ct==20u) ||
          (st==0x055Au && ct==33u) ||
          (st==0x057Bu && ct==33u) ||
          (st==0x059Cu && ct==33u) ||
          (st==0x05BDu && ct==33u) ||
          (st==0x05DEu && ct==33u) ||
          (st==0x05FFu && ct==33u) ||
          (st==0x0620u && ct==33u) ||
          (st==0x0641u && ct==33u) ||
          (st==0x0662u && ct==33u) ||
          (st==0x0683u && ct==33u) ||
          (st==0x06A4u && ct==33u) ||
          (st==0x06C5u && ct==33u) ||
          (st==0x06EAu && ct==7u) ||
          (st==0x06F1u && ct==3u) ||
          (st==0x06F4u && ct==19u);
      const bool c5cv_export_scope =
        ::thermia_clean::native_build_policy::retained_export_transport &&
        THERMIA_FC16_FIELD(c5cv_export_auto_epoch)!=0u &&
        THERMIA_FC16_FIELD(c5cv_export_auto_epoch)==THERMIA_FC16_FIELD(write_arm_ms) &&
        THERMIA_FC16_FIELD(c5bo_peer_native_reply_seen)==0u &&
        THERMIA_FC16_FIELD(main01_m6_session_state)==2u &&
        THERMIA_FC16_FIELD(thermia_last_s02_ms)!=0 &&
        (now_ms-THERMIA_FC16_FIELD(thermia_last_s02_ms))<=5000UL;
      const uint8_t c5cp_role =
        c5cn_info_bit ? 1u :
        (c5di_qualified_retained_runtime() && c5cv_export_reply_shape) ? 5u :
        (c5cv_export_scope && c5cv_export_reply_shape) ? 4u :
        ((st==0x07F8 && ct==17) || (st==0x0820 && ct==18) ||
         (st==0x0848 && ct==23) || (st==0x0870 && ct==17)) ? 2u :
        (st==0x0864 && ct==4) ? 3u : 0u;
      const bool c5cp_shape_ok = c5cp_role!=0u &&
        bc==uint8_t(ct*2u) && bytes.size()==size_t(9u+2u*ct);
      const bool c5cp_scope=c5cp_retained_transport_scope();
      const bool svc6f8_late_07f8_offer=
        st==0x07F8u && ct==17u &&
        THERMIA_FC16_FIELD(main01_m6_session_state)==2u &&
        THERMIA_FC16_FIELD(write_arm_ms)!=0u && now_ms>=THERMIA_FC16_FIELD(write_arm_ms) &&
        (now_ms-THERMIA_FC16_FIELD(write_arm_ms))>55000UL &&
        svc6f8_manual_phase_lease();
      const bool svc6f8_late_07f8_budget=
        !svc6f8_late_07f8_offer ||
        THERMIA_FC16_FIELD(svc6f8_late_07f8_ack_epoch)!=THERMIA_FC16_FIELD(write_arm_ms) ||
        THERMIA_FC16_FIELD(svc6f8_late_07f8_ack_count)<2u;
      const bool c5dg_alarm_identity_offer =
        c5cp_shape_ok && st==0x0864u && ct==4u &&
        THERMIA_FC16_FIELD(main01_m6_session_state)==2u &&
        THERMIA_FC16_FIELD(c5dg_alarm_identity_ack_epoch)!=THERMIA_FC16_FIELD(write_arm_ms) &&
        c5df_alarm_transport_lease();
      // FIX9: post-0884 07F8 is never an early manual
      // handshake ACK. Before first physical 0884, capture
      // and return RX-only, with no fallthrough to other
      // pre-existing runtime ACK branches. Automatic and
      // retained-owner paths are not affected.
      const bool svc6f9_manual_pre0884_07f8_block =
        st==0x07F8u && ct==17u &&
        THERMIA_FC16_FIELD(svc6_hj_used) && THERMIA_FC16_FIELD(svc6_hj_monitoring) &&
        THERMIA_FC16_FIELD(svc6_hj_epoch)==THERMIA_FC16_FIELD(write_arm_ms) &&
        // Before first 085F the typed role is still zero.
        // A fresh user/W2R33 trial already scopes this gate.
        THERMIA_FC16_FIELD(w2r33_trial_used) &&
        THERMIA_FC16_FIELD(w2r33_trial_epoch)==THERMIA_FC16_FIELD(write_arm_ms) &&
        THERMIA_FC16_FIELD(write_active) && THERMIA_FC16_FIELD(write_stage)==40u &&
        THERMIA_FC16_FIELD(main01_m6_session_state)==2u &&
        THERMIA_FC16_FIELD(main01_m6_session_epoch)==THERMIA_FC16_FIELD(write_arm_ms) &&
        THERMIA_FC16_FIELD(c5cg_first_0884_ack_epoch)!=THERMIA_FC16_FIELD(write_arm_ms);
      // FIX15: LOCAL XTR FIX14 LIVE 00:03:30 proved ONE exact
      // controller-offered 07E4/17 ACK, then repeatedly offered
      // 07F8/17 at ~2s intervals while 085F/0884 were absent.
      // Existing FIX9 RX-only gate prevented any continuation.
      // Test exactly two valid offered 07F8 reply slots, each
      // after that SAME-EPOCH PHYSICAL 07E4 receipt and within
      // 15s of it. A transport ACK never makes an owner or a
      // 085F role. The experiment is enabled ONLY by the
      // user's one-shot FIX15 button; no automatic TX grant.
      // FIX16 / XTR LIVE FIX15 00:16:27-00:17:12:
      // 07F8/17 repeated ~2s but no same-epoch 07E4 was
      // offered. The FIX15 anchor was an experimental
      // sequencing assumption, not an OEM-proven prerequisite.
      // Test just ONE exact controller-offered 07F8 before
      // 085F/0884 without that anchor, in the first 15s
      // after an explicitly armed fresh user one-shot.
      // All original CRC, peer, idle, epoch, DE/UART checks
      // remain in the single common permission below.
      // Do NOT mint an 085F role, owner or INFO freshness.
      const bool svc6f16_no_anchor_first_07f8 =
        svc6f9_manual_pre0884_07f8_block &&
        THERMIA_FC16_FIELD(svc6f15_07e4_ack_epoch)!=THERMIA_FC16_FIELD(write_arm_ms) &&
        THERMIA_FC16_FIELD(svc6_hj_start_ms)!=0u &&
        now_ms>=THERMIA_FC16_FIELD(svc6_hj_start_ms) &&
        (now_ms-THERMIA_FC16_FIELD(svc6_hj_start_ms))<=15000UL &&
        (THERMIA_FC16_FIELD(svc6f15_early_07f8_ack_epoch)!=THERMIA_FC16_FIELD(write_arm_ms) ||
         THERMIA_FC16_FIELD(svc6f15_early_07f8_ack_count)==0u);
      const bool svc6f15_anchored_07f8_window =
        THERMIA_FC16_FIELD(svc6f15_07e4_ack_epoch)==THERMIA_FC16_FIELD(write_arm_ms) &&
        THERMIA_FC16_FIELD(svc6f15_07e4_ack_ms)!=0u &&
        now_ms>=THERMIA_FC16_FIELD(svc6f15_07e4_ack_ms) &&
        (now_ms-THERMIA_FC16_FIELD(svc6f15_07e4_ack_ms))<=15000UL;
      const bool svc6f15_pre0884_07f8_reply =
        svc6f9_manual_pre0884_07f8_block &&
        c5cp_shape_ok &&
        (svc6f15_anchored_07f8_window ||
         svc6f16_no_anchor_first_07f8) &&
        (THERMIA_FC16_FIELD(svc6f15_early_07f8_ack_epoch)!=THERMIA_FC16_FIELD(write_arm_ms) ||
         THERMIA_FC16_FIELD(svc6f15_early_07f8_ack_count)<2u) &&
        THERMIA_FC16_FIELD(svc6f5_entry_role)==0u &&
        THERMIA_FC16_FIELD(write_runtime_085f_acked)==0u &&
        c5cp_retained_transport_context() &&
        THERMIA_FC16_FIELD(s92_rejoin_approved) &&
        THERMIA_FC16_FIELD(c5bo_peer_native_reply_seen)==0u &&
        THERMIA_FC16_FIELD(s92_v5_crc_shadow_disagreements)==0u &&
        THERMIA_FC16_FIELD(s92_v5_ambiguous_count)==0u &&
        THERMIA_FC16_FIELD(thermia_parser_resync_count)==THERMIA_FC16_FIELD(write_resync_baseline) &&
        THERMIA_FC16_FIELD(thermia_rx_buffer_drop_count)==THERMIA_FC16_FIELD(write_drop_baseline) &&
        THERMIA_FC16_FIELD(write_runtime_unknown_fc16_count)==0u &&
        THERMIA_FC16_FIELD(write_runtime_unknown_fc03_count)==0u &&
        THERMIA_FC16_FIELD(write_peer_fc17_count)==0u &&
        THERMIA_FC16_FIELD(write_peer_fc16_ack_count)==0u &&
        THERMIA_FC16_FIELD(thermia_last_valid_frame_ms)!=0u &&
        (now_ms-THERMIA_FC16_FIELD(thermia_last_valid_frame_ms))<=1500UL &&
        !THERMIA_FC16_FIELD(write_tx_used) && !THERMIA_FC16_FIELD(write_resume_started) &&
        !THERMIA_FC16_FIELD(write_recovery_in_progress) &&
        !THERMIA_FC16_FIELD(write_hot_rejoin_in_progress) &&
        !THERMIA_FC16_FIELD(write_pending_valid) && THERMIA_FC16_FIELD(write_write_state)==0u &&
        THERMIA_FC16_FIELD(write_dirty_mask)==0u &&
        0u==0u && THERMIA_FC16_FIELD(exp379_dirty_mask)==0u &&
        !false && !false;
      if (svc6f9_manual_pre0884_07f8_block &&
          !svc6f15_pre0884_07f8_reply) {
        ESP_LOGW("thermia_write",
          "[SVC6F16] PRE0884_REAL07F8_RX_ONLY epoch=%u earlyAck=%u/2 anchor=%u role=%u NO_ACK DE_LOW",
          unsigned(THERMIA_FC16_FIELD(write_arm_ms)),
          unsigned(THERMIA_FC16_FIELD(svc6f15_early_07f8_ack_epoch)==THERMIA_FC16_FIELD(write_arm_ms)?
            THERMIA_FC16_FIELD(svc6f15_early_07f8_ack_count):0u),
          unsigned(THERMIA_FC16_FIELD(svc6f15_07e4_ack_epoch)==THERMIA_FC16_FIELD(write_arm_ms)),
          unsigned(THERMIA_FC16_FIELD(svc6f5_entry_role)));
        return;
      }
      // FIX10: OEM 2.1.105 CM930Client/PatchSlave runs as
      // unit 15 and physically answers FC16 in its operation
      // block [2000..]. 07D0/19 and 07E4/17 are controller-
      // offered OPERATION pages, not authorisation handshakes.
      // FIX12: genuine controller retransmissions of 07D0/19
      // are answered through the SAME S92 owner, max eight
      // physical ACKs per manual epoch; no unsolicited TX.
      // FIX18 (LOCAL XTR 00:51:49..00:52:34): after the
      // second PHYSICAL 0884 ACK, controller offered a fresh
      // 07D0/19 which we ACKed, then 07E4/17 every ~2s.
      // The old one-per-epoch 07E4 rule blocked every offer.
      // Admit only ONE additional controller-offered 07E4
      // within 8s of that SAME-EPOCH physically ACKed
      // post-second-0884 07D0. All S92 TX owner/CRC/peer/
      // DE/idle/lease guards below remain unchanged.
      const bool svc6f18_second_round_07e4 =
        st==0x07E4u && ct==17u &&
        THERMIA_FC16_FIELD(write_arm_ms)!=0u &&
        THERMIA_FC16_FIELD(svc6f10_07e4_ack_epoch)==THERMIA_FC16_FIELD(write_arm_ms) &&
        THERMIA_FC16_FIELD(svc6f4_second_0884_epoch)==THERMIA_FC16_FIELD(write_arm_ms) &&
        THERMIA_FC16_FIELD(svc6f18_second_07e4_ack_epoch)!=THERMIA_FC16_FIELD(write_arm_ms) &&
        THERMIA_FC16_FIELD(svc6f12_second_0884_ms)!=0u &&
        THERMIA_FC16_FIELD(svc6f18_post_second_07d0_ms)!=0u &&
        THERMIA_FC16_FIELD(svc6f18_post_second_07d0_ms)>THERMIA_FC16_FIELD(svc6f12_second_0884_ms) &&
        now_ms>=THERMIA_FC16_FIELD(svc6f18_post_second_07d0_ms) &&
        now_ms-THERMIA_FC16_FIELD(svc6f18_post_second_07d0_ms)<=8000UL;
      const bool svc6f10_oem_operation_after_0884 =
        c5cp_shape_ok &&
        ((st==0x07D0u && ct==19u &&
          (THERMIA_FC16_FIELD(c5ch_first_07d0_ack_epoch)!=THERMIA_FC16_FIELD(write_arm_ms) ||
           (THERMIA_FC16_FIELD(svc6f4_second_0884_epoch)==THERMIA_FC16_FIELD(write_arm_ms) &&
            THERMIA_FC16_FIELD(svc6f12_07d0_repeat_epoch)==THERMIA_FC16_FIELD(write_arm_ms) &&
            THERMIA_FC16_FIELD(svc6f12_07d0_ack_count)<8u))) ||
         (st==0x07E4u && ct==17u &&
          (THERMIA_FC16_FIELD(svc6f10_07e4_ack_epoch)!=THERMIA_FC16_FIELD(write_arm_ms) ||
           svc6f18_second_round_07e4))) &&
        svc6f8_manual_phase_lease() &&
        THERMIA_FC16_FIELD(main01_m6_session_state)==2u &&
        THERMIA_FC16_FIELD(c5bo_peer_native_reply_seen)==0u &&
        THERMIA_FC16_FIELD(s92_v5_crc_shadow_disagreements)==0u &&
        THERMIA_FC16_FIELD(s92_v5_ambiguous_count)==0u &&
        THERMIA_FC16_FIELD(thermia_parser_resync_count)==THERMIA_FC16_FIELD(write_resync_baseline) &&
        THERMIA_FC16_FIELD(thermia_rx_buffer_drop_count)==THERMIA_FC16_FIELD(write_drop_baseline) &&
        THERMIA_FC16_FIELD(write_runtime_unknown_fc16_count)==0u &&
        THERMIA_FC16_FIELD(write_runtime_unknown_fc03_count)==0u &&
        THERMIA_FC16_FIELD(write_peer_fc17_count)==0u &&
        THERMIA_FC16_FIELD(write_peer_fc16_ack_count)==0u &&
        THERMIA_FC16_FIELD(thermia_last_valid_frame_ms)!=0u &&
        (now_ms-THERMIA_FC16_FIELD(thermia_last_valid_frame_ms))<=1500UL &&
        !THERMIA_FC16_FIELD(write_tx_used) && !THERMIA_FC16_FIELD(write_resume_started) &&
        !THERMIA_FC16_FIELD(write_recovery_in_progress) &&
        !THERMIA_FC16_FIELD(write_hot_rejoin_in_progress) &&
        !THERMIA_FC16_FIELD(write_pending_valid) && THERMIA_FC16_FIELD(write_write_state)==0u &&
        THERMIA_FC16_FIELD(write_dirty_mask)==0u &&
        0u==0u && THERMIA_FC16_FIELD(exp379_dirty_mask)==0u &&
        !false && !false;
      // Once a manual FIX10 trial has physically ACKed an
      // operation page, do not fall back to the generic C5CP
      // scope for a second copy of that same offer.
      const bool svc6f10_manual_duplicate_operation =
        svc6f8_manual_phase_lease() &&
        ((st==0x07D0u && ct==19u &&
          THERMIA_FC16_FIELD(c5ch_first_07d0_ack_epoch)==THERMIA_FC16_FIELD(write_arm_ms) &&
          (THERMIA_FC16_FIELD(svc6f4_second_0884_epoch)!=THERMIA_FC16_FIELD(write_arm_ms) ||
           THERMIA_FC16_FIELD(svc6f12_07d0_ack_count)>=8u)) ||
         (st==0x07E4u && ct==17u &&
          THERMIA_FC16_FIELD(svc6f10_07e4_ack_epoch)==THERMIA_FC16_FIELD(write_arm_ms) &&
          !(svc6f18_second_round_07e4 &&
            svc6f10_oem_operation_after_0884)));
      if (svc6f10_manual_duplicate_operation) {
        ESP_LOGW("thermia_write",
          "[SVC6F12] OEM_OPERATION_BUDGET_EXHAUSTED_OR_07E4_DUPLICATE page=%04X/%u NO_TX",
          unsigned(st),unsigned(ct));
        return;
      }
      // FIX13: pre-085F 07D0 uses the SAME physical budget,
      // even when the pre-existing C5CP INFO transport path
      // (not the post-0884 experimental branch) performs TX.
      const bool svc6f13_prefix_context=
        st==0x07D0u && ct==19u &&
        THERMIA_FC16_FIELD(svc6_hj_used) && THERMIA_FC16_FIELD(write_active) &&
        THERMIA_FC16_FIELD(write_stage)==40u &&
        THERMIA_FC16_FIELD(main01_m6_session_state)==2u &&
        THERMIA_FC16_FIELD(write_arm_ms)!=0u &&
        THERMIA_FC16_FIELD(main01_m6_session_epoch)==THERMIA_FC16_FIELD(write_arm_ms) &&
        THERMIA_FC16_FIELD(svc6f5_entry_role)==0u &&
        THERMIA_FC16_FIELD(write_runtime_085f_acked)==0u &&
        ((THERMIA_FC16_FIELD(svc6_hj_preflight) && THERMIA_FC16_FIELD(svc6f6_manual_recovery_pending)) ||
         (THERMIA_FC16_FIELD(w2r33_trial_used) &&
          THERMIA_FC16_FIELD(w2r33_trial_epoch)==THERMIA_FC16_FIELD(write_arm_ms)));
      const bool svc6f13_prefix_budget=
        !svc6f13_prefix_context ||
        THERMIA_FC16_FIELD(svc6f13_pre085f_07d0_count)<8u;
#if defined(THERMIA_FC16_MIGRATION_BODY)
      // Credit exact owned read receipts on either existing ACK branch.
      const auto svc28_credit_owned_read_receipt = [&]() {
#else
      // DEV044: both existing ACK branches close the same scoped transaction.
      const auto svc44_commit_service_receipt = [&]() {
#endif
        const auto svc52_credit_optimum=[&]() {
#if defined(THERMIA_FC16_MIGRATION_BODY)
          if(st!=0x0492u || ct!=11u || bc!=22u || bytes.size()!=31u)return;
#else
          if(bc!=22u || bytes.size()!=31u)return;
          ::thermia_clean::read_transaction::commit_owned_receipt({st,ct},{0x0492u,11u},[&](){
#endif
          THERMIA_FC16_FIELD(native_owned_page_credit)(THERMIA_FC16_FIELD(write_arm_ms),millis(),bytes.data(),11u,THERMIA_FC16_FIELD(native_service_owned_metadata)[0][0],THERMIA_FC16_FIELD(native_service_owned_metadata)[1][0],(THERMIA_FC16_FIELD(native_service_owned_words).data()+0u));
#if !defined(THERMIA_FC16_MIGRATION_BODY)
          });
#endif
        };
        const auto svc54_credit_defrost=[&]() {
#if defined(THERMIA_FC16_MIGRATION_BODY)
          if(st!=0x047Eu || ct!=19u || bc!=38u || bytes.size()!=47u)return;
#else
          if(bc!=38u || bytes.size()!=47u)return;
          ::thermia_clean::read_transaction::commit_owned_receipt({st,ct},{0x047Eu,19u},[&](){
#endif
          THERMIA_FC16_FIELD(native_owned_page_credit)(THERMIA_FC16_FIELD(write_arm_ms),millis(),bytes.data(),19u,THERMIA_FC16_FIELD(native_service_owned_metadata)[0][1],THERMIA_FC16_FIELD(native_service_owned_metadata)[1][1],(THERMIA_FC16_FIELD(native_service_owned_words).data()+11u));
#if !defined(THERMIA_FC16_MIGRATION_BODY)
          });
#endif
        };
        const auto svc55_credit_aux=[&]() {
#if defined(THERMIA_FC16_MIGRATION_BODY)
          if(st!=0x0456u || ct!=12u || bc!=24u || bytes.size()!=33u)return;
#else
          if(bc!=24u || bytes.size()!=33u)return;
          ::thermia_clean::read_transaction::commit_owned_receipt({st,ct},{0x0456u,12u},[&](){
#endif
          THERMIA_FC16_FIELD(native_owned_page_credit)(THERMIA_FC16_FIELD(write_arm_ms),millis(),bytes.data(),12u,THERMIA_FC16_FIELD(native_service_owned_metadata)[0][2],THERMIA_FC16_FIELD(native_service_owned_metadata)[1][2],(THERMIA_FC16_FIELD(native_service_owned_words).data()+30u));
#if !defined(THERMIA_FC16_MIGRATION_BODY)
          });
#endif
        };
        const auto svc57_credit_cal=[&]() {
#if defined(THERMIA_FC16_MIGRATION_BODY)
          if(st!=0x046Au || ct!=18u || bc!=36u || bytes.size()!=45u)return;
#else
          if(bc!=36u || bytes.size()!=45u)return;
          ::thermia_clean::read_transaction::commit_owned_receipt({st,ct},{0x046Au,18u},[&](){
#endif
          THERMIA_FC16_FIELD(native_owned_page_credit)(THERMIA_FC16_FIELD(write_arm_ms),millis(),bytes.data(),18u,THERMIA_FC16_FIELD(native_service_owned_metadata)[0][3],THERMIA_FC16_FIELD(native_service_owned_metadata)[1][3],(THERMIA_FC16_FIELD(native_service_owned_words).data()+42u));
#if !defined(THERMIA_FC16_MIGRATION_BODY)
          });
#endif
        };
        const auto svc58_credit_install=[&]() {
#if defined(THERMIA_FC16_MIGRATION_BODY)
          if(st!=0x0532u || ct!=18u || bc!=36u || bytes.size()!=45u)return;
#else
          if(bc!=36u || bytes.size()!=45u)return;
          ::thermia_clean::read_transaction::commit_owned_receipt({st,ct},{0x0532u,18u},[&](){
#endif
          THERMIA_FC16_FIELD(native_owned_page_credit)(THERMIA_FC16_FIELD(write_arm_ms),millis(),bytes.data(),18u,THERMIA_FC16_FIELD(native_service_owned_metadata)[0][4],THERMIA_FC16_FIELD(native_service_owned_metadata)[1][4],(THERMIA_FC16_FIELD(native_service_owned_words).data()+60u));
#if !defined(THERMIA_FC16_MIGRATION_BODY)
          });
#endif
        };
        if(config_ack_owner_code==15 && svc28_ack_owner){svc52_credit_optimum();svc54_credit_defrost();svc55_credit_aux();svc57_credit_cal();svc58_credit_install();}
#if !defined(THERMIA_FC16_MIGRATION_BODY) || defined(THERMIA_SERVICE_MIGRATION)
        if(config_ack_owner_code!=14 || THERMIA_FC16_FIELD(svc13_state)!=3u)return;
        // Exact scoped controller page plus successful physical ACK; no transport-only success.
        const uint16_t desired=THERMIA_FC16_FIELD(svc15_target);
        const unsigned word=THERMIA_FC16_FIELD(svc43_word)(THERMIA_FC16_FIELD(svc36_offset));
        const bool heating=THERMIA_FC16_FIELD(svc48_is_current)(THERMIA_FC16_FIELD(svc36_offset));
        const bool cooling=THERMIA_FC16_FIELD(svc43_page)(THERMIA_FC16_FIELD(svc36_offset))==0x0442u;
        const bool optimum=THERMIA_FC16_FIELD(svc52_is_optimum)(THERMIA_FC16_FIELD(svc36_offset));
        const bool defrost=THERMIA_FC16_FIELD(svc54_is_defrost)(THERMIA_FC16_FIELD(svc36_offset));
        const bool auxiliary=THERMIA_FC16_FIELD(svc55_is_aux)(THERMIA_FC16_FIELD(svc36_offset));
        const bool calibration=THERMIA_FC16_FIELD(svc57_is_cal)(THERMIA_FC16_FIELD(svc36_offset));
        const bool installation=THERMIA_FC16_FIELD(svc58_is_install)(THERMIA_FC16_FIELD(svc36_offset));
        const auto receipt=::thermia_clean::service_adapter::classify(
          THERMIA_FC16_FIELD(svc36_offset),desired,st,ct,bytes,THERMIA_FC16_FIELD(svc13_snapshot));
        if(receipt.result==::thermia_clean::service_adapter::Receipt::InvalidGeometry)return;
        const auto& received=receipt.words;
        const uint16_t actual=receipt.actual;
        const bool others=receipt.others;
        const bool coupled=receipt.result==::thermia_clean::service_adapter::Receipt::Coupled;
        if((receipt.result==::thermia_clean::service_adapter::Receipt::Exact || coupled) && THERMIA_FC16_FIELD(svc13_state)==3u &&
           THERMIA_FC16_FIELD(svc13_tx_pages)==1u) {
          THERMIA_FC16_FIELD(svc13_state)=7u;
          THERMIA_FC16_FIELD(svc13_stage_ms)=millis();
          THERMIA_FC16_FIELD(svc15_last_start_ms)=THERMIA_FC16_FIELD(svc13_stage_ms)?THERMIA_FC16_FIELD(svc13_stage_ms):1u;
          // Exact controller page plus flushed ACK is fresh owned source.
          // No AUTO read-cycle or continuity credit is manufactured here.
          if(optimum)svc52_credit_optimum();
          if(defrost)svc54_credit_defrost();
          if(auxiliary)svc55_credit_aux();
          if(calibration)svc57_credit_cal();
          if(installation)svc58_credit_install();
          if(!heating && !optimum && !defrost && !auxiliary && !calibration && !installation) {
            THERMIA_FC16_FIELD(svc8_0410_owned_ack_ms)=THERMIA_FC16_FIELD(svc13_stage_ms)?THERMIA_FC16_FIELD(svc13_stage_ms):1u;
            THERMIA_FC16_FIELD(svc8_0410_owned_ack_epoch)=THERMIA_FC16_FIELD(write_arm_ms);
          }
          THERMIA_FC16_OBJECT(svc13_trial_status).publish_state(coupled?
            "COMPLETE / POSITIVE / controller confirmed Cooling Flow and raised Start Flow; exact FC16 + ACK; NO RETRY":
            "COMPLETE / POSITIVE / controller-confirmed Service setting; exact FC16 + ACK; check panel; NO RETRY");
          if(installation) {
            switch(THERMIA_FC16_FIELD(svc36_offset)){
              case 140u: THERMIA_FC16_OBJECT(svc58_log_interval).publish_state(float(actual));break;
              case 121u: {const char* o[]={"Off","On"};if(actual<2u)THERMIA_FC16_OBJECT(svc58_pool).publish_state(o[actual]);}break;
              case 122u: {const char* o[]={"Off","Heating Curve","Constant Temperature"};if(actual<3u)THERMIA_FC16_OBJECT(svc58_shunt1).publish_state(o[actual]);}break;
              case 123u: {const char* o[]={"Off","Heating Curve","Constant Temperature"};if(actual<3u)THERMIA_FC16_OBJECT(svc58_shunt2).publish_state(o[actual]);}break;
              case 124u: {const char* o[]={"Off","On"};if(actual<2u)THERMIA_FC16_OBJECT(svc58_buffer).publish_state(o[actual]);}break;
              case 125u: {const char* o[]={"Off","On"};if(actual<2u)THERMIA_FC16_OBJECT(svc58_optimum).publish_state(o[actual]);}break;
              case 136u: {const char* o[]={"Off","1 Zone","2 Zones"};if(actual<3u)THERMIA_FC16_OBJECT(svc58_zoning).publish_state(o[actual]);}break;
            }
          } else if(calibration) {
            switch(word){
              case 0u: THERMIA_FC16_OBJECT(svc57_outdoor).publish_state(float(int16_t(actual)));break;
              case 1u: THERMIA_FC16_OBJECT(svc57_system_supply).publish_state(float(int16_t(actual)));break;
              case 2u: THERMIA_FC16_OBJECT(svc57_supply).publish_state(float(int16_t(actual)));break;
              case 3u: THERMIA_FC16_OBJECT(svc57_return).publish_state(float(int16_t(actual)));break;
              case 4u: THERMIA_FC16_OBJECT(svc57_dhw_lower).publish_state(float(int16_t(actual)));break;
              case 5u: THERMIA_FC16_OBJECT(svc57_dhw_upper).publish_state(float(int16_t(actual)));break;
              case 10u: THERMIA_FC16_OBJECT(svc57_eq_tank).publish_state(float(int16_t(actual)));break;
              case 11u: THERMIA_FC16_OBJECT(svc57_buffer).publish_state(float(int16_t(actual)));break;
            }
          } else if(auxiliary) {
            switch(word){
              case 0: {const char* options[]={"Off","Step 1","Step 2","Step 3","Step 4","Step 5","P (potential-free relay)"};if(actual<=6u)THERMIA_FC16_OBJECT(svc55_max_step).publish_state(options[actual]);}break;
              case 1: THERMIA_FC16_OBJECT(svc55_start).publish_state(-15.0f*float(actual));break;
              case 2: THERMIA_FC16_OBJECT(svc55_max_current).publish_state(float(actual));break;
              case 3: THERMIA_FC16_OBJECT(svc55_delay).publish_state(float(actual));break;
              case 11: THERMIA_FC16_OBJECT(svc55_freeze).publish_state(actual==1u);break;
            }
          } else if(defrost) {
            if(word==0u)THERMIA_FC16_OBJECT(svc54_compressor_stop).publish_state(actual==1u);
            else if(word==1u)THERMIA_FC16_OBJECT(svc54_dhw_priority).publish_state(actual==1u);
          } else if(optimum) {
            if(coupled)THERMIA_FC16_OBJECT(svc52_start_flow).publish_state(float(received[0]));
            switch(word){
              case 0u: THERMIA_FC16_OBJECT(svc52_start_flow).publish_state(float(actual));break;
              case 1u: THERMIA_FC16_OBJECT(svc52_idle_flow).publish_state(float(actual));break;
              case 2u: THERMIA_FC16_OBJECT(svc52_max_heat_flow).publish_state(float(actual));break;
              case 4u: THERMIA_FC16_OBJECT(svc52_min_heat_flow).publish_state(float(actual));break;
              case 5u: THERMIA_FC16_OBJECT(svc52_min_dhw_flow).publish_state(float(actual));break;
              case 6u: THERMIA_FC16_OBJECT(svc52_min_cool_flow).publish_state(float(actual));break;
              case 7u: THERMIA_FC16_OBJECT(svc52_min_pool_flow).publish_state(float(actual));break;
              case 8u: THERMIA_FC16_OBJECT(svc52_max_dhw_charge).publish_state(float(actual));break;
              case 9u: THERMIA_FC16_OBJECT(svc52_min_dhw_charge).publish_state(float(actual));break;
            }
          } else if(cooling) {
            switch(word){
              case 5u: THERMIA_FC16_OBJECT(svc48_cool_start).publish_state(5.0f*float(int16_t(actual)));break;
              case 6u: THERMIA_FC16_OBJECT(svc48_cool_stop).publish_state(5.0f*float(int16_t(actual)));break;
              case 7u: THERMIA_FC16_OBJECT(svc48_cool_time).publish_state(float(actual));break;
              case 11u: THERMIA_FC16_OBJECT(svc48_cool_low).publish_state(float(actual)/10.0f);break;
              case 12u: THERMIA_FC16_OBJECT(svc48_cool_high).publish_state(float(actual)/10.0f);break;
              case 10u: THERMIA_FC16_OBJECT(svc48_cool_room).publish_state(actual==1u);break;
            }
          } else if(heating) {
            switch(word){
              case 3u: THERMIA_FC16_OBJECT(svc44_heat_start).publish_state(-5.0f*float(int16_t(actual)));break;
              case 4u: THERMIA_FC16_OBJECT(svc44_heat_stop).publish_state(-5.0f*float(int16_t(actual)));break;
              case 5u: THERMIA_FC16_OBJECT(svc43_startup).publish_state(float(actual));break;
              case 6u: THERMIA_FC16_OBJECT(svc43_heating_time).publish_state(float(actual));break;
            }
          } else if(word==13u)THERMIA_FC16_OBJECT(svc15_041d_start_setting).publish_state(float(actual));
          else {
            switch(word){
              case 14u: THERMIA_FC16_OBJECT(svc38_time_trial).publish_state(float(actual));break;
              case 15u: THERMIA_FC16_OBJECT(svc38_interval_trial).publish_state(float(actual));break;
              case 16u: THERMIA_FC16_OBJECT(svc44_leg_duration).publish_state(float(actual));break;
              case 17u: THERMIA_FC16_OBJECT(svc44_leg_stop).publish_state(float(actual));break;
              case 18u: THERMIA_FC16_OBJECT(svc38_influence_trial).publish_state(float(actual)*5.0f);break;
              case 19u: THERMIA_FC16_OBJECT(svc38_eco_influence_trial).publish_state(float(actual)*5.0f);break;
              case 20u: THERMIA_FC16_OBJECT(svc36_stop_trial_setting).publish_state(float(actual));break;
            }
          }
          if(THERMIA_FC16_FIELD(svc46_epoch)==THERMIA_FC16_FIELD(write_arm_ms))for(unsigned k=0;k<THERMIA_FC16_FIELD(svc46_count);k++) {
            if(THERMIA_FC16_FIELD(svc43_page)(THERMIA_FC16_FIELD(svc46_offsets)[k])!=st)continue;
            bool old_match=true;
            for(unsigned i=0;i<ct;i++)if(THERMIA_FC16_FIELD(svc46_snapshots)[k*22u+i]!=THERMIA_FC16_FIELD(svc13_snapshot)[i])old_match=false;
            if(old_match)for(unsigned i=0;i<ct;i++)THERMIA_FC16_FIELD(svc46_snapshots)[k*22u+i]=received[i];
          }
          if(coupled)ESP_LOGW("thermia_service","[SVC53] COMPLETE_POSITIVE reg=0498 old=%u new=%u OEM_COUPLED_0492=%u->%u other9=unchanged controllerFC16=1 ack=1 noRetry=1",
            unsigned(THERMIA_FC16_FIELD(svc15_original)),unsigned(actual),unsigned(THERMIA_FC16_FIELD(svc13_snapshot)[0]),unsigned(received[0]));
          else ESP_LOGW("thermia_service","[SVC36] COMPLETE_POSITIVE reg=%04X old=%u new=%u pages=1/1 controllerFC16=1 ack=1 other%u=unchanged noRetry=1",
            unsigned(st+word),unsigned(THERMIA_FC16_FIELD(svc15_original)),unsigned(actual),unsigned(ct-1u));
        } else {
          THERMIA_FC16_FIELD(svc13_state)=8u;
          THERMIA_FC16_OBJECT(svc13_trial_status).publish_state(
            "COMPLETE / INCONCLUSIVE / controller page did not exactly confirm edit; check OEM setting / NO RETRY");
          ESP_LOGW("thermia_service","[SVC15] FC16_MISMATCH expected=%u actual=%u others=%u NO_RETRY",
            unsigned(desired),unsigned(actual),unsigned(others));
          for(unsigned i=0;i<ct;i++)if(i!=word && received[i]!=THERMIA_FC16_FIELD(svc13_snapshot)[i])
            ESP_LOGW("thermia_service","[SVC53] UNEXPECTED_RECEIPT_CHANGE reg=%04X before=%u after=%u NO_RETRY",unsigned(st+i),unsigned(THERMIA_FC16_FIELD(svc13_snapshot)[i]),unsigned(received[i]));
        }
#endif
      };
      const bool c5cp_can_reply_native_fc16 =
        c5cp_shape_ok &&
        (c5cp_scope || c5dg_alarm_identity_offer ||
         svc6f10_oem_operation_after_0884 ||
         svc6f15_pre0884_07f8_reply) &&
        svc6f8_late_07f8_budget && svc6f13_prefix_budget;
      // Native transport ledger is committed ONLY after send()
      // succeeds. No first-page marker, INFO mask, previous page,
      // or RUNTIME_ACK token is a prerequisite for ordinary FC16.
      // If the current bounded retained episode owns this
      // ordinary page, it must not fall through into an
      // old independent page/token permission on denial.
      const bool c5cp_retained_fc16_episode =
        c5cp_shape_ok &&
        c5cp_retained_transport_context() &&
        THERMIA_FC16_FIELD(main01_m6_session_state)==2;
      if (c5cp_retained_fc16_episode && !c5cp_can_reply_native_fc16) {
        ESP_LOGW("thermia_write",
          "[C5CP-R1] NATIVE_FC16_SCOPE_DENIED page=%04X/%u NO_ACK DE_LOW",
          unsigned(st),unsigned(ct));
        return;
      }
      if (c5cp_can_reply_native_fc16) {
        uint8_t ack[8]={0x0F,0x10,uint8_t(st>>8),uint8_t(st),
                        uint8_t(ct>>8),uint8_t(ct),0,0};
        const uint16_t crc=crc16_modbus(ack,6);
        ack[6]=uint8_t(crc); ack[7]=uint8_t(crc>>8);
        delay_microseconds_safe(1000);
        if (!::thermia_clean::read_transaction::dispatch_owned_response(
          [&](){return s92_tx_owner_send(ack,sizeof(ack));},
          [&](){
            delay_microseconds_safe(1000);
            THERMIA_FC16_OBJECT(waveshare_rs485_direction).turn_off();
            if (THERMIA_FC16_FIELD(write_runtime_fc16_ack_count)==0)
              THERMIA_FC16_FIELD(c5aw_runtime_first_ack_used)=true;
            if (c5dg_alarm_identity_offer) {
              THERMIA_FC16_FIELD(c5dg_alarm_identity_ack_epoch)=THERMIA_FC16_FIELD(write_arm_ms);
              // FIX4: this time is recorded AFTER physical TX success.
              THERMIA_FC16_FIELD(svc6f4_identity_ack_ms)=millis();
              THERMIA_FC16_FIELD(c5aw_runtime_first_ack_used)=true;
              ESP_LOGE("thermia_write",
                "[C5DG] ALARM_IDENTITY_ACK_TRANSPORT epoch=%u FC16=0864/4 ALARM_ACK_PROVEN INFO_NEXT NO_ACCEPTANCE DE_LOW",
                unsigned(THERMIA_FC16_FIELD(write_arm_ms)));
            }
            if (st==0x07D0 && ct==19)
              THERMIA_FC16_FIELD(c5ch_first_07d0_ack_epoch)=THERMIA_FC16_FIELD(write_arm_ms);
            // FIX15: sole physical sender confirms that the
            // 07E4 anchor really happened in this manual trial.
            if (st==0x07E4u && ct==17u &&
                THERMIA_FC16_FIELD(svc6_hj_used) && THERMIA_FC16_FIELD(svc6_hj_monitoring) &&
                THERMIA_FC16_FIELD(svc6_hj_epoch)==THERMIA_FC16_FIELD(write_arm_ms) &&
                THERMIA_FC16_FIELD(w2r33_trial_used) &&
                THERMIA_FC16_FIELD(w2r33_trial_epoch)==THERMIA_FC16_FIELD(write_arm_ms) &&
                THERMIA_FC16_FIELD(svc6f5_entry_role)==0u &&
                THERMIA_FC16_FIELD(write_runtime_085f_acked)==0u &&
                THERMIA_FC16_FIELD(main01_m6_session_state)==2u) {
              THERMIA_FC16_FIELD(svc6f15_07e4_ack_epoch)=THERMIA_FC16_FIELD(write_arm_ms);
              THERMIA_FC16_FIELD(svc6f15_07e4_ack_ms)=millis()?millis():1u;
              ESP_LOGW("thermia_write",
                "[SVC6F15] 07E4_PHYSICAL_ANCHOR epoch=%u noOwner=1 early07f8Max=2",
                unsigned(THERMIA_FC16_FIELD(write_arm_ms)));
            }
            if (svc6f15_pre0884_07f8_reply) {
              // Physical receipt only, after sole-owner send.
              // In no-anchor mode the first receipt exhausts
              // that mode; any later offers stay RX-only unless
              // a new *physical* 07E4 arrives in this epoch.
              if (svc6f16_no_anchor_first_07f8)
                ESP_LOGW("thermia_write",
                  "[SVC6F16] FIRST_07F8_PHYSICAL_ACK_NO_ANCHOR epoch=%u maxUnanchored=1 noOwner=1 DE_LOW",
                  unsigned(THERMIA_FC16_FIELD(write_arm_ms)));
              if (THERMIA_FC16_FIELD(svc6f15_early_07f8_ack_epoch)!=THERMIA_FC16_FIELD(write_arm_ms)) {
                THERMIA_FC16_FIELD(svc6f15_early_07f8_ack_epoch)=THERMIA_FC16_FIELD(write_arm_ms);
                THERMIA_FC16_FIELD(svc6f15_early_07f8_ack_count)=0u;
              }
              ++THERMIA_FC16_FIELD(svc6f15_early_07f8_ack_count);
              ESP_LOGW("thermia_write",
                "[SVC6F15] PRE0884_07F8_PHYSICAL_ACK epoch=%u count=%u/2 owner=UNPROVEN DE_LOW",
                unsigned(THERMIA_FC16_FIELD(write_arm_ms)),
                unsigned(THERMIA_FC16_FIELD(svc6f15_early_07f8_ack_count)));
            }
            // FIX13: the real 22:58:55 XTR capture had ONE
            // 07D0/19 INFO ACK between new S92 START and the
            // delayed role check, BEFORE any 085F ACK. Count only
            // after a successful physical S92-owner send, in the
            // user-initiated manual epoch. No semantic promotion.
            const bool svc6f13_pre085f_info =
              st==0x07D0u && ct==19u &&
              THERMIA_FC16_FIELD(svc6_hj_used) && THERMIA_FC16_FIELD(write_active) &&
              THERMIA_FC16_FIELD(write_stage)==40u &&
              THERMIA_FC16_FIELD(main01_m6_session_state)==2u &&
              THERMIA_FC16_FIELD(write_arm_ms)!=0u &&
              THERMIA_FC16_FIELD(main01_m6_session_epoch)==THERMIA_FC16_FIELD(write_arm_ms) &&
              THERMIA_FC16_FIELD(svc6f5_entry_role)==0u &&
              THERMIA_FC16_FIELD(write_runtime_085f_acked)==0u &&
              ((THERMIA_FC16_FIELD(svc6_hj_preflight) && THERMIA_FC16_FIELD(svc6f6_manual_recovery_pending)) ||
               (THERMIA_FC16_FIELD(w2r33_trial_used) &&
                THERMIA_FC16_FIELD(w2r33_trial_epoch)==THERMIA_FC16_FIELD(write_arm_ms)));
            if (svc6f13_pre085f_info) {
              if (THERMIA_FC16_FIELD(svc6f13_pre085f_07d0_epoch)!=THERMIA_FC16_FIELD(write_arm_ms)) {
                THERMIA_FC16_FIELD(svc6f13_pre085f_07d0_epoch)=THERMIA_FC16_FIELD(write_arm_ms);
                THERMIA_FC16_FIELD(svc6f13_pre085f_07d0_count)=0u;
              }
              if (THERMIA_FC16_FIELD(svc6f13_pre085f_07d0_count)<8u)
                ++THERMIA_FC16_FIELD(svc6f13_pre085f_07d0_count);
              // FIX12's eight-ACK budget includes physical
              // pre-085F 07D0: do not permit another 'first'.
              if (THERMIA_FC16_FIELD(svc6f12_07d0_repeat_epoch)!=THERMIA_FC16_FIELD(write_arm_ms)) {
                THERMIA_FC16_FIELD(svc6f12_07d0_repeat_epoch)=THERMIA_FC16_FIELD(write_arm_ms);
                THERMIA_FC16_FIELD(svc6f12_07d0_ack_count)=0u;
              }
              if (THERMIA_FC16_FIELD(svc6f12_07d0_ack_count)<8u)
                ++THERMIA_FC16_FIELD(svc6f12_07d0_ack_count);
              ESP_LOGW("thermia_write",
                "[SVC6F13] PRE_085F_07D0_PHYSICAL_ACK epoch=%u prefix=%u total07d0=%u owner=UNPROVEN",
                unsigned(THERMIA_FC16_FIELD(write_arm_ms)),
                unsigned(THERMIA_FC16_FIELD(svc6f13_pre085f_07d0_count)),
                unsigned(THERMIA_FC16_FIELD(svc6f12_07d0_ack_count)));
            }
            if (svc6f10_oem_operation_after_0884) {
              if (st==0x07E4u && ct==17u) {
                THERMIA_FC16_FIELD(svc6f10_07e4_ack_epoch)=THERMIA_FC16_FIELD(write_arm_ms);
                if (svc6f18_second_round_07e4) {
                  THERMIA_FC16_FIELD(svc6f18_second_07e4_ack_epoch)=THERMIA_FC16_FIELD(write_arm_ms);
                  ESP_LOGW("thermia_write",
                    "[SVC6F18] SECOND_ROUND_07E4_PHYSICAL_ACK epoch=%u "
                    "second0884=1 postSecond07D0=1 budget=1/1 "
                    "owner=UNPROVEN DE_LOW",
                    unsigned(THERMIA_FC16_FIELD(write_arm_ms)));
                }
              }
              if (st==0x07D0u && ct==19u) {
                if (THERMIA_FC16_FIELD(svc6f12_07d0_repeat_epoch)!=THERMIA_FC16_FIELD(write_arm_ms)) {
                  THERMIA_FC16_FIELD(svc6f12_07d0_repeat_epoch)=THERMIA_FC16_FIELD(write_arm_ms);
                  THERMIA_FC16_FIELD(svc6f12_07d0_ack_count)=0u;
                }
                ++THERMIA_FC16_FIELD(svc6f12_07d0_ack_count);
                if (THERMIA_FC16_FIELD(svc6f4_second_0884_epoch)==THERMIA_FC16_FIELD(write_arm_ms) &&
                    THERMIA_FC16_FIELD(svc6f12_second_0884_ms)!=0u &&
                    millis()>THERMIA_FC16_FIELD(svc6f12_second_0884_ms)) {
                  THERMIA_FC16_FIELD(svc6f18_post_second_07d0_ms)=millis();
                  ESP_LOGW("thermia_write",
                    "[SVC6F18] SECOND_ROUND_07D0_PHYSICAL_ANCHOR epoch=%u "
                    "07d0Physical=%u/8 owner=UNPROVEN DE_LOW",
                    unsigned(THERMIA_FC16_FIELD(write_arm_ms)),
                    unsigned(THERMIA_FC16_FIELD(svc6f12_07d0_ack_count)));
                }
              }
              ESP_LOGW("thermia_write",
                "[SVC6F12] OEM_OPERATION_REAL_ACK page=%04X/%u epoch=%u "
                "07d0Physical=%u/8 owner=UNPROVEN DE_LOW",
                unsigned(st),unsigned(ct),unsigned(THERMIA_FC16_FIELD(write_arm_ms)),
                unsigned(THERMIA_FC16_FIELD(svc6f12_07d0_ack_count)));
            }
            // FIX8: count only successful physical late 07F8 ACKs;
            // a transport receipt is NEVER semantic acceptance.
            if (svc6f8_late_07f8_offer) {
              if (THERMIA_FC16_FIELD(svc6f8_late_07f8_ack_epoch)!=THERMIA_FC16_FIELD(write_arm_ms)) {
                THERMIA_FC16_FIELD(svc6f8_late_07f8_ack_epoch)=THERMIA_FC16_FIELD(write_arm_ms);
                THERMIA_FC16_FIELD(svc6f8_late_07f8_ack_count)=0u;
              }
              ++THERMIA_FC16_FIELD(svc6f8_late_07f8_ack_count);
              ESP_LOGW("thermia_write",
                "[SVC6F8] LATE_REAL_07F8_ACK_SENT epoch=%u n=%u/2 "
                "firstAge=%ums infoSent=%u owner=UNPROVEN DE_LOW",
                unsigned(THERMIA_FC16_FIELD(write_arm_ms)),
                unsigned(THERMIA_FC16_FIELD(svc6f8_late_07f8_ack_count)),
                unsigned(millis()-THERMIA_FC16_FIELD(svc6f4_first_0884_ms)),
                unsigned(THERMIA_FC16_FIELD(c5ax_info_request_ms)!=0u));
            }
            if (c5cn_info_bit) {
              const uint8_t before=THERMIA_FC16_FIELD(c5ax_info_acked_mask);
              THERMIA_FC16_FIELD(c5ax_info_acked_mask)|=c5cn_info_bit;
              if (before!=0x1Fu && THERMIA_FC16_FIELD(c5ax_info_acked_mask)==0x1Fu)
                ESP_LOGW("thermia_write","[WU11-RC05] INFO_ALL_PHYSICAL_ACKS page=%04X/%u mask=1F epoch=%u m6=%u",
                  unsigned(st),unsigned(ct),unsigned(THERMIA_FC16_FIELD(write_arm_ms)),unsigned(THERMIA_FC16_FIELD(main01_m6_session_state)));
            }
            THERMIA_FC16_FIELD(write_runtime_last_ack_start)=st;
            THERMIA_FC16_FIELD(write_runtime_last_ack_count)=ct;
            THERMIA_FC16_FIELD(write_runtime_last_ack_ms)=millis();
            THERMIA_FC16_FIELD(write_runtime_last_service_ms)=THERMIA_FC16_FIELD(write_runtime_last_ack_ms);
            THERMIA_FC16_FIELD(write_runtime_fc16_ack_count)++;
            if (c5cp_role==4u) {
              ++THERMIA_FC16_FIELD(c5cv_export_physical_acks);
              ESP_LOGE("thermia_write", "[C5CV] EXPORT_FC16_ACK epoch=%u page=%04X/%u receipts=%u M6_STILL_UNPROVEN DE_LOW",unsigned(THERMIA_FC16_FIELD(write_arm_ms)),unsigned(st),unsigned(ct),unsigned(THERMIA_FC16_FIELD(c5cv_export_physical_acks)));
            }
            THERMIA_FC16_OBJECT(thermia_write_runtime_fc16_ack_sensor).publish_state(
              float(THERMIA_FC16_FIELD(write_runtime_fc16_ack_count)));
            // C5CT: same owner-ACKed CURRENT receipt path as legacy.
            // Invoked ONLY after the sole UART owner has sent the
            // valid FC16 ACK; no additional UART, DE or TX action.
            // The exact four H/D/C/M shapes and session epoch are
            // still checked by m6_commit_owned_current_page().
            m6_commit_owned_current_page();
#if defined(THERMIA_FC16_MIGRATION_BODY)
            svc28_credit_owned_read_receipt();
#else
            svc44_commit_service_receipt();
#endif
            // Log first real post-qualification export ACK
            // and every 64th thereafter. Ordinary valid FC16
            // follows the same sampling cadence. Physical RX/TX
            // counters and cache receipts remain per-frame.
            if (c5cp_role==5u) ++THERMIA_FC16_FIELD(c5dj_runtime_role5_acks);
            const bool log_native_ack =
              (c5cp_role==5u &&
                (THERMIA_FC16_FIELD(c5dj_runtime_role5_acks)==1u ||
                 (THERMIA_FC16_FIELD(c5dj_runtime_role5_acks)%64u)==0u)) ||
              (c5cp_role!=5u &&
                (THERMIA_FC16_FIELD(write_runtime_fc16_ack_count)==1u ||
                 (THERMIA_FC16_FIELD(write_runtime_fc16_ack_count)%64u)==0u));
            if (log_native_ack)
              ESP_LOGW("thermia_write",
                "[C5CP] NATIVE_FC16_PHYSICAL_ACK role=%u page=%04X/%u info=%02X "
                "transport=BOUNDED m6=%u semantic=INDEPENDENT DE_LOW",
                unsigned(c5cp_role),unsigned(st),unsigned(ct),
                unsigned(THERMIA_FC16_FIELD(c5ax_info_acked_mask)),
                unsigned(THERMIA_FC16_FIELD(main01_m6_session_state)));
          },
          [&](){
            write_stop("ABORTED / C5CP central native ACK refused",
                       "Single S92 writer refused; DE LOW, no receipt");
          })) return;
        return;
      }

      // C5CB: refactor only. Preserve exact C5CA boolean logic and
      // transport/semantic acceptance separation. No new TX path.
      const bool s92_first_ack_legacy_0848 =
        st==0x0848 && ct==23 && bc==46 && bytes.size()==55;
      const bool s92_first_ack_retained_shape =
        (st==0x07D0 && ct==19 && bc==38 && bytes.size()==47) ||
        // C5CM: genuine XTR retained-runtime first page 07F8/17.
        // Same bounded single first-ACK gate as 07D0/0870.
        (st==0x07F8 && ct==17 && bc==34 && bytes.size()==43) ||
        (st==0x0870 && ct==17 && bc==34 && bytes.size()==43);
      const bool s92_first_ack_retained_phase =
        THERMIA_FC16_FIELD(c5bo_auto_rejoin_attempted) &&
        c5di_setup_or_qualified_runtime() &&
        THERMIA_FC16_FIELD(c5bx_0708_poll_seen)>=1u &&
        THERMIA_FC16_FIELD(c5bx_runtime_fc16_seen)>=3u &&
        THERMIA_FC16_FIELD(c5bo_peer_native_reply_seen)==0u;
      const bool s92_first_ack_session =
        THERMIA_FC16_FIELD(write_active) && THERMIA_FC16_FIELD(write_stage)==40 &&
        THERMIA_FC16_FIELD(main01_m6_session_state)==2 && THERMIA_FC16_FIELD(s92_rejoin_approved) &&
        THERMIA_FC16_FIELD(write_arm_ms)!=0 && THERMIA_FC16_FIELD(main01_m6_session_epoch)==THERMIA_FC16_FIELD(write_arm_ms) &&
        (now_ms-THERMIA_FC16_FIELD(write_arm_ms))<=55000UL &&
        !THERMIA_FC16_FIELD(c5aw_runtime_first_ack_used) && !THERMIA_FC16_FIELD(c5ad_first_join_used) &&
        !THERMIA_FC16_FIELD(c5ab_join_first_used) && !THERMIA_FC16_FIELD(c5al_used) && !THERMIA_FC16_FIELD(write_tx_used) &&
        !THERMIA_FC16_FIELD(write_resume_started) && !THERMIA_FC16_FIELD(write_resume_armed) &&
        !THERMIA_FC16_FIELD(write_recovery_in_progress) && !THERMIA_FC16_FIELD(write_hot_rejoin_in_progress) &&
        !THERMIA_FC16_FIELD(write_hot_rejoin_wait_runtime) &&
        THERMIA_FC16_FIELD(write_runtime_fc16_ack_count)==0 &&
        THERMIA_FC16_FIELD(write_runtime_0708_reply_count)==0;
      const bool s92_first_ack_bus_clean =
        THERMIA_FC16_FIELD(write_write_state)==0 && !THERMIA_FC16_FIELD(write_pending_valid) &&
        THERMIA_FC16_FIELD(write_dirty_mask)==0 &&
        THERMIA_FC16_FIELD(write_runtime_unknown_fc16_count)==0 &&
        THERMIA_FC16_FIELD(write_runtime_unknown_fc03_count)==0 &&
        THERMIA_FC16_FIELD(write_peer_fc17_count)==0 && THERMIA_FC16_FIELD(write_peer_fc16_ack_count)==0 &&
        THERMIA_FC16_FIELD(thermia_parser_resync_count)==THERMIA_FC16_FIELD(write_resync_baseline) &&
        THERMIA_FC16_FIELD(thermia_rx_buffer_drop_count)==THERMIA_FC16_FIELD(write_drop_baseline) &&
        THERMIA_FC16_FIELD(thermia_last_valid_frame_ms)!=0 &&
        (now_ms-THERMIA_FC16_FIELD(thermia_last_valid_frame_ms))<=1500UL;
      const bool s92_first_runtime_ack_allowed =
        (s92_first_ack_legacy_0848 ||
         (s92_first_ack_retained_shape && s92_first_ack_retained_phase)) &&
        s92_first_ack_session && s92_first_ack_bus_clean;

      // Thermia Write post-export discriminator. W2=7FFF does NOT select
      // W2 bit15/06F4. If it appears immediately after the export,
      // capture only and stop; never silently promote it to expected.
      if (THERMIA_FC16_FIELD(write_hot_rejoin_export_complete) &&
          THERMIA_FC16_FIELD(write_hot_rejoin_complete_ms) &&
          (now_ms-THERMIA_FC16_FIELD(write_hot_rejoin_complete_ms))<5000UL &&
          st==0x06F4 && ct==19) {
#if defined(THERMIA_FC16_MIGRATION_BODY)
        do { if (private_diagnostics) { ESP_LOGE("thermia_write","\033[31m[WRITE] ===== HOT_REJOIN_UNREQUESTED_06F4 NO_ACK FAIL_CLOSED RAW=%s =====\033[0m",raw325); } else { ESP_LOGW("cm930_beta", "Protocol guard or timeout event (private details withheld); inspect Native Session and Recovery Status"); } } while (false);
#else
        ESP_LOGE("thermia_write","\033[31m[WRITE] ===== HOT_REJOIN_UNREQUESTED_06F4 NO_ACK FAIL_CLOSED RAW=%s =====\033[0m",raw325);
#endif
        write_stop("COMPLETE / INCONCLUSIVE / unrequested 06F4 after 31-page bitmap",
                    "06F4 observed in post-export capture window; no ACK transmitted");
      } else if (s92_first_runtime_ack_allowed) {
        // C5AW: ONE controller-offered 0848/23 runtime entry ACK.
        // Same native S92 TX owner; exact geometry/CRC checked by RX.
        // Transport acknowledgment is NOT semantic ownership.
        uint8_t ack[8]={0x0F,0x10,uint8_t(st>>8),uint8_t(st),uint8_t(ct>>8),uint8_t(ct),0,0};
        const uint16_t crc=crc16_modbus(ack,6);
        ack[6]=uint8_t(crc); ack[7]=uint8_t(crc>>8);
        THERMIA_FC16_FIELD(c5aw_runtime_first_ack_used)=true; // consume before bus TX
        ESP_LOGE("thermia_write","[C5BY] FIRST_RUNTIME_ACK_INTENT page=%04X/%u autoOTA=%u owner=UNPROVEN DE_LOW",unsigned(st),unsigned(ct),unsigned(THERMIA_FC16_FIELD(c5bo_auto_rejoin_attempted)));
        delay_microseconds_safe(1000);
        if (!::thermia_clean::read_transaction::dispatch_owned_response(
          [&](){return s92_tx_owner_send(ack,sizeof(ack));},
          [&](){
            delay_microseconds_safe(1000);
            THERMIA_FC16_OBJECT(waveshare_rs485_direction).turn_off();
            THERMIA_FC16_FIELD(write_runtime_last_ack_start)=st;
            THERMIA_FC16_FIELD(write_runtime_last_ack_count)=ct;
            THERMIA_FC16_FIELD(write_runtime_last_ack_ms)=millis();
            THERMIA_FC16_FIELD(write_runtime_last_service_ms)=THERMIA_FC16_FIELD(write_runtime_last_ack_ms);
            // Credit only a real, already-transmitted first 07D0 ACK.
            if (st==0x07D0 && ct==19) THERMIA_FC16_FIELD(c5ch_first_07d0_ack_epoch)=THERMIA_FC16_FIELD(write_arm_ms);
            THERMIA_FC16_FIELD(write_runtime_fc16_ack_count)++;
            THERMIA_FC16_OBJECT(thermia_write_runtime_fc16_ack_sensor).publish_state(float(THERMIA_FC16_FIELD(write_runtime_fc16_ack_count)));
            THERMIA_FC16_OBJECT(thermia_write_last_event).publish_state("C5BY controller-offered first runtime ACK; await real 0708; owner UNPROVEN");
            ESP_LOGE("thermia_write","[C5BY] FIRST_RUNTIME_ACK_SENT page=%04X/%u FC16ACK=%u OWNER_UNPROVEN DE_LOW",unsigned(st),unsigned(ct),unsigned(THERMIA_FC16_FIELD(write_runtime_fc16_ack_count)));
          },
          [&](){
            write_stop("ABORTED / C5AW first runtime ACK refused","owner denied; DE LOW");
          })) return;
        return;

      } else if (st==0x0848u && ct==23u && bc==46u && bytes.size()==55u &&
                 // FIX7: XTR 20:50:12 physically offered 0848/23
                 // AFTER one physically ACKed 0884/60 in a new,
                 // explicitly user-initiated alarm-first epoch.
                 // Existing C5AW requires ACKcount=0 and C5CN
                 // requires INFO already complete: neither
                 // applies to this observed PRE-0708 interleave.
                 // Exactly ONE ACK to a REAL CRC-qualified offer;
                 // NO invented 0708, INFO, session owner or retry.
                 THERMIA_FC16_FIELD(svc6_hj_used) && THERMIA_FC16_FIELD(svc6_hj_monitoring) &&
                 THERMIA_FC16_FIELD(svc6_hj_epoch)==THERMIA_FC16_FIELD(write_arm_ms) &&
                 THERMIA_FC16_FIELD(svc6f5_entry_role)==2u &&
                 THERMIA_FC16_FIELD(svc6f5_entry_epoch)==THERMIA_FC16_FIELD(write_arm_ms) &&
                 THERMIA_FC16_FIELD(w2r33_trial_used) &&
                 THERMIA_FC16_FIELD(w2r33_trial_epoch)==THERMIA_FC16_FIELD(write_arm_ms) &&
                 THERMIA_FC16_FIELD(w2r33_trial_0884_sent) &&
                 THERMIA_FC16_FIELD(c5cg_first_0884_ack_epoch)!=0u &&
                 THERMIA_FC16_FIELD(c5cg_first_0884_ack_epoch)==THERMIA_FC16_FIELD(write_arm_ms) &&
                 THERMIA_FC16_FIELD(svc6f7_post0884_0848_epoch)!=THERMIA_FC16_FIELD(write_arm_ms) &&
                 THERMIA_FC16_FIELD(svc6f4_second_0884_epoch)!=THERMIA_FC16_FIELD(write_arm_ms) &&
                 THERMIA_FC16_FIELD(c5dg_alarm_identity_ack_epoch)!=THERMIA_FC16_FIELD(write_arm_ms) &&
                 THERMIA_FC16_FIELD(svc6f4_first_0884_ms)!=0u &&
                 now_ms>=THERMIA_FC16_FIELD(svc6f4_first_0884_ms) &&
                 (now_ms-THERMIA_FC16_FIELD(svc6f4_first_0884_ms))>=1000UL &&
                 (now_ms-THERMIA_FC16_FIELD(svc6f4_first_0884_ms))<=25000UL &&
                 THERMIA_FC16_FIELD(c5an_oem_085f_first_ack_used) &&
                 THERMIA_FC16_FIELD(write_runtime_085f_acked)>=1u &&
                 THERMIA_FC16_FIELD(write_runtime_085f_acked)<=2u &&
                 THERMIA_FC16_FIELD(write_runtime_fc16_ack_count)>=2u &&
                 THERMIA_FC16_FIELD(c5bo_auto_rejoin_attempted) &&
                 THERMIA_FC16_FIELD(s92_rejoin_approved) &&
                 THERMIA_FC16_FIELD(write_active) && THERMIA_FC16_FIELD(write_stage)==40u &&
                 THERMIA_FC16_FIELD(main01_m6_session_state)==2u &&
                 THERMIA_FC16_FIELD(main01_m6_session_epoch)==THERMIA_FC16_FIELD(write_arm_ms) &&
                 THERMIA_FC16_FIELD(main01_native_accepted_epoch)!=THERMIA_FC16_FIELD(write_arm_ms) &&
                 THERMIA_FC16_FIELD(write_arm_ms)!=0u && now_ms>=THERMIA_FC16_FIELD(write_arm_ms) &&
                 ((now_ms-THERMIA_FC16_FIELD(write_arm_ms))<=55000UL ||
                  svc6f8_manual_phase_lease()) &&
                 THERMIA_FC16_FIELD(c5bx_0708_poll_seen)==0u &&
                 THERMIA_FC16_FIELD(write_runtime_0708_reply_count)==0u &&
                 !THERMIA_FC16_FIELD(c5av_first_join_read_used) &&
                 !THERMIA_FC16_FIELD(c5av_first_join_read_pending) &&
                 THERMIA_FC16_FIELD(c5ax_info_request_ms)==0u &&
                 !THERMIA_FC16_FIELD(write_tx_used) &&
                 !THERMIA_FC16_FIELD(write_resume_started) && !THERMIA_FC16_FIELD(write_resume_armed) &&
                 !THERMIA_FC16_FIELD(write_recovery_in_progress) &&
                 !THERMIA_FC16_FIELD(write_hot_rejoin_in_progress) &&
                 !THERMIA_FC16_FIELD(write_hot_rejoin_wait_runtime) &&
                 THERMIA_FC16_FIELD(write_write_state)==0u &&
                 !THERMIA_FC16_FIELD(write_pending_valid) && THERMIA_FC16_FIELD(write_dirty_mask)==0u &&
                 !THERMIA_FC16_FIELD(write_delayed_refresh_pending) &&
                 !THERMIA_FC16_FIELD(main01_m6_refresh_active) &&
                 !THERMIA_FC16_FIELD(native_app_flags)[0] &&
                 0u==0u &&
                 THERMIA_FC16_FIELD(exp379_dirty_mask)==0u &&
                 !false && !false &&
                 THERMIA_FC16_FIELD(write_runtime_unknown_fc16_count)==0u &&
                 THERMIA_FC16_FIELD(write_runtime_unknown_fc03_count)==0u &&
                 THERMIA_FC16_FIELD(write_peer_fc17_count)==0u &&
                 THERMIA_FC16_FIELD(write_peer_fc16_ack_count)==0u &&
                 THERMIA_FC16_FIELD(c5bo_peer_native_reply_seen)==0u &&
                 THERMIA_FC16_FIELD(s92_v5_crc_shadow_disagreements)==0u &&
                 THERMIA_FC16_FIELD(s92_v5_ambiguous_count)==0u &&
                 THERMIA_FC16_FIELD(thermia_parser_resync_count)==THERMIA_FC16_FIELD(write_resync_baseline) &&
                 THERMIA_FC16_FIELD(thermia_rx_buffer_drop_count)==THERMIA_FC16_FIELD(write_drop_baseline) &&
                 THERMIA_FC16_FIELD(thermia_last_valid_frame_ms)!=0u &&
                 now_ms>=THERMIA_FC16_FIELD(thermia_last_valid_frame_ms) &&
                 (now_ms-THERMIA_FC16_FIELD(thermia_last_valid_frame_ms))<=1500UL) {
        // The SAME physically verified S92 TX owner and the
        // standard FC16 acknowledgment shape. No NEW UART/DE
        // ownership, no unsolicited frame or setting write.
        uint8_t ack[8]={0x0F,0x10,0x08,0x48,0x00,0x17,0,0};
        const uint16_t crc=crc16_modbus(ack,6);
        ack[6]=uint8_t(crc); ack[7]=uint8_t(crc>>8);
        ESP_LOGW("thermia_write",
          "[SVC6F7] POST0884_REAL0848_ACK_INTENT epoch=%u first0884=1 "
          "085f=%u 0708=0 oneShot=1 NO_OWNER_CREDIT DE_LOW",
          unsigned(THERMIA_FC16_FIELD(write_arm_ms)),unsigned(THERMIA_FC16_FIELD(write_runtime_085f_acked)));
        delay_microseconds_safe(1000);
        if (!::thermia_clean::read_transaction::dispatch_owned_response(
          [&](){return s92_tx_owner_send(ack,sizeof(ack));},
          [&](){
            delay_microseconds_safe(1000);
            THERMIA_FC16_OBJECT(waveshare_rs485_direction).turn_off();
            THERMIA_FC16_FIELD(write_runtime_last_ack_start)=st;
            THERMIA_FC16_FIELD(write_runtime_last_ack_count)=ct;
            THERMIA_FC16_FIELD(write_runtime_last_ack_ms)=millis();
            THERMIA_FC16_FIELD(write_runtime_last_service_ms)=THERMIA_FC16_FIELD(write_runtime_last_ack_ms);
            THERMIA_FC16_FIELD(write_runtime_fc16_ack_count)++;
            THERMIA_FC16_OBJECT(thermia_write_runtime_fc16_ack_sensor).publish_state(
              float(THERMIA_FC16_FIELD(write_runtime_fc16_ack_count)));
            THERMIA_FC16_FIELD(svc6f7_post0884_0848_epoch)=THERMIA_FC16_FIELD(write_arm_ms);
            THERMIA_FC16_OBJECT(svc6_hj_status).publish_state(
              "RUNNING / PARTIAL / FIX7 REAL 0848 ACK sent after 0884; "
              "await REAL 0708 INFO CURRENT 4/4; owner UNPROVEN");
            ESP_LOGE("thermia_write",
              "[SVC6F7] POST0884_REAL0848_ACK_SENT epoch=%u "
              "ageFirstMs=%u FC16ACK=%u poll0708=%u owner=UNPROVEN DE_LOW",
              unsigned(THERMIA_FC16_FIELD(write_arm_ms)),
              unsigned(THERMIA_FC16_FIELD(write_runtime_last_ack_ms)-THERMIA_FC16_FIELD(svc6f4_first_0884_ms)),
              unsigned(THERMIA_FC16_FIELD(write_runtime_fc16_ack_count)),
              unsigned(THERMIA_FC16_FIELD(write_runtime_0708_reply_count)));
            // No C5AW runtime-first credit, NO C5AX fake INFO,
            // NO M6 state change, NO transport/semantic acceptance.
          },
          [&](){
            write_stop("ABORTED / FIX7 post0884 0848 TX owner refused",
              "sole S92 UART/DE owner refused, DE LOW");
          })) return;
        return;
      } else if (THERMIA_FC16_FIELD(c5ax_info_request_ms)!=0 &&
                 THERMIA_FC16_FIELD(c5av_first_join_read_used) &&
                 (THERMIA_FC16_FIELD(c5aw_runtime_first_ack_used) ||
                  // C5CI: first physically ACKed 0884/60 is already
                  // a scoped transport anchor for the OEM INFO read.
                  // Accept that same anchor for subsequent REAL FC16
                  // info-page requests; never infer semantic owner.
                  (THERMIA_FC16_FIELD(c5cg_first_0884_ack_epoch)!=0 &&
                   THERMIA_FC16_FIELD(c5cg_first_0884_ack_epoch)==THERMIA_FC16_FIELD(write_arm_ms) &&
                   THERMIA_FC16_FIELD(c5bo_auto_rejoin_attempted) &&
                   (c5di_setup_or_qualified_runtime() ||
                    svc6f8_manual_phase_lease())) ||
                  (THERMIA_FC16_FIELD(c5az_first_normal_ack_ms)!=0 &&
                   THERMIA_FC16_FIELD(c5ay_prefix_epoch)==THERMIA_FC16_FIELD(write_arm_ms) &&
                   (THERMIA_FC16_FIELD(c5ay_prefix_tx_count)>0 || (THERMIA_FC16_FIELD(c5cf_042e_ack_epoch)!=0 && THERMIA_FC16_FIELD(c5cf_042e_ack_epoch)==THERMIA_FC16_FIELD(write_arm_ms))))) &&
                 THERMIA_FC16_FIELD(write_active) && THERMIA_FC16_FIELD(write_stage)==40 &&
                 (THERMIA_FC16_FIELD(main01_m6_session_state)==2 ||
                  THERMIA_FC16_FIELD(main01_m6_session_state)==4) &&
                 THERMIA_FC16_FIELD(s92_rejoin_approved) &&
                 THERMIA_FC16_FIELD(write_arm_ms)!=0 && THERMIA_FC16_FIELD(main01_m6_session_epoch)==THERMIA_FC16_FIELD(write_arm_ms) &&
                 now_ms>=THERMIA_FC16_FIELD(c5ax_info_request_ms) &&
                 ((now_ms-THERMIA_FC16_FIELD(write_arm_ms))<=55000UL ||
                  svc6f8_manual_phase_lease()) &&
                 (now_ms-THERMIA_FC16_FIELD(c5ax_info_request_ms))<=55000UL &&
                 !THERMIA_FC16_FIELD(write_tx_used) && !THERMIA_FC16_FIELD(write_resume_started) &&
                 !THERMIA_FC16_FIELD(write_recovery_in_progress) &&
                 !THERMIA_FC16_FIELD(write_hot_rejoin_in_progress) &&
                 THERMIA_FC16_FIELD(write_write_state)==0 && !THERMIA_FC16_FIELD(write_pending_valid) &&
                 THERMIA_FC16_FIELD(write_dirty_mask)==0 &&
                 0u==0 && THERMIA_FC16_FIELD(exp379_dirty_mask)==0 &&
                 !false && !false &&
                 THERMIA_FC16_FIELD(write_runtime_unknown_fc16_count)==0 &&
                 THERMIA_FC16_FIELD(write_runtime_unknown_fc03_count)==0 &&
                 THERMIA_FC16_FIELD(write_peer_fc17_count)==0 && THERMIA_FC16_FIELD(write_peer_fc16_ack_count)==0 &&
                 THERMIA_FC16_FIELD(thermia_parser_resync_count)==THERMIA_FC16_FIELD(write_resync_baseline) &&
                 THERMIA_FC16_FIELD(thermia_rx_buffer_drop_count)==THERMIA_FC16_FIELD(write_drop_baseline) &&
                 // C5CN: one canonical shape/role decision for the
                 // same guarded native INFO responder. The page order
                 // is controller-authored; no synthetic receipt/owner.
                 c5cn_allowed_info_shape &&
                 bc==uint8_t(ct*2u) && bytes.size()==size_t(9u+2u*ct)) {
        // C5AX OEM info-first: FIVE known XTR controller-owned
        // page geometries only, at most one valid ACK each in
        // the same manually authorized 60-second session.
        // A receipt is NOT native owner, profile, or freshness.
        const bool c5bu_runtime_continuation=c5cn_07f8;
        const bool c5ch_runtime_0820=c5cn_0820;
        const bool c5cj_runtime_0848=c5cn_0848;
        const bool c5cn_identity_0864=c5cn_0864;
        const uint8_t bit=c5cn_info_bit;
        // Only the five INFO groups can change INFO freshness.
        const bool c5bm_new_info_group=bit!=0u &&
          (THERMIA_FC16_FIELD(c5ax_info_acked_mask)&bit)==0u;
        uint8_t ack[8]={0x0F,0x10,uint8_t(st>>8),uint8_t(st),
                        uint8_t(ct>>8),uint8_t(ct),0,0};
        const uint16_t crc=crc16_modbus(ack,6);
        ack[6]=uint8_t(crc); ack[7]=uint8_t(crc>>8);
        delay_microseconds_safe(1000);
        if (!::thermia_clean::read_transaction::dispatch_owned_response(
          [&](){return s92_tx_owner_send(ack,sizeof(ack));},
          [&](){
            delay_microseconds_safe(1000);
            THERMIA_FC16_OBJECT(waveshare_rs485_direction).turn_off();
            // Only a successful, physically sent acknowledgement
            // commits the first unique receipt. Retries do not
            // change the bitmap, request flags or semantic owner.
            if (c5bm_new_info_group) THERMIA_FC16_FIELD(c5ax_info_acked_mask)|=bit;
            THERMIA_FC16_FIELD(write_runtime_last_ack_start)=st;
            THERMIA_FC16_FIELD(write_runtime_last_ack_count)=ct;
            THERMIA_FC16_FIELD(write_runtime_last_ack_ms)=millis();
            THERMIA_FC16_FIELD(write_runtime_last_service_ms)=THERMIA_FC16_FIELD(write_runtime_last_ack_ms);
            THERMIA_FC16_FIELD(write_runtime_fc16_ack_count)++;
            THERMIA_FC16_OBJECT(thermia_write_runtime_fc16_ack_sensor).publish_state(
              float(THERMIA_FC16_FIELD(write_runtime_fc16_ack_count)));
            if (c5bu_runtime_continuation) {
              ESP_LOGE("thermia_write","[C5BU] RUNTIME_07F8_ACK_SENT count=17 infoMask=%02X owner=UNPROVEN DE_LOW",unsigned(THERMIA_FC16_FIELD(c5ax_info_acked_mask)));
            } else if (c5ch_runtime_0820) {
              ESP_LOGE("thermia_write","[C5CH] RUNTIME_0820_ACK_SENT count=18 infoMask=%02X owner=UNPROVEN DE_LOW",unsigned(THERMIA_FC16_FIELD(c5ax_info_acked_mask)));
            } else if (c5cj_runtime_0848) {
              ESP_LOGE("thermia_write","[C5CJ] RUNTIME_0848_ACK_SENT count=23 infoMask=%02X owner=UNPROVEN DE_LOW",unsigned(THERMIA_FC16_FIELD(c5ax_info_acked_mask)));
            } else if (c5cn_identity_0864) {
              // C5CO: reconcile RUNTIME_ACK with the new canonical
              // INFO responder. Commit token ONLY after its
              // successful physical 0864/4 ACK in this session.
              THERMIA_FC16_FIELD(exp418_0870_token)=true;
              THERMIA_FC16_FIELD(exp418_0870_token_source)=2;
              THERMIA_FC16_FIELD(exp418_0870_token_set_count)++;
              ESP_LOGE("thermia_write","[C5CO] INFO_0864_0870_TOKEN_SET physicalACK=1 infoMask=%02X owner=UNPROVEN",unsigned(THERMIA_FC16_FIELD(c5ax_info_acked_mask)));
              ESP_LOGE("thermia_write","[C5CN] IDENTITY_0864_ACK_SENT count=4 infoMask=%02X owner=UNPROVEN DE_LOW",unsigned(THERMIA_FC16_FIELD(c5ax_info_acked_mask)));
            } else if (c5bm_new_info_group) {
              ESP_LOGE("thermia_write",
                "[C5AX] INFO_PAGE_ACK_SENT start=%04X count=%u mask=%02X/1F owner=UNPROVEN DE_LOW",
                unsigned(st),unsigned(ct),unsigned(THERMIA_FC16_FIELD(c5ax_info_acked_mask)));
              if (THERMIA_FC16_FIELD(c5ax_info_acked_mask)==0x1Fu)
                THERMIA_FC16_OBJECT(thermia_write_last_event).publish_state(
                  "C5AX all five OEM information pages ACKed; native owner still UNPROVEN");
            } else {
              ESP_LOGE("thermia_write",
                "[C5BM] INFO_PAGE_DUPLICATE_REACK_SENT start=%04X count=%u mask=%02X/1F owner=UNPROVEN DE_LOW",
                unsigned(st),unsigned(ct),unsigned(THERMIA_FC16_FIELD(c5ax_info_acked_mask)));
            }
          },
          [&](){
            write_stop("ABORTED / C5AX info-page TX refused",
                       "S92 single UART/DE owner refused; DE LOW");
          })) return;
        return;
      } else if (THERMIA_FC16_FIELD(c5az_first_normal_ack_ms)!=0 &&
                 THERMIA_FC16_FIELD(c5ay_prefix_epoch)==THERMIA_FC16_FIELD(write_arm_ms) &&
                 THERMIA_FC16_FIELD(write_active) && THERMIA_FC16_FIELD(write_stage)==40 &&
                 THERMIA_FC16_FIELD(main01_m6_session_state)==2 &&
                 THERMIA_FC16_FIELD(s92_rejoin_approved) &&
                 THERMIA_FC16_FIELD(write_arm_ms)!=0 &&
                 THERMIA_FC16_FIELD(main01_m6_session_epoch)==THERMIA_FC16_FIELD(write_arm_ms) &&
                 (now_ms-THERMIA_FC16_FIELD(write_arm_ms))<=55000UL &&
                 (now_ms-THERMIA_FC16_FIELD(c5az_first_normal_ack_ms))<=55000UL &&
                 !THERMIA_FC16_FIELD(c5av_first_join_read_used) &&
                 !THERMIA_FC16_FIELD(write_tx_used) && !THERMIA_FC16_FIELD(write_resume_started) &&
                 !THERMIA_FC16_FIELD(write_resume_armed) &&
                 !THERMIA_FC16_FIELD(write_recovery_in_progress) &&
                 !THERMIA_FC16_FIELD(write_hot_rejoin_in_progress) &&
                 !THERMIA_FC16_FIELD(write_hot_rejoin_wait_runtime) &&
                 THERMIA_FC16_FIELD(write_write_state)==0 && !THERMIA_FC16_FIELD(write_pending_valid) &&
                 THERMIA_FC16_FIELD(write_dirty_mask)==0 &&
                 0u==0 && THERMIA_FC16_FIELD(exp379_dirty_mask)==0 &&
                 !false && !false &&
                 THERMIA_FC16_FIELD(write_runtime_unknown_fc16_count)==0 &&
                 THERMIA_FC16_FIELD(write_runtime_unknown_fc03_count)==0 &&
                 THERMIA_FC16_FIELD(write_peer_fc17_count)==0 &&
                 THERMIA_FC16_FIELD(write_peer_fc16_ack_count)==0 &&
                 THERMIA_FC16_FIELD(thermia_parser_resync_count)==THERMIA_FC16_FIELD(write_resync_baseline) &&
                 THERMIA_FC16_FIELD(thermia_rx_buffer_drop_count)==THERMIA_FC16_FIELD(write_drop_baseline) &&
                 THERMIA_FC16_FIELD(thermia_last_valid_frame_ms)!=0 &&
                 (now_ms-THERMIA_FC16_FIELD(thermia_last_valid_frame_ms))<=1500UL &&
                 (local_config || (st==0x04A6 && ct==13)) &&
                 bc==uint8_t(ct*2u) &&
                 bytes.size()==size_t(9u+2u*ct) &&
                 // Exactly the proven local XTR geometry table;
                 // first 042E or 0442 transport ACK is separately accounted.
                 ((st==0x03E8 && ct==14) ||
                  (st==0x03FC && ct==11) ||
                  (st==0x0410 && ct==22) ||
                  (st==0x0442 && ct==13) ||
                  (st==0x0456 && ct==12) ||
                  (st==0x046A && ct==18) ||
                  (st==0x047E && ct==19) ||
                  (st==0x0492 && ct==11) ||
                  (st==0x04A6 && ct==13) ||
                  c5ao_first_cfg_idx>=0)) {
        // C5AY: One integrated OEM-equivalent native config
        // continuation, not an isolated 0442 ACK experiment.
        // Exact 31 proven page shapes, 1 ACK maximum per shape
        // following a real first config ACK in THIS manual epoch.
        // No new UART/DE writer and no semantic owner promotion.
        static const uint16_t prefix_st[9]={
          0x03E8,0x03FC,0x0410,0x0442,0x0456,
          0x046A,0x047E,0x0492,0x04A6};
        static const uint16_t prefix_ct[9]={
          14,11,22,13,12,18,19,11,13};
        int ix=-1;
        for (uint8_t j=0;j<9;j++)
          if (st==prefix_st[j] && ct==prefix_ct[j]) { ix=j; break; }
        if (ix<0 && c5ao_first_cfg_idx>=0)
          ix=9+c5ao_first_cfg_idx;
        if (ix>=0 && ix<31) {
          const uint32_t bit=(uint32_t(1)<<unsigned(ix));
          if ((THERMIA_FC16_FIELD(c5ay_prefix_acked_mask)&bit)==0u &&
              THERMIA_FC16_FIELD(c5ay_prefix_tx_count)<31) {
            uint8_t ack[8]={0x0F,0x10,uint8_t(st>>8),uint8_t(st),
                            uint8_t(ct>>8),uint8_t(ct),0,0};
            const uint16_t crc=crc16_modbus(ack,6);
            ack[6]=uint8_t(crc); ack[7]=uint8_t(crc>>8);
            THERMIA_FC16_FIELD(c5ay_prefix_acked_mask)|=bit; // consume before TX
            delay_microseconds_safe(1000);
            if (!::thermia_clean::read_transaction::dispatch_owned_response(
              [&](){return s92_tx_owner_send(ack,sizeof(ack));},
              [&](){
                delay_microseconds_safe(1000);
                THERMIA_FC16_OBJECT(waveshare_rs485_direction).turn_off();
                THERMIA_FC16_FIELD(c5ay_prefix_tx_count)++;
                 // W2R18: RX observed 0546 as export-shaped
                 // BEFORE the original C5AZ physical ACK. Only
                 // THIS actually sent ACK can assign normal-role
                 // provenance; another setup event must still veto.
                 // Marker alone sends NOTHING, and the new
                 // continuation remains compiled OFF by default.
                 if (st==0x0546u && ct==20u &&
                     THERMIA_FC16_FIELD(main01_m6_session_state)==2u &&
                     THERMIA_FC16_FIELD(write_arm_ms)!=0u &&
                     THERMIA_FC16_FIELD(c5ay_prefix_epoch)==THERMIA_FC16_FIELD(write_arm_ms) &&
                     THERMIA_FC16_FIELD(c5cl_setup_entry_baseline)<0xFFFFFFFFu &&
                     THERMIA_FC16_FIELD(c5bx_setup_fc16_seen)==THERMIA_FC16_FIELD(c5cl_setup_entry_baseline)+1u) {
                   THERMIA_FC16_FIELD(c5az_0546_ack_epoch)=THERMIA_FC16_FIELD(write_arm_ms);
                   THERMIA_FC16_FIELD(c5az_0546_setup_count)=THERMIA_FC16_FIELD(c5bx_setup_fc16_seen);
                   ESP_LOGW("thermia_write",
                     "[W2R18] C5AZ_0546_ROLE_PROVEN_BY_S92_ACK epoch=%u setup=%u baseline=%u continuation=%s DE_LOW",
                     unsigned(THERMIA_FC16_FIELD(write_arm_ms)),
                     unsigned(THERMIA_FC16_FIELD(c5az_0546_setup_count)),
                     unsigned(THERMIA_FC16_FIELD(c5cl_setup_entry_baseline)),
                     ::thermia_clean::native_build_policy::legacy_role_recovery_exception ? "BOUNDED_USER_ONLY" : "TX_HOLD");
                 }
                 THERMIA_FC16_FIELD(write_runtime_last_ack_start)=st;
                THERMIA_FC16_FIELD(write_runtime_last_ack_count)=ct;
                THERMIA_FC16_FIELD(write_runtime_last_ack_ms)=millis();
                THERMIA_FC16_FIELD(write_runtime_last_service_ms)=THERMIA_FC16_FIELD(write_runtime_last_ack_ms);
                THERMIA_FC16_FIELD(write_runtime_fc16_ack_count)++;
                THERMIA_FC16_OBJECT(thermia_write_runtime_fc16_ack_sensor).publish_state(
                  float(THERMIA_FC16_FIELD(write_runtime_fc16_ack_count)));
                THERMIA_FC16_OBJECT(thermia_write_last_event).publish_state(
                  "C5AZ guarded native prefix continuation; await genuine controller 0708; owner UNPROVEN");
                ESP_LOGE("thermia_write",
                  "[C5AZ] PREFIX_PAGE_ACK_SENT start=%04X count=%u mask=%08lX pages=%u/31 owner=UNPROVEN DE_LOW",
                  unsigned(st),unsigned(ct),
                  static_cast<unsigned long>(THERMIA_FC16_FIELD(c5ay_prefix_acked_mask)),
                  unsigned(THERMIA_FC16_FIELD(c5ay_prefix_tx_count)));
              },
              [&](){
                write_stop("ABORTED / C5AZ FC16 continuation TX refused",
                           "sole S92 UART/DE owner denied; DE LOW");
              })) return;
          } else {
            ESP_LOGE("thermia_write",
              "[C5AZ] PREFIX_REPEAT_NO_ACK start=%04X count=%u already=%u DE_LOW",
              unsigned(st),unsigned(ct),
              unsigned((THERMIA_FC16_FIELD(c5ay_prefix_acked_mask)&bit)!=0));
          }
        }
        return;
      } else if (runtime_04a6_capture_only) {
        if (!THERMIA_FC16_FIELD(write_resume_started)) THERMIA_FC16_FIELD(write_pre_resume_04a6_seen)++;
        // C5AO: genuine XTR 2.4.2 OEM FC16 server acknowledges the
        // FIRST controller-offered 04A6/count13. Do not wait for an
        // invented second offer or a competing R4 arm timer.
        // This is only an explicitly user-started S92 stage40
        // unqualified native join, NOT session/owner promotion.
        const bool c5ao_first_04a6 =
          THERMIA_FC16_FIELD(write_active) && THERMIA_FC16_FIELD(write_stage)==40 &&
          THERMIA_FC16_FIELD(main01_m6_session_state)==2 &&
          THERMIA_FC16_FIELD(s92_rejoin_approved) && THERMIA_FC16_FIELD(write_arm_ms)!=0 &&
          THERMIA_FC16_FIELD(main01_m6_session_epoch)==THERMIA_FC16_FIELD(write_arm_ms) &&
          (now_ms-THERMIA_FC16_FIELD(write_arm_ms))<=55000UL &&
          THERMIA_FC16_FIELD(write_pre_resume_04a6_seen)==1 &&
          THERMIA_FC16_FIELD(write_runtime_fc16_ack_count)==
            (THERMIA_FC16_FIELD(c5an_oem_085f_first_ack_used)?1u:0u) &&
          THERMIA_FC16_FIELD(write_runtime_0708_reply_count)==0 &&
          !THERMIA_FC16_FIELD(c5ab_join_first_used) && !THERMIA_FC16_FIELD(c5ad_first_join_used) &&
          !THERMIA_FC16_FIELD(write_resume_started) && !THERMIA_FC16_FIELD(write_resume_done) &&
          !THERMIA_FC16_FIELD(write_resume_armed) && !THERMIA_FC16_FIELD(write_tx_used) &&
          !THERMIA_FC16_FIELD(write_recovery_in_progress) &&
          !THERMIA_FC16_FIELD(write_hot_rejoin_in_progress) &&
          !THERMIA_FC16_FIELD(write_hot_rejoin_wait_runtime) &&
          THERMIA_FC16_FIELD(write_write_state)==0 && !THERMIA_FC16_FIELD(write_pending_valid) &&
          THERMIA_FC16_FIELD(write_dirty_mask)==0 &&
          THERMIA_FC16_FIELD(write_runtime_unknown_fc16_count)==0 &&
          THERMIA_FC16_FIELD(write_runtime_unknown_fc03_count)==0 &&
          THERMIA_FC16_FIELD(write_peer_fc17_count)==0 &&
          THERMIA_FC16_FIELD(write_peer_fc16_ack_count)==0 &&
          THERMIA_FC16_FIELD(thermia_parser_resync_count)==THERMIA_FC16_FIELD(write_resync_baseline) &&
          THERMIA_FC16_FIELD(thermia_rx_buffer_drop_count)==THERMIA_FC16_FIELD(write_drop_baseline);
        // Existing guarded rejoin of an already qualified session
        // remains unchanged; this fixes the FIRST cold-join offer.
        if (THERMIA_FC16_FIELD(write_resume_armed) && (now_ms-THERMIA_FC16_FIELD(write_resume_start_ms))>12000UL) {
          THERMIA_FC16_FIELD(write_resume_armed)=false;
          ESP_LOGE("thermia_write","\033[38;5;130m[S92-R4] 04A6_RESUME_ARM_EXPIRED TX=0 DE=LOW\033[0m");
        }
        // FIX24: revalidate ALL manual one-shot preconditions at
        // actual physical send time, not only at button press.
        // A changed epoch, unexpected intervening response or
        // expired owner must fail closed, never inherit approval.
        const uint32_t resume_age=now_ms-THERMIA_FC16_FIELD(write_resume_start_ms);
        const uint32_t rx_age=THERMIA_FC16_FIELD(thermia_last_valid_frame_ms)
          ? (now_ms-THERMIA_FC16_FIELD(thermia_last_valid_frame_ms)) : 0xFFFFFFFFUL;
        const bool resume_tx_authorized=
            (THERMIA_FC16_FIELD(write_resume_armed) || c5ao_first_04a6) &&
            !THERMIA_FC16_FIELD(write_resume_started) &&
            THERMIA_FC16_FIELD(write_active) && THERMIA_FC16_FIELD(write_stage)==40 &&
            THERMIA_FC16_FIELD(s92_rejoin_approved) && THERMIA_FC16_FIELD(write_arm_ms)!=0 &&
            THERMIA_FC16_FIELD(main01_m6_session_epoch)==THERMIA_FC16_FIELD(write_arm_ms) &&
            (c5ao_first_04a6 || resume_age<=12000UL) &&
            rx_age<=1500UL &&
            (c5ao_first_04a6 || THERMIA_FC16_FIELD(write_runtime_fc16_ack_count)>=1 ||
             (THERMIA_FC16_FIELD(c5ab_join_first_r4) && !THERMIA_FC16_FIELD(c5ab_join_first_used) &&
              THERMIA_FC16_FIELD(write_pre_resume_04a6_seen)>=2 &&
              (now_ms-THERMIA_FC16_FIELD(write_arm_ms))<=55000UL)) &&
            THERMIA_FC16_FIELD(write_runtime_0708_reply_count)==0 &&
            THERMIA_FC16_FIELD(write_pre_resume_04a6_seen)>=
              (c5ao_first_04a6 ? 1u : 2u) &&
            !THERMIA_FC16_FIELD(write_resume_done) && !THERMIA_FC16_FIELD(write_tx_used) &&
            !THERMIA_FC16_FIELD(write_recovery_in_progress) &&
            !THERMIA_FC16_FIELD(write_hot_rejoin_in_progress) &&
            !THERMIA_FC16_FIELD(write_hot_rejoin_wait_runtime) &&
            THERMIA_FC16_FIELD(write_write_state)==0 && !THERMIA_FC16_FIELD(write_pending_valid) &&
            THERMIA_FC16_FIELD(write_dirty_mask)==0 &&
            THERMIA_FC16_FIELD(write_runtime_unknown_fc16_count)==0 &&
            THERMIA_FC16_FIELD(write_runtime_unknown_fc03_count)==0 &&
            THERMIA_FC16_FIELD(write_peer_fc17_count)==0 &&
            THERMIA_FC16_FIELD(write_peer_fc16_ack_count)==0 &&
            (THERMIA_FC16_FIELD(thermia_parser_resync_count)-THERMIA_FC16_FIELD(write_resync_baseline))==0 &&
            (THERMIA_FC16_FIELD(thermia_rx_buffer_drop_count)-THERMIA_FC16_FIELD(write_drop_baseline))==0;
        if (resume_tx_authorized) {
          static const uint8_t ack04a6[8]={0x0F,0x10,0x04,0xA6,0x00,0x0D,0xE1,0xF1};
          // FIX6: one-shot authorization consumed before TX,
          // but do not mark resumed or credit a runtime ACK yet.
          THERMIA_FC16_FIELD(write_resume_armed)=false;
          if (THERMIA_FC16_FIELD(c5ab_join_first_r4) || c5ao_first_04a6) {
            THERMIA_FC16_FIELD(c5ab_join_first_used)=true;
            THERMIA_FC16_FIELD(c5ab_join_first_r4)=false;
            ESP_LOGE("thermia_write","[C5AO] OEM_FIRST_04A6_ACK_INTENT firstOffer=%u controller=2.4.2 owner=UNPROVEN",unsigned(c5ao_first_04a6));
          }
#if defined(THERMIA_FC16_MIGRATION_BODY)
          do { if (private_diagnostics) { ESP_LOGE("thermia_write","\033[31m[C5AO] EXPORT_RESUME_04A6_ACK_INTENT offers=%u firstOEM=%u frame=0F1004A6000DE1F1 expectedNext=CONTROLLER_OFFERED RAW=%s\033[0m",unsigned(THERMIA_FC16_FIELD(write_pre_resume_04a6_seen)),unsigned(c5ao_first_04a6),raw325); } } while (false);
#else
          ESP_LOGE("thermia_write","\033[31m[C5AO] EXPORT_RESUME_04A6_ACK_INTENT offers=%u firstOEM=%u frame=0F1004A6000DE1F1 expectedNext=CONTROLLER_OFFERED RAW=%s\033[0m",unsigned(THERMIA_FC16_FIELD(write_pre_resume_04a6_seen)),unsigned(c5ao_first_04a6),raw325);
#endif
          /* S92: one existing UART/DE owner, unchanged payload. */
          delayMicroseconds(300);
          if (!::thermia_clean::read_transaction::dispatch_owned_response(
            [&](){
              const bool resume_tx_sent=s92_tx_owner_send(ack04a6,sizeof(ack04a6));
              delayMicroseconds(250); THERMIA_FC16_OBJECT(waveshare_rs485_direction).turn_off();
              return resume_tx_sent;
            },
            [&](){
              THERMIA_FC16_FIELD(write_resume_started)=true;
              // Sparse OEM cold join is NOT an ordered full cold-start export.
              // The separate C5AC bitmap applies only to the first ownerless R4 entry.
              THERMIA_FC16_FIELD(c5ac_cold_join_sparse)=THERMIA_FC16_FIELD(c5ab_join_first_used);
              THERMIA_FC16_FIELD(c5ac_join_page_mask)=0;
              THERMIA_FC16_FIELD(c5ac_join_page_repeats)=0;
              THERMIA_FC16_FIELD(write_resume_done)=false;
              THERMIA_FC16_FIELD(write_resume_start_ms)=now_ms;
              THERMIA_FC16_FIELD(write_resume_expected_index)=0;
              THERMIA_FC16_FIELD(write_resume_pages_acked)=0;
              THERMIA_FC16_FIELD(write_resume_runtime_interleaves)=0;
              THERMIA_FC16_FIELD(write_runtime_04a6_acked)++;

              THERMIA_FC16_OBJECT(thermia_write_status).publish_state("RUNNING / 04A6 TX sent / wait 04BA..06F4");
              THERMIA_FC16_OBJECT(thermia_write_last_event).publish_state("04A6 TX_SENT: wait controller 04BA; not yet config synced");
              ESP_LOGE("thermia_write","\033[31m[WRITE] EXPORT_RESUME_04A6_TX_SENT DE=LOW timeout=60s expectedNext=04BA\033[0m");
            },
            [&](){
              write_stop("ABORTED / 04A6 TX owner refused; no resume",
                         "04A6 send failed; resume and counters NOT committed");
              ESP_LOGE("thermia_write","\033[31m[FIX6] 04A6_TX_FAILED NO_ACK_CREDIT DE=LOW\033[0m");
            })) return;
        } else if (THERMIA_FC16_FIELD(write_resume_armed) && !THERMIA_FC16_FIELD(write_resume_started)) {
          // FIX24: revoke a one-shot if its context changed.
          THERMIA_FC16_FIELD(write_resume_armed)=false;
          ESP_LOGE("thermia_write","\033[38;5;130m[FIX24] 04A6_REVOKED_AT_TX_GATE age=%u rxAge=%u fc16=%u 0708=%u seen=%u NO_TX DE=LOW\033[0m",
            unsigned(resume_age),unsigned(rx_age),
            unsigned(THERMIA_FC16_FIELD(write_runtime_fc16_ack_count)),
            unsigned(THERMIA_FC16_FIELD(write_runtime_0708_reply_count)),
            unsigned(THERMIA_FC16_FIELD(write_pre_resume_04a6_seen)));
        } else if (THERMIA_FC16_FIELD(write_resume_started) && !THERMIA_FC16_FIELD(write_resume_done)) {
#if defined(THERMIA_FC16_MIGRATION_BODY)
          do { if (private_diagnostics) { ESP_LOGE("thermia_write","\033[31m[WRITE] ===== EXPORT_RESUME_ABORT_RETRIED_04A6 NO_ACK expectedIndex=%u RAW=%s =====\033[0m",unsigned(THERMIA_FC16_FIELD(write_resume_expected_index)),raw325); } else { ESP_LOGW("cm930_beta", "Protocol guard or timeout event (private details withheld); inspect Native Session and Recovery Status"); } } while (false);
#else
          ESP_LOGE("thermia_write","\033[31m[WRITE] ===== EXPORT_RESUME_ABORT_RETRIED_04A6 NO_ACK expectedIndex=%u RAW=%s =====\033[0m",unsigned(THERMIA_FC16_FIELD(write_resume_expected_index)),raw325);
#endif
          write_stop("COMPLETE / INCONCLUSIVE / 04A6 retried after resume ACK","repeated 04A6 after one-shot ACK; no second ACK");
        } else {
#if defined(THERMIA_FC16_MIGRATION_BODY)
          do { if (private_diagnostics) { ESP_LOGE("thermia_write","\033[38;5;130m[WRITE] RUNTIME_04A6_CAPTURE_ONLY start=04A6 count=13 NO_ACK resumeArmed=%u resumeStarted=%u seen=%u DE=LOW RAW=%s\033[0m",
            unsigned(THERMIA_FC16_FIELD(write_resume_armed)),unsigned(THERMIA_FC16_FIELD(write_resume_started)),unsigned(THERMIA_FC16_FIELD(write_pre_resume_04a6_seen)),raw325); } } while (false);
#else
          ESP_LOGE("thermia_write","\033[38;5;130m[WRITE] RUNTIME_04A6_CAPTURE_ONLY start=04A6 count=13 NO_ACK resumeArmed=%u resumeStarted=%u seen=%u DE=LOW RAW=%s\033[0m",
            unsigned(THERMIA_FC16_FIELD(write_resume_armed)),unsigned(THERMIA_FC16_FIELD(write_resume_started)),unsigned(THERMIA_FC16_FIELD(write_pre_resume_04a6_seen)),raw325);
#endif
        }
      } else if (runtime_0834_unsupported) {
        THERMIA_FC16_FIELD(write_runtime_unknown_fc16_count)++;

#if defined(THERMIA_FC16_MIGRATION_BODY)
        do { if (private_diagnostics) { ESP_LOGE("thermia_write","\033[31m[WRITE] ===== RUNTIME_0834_UNSUPPORTED NO_ACK FAIL_CLOSED RAW=%s =====\033[0m",raw325); } else { ESP_LOGW("cm930_beta", "Protocol guard or timeout event (private details withheld); inspect Native Session and Recovery Status"); } } while (false);
#else
        ESP_LOGE("thermia_write","\033[31m[WRITE] ===== RUNTIME_0834_UNSUPPORTED NO_ACK FAIL_CLOSED RAW=%s =====\033[0m",raw325);
#endif
        write_stop("STOPPED / unsupported runtime 0834/count18",
                    "0834/count18 capture-only locally; no ACK transmitted");
      } else if (local_085f_known &&
                 // C5AN OEM-equivalent FIRST alarm reply in ONE
                 // user-started, unqualified S92 native session.
                 // Unlike the obsolete C5AM route, there is no
                 // extra prearm, no second offer and no 0662 gate.
                 THERMIA_FC16_FIELD(write_active) && THERMIA_FC16_FIELD(write_stage)==40 &&
                 THERMIA_FC16_FIELD(write_arm_ms)!=0 &&
                 THERMIA_FC16_FIELD(main01_m6_session_epoch)==THERMIA_FC16_FIELD(write_arm_ms) &&
                 THERMIA_FC16_FIELD(s92_rejoin_approved) &&
                 (THERMIA_FC16_FIELD(main01_m6_session_state)==2 || THERMIA_FC16_FIELD(main01_m6_session_state)==3) &&
                 (now_ms-THERMIA_FC16_FIELD(write_arm_ms))<=60000UL &&
                 !THERMIA_FC16_FIELD(c5an_oem_085f_first_ack_used) &&
                 !THERMIA_FC16_FIELD(c5af_085f_first_ack_used) &&
                 !THERMIA_FC16_FIELD(c5ae_085f_join_ack_used) &&
                 !THERMIA_FC16_FIELD(c5ad_first_join_used) &&
                 !THERMIA_FC16_FIELD(write_resume_done) && !THERMIA_FC16_FIELD(write_config_synced) &&
                 !THERMIA_FC16_FIELD(write_tx_used) &&
                 THERMIA_FC16_FIELD(write_write_state)==0 && !THERMIA_FC16_FIELD(write_pending_valid) &&
                 THERMIA_FC16_FIELD(write_dirty_mask)==0 &&
                 THERMIA_FC16_FIELD(write_runtime_0708_reply_count)==0 &&
                 !THERMIA_FC16_FIELD(write_recovery_in_progress) &&
                 !THERMIA_FC16_FIELD(write_hot_rejoin_in_progress) &&
                 !THERMIA_FC16_FIELD(write_hot_rejoin_wait_runtime) &&
                 THERMIA_FC16_FIELD(write_runtime_unknown_fc16_count)==0 &&
                 THERMIA_FC16_FIELD(write_runtime_unknown_fc03_count)==0 &&
                 THERMIA_FC16_FIELD(write_peer_fc17_count)==0 &&
                 THERMIA_FC16_FIELD(write_peer_fc16_ack_count)==0 &&
                 THERMIA_FC16_FIELD(thermia_parser_resync_count)==THERMIA_FC16_FIELD(write_resync_baseline) &&
                 THERMIA_FC16_FIELD(thermia_rx_buffer_drop_count)==THERMIA_FC16_FIELD(write_drop_baseline) &&
                 THERMIA_FC16_FIELD(thermia_last_valid_frame_ms)!=0 &&
                 now_ms-THERMIA_FC16_FIELD(thermia_last_valid_frame_ms)<=1500UL) {
        // Consume BEFORE TX. One-off bound applies only to
        // not-yet-validated cold join; qualified OEM runtime
        // retains its existing normal FC16 handler.
        THERMIA_FC16_FIELD(c5an_oem_085f_first_ack_used)=true;
        uint8_t ack[8]={0x0F,0x10,0x08,0x5F,0x00,0x05,0,0};
        uint16_t crc=0xFFFF;
        for(unsigned i=0;i<6;i++) {
          crc^=ack[i];
          for(unsigned b=0;b<8;b++) crc=(crc&1)?uint16_t((crc>>1)^0xA001):uint16_t(crc>>1);
        }
        ack[6]=uint8_t(crc); ack[7]=uint8_t(crc>>8);
#if defined(THERMIA_FC16_MIGRATION_BODY)
        do { if (private_diagnostics) { ESP_LOGE("thermia_write","[C5AN] OEM_FIRST_085F_ACK_INTENT payload=%s oneShot=1 accepted=0",local_085f_zero?"ZERO":"0861_0800"); } } while (false);
#else
        ESP_LOGE("thermia_write","[C5AN] OEM_FIRST_085F_ACK_INTENT payload=%s oneShot=1 accepted=0",local_085f_zero?"ZERO":"0861_0800");
#endif
        delay_microseconds_safe(1000);
        if (!::thermia_clean::read_transaction::dispatch_owned_response(
          [&](){return s92_tx_owner_send(ack,sizeof(ack));},
          [&](){
            delay_microseconds_safe(1000);
            THERMIA_FC16_OBJECT(waveshare_rs485_direction).turn_off();
            // C5BG: persist a PHYSICALLY ACKed 04BA -> 085F
            // transition in this exact manual epoch. A 085F ACK
            // overwrites last_ack; checking last_ack==04BA in
            // the later FC23 guard was an impossible condition.
            if (THERMIA_FC16_FIELD(write_active) && THERMIA_FC16_FIELD(write_stage)==40 &&
                THERMIA_FC16_FIELD(s92_rejoin_approved) && THERMIA_FC16_FIELD(write_arm_ms)!=0 &&
                THERMIA_FC16_FIELD(main01_m6_session_epoch)==THERMIA_FC16_FIELD(write_arm_ms) &&
                THERMIA_FC16_FIELD(write_runtime_last_ack_start)==0x04BA &&
                THERMIA_FC16_FIELD(write_runtime_last_ack_count)==22 &&
                THERMIA_FC16_FIELD(write_runtime_04a6_acked)>=1 &&
                THERMIA_FC16_FIELD(write_resume_started) && !THERMIA_FC16_FIELD(write_resume_done))
              THERMIA_FC16_FIELD(c5bg_04ba_to_085f_epoch)=THERMIA_FC16_FIELD(write_arm_ms);
            THERMIA_FC16_FIELD(write_runtime_last_ack_start)=st;
            THERMIA_FC16_FIELD(write_runtime_last_ack_count)=ct;
            THERMIA_FC16_FIELD(write_runtime_last_ack_ms)=millis();
            THERMIA_FC16_FIELD(write_runtime_last_service_ms)=THERMIA_FC16_FIELD(write_runtime_last_ack_ms);
            THERMIA_FC16_FIELD(write_runtime_fc16_ack_count)++;
            THERMIA_FC16_FIELD(write_runtime_085f_acked)++;
            // FIX5: a manual W2R34 alarm-first role can be credited
            // ONLY after this exact controller-offered 085F was
            // PHYSICALLY ACKed by the existing S92 TX owner.
            // Never reclassify a proven retained/normal/export AUTO.
            if (THERMIA_FC16_FIELD(svc6f5_entry_role)==0u &&
                THERMIA_FC16_FIELD(w2r33_trial_used) &&
                THERMIA_FC16_FIELD(w2r33_trial_epoch)==THERMIA_FC16_FIELD(write_arm_ms) &&
                THERMIA_FC16_FIELD(main01_m6_session_epoch)==THERMIA_FC16_FIELD(write_arm_ms)) {
              THERMIA_FC16_FIELD(svc6f5_entry_role)=2u;
              THERMIA_FC16_FIELD(svc6f5_entry_epoch)=THERMIA_FC16_FIELD(write_arm_ms);
              ESP_LOGW("thermia_write",
                "[SVC6F6] MANUAL_ALARM_ROLE_AFTER_REAL_085F epoch=%u real085f=%u noInheritedACK=1 ACK_ONLY OWNER_UNPROVEN",
                unsigned(THERMIA_FC16_FIELD(write_arm_ms)),unsigned(THERMIA_FC16_FIELD(write_runtime_085f_acked)));
            }
            THERMIA_FC16_OBJECT(thermia_write_runtime_fc16_ack_sensor).publish_state(float(THERMIA_FC16_FIELD(write_runtime_fc16_ack_count)));

            THERMIA_FC16_OBJECT(thermia_write_last_event).publish_state("C5AN OEM 085F answered at first offer; not accepted; wait controller continuation");
            ESP_LOGE("thermia_write","[C5AN] OEM_FIRST_085F_ACK_EXECUTED owner=UNPROVEN FC03=LOCKED HA_WRITES=HOLD DE=LOW");
          },
          [&](){
            write_stop("ABORTED / C5AN OEM 085F TX denied","S92 TX owner refused alarm reply; DE LOW");
          })) return;
      } else if (local_085f_zero &&
                 !THERMIA_FC16_FIELD(c5af_085f_first_ack_used) &&
                 THERMIA_FC16_FIELD(c5af_085f_repeat_count)>=2 &&
                 THERMIA_FC16_FIELD(c5af_085f_repeat_ms)!=0 &&
                 (now_ms-THERMIA_FC16_FIELD(c5af_085f_repeat_ms))<=5000UL &&
                 THERMIA_FC16_FIELD(write_active) && THERMIA_FC16_FIELD(write_stage)==40 &&
                 THERMIA_FC16_FIELD(write_arm_ms)!=0 &&
                 THERMIA_FC16_FIELD(main01_m6_session_epoch)==THERMIA_FC16_FIELD(write_arm_ms) &&
                 (now_ms-THERMIA_FC16_FIELD(write_arm_ms))<=55000UL &&
                 THERMIA_FC16_FIELD(main01_m6_session_state)==2 &&
                 !THERMIA_FC16_FIELD(c5ac_cold_join_sparse) &&
                 !THERMIA_FC16_FIELD(c5ad_first_join_used) &&
                 !THERMIA_FC16_FIELD(write_resume_started) &&
                 THERMIA_FC16_FIELD(write_runtime_fc16_ack_count)==0 &&
                 THERMIA_FC16_FIELD(write_runtime_0708_reply_count)==0 &&
                 THERMIA_FC16_FIELD(write_write_state)==0 && !THERMIA_FC16_FIELD(write_pending_valid) &&
                 THERMIA_FC16_FIELD(write_dirty_mask)==0 && !THERMIA_FC16_FIELD(write_tx_used) &&
                 !THERMIA_FC16_FIELD(write_recovery_in_progress) &&
                 !THERMIA_FC16_FIELD(write_hot_rejoin_in_progress) &&
                 !THERMIA_FC16_FIELD(write_hot_rejoin_wait_runtime) &&
                 THERMIA_FC16_FIELD(write_runtime_unknown_fc16_count)==0 &&
                 THERMIA_FC16_FIELD(write_runtime_unknown_fc03_count)==0 &&
                 THERMIA_FC16_FIELD(write_peer_fc17_count)==0 &&
                 THERMIA_FC16_FIELD(write_peer_fc16_ack_count)==0 &&
                 THERMIA_FC16_FIELD(thermia_parser_resync_count)==THERMIA_FC16_FIELD(write_resync_baseline) &&
                 THERMIA_FC16_FIELD(thermia_rx_buffer_drop_count)==THERMIA_FC16_FIELD(write_drop_baseline) &&
                 THERMIA_FC16_FIELD(thermia_last_valid_frame_ms) &&
                 (now_ms-THERMIA_FC16_FIELD(thermia_last_valid_frame_ms))<=1500UL) {
        // C5AF one bounded first-response experiment. This is NOT
        // evidence of accepted session or XTR OEM equivalence.
        // Physical bus TX still passes the sole S92 TX owner.
        THERMIA_FC16_FIELD(c5af_085f_first_ack_used)=true;
        uint8_t ack[8]={0x0F,0x10,0x08,0x5F,0x00,0x05,0,0};
        uint16_t crc=0xFFFF;
        for(unsigned i=0;i<6;i++) {
          crc^=ack[i];
          for(unsigned b=0;b<8;b++) crc=(crc&1)?uint16_t((crc>>1)^0xA001):uint16_t(crc>>1);
        }
        ack[6]=uint8_t(crc); ack[7]=uint8_t(crc>>8);
        ESP_LOGE("thermia_write","[C5AF] FIRST_085F_ACK_INTENT exact=ZERO repeated=%u one_shot=1 NO_ACCEPTANCE",unsigned(THERMIA_FC16_FIELD(c5af_085f_repeat_count)));
        delay_microseconds_safe(1000);
        if (!::thermia_clean::read_transaction::dispatch_owned_response(
          [&](){return s92_tx_owner_send(ack,sizeof(ack));},
          [&](){
            delay_microseconds_safe(1000);
            THERMIA_FC16_OBJECT(waveshare_rs485_direction).turn_off();
            THERMIA_FC16_FIELD(write_runtime_last_ack_start)=st;
            THERMIA_FC16_FIELD(write_runtime_last_ack_count)=ct;
            THERMIA_FC16_FIELD(write_runtime_last_ack_ms)=millis();
            THERMIA_FC16_FIELD(write_runtime_last_service_ms)=THERMIA_FC16_FIELD(write_runtime_last_ack_ms);
            THERMIA_FC16_FIELD(write_runtime_fc16_ack_count)++;
            THERMIA_FC16_FIELD(write_runtime_085f_acked)++;
            THERMIA_FC16_OBJECT(thermia_write_runtime_fc16_ack_sensor).publish_state(float(THERMIA_FC16_FIELD(write_runtime_fc16_ack_count)));

            THERMIA_FC16_OBJECT(thermia_write_last_event).publish_state("C5AF FIRST 085F ACK: owner NOT QUALIFIED, FC03 locked");
            ESP_LOGE("thermia_write","[C5AF] FIRST_085F_ACK_EXECUTED session=UNQUALIFIED FC03=LOCKED HA_WRITES=HOLD DE=LOW");
          },
          [&](){
            write_stop("ABORTED / C5AF first 085F TX denied","S92 owner refused first 085F; DE LOW");
          })) return;
      } else if (local_085f_known &&
                 THERMIA_FC16_FIELD(c5ac_cold_join_sparse) &&
                 THERMIA_FC16_FIELD(c5ad_first_join_used) &&
                 !THERMIA_FC16_FIELD(c5ae_085f_join_ack_used) &&
                 THERMIA_FC16_FIELD(write_resume_started) && !THERMIA_FC16_FIELD(write_resume_done) &&
                 THERMIA_FC16_FIELD(write_resume_pages_acked)>=2 &&
                 THERMIA_FC16_FIELD(write_active) && THERMIA_FC16_FIELD(write_stage)==40 &&
                 THERMIA_FC16_FIELD(write_arm_ms)!=0 &&
                 THERMIA_FC16_FIELD(main01_m6_session_epoch)==THERMIA_FC16_FIELD(write_arm_ms) &&
                 THERMIA_FC16_FIELD(s92_rejoin_approved) &&
                 THERMIA_FC16_FIELD(main01_m6_session_state)==3 &&
                 (now_ms-THERMIA_FC16_FIELD(write_arm_ms))<60000UL &&
                 THERMIA_FC16_FIELD(write_resume_start_ms)>=THERMIA_FC16_FIELD(write_arm_ms) &&
                 (now_ms-THERMIA_FC16_FIELD(write_resume_start_ms))<60000UL &&
                 THERMIA_FC16_FIELD(write_runtime_fc16_ack_count)>=2 &&
                 THERMIA_FC16_FIELD(write_runtime_0708_reply_count)==0 &&
                 THERMIA_FC16_FIELD(write_write_state)==0 && !THERMIA_FC16_FIELD(write_pending_valid) &&
                 THERMIA_FC16_FIELD(write_dirty_mask)==0 &&
                 !THERMIA_FC16_FIELD(write_tx_used) &&
                 !THERMIA_FC16_FIELD(write_recovery_in_progress) &&
                 !THERMIA_FC16_FIELD(write_hot_rejoin_in_progress) &&
                 !THERMIA_FC16_FIELD(write_hot_rejoin_wait_runtime) &&
                 THERMIA_FC16_FIELD(write_runtime_unknown_fc16_count)==0 &&
                 THERMIA_FC16_FIELD(write_runtime_unknown_fc03_count)==0 &&
                 THERMIA_FC16_FIELD(write_peer_fc17_count)==0 &&
                 THERMIA_FC16_FIELD(write_peer_fc16_ack_count)==0 &&
                 THERMIA_FC16_FIELD(thermia_parser_resync_count)==THERMIA_FC16_FIELD(write_resync_baseline) &&
                 THERMIA_FC16_FIELD(thermia_rx_buffer_drop_count)==THERMIA_FC16_FIELD(write_drop_baseline) &&
                 THERMIA_FC16_FIELD(thermia_last_valid_frame_ms) &&
                 (now_ms-THERMIA_FC16_FIELD(thermia_last_valid_frame_ms))<=1500UL) {
        // C5AE original direct-join context preserved.
        // Alarm response is never semantic acceptance.
        THERMIA_FC16_FIELD(c5ae_085f_join_ack_used)=true; // consume before physical TX
        uint8_t ack[8]={0x0F,0x10,0x08,0x5F,0x00,0x05,0,0};
        uint16_t crc=0xFFFF;
        for (unsigned i=0;i<6;i++) {
          crc^=ack[i];
          for (unsigned b=0;b<8;b++)
            crc=(crc&1)?uint16_t((crc>>1)^0xA001):uint16_t(crc>>1);
        }
        ack[6]=uint8_t(crc); ack[7]=uint8_t(crc>>8);
#if defined(THERMIA_FC16_MIGRATION_BODY)
        do { if (private_diagnostics) { ESP_LOGE("thermia_write","[C5AE] JOIN_085F_ACK_INTENT pages=%u payload=%s single=1 NO_ACCEPTANCE",unsigned(THERMIA_FC16_FIELD(write_resume_pages_acked)),local_085f_zero?"ZERO":"0861_0800"); } } while (false);
#else
        ESP_LOGE("thermia_write","[C5AE] JOIN_085F_ACK_INTENT pages=%u payload=%s single=1 NO_ACCEPTANCE",unsigned(THERMIA_FC16_FIELD(write_resume_pages_acked)),local_085f_zero?"ZERO":"0861_0800");
#endif
        delay_microseconds_safe(1000);
        if (!::thermia_clean::read_transaction::dispatch_owned_response(
          [&](){return s92_tx_owner_send(ack,sizeof(ack));},
          [&](){
            delay_microseconds_safe(1000);
            THERMIA_FC16_OBJECT(waveshare_rs485_direction).turn_off();
            THERMIA_FC16_FIELD(write_runtime_last_ack_start)=st;
            THERMIA_FC16_FIELD(write_runtime_last_ack_count)=ct;
            THERMIA_FC16_FIELD(write_runtime_last_ack_ms)=millis();
            THERMIA_FC16_FIELD(write_runtime_last_service_ms)=THERMIA_FC16_FIELD(write_runtime_last_ack_ms);
            THERMIA_FC16_FIELD(write_runtime_fc16_ack_count)++;
            THERMIA_FC16_FIELD(write_runtime_085f_acked)++;
            THERMIA_FC16_OBJECT(thermia_write_runtime_fc16_ack_sensor).publish_state(float(THERMIA_FC16_FIELD(write_runtime_fc16_ack_count)));

            THERMIA_FC16_OBJECT(thermia_write_last_event).publish_state("C5AE guarded one-shot 085F cold-join ACK; owner still NOT QUALIFIED");
            ESP_LOGE("thermia_write","[C5AE] JOIN_085F_ACK_EXECUTED pages=%u owner=UNPROVEN FC03=LOCKED HA_WRITES=HOLD DE=LOW",unsigned(THERMIA_FC16_FIELD(write_resume_pages_acked)));
          },
          [&](){
            write_stop("ABORTED / C5AE guarded 085F TX denied", "S92 owner rejected cold join 085F; DE LOW");
          })) return;
      } else if (native_alarm_085f_stable_retained_no_context) {
        THERMIA_FC16_FIELD(exp419_085f_no_context_count)++;
        char msg[176];
        snprintf(msg,sizeof(msg),
          "RUNNING / NATIVE_ALARM known 085F without retained-runtime owner / NO_ACK / count=%u",
          unsigned(THERMIA_FC16_FIELD(exp419_085f_no_context_count)));
        THERMIA_FC16_OBJECT(exp419_status).publish_state(msg);
        // FIX10: retained context remains unproven; repeated requests
        // are NOT authority. Keep hot-rejoin RX alive for a genuine
        // controller restart and its existing guarded cold-start path.
#if defined(THERMIA_FC16_MIGRATION_BODY)
        do { if (private_diagnostics) { ESP_LOGE("thermia_native_alarm",
          "\033[31m[NATIVE_ALARM] ===== NATIVE_ALARM_085F_NO_CONTEXT payload=%s "
          "NO_ACK stage=%u freshApproval=%u recovery=%u hotRejoin=%u "
          "waitRuntime=%u resume=%u noContextCount=%u CAPTURE_ONLY=1 RAW=%s =====\033[0m",
          local_085f_zero ? "ZERO" : "0861_0800",
          unsigned(THERMIA_FC16_FIELD(write_stage)),
          unsigned(THERMIA_FC16_FIELD(write_tx_used)),
          unsigned(THERMIA_FC16_FIELD(write_recovery_in_progress)),
          unsigned(THERMIA_FC16_FIELD(write_hot_rejoin_in_progress)),
          unsigned(THERMIA_FC16_FIELD(write_hot_rejoin_wait_runtime)),
          unsigned(THERMIA_FC16_FIELD(write_resume_started) && !THERMIA_FC16_FIELD(write_resume_done)),
          unsigned(THERMIA_FC16_FIELD(exp419_085f_no_context_count)),raw325); } } while (false);
#else
        ESP_LOGE("thermia_native_alarm",
          "\033[31m[NATIVE_ALARM] ===== NATIVE_ALARM_085F_NO_CONTEXT payload=%s "
          "NO_ACK stage=%u freshApproval=%u recovery=%u hotRejoin=%u "
          "waitRuntime=%u resume=%u noContextCount=%u CAPTURE_ONLY=1 RAW=%s =====\033[0m",
          local_085f_zero ? "ZERO" : "0861_0800",
          unsigned(THERMIA_FC16_FIELD(write_stage)),
          unsigned(THERMIA_FC16_FIELD(write_tx_used)),
          unsigned(THERMIA_FC16_FIELD(write_recovery_in_progress)),
          unsigned(THERMIA_FC16_FIELD(write_hot_rejoin_in_progress)),
          unsigned(THERMIA_FC16_FIELD(write_hot_rejoin_wait_runtime)),
          unsigned(THERMIA_FC16_FIELD(write_resume_started) && !THERMIA_FC16_FIELD(write_resume_done)),
          unsigned(THERMIA_FC16_FIELD(exp419_085f_no_context_count)),raw325);
#endif
      } else if (st==0x085F && ct==5 && !local_085f_known) {
        THERMIA_FC16_FIELD(write_runtime_unknown_fc16_count)++;

#if defined(THERMIA_FC16_MIGRATION_BODY)
        do { if (private_diagnostics) { ESP_LOGE("thermia_write","\033[31m[WRITE] ===== RUNTIME_085F_UNKNOWN_PAYLOAD NO_ACK FAIL_CLOSED RAW=%s =====\033[0m",raw325); } else { ESP_LOGW("cm930_beta", "Protocol guard or timeout event (private details withheld); inspect Native Session and Recovery Status"); } } while (false);
#else
        ESP_LOGE("thermia_write","\033[31m[WRITE] ===== RUNTIME_085F_UNKNOWN_PAYLOAD NO_ACK FAIL_CLOSED RAW=%s =====\033[0m",raw325);
#endif
        write_stop("STOPPED / unknown runtime 085F/count5 payload",
                    "only all-zero and 0861=0800 payloads are locally ACK-proven");
      } else if (c5al_0864_entry_ready) {
        // Do not mint native owner or accepted epoch from this ACK.
        static const uint8_t c5al_ack0864[8]={0x0F,0x10,0x08,0x64,0x00,0x04,0x83,0x5B};
        const bool crc_ok=crc16_modbus(c5al_ack0864,6)==0x5B83;
        (void)0;
        THERMIA_FC16_FIELD(c5al_arm_epoch)=THERMIA_FC16_FIELD(write_arm_ms); // current ACK provenance, NOT owner
        THERMIA_FC16_FIELD(c5al_used)=true;
        if (!crc_ok) {
          write_stop("ABORTED / C5AL ACK geometry mismatch", "no 0864 TX CRC guard failed");
          return;
        }
        ESP_LOGE("thermia_write","\033[31m[C5AP] OEM_FIRST_0864_ACK_INTENT repeatRequired=0 version=2.4.2 oneShot=1 controllerOffered=1 NO_OWNER_YET\033[0m");
        if (!::thermia_clean::read_transaction::dispatch_owned_response(
          [&](){return s92_tx_owner_send(c5al_ack0864,sizeof(c5al_ack0864));},
          [&](){
            m6_commit_owned_app_page();  // no semantic acceptance, just owned receipt
            THERMIA_FC16_FIELD(c5al_entry_ack_ms)=millis();
            THERMIA_FC16_FIELD(write_runtime_last_ack_start)=st;
            THERMIA_FC16_FIELD(write_runtime_last_ack_count)=ct;
            THERMIA_FC16_FIELD(write_runtime_last_ack_ms)=THERMIA_FC16_FIELD(c5al_entry_ack_ms);
            THERMIA_FC16_FIELD(write_runtime_last_service_ms)=THERMIA_FC16_FIELD(c5al_entry_ack_ms);
            THERMIA_FC16_FIELD(write_runtime_fc16_ack_count)++;
            THERMIA_FC16_OBJECT(thermia_write_runtime_fc16_ack_sensor).publish_state(float(THERMIA_FC16_FIELD(write_runtime_fc16_ack_count)));
            // Existing RUNTIME_ACK 0864->0870 context token, physical ACK only.
            THERMIA_FC16_FIELD(exp418_0870_token)=true;
            THERMIA_FC16_FIELD(exp418_0870_token_source)=2;
            THERMIA_FC16_FIELD(exp418_0870_token_set_count)++;
            THERMIA_FC16_OBJECT(thermia_write_status).publish_state("C5AP / first 0864 ACK sent; wait controller-offered 0870; NOT accepted");
            ESP_LOGE("thermia_write","\033[31m[C5AP] OEM_FIRST_0864_ACK_EXECUTED DE_LOW candidate=WAIT_0870 sessionBounded=1 accepted=0\033[0m");
          },
          [&](){
            write_stop("ABORTED / C5AL 0864 central owner refused", "NO_OWNER / DE LOW");
          })) return;
      } else if (runtime_ack_is_0870 && !runtime_ack_0870_owned) {
        THERMIA_FC16_FIELD(exp418_0870_no_token_count)++;
        char msg[112];
        snprintf(msg,sizeof(msg),
          "RUNTIME_ACK NEGATIVE / 0870 without ownership token / NO_ACK / count=%u",
          unsigned(THERMIA_FC16_FIELD(exp418_0870_no_token_count)));
        THERMIA_FC16_OBJECT(exp418_status).publish_state(msg);
#if defined(THERMIA_FC16_MIGRATION_BODY)
        do { if (private_diagnostics) { ESP_LOGE("thermia_runtime_ack",
          "\033[31m[RUNTIME_ACK] ===== RUNTIME_ACK_0870_NO_TOKEN start=0870 count=17 "
          "NO_ACK token=0 recovery=%u hotRejoin=%u resume=%u noTokenCount=%u "
          "CAPTURE_ONLY=1 RAW=%s =====\033[0m",
          unsigned(THERMIA_FC16_FIELD(write_recovery_in_progress)),
          unsigned(THERMIA_FC16_FIELD(write_hot_rejoin_wait_runtime)),
          unsigned(THERMIA_FC16_FIELD(write_resume_started) && !THERMIA_FC16_FIELD(write_resume_done)),
          unsigned(THERMIA_FC16_FIELD(exp418_0870_no_token_count)),raw325); } } while (false);
#else
        ESP_LOGE("thermia_runtime_ack",
          "\033[31m[RUNTIME_ACK] ===== RUNTIME_ACK_0870_NO_TOKEN start=0870 count=17 "
          "NO_ACK token=0 recovery=%u hotRejoin=%u resume=%u noTokenCount=%u "
          "CAPTURE_ONLY=1 RAW=%s =====\033[0m",
          unsigned(THERMIA_FC16_FIELD(write_recovery_in_progress)),
          unsigned(THERMIA_FC16_FIELD(write_hot_rejoin_wait_runtime)),
          unsigned(THERMIA_FC16_FIELD(write_resume_started) && !THERMIA_FC16_FIELD(write_resume_done)),
          unsigned(THERMIA_FC16_FIELD(exp418_0870_no_token_count)),raw325);
#endif
      } else if (m7_manual_0662_owner) {
        // C5AJ: S92 manual START authorizes a bounded native
        // session, rather than a second button per known page.
        // Repeated frames are NOT accepted as ownership.
        // EXP426 ACK is still the same exact OEM FC16 ACK;
        // all TX electrical and collision gates are unchanged.

        // EXP426 controlled action: ACK only. No ordered-resume
        // state, no selector, no semantic value, no 0708 hold.
        static const uint8_t exp426_ack0662[8]={
          0x0F,0x10,0x06,0x62,0x00,0x21,0xA0,0x69
        };

        // C5AJ: consume this session's first 0662 opportunity
        // before physical TX, but do NOT
        // publish ACK success or change resume/session authority yet.
        // Original Connect separates response-sent from accepted
        // and keeps controller FC16 receipts independent of TX.
        if (m7_manual_0662_owner) {
          THERMIA_FC16_FIELD(main01_m7_0662_used)=true;
          THERMIA_FC16_FIELD(main01_m7_0662_arm_ms)=0;
          THERMIA_FC16_FIELD(main01_m7_0662_arm_epoch)=0;
          THERMIA_FC16_FIELD(main01_m7_0662_retry_count)=0;
        }

#if defined(THERMIA_FC16_MIGRATION_BODY)
        do { if (private_diagnostics) { ESP_LOGE("thermia_exp426",
          "\033[31m[EXP426] ===== 0662_RELEASE_ACK_INTENT "
          "repeat=%u frame=0F1006620021A069 "
          "M7_SCOPED=%u NO_0708_HOLD=1 SEMANTIC_TX=0 RAW=%s =====\033[0m",
          unsigned(THERMIA_FC16_FIELD(exp426_0662_repeat_count)),unsigned(m7_manual_0662_owner),raw325); } } while (false);
#else
        ESP_LOGE("thermia_exp426",
          "\033[31m[EXP426] ===== 0662_RELEASE_ACK_INTENT "
          "repeat=%u frame=0F1006620021A069 "
          "M7_SCOPED=%u NO_0708_HOLD=1 SEMANTIC_TX=0 RAW=%s =====\033[0m",
          unsigned(THERMIA_FC16_FIELD(exp426_0662_repeat_count)),unsigned(m7_manual_0662_owner),raw325);
#endif

        /* S92: DE owned centrally */
        delay_microseconds_safe(1000);
        if (!::thermia_clean::read_transaction::dispatch_owned_response(
          [&](){
            const bool m7_ack_sent=s92_tx_owner_send(exp426_ack0662,sizeof(exp426_ack0662));
            /* S92: owner already flushed */
            delay_microseconds_safe(1000);
            THERMIA_FC16_OBJECT(waveshare_rs485_direction).turn_off();
            return m7_ack_sent;
          },
          [&](){
            // The sole original S92 owner reported successful queue
            // drain. This is TX-SENT evidence, NOT controller uptake.
            THERMIA_FC16_FIELD(exp426_0662_released)=true;
            THERMIA_FC16_FIELD(exp426_0662_release_ack_count)++;
            THERMIA_FC16_FIELD(write_runtime_last_ack_start)=0x0662;
            THERMIA_FC16_FIELD(write_runtime_last_ack_count)=33;
            THERMIA_FC16_FIELD(write_runtime_last_ack_ms)=now_ms;
            THERMIA_FC16_FIELD(write_runtime_last_service_ms)=now_ms;
            THERMIA_FC16_FIELD(write_runtime_fc16_ack_count)++;
            THERMIA_FC16_OBJECT(thermia_write_runtime_fc16_ack_sensor).publish_state(
              float(THERMIA_FC16_FIELD(write_runtime_fc16_ack_count)));
            if (m7_manual_0662_owner) {
              THERMIA_FC16_FIELD(main01_m7_0662_tail_active)=true;
              THERMIA_FC16_FIELD(write_resume_started)=true;
              THERMIA_FC16_FIELD(write_resume_done)=false;
              THERMIA_FC16_FIELD(write_resume_start_ms)=now_ms;
              THERMIA_FC16_FIELD(write_resume_expected_index)=16; // 0683 after 0662
              THERMIA_FC16_FIELD(write_resume_pages_acked)=1;
              THERMIA_FC16_FIELD(write_resume_runtime_interleaves)=0;
            }
            THERMIA_FC16_OBJECT(thermia_write_status).publish_state(m7_manual_0662_owner?
              "RUNNING / native 0662 ACK sent / await 0683..06F4; FC03 not yet proven":
              "RUNNING / EXP426 0662 TX sent / not semantically verified");
            THERMIA_FC16_OBJECT(thermia_write_last_event).publish_state(m7_manual_0662_owner?
              "C5AJ 0662 ACK sent via S92 / await controller FC16 tail":
              "EXP426 0662 TX_SENT / await controller progress");

            ESP_LOGE("thermia_exp426",
              "\033[31m[EXP426] ===== 0662_RELEASE_ACK_EXECUTED "
              "releaseCount=%u resumeStarted=%u configSynced=%u DE=LOW =====\033[0m",
              unsigned(THERMIA_FC16_FIELD(exp426_0662_release_ack_count)),
              unsigned(THERMIA_FC16_FIELD(write_resume_started)),
              unsigned(THERMIA_FC16_FIELD(write_config_synced)));
          },
          [&](){
            // Fail closed: no phantom ACK counters, no 0683 tail,
            // no second transmission even if the bus retries.
            THERMIA_FC16_FIELD(main01_m7_0662_tail_active)=false;
            THERMIA_FC16_FIELD(write_resume_started)=false;
            THERMIA_FC16_FIELD(write_resume_done)=false;
            THERMIA_FC16_FIELD(main01_m7_0662_arm_ms)=0;
            write_stop("ABORTED / 0662 TX owner refused; no ACK committed",
                       "M7/EXP426 0662 send failed; release NOT confirmed; DE LOW");
            ESP_LOGE("main01_m7","\033[31m[M7] 0662_TX_FAILED OWNER_DENY NO_ACK_CREDIT NO_RESUME DE=LOW\033[0m");
          })) return;
      } else if (THERMIA_FC16_FIELD(write_active) && THERMIA_FC16_FIELD(write_stage)==40 &&
                 THERMIA_FC16_FIELD(write_arm_ms)!=0 &&
                 THERMIA_FC16_FIELD(main01_m6_session_epoch)==THERMIA_FC16_FIELD(write_arm_ms) &&
                 (now_ms-THERMIA_FC16_FIELD(write_arm_ms))<=60000UL &&
                 THERMIA_FC16_FIELD(write_write_state)==0 && !THERMIA_FC16_FIELD(write_pending_valid) &&
                 THERMIA_FC16_FIELD(write_dirty_mask)==0 &&
                 !THERMIA_FC16_FIELD(write_recovery_in_progress) && !THERMIA_FC16_FIELD(write_resume_started) &&
                 THERMIA_FC16_FIELD(write_runtime_fc16_ack_count)==
                   (THERMIA_FC16_FIELD(c5an_oem_085f_first_ack_used)?1u:0u) &&
                 THERMIA_FC16_FIELD(write_peer_fc17_count)==0 &&
                 THERMIA_FC16_FIELD(write_peer_fc16_ack_count)==0 &&
                 THERMIA_FC16_FIELD(write_runtime_unknown_fc16_count)==0 &&
                 THERMIA_FC16_FIELD(write_runtime_unknown_fc03_count)==0 &&
                 THERMIA_FC16_FIELD(thermia_parser_resync_count)==THERMIA_FC16_FIELD(write_resync_baseline) &&
                 THERMIA_FC16_FIELD(thermia_rx_buffer_drop_count)==THERMIA_FC16_FIELD(write_drop_baseline) &&
                 ((st==0x042E && ct==15 && bc==30 && bytes.size()==39) ||
                  (st==0x0442 && ct==13 && bc==26 && bytes.size()==35) ||
                  (st==0x080C && ct==18 && bc==36 && bytes.size()==45))) {
        // C5AA: bounded OEM-equivalent first-response experiment.
        // C5AZ: XTR already proved both 042E/15 and 0442/13 normal
        // FC16 page geometries; either can be first on an already
        // running controller.  One real ACK in this S92 manual
        // epoch may initialize local transport continuation only.
        // This path does NOT qualify semantic owner or profile.
        // This branch responds only to CRC-validated XTR shapes;
        // no inherited
        // session ownership is inferred from observation or ACK.
        static uint16_t c5aa_last_start=0;
        static uint32_t c5aa_last_ms=0;
        static bool c5aa_one_shot_used=false;
        static uint8_t c5aa_repeats=0;
        if (!c5aa_one_shot_used) {
          if (c5aa_last_start==st && c5aa_last_ms &&
              now_ms-c5aa_last_ms<=5000UL) c5aa_repeats++;
          else c5aa_repeats=1;
          c5aa_last_start=st;
          c5aa_last_ms=now_ms;
          // C5CD: C5AZ normal controller pages have already
          // been independently observed >=3 times in this
          // passive window before automatic S92 activation.
          // Do not impose a second, artificial same-page
          // repeat on the first valid request AFTER arming.
          // Manual S92 sessions retain their old repeat guard.
          const bool c5cd_auto_normal_first =
            THERMIA_FC16_FIELD(c5bo_auto_rejoin_attempted) &&
            THERMIA_FC16_FIELD(c5cd_auto_entry_epoch)!=0u &&
            THERMIA_FC16_FIELD(c5cd_auto_entry_epoch)==THERMIA_FC16_FIELD(write_arm_ms) &&
            THERMIA_FC16_FIELD(c5cd_normal_fc16_seen)>=3u &&
            c5di_setup_or_qualified_runtime() &&
            ((st==0x042E && ct==15 && bc==30 && bytes.size()==39) ||
             (st==0x0442 && ct==13 && bc==26 && bytes.size()==35));
          if (c5aa_repeats>=2 || c5cd_auto_normal_first) {
            // Consume the once-per-ESP-boot opportunity before TX.
            c5aa_one_shot_used=true;
            uint8_t ack[8]={0x0F,0x10,uint8_t(st>>8),uint8_t(st),
                            uint8_t(ct>>8),uint8_t(ct),0,0};
            uint16_t crc=0xFFFF;
            for (int i=0;i<6;i++) {
              crc^=ack[i];
              for (int bit=0;bit<8;bit++)
                crc=(crc&1)?uint16_t((crc>>1)^0xA001):uint16_t(crc>>1);
            }
            ack[6]=uint8_t(crc); ack[7]=uint8_t(crc>>8);
            ESP_LOGE("thermia_write", "[C5CD] NORMAL_FIRST_ACK_INTENT page=%04X/%u repeat=%u autoNormal=%u single=1 DE_LOW",unsigned(st),unsigned(ct),unsigned(c5aa_repeats),unsigned(c5cd_auto_normal_first));
            if (!::thermia_clean::read_transaction::dispatch_owned_response(
              [&](){return s92_tx_owner_send(ack,sizeof(ack));},
              [&](){
                // C5AZ: the first physically sent native FC16 ACK in a
                // user-started unproven epoch can be 042E OR 0442.
                // Same original C5AA TX path, no new DE/UART owner.
                // 0442 is page index 3 in the existing C5AY 31-bit
                // prefix map and MUST already count as ACKed once.
                if (((st==0x042E && ct==15) ||
                     (st==0x0442 && ct==13)) &&
                    THERMIA_FC16_FIELD(write_active) && THERMIA_FC16_FIELD(write_stage)==40 &&
                    THERMIA_FC16_FIELD(main01_m6_session_state)==2 &&
                    THERMIA_FC16_FIELD(s92_rejoin_approved) && THERMIA_FC16_FIELD(write_arm_ms) &&
                    THERMIA_FC16_FIELD(main01_m6_session_epoch)==THERMIA_FC16_FIELD(write_arm_ms) &&
                    (millis()-THERMIA_FC16_FIELD(write_arm_ms))<=55000UL) {
                  THERMIA_FC16_FIELD(c5az_first_normal_ack_ms)=millis();
                  // C5CF: first ACK 042E has NO prefix bitmap page.
                  // Do not forge c5ay_prefix_tx_count; credit only
                  // the actually sent ACK after UART flush / DE LOW.
                  if (st==0x042E && ct==15)
                    THERMIA_FC16_FIELD(c5cf_042e_ack_epoch)=THERMIA_FC16_FIELD(write_arm_ms);
                  THERMIA_FC16_FIELD(c5ay_prefix_epoch)=THERMIA_FC16_FIELD(write_arm_ms);
                  THERMIA_FC16_FIELD(c5ay_prefix_acked_mask)=
                    (st==0x0442)?(uint32_t(1)<<3u):0u;
                  THERMIA_FC16_FIELD(c5ay_prefix_tx_count)=
                    (st==0x0442)?1u:0u;
                  // Real physically sent C5AA ACK must be accounted
                  // in runtime FC16 counters, as other ACK handlers do.
                  THERMIA_FC16_FIELD(write_runtime_last_ack_start)=st;
                  THERMIA_FC16_FIELD(write_runtime_last_ack_count)=ct;
                  THERMIA_FC16_FIELD(write_runtime_last_ack_ms)=millis();
                  THERMIA_FC16_FIELD(write_runtime_last_service_ms)=THERMIA_FC16_FIELD(write_runtime_last_ack_ms);
                  THERMIA_FC16_FIELD(write_runtime_fc16_ack_count)++;
                  THERMIA_FC16_OBJECT(thermia_write_runtime_fc16_ack_sensor).publish_state(
                    float(THERMIA_FC16_FIELD(write_runtime_fc16_ack_count)));
                  ESP_LOGE("thermia_write",
                    "[C5AZ] PREFIX_FIRST_NORMAL_ACK_ANCHOR page=%04X/%u sent=1 prefixMask=%08lX owner=UNPROVEN DE_LOW",
                    unsigned(st),unsigned(ct),
                    static_cast<unsigned long>(THERMIA_FC16_FIELD(c5ay_prefix_acked_mask)));
                }
                THERMIA_FC16_OBJECT(thermia_write_last_event).publish_state("C5AA one guarded retained ACK sent; controller continuation NOT YET PROVEN");
                ESP_LOGE("thermia_write", "[C5AA] RETAINED_FIRST_ACK_TX_SENT page=%04X/%u OWNER_NOT_PROMOTED DE_LOW",unsigned(st),unsigned(ct));
              },
              [&](){
                write_stop("ABORTED / C5AA first ACK owner denial", "no retained authority granted; DE LOW");
              })) return;
          }
        }
      } else if (local_config && !config_ack_config_owned &&
                 c5ao_first_cfg_idx>=0 &&
                 THERMIA_FC16_FIELD(write_active) && THERMIA_FC16_FIELD(write_stage)==40 &&
                 THERMIA_FC16_FIELD(main01_m6_session_state)==2 &&
                 THERMIA_FC16_FIELD(s92_rejoin_approved) && THERMIA_FC16_FIELD(write_arm_ms)!=0 &&
                 THERMIA_FC16_FIELD(main01_m6_session_epoch)==THERMIA_FC16_FIELD(write_arm_ms) &&
                 !THERMIA_FC16_FIELD(c5ad_first_join_used) && !THERMIA_FC16_FIELD(c5ab_join_first_used) &&
                 !THERMIA_FC16_FIELD(write_tx_used) && !THERMIA_FC16_FIELD(write_resume_started) &&
                 !THERMIA_FC16_FIELD(write_resume_armed) && !THERMIA_FC16_FIELD(write_resume_done) &&
                 // A first C5AN 085F transport ACK is not an export ACK.
                 THERMIA_FC16_FIELD(write_runtime_fc16_ack_count)==(THERMIA_FC16_FIELD(c5an_oem_085f_first_ack_used)?1u:0u) &&
                 THERMIA_FC16_FIELD(write_runtime_0708_reply_count)==0 &&
                 (now_ms-THERMIA_FC16_FIELD(write_arm_ms))<=55000UL &&
                 THERMIA_FC16_FIELD(write_write_state)==0 && !THERMIA_FC16_FIELD(write_pending_valid) &&
                 THERMIA_FC16_FIELD(write_dirty_mask)==0 && !THERMIA_FC16_FIELD(write_config_synced) &&
                 !THERMIA_FC16_FIELD(write_recovery_in_progress) &&
                 !THERMIA_FC16_FIELD(write_hot_rejoin_in_progress) &&
                 !THERMIA_FC16_FIELD(write_hot_rejoin_wait_runtime) &&
                 THERMIA_FC16_FIELD(write_runtime_unknown_fc16_count)==0 &&
                 THERMIA_FC16_FIELD(write_runtime_unknown_fc03_count)==0 &&
                 THERMIA_FC16_FIELD(write_peer_fc17_count)==0 &&
                 THERMIA_FC16_FIELD(write_peer_fc16_ack_count)==0 &&
                 THERMIA_FC16_FIELD(thermia_parser_resync_count)==THERMIA_FC16_FIELD(write_resync_baseline) &&
                 THERMIA_FC16_FIELD(thermia_rx_buffer_drop_count)==THERMIA_FC16_FIELD(write_drop_baseline) &&
                 THERMIA_FC16_FIELD(thermia_last_valid_frame_ms) &&
                 (now_ms-THERMIA_FC16_FIELD(thermia_last_valid_frame_ms))<=1500UL) {
        // First normal FC16 page: OEM 930/2.4.2 responds
        // on the first exact controller offer. Local capture
        // proves first 059C/33 => ~14ms ACK; all 22 other
        // geometries already belong to the existing C5AC
        // known-page export table (no new arbitrary register).
        {
          THERMIA_FC16_FIELD(c5ad_first_join_used)=true; // consume before physical TX
          uint8_t ack[8]={0x0F,0x10,uint8_t(st>>8),uint8_t(st),
                          uint8_t(ct>>8),uint8_t(ct),0,0};
          uint16_t crc=0xFFFF;
          for (unsigned i=0;i<6;i++) {
            crc^=ack[i];
            for (unsigned b=0;b<8;b++)
              crc=(crc&1)?uint16_t((crc>>1)^0xA001):uint16_t(crc>>1);
          }
          ack[6]=uint8_t(crc); ack[7]=uint8_t(crc>>8);
          ESP_LOGE("thermia_write","[C5AO] OEM_FIRST_CONFIG_ACK_INTENT page=%04X/%u index=%u firstOffer=1 profile=2.4.2 owner=UNPROVEN",
            unsigned(st),unsigned(ct),unsigned(c5ao_first_cfg_idx));
          delay_microseconds_safe(1000);
          if (!::thermia_clean::read_transaction::dispatch_owned_response(
            [&](){return s92_tx_owner_send(ack,sizeof(ack));},
            [&](){
              delay_microseconds_safe(1000);
              THERMIA_FC16_OBJECT(waveshare_rs485_direction).turn_off();
              // A normal configuration-page request offered by
              // the controller is a cold-join candidate, not
              // controller-restart or semantic acceptance proof.
              THERMIA_FC16_FIELD(c5ag_origin)=3u;
              THERMIA_FC16_FIELD(c5ag_controller_init_start)=st;
              THERMIA_FC16_FIELD(c5ac_cold_join_sparse)=true;
              THERMIA_FC16_FIELD(c5ac_join_page_mask)=(uint32_t(1)<<uint8_t(c5ao_first_cfg_idx));
              THERMIA_FC16_FIELD(c5ac_join_page_repeats)=0;
              THERMIA_FC16_FIELD(write_resume_started)=true;
              THERMIA_FC16_FIELD(write_resume_done)=false;
              THERMIA_FC16_FIELD(write_resume_start_ms)=millis();
              THERMIA_FC16_FIELD(write_resume_expected_index)=0;
              THERMIA_FC16_FIELD(write_resume_pages_acked)=1;
              THERMIA_FC16_FIELD(write_resume_runtime_interleaves)=0;
              THERMIA_FC16_FIELD(write_runtime_last_ack_start)=st;
              THERMIA_FC16_FIELD(write_runtime_last_ack_count)=ct;
              THERMIA_FC16_FIELD(write_runtime_last_ack_ms)=millis();
              THERMIA_FC16_FIELD(write_runtime_last_service_ms)=THERMIA_FC16_FIELD(write_runtime_last_ack_ms);
              THERMIA_FC16_FIELD(write_runtime_fc16_ack_count)++;
              THERMIA_FC16_OBJECT(thermia_write_runtime_fc16_ack_sensor).publish_state(float(THERMIA_FC16_FIELD(write_runtime_fc16_ack_count)));
              THERMIA_FC16_OBJECT(thermia_write_status).publish_state("RUNNING / C5AO first OEM config ACK; owner NOT QUALIFIED");
              THERMIA_FC16_OBJECT(thermia_write_last_event).publish_state("C5AO first native config FC16 ACK; wait controller continuation; NO owner/cache promotion");
              ESP_LOGE("thermia_write","[C5AO] OEM_FIRST_CONFIG_ACK_EXECUTED page=%04X/%u mask=%06lX owner=UNPROVEN DE_LOW",
                unsigned(st),unsigned(ct),static_cast<unsigned long>(THERMIA_FC16_FIELD(c5ac_join_page_mask)));
            },
            [&](){
              write_stop("ABORTED / C5AD S92 TX owner denied first join", "no page or session qualified; DE LOW");
            })) return;
        }
      } else if (local_config && !config_ack_config_owned) {
        THERMIA_FC16_FIELD(exp420_config_no_owner_count)++;
        char msg[180];
        snprintf(msg,sizeof(msg),
          "RUNNING / CONFIG_ACK config without owner / %04X/%u / NO_ACK / count=%u",
          unsigned(st),unsigned(ct),unsigned(THERMIA_FC16_FIELD(exp420_config_no_owner_count)));
        THERMIA_FC16_OBJECT(exp420_status).publish_state(msg);
        if (THERMIA_FC16_FIELD(exp420_config_no_owner_count)==1 || (THERMIA_FC16_FIELD(exp420_config_no_owner_count)&63U)==0U)
#if defined(THERMIA_FC16_MIGRATION_BODY)
          do { if (private_diagnostics) { ESP_LOGE("thermia_config_ack",
          "\033[31m[CONFIG_ACK] ===== CONFIG_ACK_CONFIG_NO_OWNER start=%04X count=%u "
          "NO_ACK ws=%u e378=%u e379=%u e380=%u e410=%u "
          "e430=%u e430Page=%04X e430Count=%u resume=%u "
          "configSynced=%u pending=%u prodDirty=%04X noOwnerCount=%u "
          "CAPTURE_ONLY=1 RAW=%s =====\033[0m",
          unsigned(st),unsigned(ct),
          unsigned(config_ack_ws_before),
          unsigned(config_ack_e378_before),
          unsigned(config_ack_e379_before),
          unsigned(config_ack_e380_before),
          unsigned(legacy_dated_calendar_state_before),
          unsigned(exp431_e430_before),
          unsigned(exp431_page_before),
          unsigned(exp431_count_before),
          unsigned(THERMIA_FC16_FIELD(write_resume_started) && !THERMIA_FC16_FIELD(write_resume_done)),
          unsigned(THERMIA_FC16_FIELD(write_config_synced)),
          unsigned(THERMIA_FC16_FIELD(write_pending_valid)),
          unsigned(THERMIA_FC16_FIELD(write_dirty_mask)),
          unsigned(THERMIA_FC16_FIELD(exp420_config_no_owner_count)),raw325); } } while (false);
#else
          ESP_LOGE("thermia_config_ack",
          "\033[31m[CONFIG_ACK] ===== CONFIG_ACK_CONFIG_NO_OWNER start=%04X count=%u "
          "NO_ACK ws=%u e378=%u e379=%u e380=%u e410=%u "
          "e430=%u e430Page=%04X e430Count=%u resume=%u "
          "configSynced=%u pending=%u prodDirty=%04X noOwnerCount=%u "
          "CAPTURE_ONLY=1 RAW=%s =====\033[0m",
          unsigned(st),unsigned(ct),
          unsigned(config_ack_ws_before),
          unsigned(config_ack_e378_before),
          unsigned(config_ack_e379_before),
          unsigned(config_ack_e380_before),
          unsigned(legacy_dated_calendar_state_before),
          unsigned(exp431_e430_before),
          unsigned(exp431_page_before),
          unsigned(exp431_count_before),
          unsigned(THERMIA_FC16_FIELD(write_resume_started) && !THERMIA_FC16_FIELD(write_resume_done)),
          unsigned(THERMIA_FC16_FIELD(write_config_synced)),
          unsigned(THERMIA_FC16_FIELD(write_pending_valid)),
          unsigned(THERMIA_FC16_FIELD(write_dirty_mask)),
          unsigned(THERMIA_FC16_FIELD(exp420_config_no_owner_count)),raw325);
#endif
      } else if (st==0x0884 && ct==60 && bc==120 && bytes.size()==129 &&
                 // C5CG: bounded initial retained transport ACK for the
                 // exact controller-authored 0884-first phase LIVE on XTR.
                 // This is not a claim of application acceptance or cache freshness.
                 THERMIA_FC16_FIELD(write_active) && THERMIA_FC16_FIELD(write_stage)==40 &&
                 THERMIA_FC16_FIELD(c5bo_auto_rejoin_attempted) && THERMIA_FC16_FIELD(s92_rejoin_approved) &&
                 THERMIA_FC16_FIELD(main01_m6_session_state)==2 &&
                 THERMIA_FC16_FIELD(write_arm_ms)!=0 &&
                 THERMIA_FC16_FIELD(main01_m6_session_epoch)==THERMIA_FC16_FIELD(write_arm_ms) &&
                 now_ms>=THERMIA_FC16_FIELD(write_arm_ms) &&
                 ((now_ms-THERMIA_FC16_FIELD(write_arm_ms))<=55000UL ||
                   svc6f11_late_manual_alarm_first) &&
                  THERMIA_FC16_FIELD(c5cg_first_0884_ack_epoch)==0u &&
                  // FIX5: no zero-counter or zero-setup shortcut.
                  // Retained: actual passive FC16 + 0708 and no
                  // alarm TX; alarm: same-epoch real 085F ACK(s)
                  // plus W2R34 user scope for pre-0708 order.
                  (svc6f5_retained_first || svc6f5_alarm_first ||
                   svc6f11_late_manual_alarm_first) &&
                 !THERMIA_FC16_FIELD(write_resume_started) && !THERMIA_FC16_FIELD(write_tx_used) &&
                 THERMIA_FC16_FIELD(write_write_state)==0 && !THERMIA_FC16_FIELD(write_pending_valid) &&
                 THERMIA_FC16_FIELD(write_dirty_mask)==0 &&
                 !THERMIA_FC16_FIELD(write_recovery_in_progress) &&
                 !THERMIA_FC16_FIELD(write_hot_rejoin_in_progress) &&
                 THERMIA_FC16_FIELD(write_runtime_unknown_fc16_count)==0 &&
                 THERMIA_FC16_FIELD(write_runtime_unknown_fc03_count)==0 &&
                 THERMIA_FC16_FIELD(write_peer_fc17_count)==0 &&
                 THERMIA_FC16_FIELD(write_peer_fc16_ack_count)==0 &&
                 THERMIA_FC16_FIELD(c5bo_peer_native_reply_seen)==0 &&
                 THERMIA_FC16_FIELD(thermia_parser_resync_count)==THERMIA_FC16_FIELD(write_resync_baseline) &&
                 THERMIA_FC16_FIELD(thermia_rx_buffer_drop_count)==THERMIA_FC16_FIELD(write_drop_baseline) &&
                 THERMIA_FC16_FIELD(thermia_last_valid_frame_ms)!=0 &&
                 (now_ms-THERMIA_FC16_FIELD(thermia_last_valid_frame_ms))<=1500UL) {
        uint8_t ack[8]={0x0F,0x10,0x08,0x84,0x00,0x3C,0,0};
        const uint16_t crc=crc16_modbus(ack,6);
        ack[6]=uint8_t(crc); ack[7]=uint8_t(crc>>8);
        ESP_LOGE("thermia_write","[C5CG] FIRST_0884_ACK_INTENT first=1 owner=UNPROVEN DE_LOW");
        delay_microseconds_safe(1000);
        if (!::thermia_clean::read_transaction::dispatch_owned_response(
          [&](){return s92_tx_owner_send(ack,sizeof(ack));},
          [&](){
            delay_microseconds_safe(1000);
            THERMIA_FC16_OBJECT(waveshare_rs485_direction).turn_off();
            THERMIA_FC16_FIELD(write_runtime_last_ack_start)=st;
            THERMIA_FC16_FIELD(write_runtime_last_ack_count)=ct;
            THERMIA_FC16_FIELD(write_runtime_last_ack_ms)=millis();
            THERMIA_FC16_FIELD(write_runtime_last_service_ms)=THERMIA_FC16_FIELD(write_runtime_last_ack_ms);
            THERMIA_FC16_FIELD(write_runtime_fc16_ack_count)++;
            THERMIA_FC16_OBJECT(thermia_write_runtime_fc16_ack_sensor).publish_state(float(THERMIA_FC16_FIELD(write_runtime_fc16_ack_count)));
            THERMIA_FC16_FIELD(c5cg_first_0884_ack_epoch)=THERMIA_FC16_FIELD(write_arm_ms);
            if (svc6f11_late_manual_alarm_first)
              ESP_LOGW("thermia_write",
                "[SVC6F11] LATE_MANUAL_0884_PHYS_ACK age=%u 085fAck=%u epoch=%u OWNER_UNPROVEN DE_LOW",
                unsigned(millis()-THERMIA_FC16_FIELD(write_arm_ms)),
                unsigned(THERMIA_FC16_FIELD(write_runtime_085f_acked)),
                unsigned(THERMIA_FC16_FIELD(write_arm_ms)));
            THERMIA_FC16_FIELD(svc6f4_first_0884_ms)=THERMIA_FC16_FIELD(write_runtime_last_ack_ms);
            if (svc39_auto_alarm_identity_scope && svc6f9_physical_identity_before_first_0884)
              ESP_LOGW("thermia_write", "[SVC39] AUTO_ALARM_IDENTITY_0884_PHYSICAL_ACK epoch=%u OWNER_UNPROVEN / original 55s lease", unsigned(THERMIA_FC16_FIELD(write_arm_ms)));
            if (THERMIA_FC16_FIELD(w2r33_trial_used) && THERMIA_FC16_FIELD(w2r33_trial_epoch)==THERMIA_FC16_FIELD(write_arm_ms)) {
              THERMIA_FC16_FIELD(w2r33_trial_0884_sent)=true;
              ESP_LOGE("thermia_write","[W2R33] ALARM_0884_PHYS_ACKED owner=UNPROVEN / no cache or M6 credit yet");
            }
             ESP_LOGE("thermia_write","[C5CG] FIRST_0884_ACK_SENT first=1 owner=UNPROVEN FC03_NEXT_REAL_POLL_ONLY DE_LOW");
             if (THERMIA_FC16_FIELD(svc6_hj_monitoring) && THERMIA_FC16_FIELD(svc6_hj_epoch)==THERMIA_FC16_FIELD(write_arm_ms) &&
                 THERMIA_FC16_FIELD(c5bx_0708_poll_seen)==0u)
               ESP_LOGW("thermia_write",
                 "[SVC6F2] USER_SCOPED_0884_BEFORE_0708_PHYSICAL_ACKED epoch=%u real085f=%u semantic=UNPROVEN waitReal0708AndCURRENT4",
                 unsigned(THERMIA_FC16_FIELD(write_arm_ms)),unsigned(THERMIA_FC16_FIELD(write_runtime_085f_acked)));
          },
          [&](){
            write_stop("ABORTED / C5CG first 0884 TX denied","sole S92 owner refused; DE LOW");
          })) return;
         return;
      } else if (st==0x0884u && ct==60u && bc==120u && bytes.size()==129u &&
                 // FIX4: a SECOND real controller-origin 0884/60
                 // after the physically ACKed first 0884 and an
                 // independently physically ACKed 0864/4 identity.
                 // This was the exact unhandled 18:29:56 XTR offer.
                 // No invented 0708, INFO, owner or M6 promotion.
                 THERMIA_FC16_FIELD(svc6_hj_used) && THERMIA_FC16_FIELD(svc6_hj_monitoring) &&
                 THERMIA_FC16_FIELD(svc6_hj_epoch)==THERMIA_FC16_FIELD(write_arm_ms) &&
                 THERMIA_FC16_FIELD(svc6f5_entry_role)==2u &&
                 THERMIA_FC16_FIELD(svc6f5_entry_epoch)==THERMIA_FC16_FIELD(write_arm_ms) &&
                 THERMIA_FC16_FIELD(w2r33_trial_used) &&
                 THERMIA_FC16_FIELD(w2r33_trial_epoch)==THERMIA_FC16_FIELD(write_arm_ms) &&
                 THERMIA_FC16_FIELD(w2r33_trial_0884_sent) &&
                 THERMIA_FC16_FIELD(c5bo_auto_rejoin_attempted) &&
                 THERMIA_FC16_FIELD(s92_rejoin_approved) &&
                 THERMIA_FC16_FIELD(write_active) && THERMIA_FC16_FIELD(write_stage)==40u &&
                 THERMIA_FC16_FIELD(main01_m6_session_state)==2u &&
                 THERMIA_FC16_FIELD(main01_m6_session_epoch)==THERMIA_FC16_FIELD(write_arm_ms) &&
                 THERMIA_FC16_FIELD(main01_native_accepted_epoch)==0u &&
                 THERMIA_FC16_FIELD(c5cg_first_0884_ack_epoch)!=0u &&
                 THERMIA_FC16_FIELD(c5cg_first_0884_ack_epoch)==THERMIA_FC16_FIELD(write_arm_ms) &&
                 THERMIA_FC16_FIELD(svc6f4_second_0884_epoch)!=THERMIA_FC16_FIELD(write_arm_ms) &&
                 THERMIA_FC16_FIELD(c5dg_alarm_identity_ack_epoch)==THERMIA_FC16_FIELD(write_arm_ms) &&
                 THERMIA_FC16_FIELD(svc6f4_first_0884_ms)!=0u &&
                 // FIX17 XTR LIVE 00:38:28->00:38:32: 0864/4
                 // was physically ACKed BEFORE first 0884/60.
                 // The old identity>=first0884 ordering made
                 // second-0884 continuation unreachable for
                 // this real same-epoch identity interleave.
                 // Require physical identity in THIS manual
                 // epoch, regardless of relative offer order;
                 // first 0884, the 5..40s second window and
                 // all single-owner/integrity guards remain.
                 THERMIA_FC16_FIELD(svc6f4_identity_ack_ms)!=0u &&
                 THERMIA_FC16_FIELD(svc6f4_identity_ack_ms)>=THERMIA_FC16_FIELD(write_arm_ms) &&
                 now_ms>=THERMIA_FC16_FIELD(svc6f4_identity_ack_ms) &&
                 now_ms>=THERMIA_FC16_FIELD(svc6f4_first_0884_ms) &&
                 (now_ms-THERMIA_FC16_FIELD(svc6f4_first_0884_ms))>=5000UL &&
                 (now_ms-THERMIA_FC16_FIELD(svc6f4_first_0884_ms))<=40000UL &&
                 THERMIA_FC16_FIELD(write_arm_ms)!=0u && now_ms>=THERMIA_FC16_FIELD(write_arm_ms) &&
                 ((now_ms-THERMIA_FC16_FIELD(write_arm_ms))<=55000UL ||
                  svc6f8_manual_phase_lease()) &&
                 THERMIA_FC16_FIELD(c5bx_0708_poll_seen)==0u &&
                 THERMIA_FC16_FIELD(write_runtime_0708_reply_count)==0u &&
                 !THERMIA_FC16_FIELD(c5av_first_join_read_used) &&
                 THERMIA_FC16_FIELD(c5ax_info_request_ms)==0u &&
                 THERMIA_FC16_FIELD(c5an_oem_085f_first_ack_used) &&
                 THERMIA_FC16_FIELD(write_runtime_085f_acked)>=1u &&
                 THERMIA_FC16_FIELD(write_runtime_085f_acked)<=2u &&
                 THERMIA_FC16_FIELD(write_runtime_fc16_ack_count)>=3u &&
                 !THERMIA_FC16_FIELD(write_resume_started) && !THERMIA_FC16_FIELD(write_resume_armed) &&
                 !THERMIA_FC16_FIELD(write_tx_used) &&
                 !THERMIA_FC16_FIELD(write_recovery_in_progress) &&
                 !THERMIA_FC16_FIELD(write_hot_rejoin_in_progress) &&
                 !THERMIA_FC16_FIELD(write_hot_rejoin_wait_runtime) &&
                 THERMIA_FC16_FIELD(write_write_state)==0u &&
                 !THERMIA_FC16_FIELD(write_pending_valid) && THERMIA_FC16_FIELD(write_dirty_mask)==0u &&
                 !THERMIA_FC16_FIELD(write_delayed_refresh_pending) &&
                 !THERMIA_FC16_FIELD(main01_m6_refresh_active) &&
                 !THERMIA_FC16_FIELD(native_app_flags)[0] &&
                 0u==0u &&
                 THERMIA_FC16_FIELD(exp379_dirty_mask)==0u &&
                 !false && !false &&
                 THERMIA_FC16_FIELD(write_runtime_unknown_fc16_count)==0u &&
                 THERMIA_FC16_FIELD(write_runtime_unknown_fc03_count)==0u &&
                 THERMIA_FC16_FIELD(write_peer_fc17_count)==0u &&
                 THERMIA_FC16_FIELD(write_peer_fc16_ack_count)==0u &&
                 THERMIA_FC16_FIELD(c5bo_peer_native_reply_seen)==0u &&
                 THERMIA_FC16_FIELD(s92_v5_crc_shadow_disagreements)==0u &&
                 THERMIA_FC16_FIELD(s92_v5_ambiguous_count)==0u &&
                 THERMIA_FC16_FIELD(thermia_parser_resync_count)==THERMIA_FC16_FIELD(write_resync_baseline) &&
                 THERMIA_FC16_FIELD(thermia_rx_buffer_drop_count)==THERMIA_FC16_FIELD(write_drop_baseline) &&
                 THERMIA_FC16_FIELD(thermia_last_valid_frame_ms)!=0u &&
                 now_ms>=THERMIA_FC16_FIELD(thermia_last_valid_frame_ms) &&
                 (now_ms-THERMIA_FC16_FIELD(thermia_last_valid_frame_ms))<=1500UL) {
        uint8_t ack[8]={0x0F,0x10,0x08,0x84,0x00,0x3C,0,0};
        const uint16_t crc=crc16_modbus(ack,6);
        ack[6]=uint8_t(crc); ack[7]=uint8_t(crc>>8);
        ESP_LOGW("thermia_write",
          "[SVC6F4] SECOND_0884_ACK_INTENT sameEpoch=1 realFirst=1 real0864=1 secondBudget=1 NO_OWNER_CREDIT");
        delay_microseconds_safe(1000);
        if (!::thermia_clean::read_transaction::dispatch_owned_response(
          [&](){return s92_tx_owner_send(ack,sizeof(ack));},
          [&](){
            delay_microseconds_safe(1000);
            THERMIA_FC16_OBJECT(waveshare_rs485_direction).turn_off();
            THERMIA_FC16_FIELD(write_runtime_last_ack_start)=st;
            THERMIA_FC16_FIELD(write_runtime_last_ack_count)=ct;
            THERMIA_FC16_FIELD(write_runtime_last_ack_ms)=millis();
            THERMIA_FC16_FIELD(write_runtime_last_service_ms)=THERMIA_FC16_FIELD(write_runtime_last_ack_ms);
            THERMIA_FC16_FIELD(write_runtime_fc16_ack_count)++;
            THERMIA_FC16_OBJECT(thermia_write_runtime_fc16_ack_sensor).publish_state(
              float(THERMIA_FC16_FIELD(write_runtime_fc16_ack_count)));
            THERMIA_FC16_FIELD(svc6f4_second_0884_epoch)=THERMIA_FC16_FIELD(write_arm_ms);
            THERMIA_FC16_FIELD(svc6f12_second_0884_ms)=THERMIA_FC16_FIELD(write_runtime_last_ack_ms);
            THERMIA_FC16_OBJECT(svc6_hj_status).publish_state(
              "RUNNING / PARTIAL / second REAL 0884 ACK sent; await REAL 0708 + INFO + CURRENT 4/4");
            ESP_LOGE("thermia_write",
              "[SVC6F4] SECOND_0884_ACK_SENT epoch=%u sinceFirstMs=%u 0708=%u INFO=%u owner=UNPROVEN DE_LOW",
              unsigned(THERMIA_FC16_FIELD(write_arm_ms)),
              unsigned(THERMIA_FC16_FIELD(write_runtime_last_ack_ms)-THERMIA_FC16_FIELD(svc6f4_first_0884_ms)),
              unsigned(THERMIA_FC16_FIELD(write_runtime_0708_reply_count)),
              unsigned(THERMIA_FC16_FIELD(c5ax_info_acked_mask)));
            // Do not claim transport acceptance or trigger M6
            // event4. A later REAL controller 0708 still owns
            // the existing C5AX INFO-first selector; only same-
            // epoch controller CURRENT4/4 can establish M6=5.
          },
          [&](){
            write_stop("ABORTED / FIX4 second 0884 TX denied",
                       "sole S92 owner refused; DE LOW");
          })) return;
        return;
      } else if (st==0x0884 && ct==60 && bc==120 && bytes.size()==129 &&
                 THERMIA_FC16_FIELD(write_active) && THERMIA_FC16_FIELD(write_stage)==40 &&
                 THERMIA_FC16_FIELD(c5bo_auto_rejoin_attempted) &&
                 (
                   // Existing C5BW config-export interleave, unchanged.
                   (THERMIA_FC16_FIELD(c5ac_cold_join_sparse) &&
                    THERMIA_FC16_FIELD(write_resume_started) && !THERMIA_FC16_FIELD(write_resume_done) &&
                    THERMIA_FC16_FIELD(write_resume_pages_acked)>=3 &&
                    THERMIA_FC16_FIELD(c5av_first_join_read_used) &&
                    THERMIA_FC16_FIELD(c5ag_controller_init_start)==0x0546 &&
                    THERMIA_FC16_FIELD(main01_m6_session_state)==3 &&
                    THERMIA_FC16_FIELD(write_resume_runtime_interleaves)<3) ||
                   // C5CE: ACTUAL XTR OTA retained runtime sequence:
                   // physical 0870 ACK + served 0708 + INFO 0532 and 06F1,
                   // then exact controller-offered 0884/60. One boot epoch.
                   (THERMIA_FC16_FIELD(main01_m6_session_state)==2 &&
                    // C5CX: XTR LIVE 0884-FIRST is a valid,
                    // physically ACKed same-epoch native anchor.
                    // C5CG records it on successful TX; C5AW
                    // only records the older non-0884 first route.
                    (THERMIA_FC16_FIELD(c5aw_runtime_first_ack_used) ||
                     (THERMIA_FC16_FIELD(c5cg_first_0884_ack_epoch)!=0u &&
                      THERMIA_FC16_FIELD(c5cg_first_0884_ack_epoch)==THERMIA_FC16_FIELD(write_arm_ms))) &&
                    THERMIA_FC16_FIELD(c5av_first_join_read_used) &&
                    (THERMIA_FC16_FIELD(c5ax_info_acked_mask)&0x03u)==0x03u &&
                    (c5di_setup_or_qualified_runtime() ||
                     svc6f8_manual_phase_lease()) &&
                    !THERMIA_FC16_FIELD(write_resume_started) && !THERMIA_FC16_FIELD(write_tx_used) &&
                    THERMIA_FC16_FIELD(c5ce_retained_0884_ack_epoch)!=THERMIA_FC16_FIELD(write_arm_ms))
                 ) &&
                 THERMIA_FC16_FIELD(write_runtime_fc16_ack_count)>=3 &&
                 THERMIA_FC16_FIELD(write_runtime_0708_reply_count)>=1 &&
                 THERMIA_FC16_FIELD(s92_rejoin_approved) &&
                 THERMIA_FC16_FIELD(write_arm_ms)!=0 &&
                 THERMIA_FC16_FIELD(main01_m6_session_epoch)==THERMIA_FC16_FIELD(write_arm_ms) &&
                 now_ms>=THERMIA_FC16_FIELD(write_arm_ms) &&
                 ((now_ms-THERMIA_FC16_FIELD(write_arm_ms))<=55000UL ||
                  svc6f8_manual_phase_lease()) &&
                 THERMIA_FC16_FIELD(write_write_state)==0 && !THERMIA_FC16_FIELD(write_pending_valid) &&
                 THERMIA_FC16_FIELD(write_dirty_mask)==0 &&
                 !THERMIA_FC16_FIELD(write_recovery_in_progress) &&
                 !THERMIA_FC16_FIELD(write_hot_rejoin_in_progress) &&
                 THERMIA_FC16_FIELD(write_runtime_unknown_fc16_count)==0 &&
                 THERMIA_FC16_FIELD(write_runtime_unknown_fc03_count)==0 &&
                 THERMIA_FC16_FIELD(write_peer_fc17_count)==0 &&
                 THERMIA_FC16_FIELD(write_peer_fc16_ack_count)==0 &&
                 THERMIA_FC16_FIELD(c5bo_peer_native_reply_seen)==0 &&
                 THERMIA_FC16_FIELD(thermia_parser_resync_count)==THERMIA_FC16_FIELD(write_resync_baseline) &&
                 THERMIA_FC16_FIELD(thermia_rx_buffer_drop_count)==THERMIA_FC16_FIELD(write_drop_baseline) &&
                 THERMIA_FC16_FIELD(thermia_last_valid_frame_ms)!=0 &&
                 (now_ms-THERMIA_FC16_FIELD(thermia_last_valid_frame_ms))<=1500UL) {
        const bool c5ce_retained_0884 =
          THERMIA_FC16_FIELD(main01_m6_session_state)==2 &&
          // C5CY: the physically ACKed controller-first
          // 0884 is the same current-epoch transport anchor
          // used by the outer follow-up guard and M6 event4.
          (THERMIA_FC16_FIELD(c5aw_runtime_first_ack_used) ||
           (THERMIA_FC16_FIELD(c5cg_first_0884_ack_epoch)!=0u &&
            THERMIA_FC16_FIELD(c5cg_first_0884_ack_epoch)==THERMIA_FC16_FIELD(write_arm_ms))) &&
          !THERMIA_FC16_FIELD(write_resume_started);
        // C5BW: only controller-observed 0884/60 interleave after
        // 0546 + two further physically ACKed known config pages
        // and real 0708 response. No arbitrary runtime owner grant,
        // no config-page credit, no H/D/C/M freshness inference.
        // Bounded to THREE interleaves, existing session epoch.
        uint8_t ack[8]={0x0F,0x10,0x08,0x84,0x00,0x3C,0,0};
        const uint16_t crc=crc16_modbus(ack,6);
        ack[6]=uint8_t(crc); ack[7]=uint8_t(crc>>8);
        // Consume bounded opportunity before physical TX.
        THERMIA_FC16_FIELD(write_resume_runtime_interleaves)++;
        ESP_LOGE("thermia_write","[C5BW] 0884_INTERLEAVE_INTENT n=%u configPages=%u owner=UNPROVEN DE_LOW",
                 unsigned(THERMIA_FC16_FIELD(write_resume_runtime_interleaves)),unsigned(THERMIA_FC16_FIELD(write_resume_pages_acked)));
        delay_microseconds_safe(1000);
        if (!::thermia_clean::read_transaction::dispatch_owned_response(
          [&](){return s92_tx_owner_send(ack,sizeof(ack));},
          [&](){
            delay_microseconds_safe(1000);
            THERMIA_FC16_OBJECT(waveshare_rs485_direction).turn_off();
            THERMIA_FC16_FIELD(write_runtime_last_ack_start)=st;
            THERMIA_FC16_FIELD(write_runtime_last_ack_count)=ct;
            THERMIA_FC16_FIELD(write_runtime_last_ack_ms)=millis();
            THERMIA_FC16_FIELD(write_runtime_last_service_ms)=THERMIA_FC16_FIELD(write_runtime_last_ack_ms);
            THERMIA_FC16_FIELD(write_runtime_fc16_ack_count)++;
            THERMIA_FC16_OBJECT(thermia_write_runtime_fc16_ack_sensor).publish_state(float(THERMIA_FC16_FIELD(write_runtime_fc16_ack_count)));
            if (c5ce_retained_0884) {
              // Commit authority only AFTER the sole UART owner flushed
              // the actual ACK. M6 event4 independently checks the
              // complete current-epoch transport evidence, not HA cache.
              THERMIA_FC16_FIELD(c5ce_retained_0884_ack_epoch)=THERMIA_FC16_FIELD(write_arm_ms);
              THERMIA_FC16_OBJECT(main01_m6_transition).execute(4);
              ESP_LOGE("thermia_write","[C5CE] RETAINED_0884_ACK_SENT infoMask=%02X FC16ACK=%u FC03=%u TRANSPORT_CANDIDATE=1 DE_LOW",
                unsigned(THERMIA_FC16_FIELD(c5ax_info_acked_mask)),unsigned(THERMIA_FC16_FIELD(write_runtime_fc16_ack_count)),
                unsigned(THERMIA_FC16_FIELD(write_runtime_0708_reply_count)));
            } else {
              ESP_LOGE("thermia_write","[C5BW] 0884_INTERLEAVE_SENT n=%u FC16ACK=%u owner=UNPROVEN DE_LOW",
                unsigned(THERMIA_FC16_FIELD(write_resume_runtime_interleaves)),unsigned(THERMIA_FC16_FIELD(write_runtime_fc16_ack_count)));
            }
          },
          [&](){
            write_stop("ABORTED / C5BW 0884 TX owner refused","same S92 TX owner refused; DE LOW");
          })) return;
        return;
      } else if (config_ack_config_owned || local_runtime_ack_proven) {
        bool allow_ack=true;
        bool resume_page=false;
        uint16_t expected_st=0; uint16_t expected_ct=0;
        if (THERMIA_FC16_FIELD(write_resume_started) && !THERMIA_FC16_FIELD(write_resume_done)) {
          const uint16_t *r_st=c5ao_cfg_st;
          const uint16_t *r_ct=c5ao_cfg_ct;
          const uint8_t ix=THERMIA_FC16_FIELD(write_resume_expected_index);
          if (ix<22) { expected_st=r_st[ix]; expected_ct=r_ct[ix]; }
          if (local_config) {
            resume_page=true;
            if (THERMIA_FC16_FIELD(c5ac_cold_join_sparse)) {
              // A running controller may send only its current pages,
              // in any order. Accept only the *same* proven 22 geometries;
              // a valid CRC by itself grants neither ACK nor ownership.
              int matched=-1;
              for (uint8_t j=0;j<22;j++) {
                if (st==r_st[j] && ct==r_ct[j]) { matched=j; break; }
              }
              if (matched<0) {
                allow_ack=false;
                ESP_LOGE("thermia_write","[C5AC] JOIN_UNKNOWN_CONFIG %04X/%u NO_ACK DE_LOW",unsigned(st),unsigned(ct));
              } else {
                const uint32_t bit=(uint32_t(1)<<uint8_t(matched));
                if (THERMIA_FC16_FIELD(c5ac_join_page_mask)&bit) THERMIA_FC16_FIELD(c5ac_join_page_repeats)++;
                // ACK still flows through the existing sole S92 owner.
                // No session acceptance is inferred from this page.
              }
            } else if (ix>=22 || st!=expected_st || ct!=expected_ct) {
              allow_ack=false;
#if defined(THERMIA_FC16_MIGRATION_BODY)
              do { if (private_diagnostics) { ESP_LOGE("thermia_write","\033[31m[WRITE] ===== EXPORT_RESUME_OUT_OF_ORDER got=%04X/%u expected=%04X/%u index=%u NO_ACK RAW=%s =====\033[0m",unsigned(st),unsigned(ct),unsigned(expected_st),unsigned(expected_ct),unsigned(ix),raw325); } } while (false);
#else
              ESP_LOGE("thermia_write","\033[31m[WRITE] ===== EXPORT_RESUME_OUT_OF_ORDER got=%04X/%u expected=%04X/%u index=%u NO_ACK RAW=%s =====\033[0m",unsigned(st),unsigned(ct),unsigned(expected_st),unsigned(expected_ct),unsigned(ix),raw325);
#endif
              write_stop("COMPLETE / INCONCLUSIVE / out-of-order config page during resume","config page did not match expected ordered continuation; ACK withheld");
            }
          } else if (local_runtime_ack_proven) {
            THERMIA_FC16_FIELD(write_resume_runtime_interleaves)++;
#if defined(THERMIA_FC16_MIGRATION_BODY)
            do { if (private_diagnostics) { ESP_LOGE("thermia_write","\033[38;5;130m[WRITE] EXPORT_RESUME_RUNTIME_INTERLEAVE n=%u start=%04X count=%u expected=%04X/%u KEEP_EXPECTED=1 RAW=%s\033[0m",unsigned(THERMIA_FC16_FIELD(write_resume_runtime_interleaves)),unsigned(st),unsigned(ct),unsigned(expected_st),unsigned(expected_ct),raw325); } } while (false);
#else
            ESP_LOGE("thermia_write","\033[38;5;130m[WRITE] EXPORT_RESUME_RUNTIME_INTERLEAVE n=%u start=%04X count=%u expected=%04X/%u KEEP_EXPECTED=1 RAW=%s\033[0m",unsigned(THERMIA_FC16_FIELD(write_resume_runtime_interleaves)),unsigned(st),unsigned(ct),unsigned(expected_st),unsigned(expected_ct),raw325);
#endif
          }
        }
        if (allow_ack) {
          const char *evidence=resume_page?"LOCAL_SYNC_ORDER_PROVEN":"LOCAL_ACK_PROVEN";
          uint8_t ack[8]={0x0F,0x10,uint8_t((st>>8)&0xFF),uint8_t(st&0xFF),uint8_t((ct>>8)&0xFF),uint8_t(ct&0xFF),0,0};
          uint16_t crc=0xFFFF;
          for (size_t i=0;i<6;i++) { crc ^= ack[i]; for (uint8_t b=0;b<8;b++) crc=(crc&1)?uint16_t((crc>>1)^0xA001):uint16_t(crc>>1); }
          ack[6]=uint8_t(crc&0xFF); ack[7]=uint8_t((crc>>8)&0xFF);
          // W2R70L: normal recurring FC16 acknowledgements are DEBUG,
          // but exceptional export-resume transactions retain ERROR visibility.
#if defined(THERMIA_FC16_MIGRATION_BODY)
          if(resume_page) do { if (private_diagnostics) { ESP_LOGE("thermia_write","[WRITE] EXPORT_RESUME_PAGE_ACK_INTENT n=%u start=%04X count=%u crc=%04X RAW=%s",unsigned(THERMIA_FC16_FIELD(write_runtime_fc16_ack_count)+1),unsigned(st),unsigned(ct),unsigned(crc),raw325); } } while (false);
          else { do { if (private_diagnostics) { ESP_LOGD("thermia_write","[WRITE] RUNTIME_FC16_ACK_INTENT n=%u start=%04X count=%u crc=%04X RAW=%s",unsigned(THERMIA_FC16_FIELD(write_runtime_fc16_ack_count)+1),unsigned(st),unsigned(ct),unsigned(crc),raw325); } } while (false); }
#else
          if(resume_page) ESP_LOGE("thermia_write","[WRITE] EXPORT_RESUME_PAGE_ACK_INTENT n=%u start=%04X count=%u crc=%04X RAW=%s",unsigned(THERMIA_FC16_FIELD(write_runtime_fc16_ack_count)+1),unsigned(st),unsigned(ct),unsigned(crc),raw325);
          else { ESP_LOGD("thermia_write","[WRITE] RUNTIME_FC16_ACK_INTENT n=%u start=%04X count=%u crc=%04X RAW=%s",unsigned(THERMIA_FC16_FIELD(write_runtime_fc16_ack_count)+1),unsigned(st),unsigned(ct),unsigned(crc),raw325); }
#endif
          /* S92: DE owned centrally */ delay_microseconds_safe(1000); if (!::thermia_clean::read_transaction::dispatch_owned_response([&](){return s92_tx_owner_send(ack,sizeof(ack));},[&](){m6_commit_owned_current_page();},[&](){write_stop("ABORTED / native TX owner refused response", "S92 guarded native send refused; no next stage");})) return; /* S92: owner already flushed */ delay_microseconds_safe(1000); THERMIA_FC16_OBJECT(waveshare_rs485_direction).turn_off();
          THERMIA_FC16_FIELD(write_runtime_last_ack_start)=st; THERMIA_FC16_FIELD(write_runtime_last_ack_count)=ct; THERMIA_FC16_FIELD(write_runtime_last_ack_ms)=millis(); THERMIA_FC16_FIELD(write_runtime_last_service_ms)=THERMIA_FC16_FIELD(write_runtime_last_ack_ms);
          THERMIA_FC16_FIELD(write_runtime_fc16_ack_count)++;
          if ((c5al_0870_candidate || c5co_0870_info_followup) && st==0x0870 && ct==17) {
            THERMIA_FC16_FIELD(c5al_followup_0870_ms)=millis();
            THERMIA_FC16_FIELD(c5al_handoff_epoch)=THERMIA_FC16_FIELD(write_arm_ms);
            ESP_LOGE("thermia_write","\033[31m[C5AL] CONTROLLER_0870_FOLLOWUP_ACKED after0864=1 sessionEpoch=%u WAIT_0708_WITHIN_15S NOT_ACCEPTED_YET DE_LOW\033[0m",unsigned(THERMIA_FC16_FIELD(write_arm_ms)));
          }
          if (c5v_direct_07e4_ack) {
            THERMIA_FC16_FIELD(c5v_07e4_handoff_epoch)=THERMIA_FC16_FIELD(write_arm_ms);
            THERMIA_FC16_FIELD(s92_rejoin_approved)=true;
            THERMIA_FC16_FIELD(main01_native_accepted_epoch)=THERMIA_FC16_FIELD(write_arm_ms);
            ESP_LOGE("thermia_write","[C5V] EXP315_DIRECT_07E4_ACK_SENT / owner scope current epoch / await controller scheduler and 0708");
          }
          // FIX33: the same post-owner-ACK ledger handles
          // cold and runtime pages without a competing RX path.
          m6_commit_owned_app_page();
#if defined(THERMIA_FC16_MIGRATION_BODY)
          svc28_credit_owned_read_receipt();
#else
          svc44_commit_service_receipt();
#endif
          if (config_ack_owner_code==13) {
            // Strictly after successful physical native FC16 ACK;
            // a received 0410 page or transport ACK alone is insufficient.
            THERMIA_FC16_FIELD(svc8_0410_owned_ack_ms)=millis();
            THERMIA_FC16_FIELD(svc8_0410_owned_ack_epoch)=THERMIA_FC16_FIELD(write_arm_ms);
            THERMIA_FC16_FIELD(svc8_0410_0708_baseline)=THERMIA_FC16_FIELD(write_runtime_0708_reply_count);
            // Following a controller-owned 0410 ACK,
            // preserve this same-session grant for periodic reads.
            // Otherwise each periodic ACK would revoke its own
            // switch before the next controller 0708 response.
            if(!THERMIA_FC16_OBJECT(svc5_0410_auto_enabled).state)
              THERMIA_FC16_FIELD(svc8_0410_continuity_epoch)=0u;
            const bool closed=THERMIA_FC16_FIELD(native_app_masks)[2]==0u;
            THERMIA_FC16_OBJECT(svc5_0410_status).publish_state(closed
              ? "CONTROLLER ACKED / 0410/22 owned by S92, app pending cleared / verify next 0708"
              : "ACK SENT / 0410/22 received but app ledger still pending");
            ESP_LOGW("thermia_service",
              "[SVC5FIX2] SCOPED_0410_ACK_SENT appPending=%u expectNext0708=1 sameEpoch=1 parameterWrite=0",
              unsigned(!closed));
          }
          if (THERMIA_FC16_FIELD(native_app_flags)[0] &&
              THERMIA_FC16_FIELD(native_app_times)[3]==THERMIA_FC16_FIELD(write_arm_ms) &&
              THERMIA_FC16_FIELD(native_app_masks)[2]==0) {
#if defined(THERMIA_FC16_MIGRATION_BODY)
            THERMIA_FC16_FIELD(native_app_transition)(18u /* TX_INACTIVE */,0u,0u,0u,THERMIA_FC16_FIELD(native_app_masks),THERMIA_FC16_FIELD(native_app_times),THERMIA_FC16_FIELD(native_app_phase),THERMIA_FC16_FIELD(native_app_flags),THERMIA_FC16_FIELD(main01_m6_app_page_ms));
#else
            THERMIA_FC16_FIELD(native_app_event)(thermia_ctx.runtime.refresh,::thermia_clean::read_transaction::AppEvent::TxInactive,0u,0u,0u);
#endif
            ESP_LOGE("main01_m6","\033[38;5;130m[FIX33] APP_READ_ACKED_REQUESTABLE_GROUPS locallyOnly=1 NOT_ONLINE=1\033[0m");
          }
          if (config_ack_m6_refresh_owner) {
            // Only ACKs which the ONE UART/DE owner has flushed
            // credit the manual CURRENT-page response. Cache
            // timestamps were captured earlier in CRC-valid RX.
            THERMIA_FC16_FIELD(main01_m6_refresh_ack_mask) |= m6_refresh_bit;
            const uint8_t m=THERMIA_FC16_FIELD(main01_m6_refresh_ack_mask);
            THERMIA_FC16_FIELD(main01_refresh_last_result)="PARTIAL / ACKED CONTROLLER PAGES";
            ESP_LOGE("main01_m6","\033[38;5;130m[M6] CURRENT_PAGE_ACK_RECEIPT page=%04X mask=%02X/0F epoch=%u DE=LOW\033[0m",
              unsigned(st),unsigned(m),unsigned(THERMIA_FC16_FIELD(write_arm_ms)));
            if (m==0x0F) {
              const uint32_t req=THERMIA_FC16_FIELD(write_refresh_request_ms);
              const bool all_fresh=req &&
                THERMIA_FC16_FIELD(native_current_page_epoch)[0]==THERMIA_FC16_FIELD(write_arm_ms) && THERMIA_FC16_FIELD(native_current_page_rx_ms)[0]!=0u && int32_t(THERMIA_FC16_FIELD(native_current_page_rx_ms)[0]-req)>=0 &&
                THERMIA_FC16_FIELD(native_current_page_epoch)[1]==THERMIA_FC16_FIELD(write_arm_ms) && THERMIA_FC16_FIELD(native_current_page_rx_ms)[1]!=0u && int32_t(THERMIA_FC16_FIELD(native_current_page_rx_ms)[1]-req)>=0 &&
                THERMIA_FC16_FIELD(native_current_page_epoch)[2]==THERMIA_FC16_FIELD(write_arm_ms) && THERMIA_FC16_FIELD(native_current_page_rx_ms)[2]!=0u && int32_t(THERMIA_FC16_FIELD(native_current_page_rx_ms)[2]-req)>=0 &&
                THERMIA_FC16_FIELD(native_current_page_epoch)[3]==THERMIA_FC16_FIELD(write_arm_ms) && THERMIA_FC16_FIELD(native_current_page_rx_ms)[3]!=0u && int32_t(THERMIA_FC16_FIELD(native_current_page_rx_ms)[3]-req)>=0 &&
              THERMIA_FC16_FIELD(m6s_epoch)==THERMIA_FC16_FIELD(write_arm_ms) && THERMIA_FC16_FIELD(m6s_oldest_ms)!=0 &&
              THERMIA_FC16_FIELD(m6s_generation)>THERMIA_FC16_FIELD(main01_m6_refresh_base_generation) &&
              (millis()-THERMIA_FC16_FIELD(m6s_oldest_ms))<300000UL;
              THERMIA_FC16_FIELD(main01_m6_refresh_active)=false;
              THERMIA_FC16_FIELD(write_refresh_request_ms)=0;
              THERMIA_FC16_FIELD(write_write_state)=0; // Read-only CURRENT complete; normal service resumes
              if (all_fresh) {
                THERMIA_FC16_FIELD(write_refresh_confirmed_count)++;
                // C5DH: 12 protects against consecutive
                // unconfirmed refresh requests, not against
                // normal successful OEM-style maintenance.
                // A successful FULL owned 4/4 makes the
                // next periodic generation independently safe.
                THERMIA_FC16_FIELD(main01_m6_refresh_attempts)=0;
                // A genuine owner-ACKed 4/4 completion is the
                // only normal success that clears B retry budget.
                THERMIA_FC16_FIELD(main04b_retry_pending_kind)=0u;
                THERMIA_FC16_FIELD(main04b_retry_pending_epoch)=0u;
                THERMIA_FC16_FIELD(main04b_retry_pending_generation)=0u;
                THERMIA_FC16_FIELD(main04b_auto_inflight_kind)=0u;
                THERMIA_FC16_FIELD(main04b_retry_consumed)=false;

                THERMIA_FC16_FIELD(main01_refresh_last_result)="CONFIRMED / FOUR CURRENT PAGES ACKED";
                THERMIA_FC16_OBJECT(thermia_write_status).publish_state("RUNTIME / Four controller CURRENT pages received and ACKed / no parameter writes");
                THERMIA_FC16_OBJECT(main01_m6_transition).execute(5);
                ESP_LOGW("main01_m6","\033[31m[M6] CURRENT_4PAGE_CONFIRMED mask=0F pages=4/4 DE=LOW semanticTX=0\033[0m");
                if (THERMIA_FC16_FIELD(c5al_handoff_epoch)==THERMIA_FC16_FIELD(write_arm_ms) &&
                    THERMIA_FC16_FIELD(c5al_auto_current_armed)) {
                  ESP_LOGW("thermia_write","\033[31m[C5AL] HOT_REJOIN_CURRENT_4PAGE_POSITIVE candidate=0864_0870_0708 freshPages=4/4 snapGen=%u nativeAcceptedEpoch=%u DE_LOW\033[0m",
                    unsigned(THERMIA_FC16_FIELD(m6s_generation)),unsigned(THERMIA_FC16_FIELD(main01_native_accepted_epoch)));
                }
              } else {
                // MAIN03-C0: a rejected 4/4 must not leave
                // an unfinished prior staging generation.
                THERMIA_FC16_FIELD(m6s_stage_mask)=0;
                THERMIA_FC16_FIELD(m6s_stage_epoch)=0;
                // Last proven full snapshot remains usable
                // only while its real age <300s and owner.
                THERMIA_FC16_FIELD(main01_refresh_last_result)="FAILED / PAGE RECEIPT FRESHNESS";
                ESP_LOGE("main01_m6","\033[31m[MAIN03-C0] CURRENT_4PAGE_INVALID_RX_TIME STAGING_REVOKED=1 LAST_GOOD_TTL_UNCHANGED=1 DE=LOW\033[0m");
              }
            }
          }
          if (st==0x085F && ct==5) {
            THERMIA_FC16_FIELD(write_runtime_085f_acked)++;
            THERMIA_FC16_FIELD(exp419_085f_context_ack_count)++;
            if (w2r97_owned_alarm_ack) {
              THERMIA_FC16_FIELD(w2r97_alarm_read_state)=3u;
              ESP_LOGW("thermia_alarm","[WU11-RC04] COMPLETE_POSITIVE CONTROLLER_FC16_085F_5 ACK_SENT=1 epoch=%u ageMs=%u ONE_REQUEST NO_RETRY",
                unsigned(alarm_ack_epoch),unsigned(now_ms-THERMIA_FC16_FIELD(w2r97_alarm_read_tx_ms)));
            }
#if defined(THERMIA_FC16_MIGRATION_BODY)
            do { if (private_diagnostics) { ESP_LOGE("thermia_native_alarm",
              "\033[38;5;130m[NATIVE_ALARM] ===== 085F_CONTEXT_ACK_EXECUTED payload=%s "
              "contextAckCount=%u freshApproval=%u recovery=%u hotRejoin=%u "
              "waitRuntime=%u resume=%u =====\033[0m",
              local_085f_zero ? "ZERO" : "0861_0800",
              unsigned(THERMIA_FC16_FIELD(exp419_085f_context_ack_count)),
              unsigned(THERMIA_FC16_FIELD(write_tx_used)),
              unsigned(THERMIA_FC16_FIELD(write_recovery_in_progress)),
              unsigned(THERMIA_FC16_FIELD(write_hot_rejoin_in_progress)),
              unsigned(THERMIA_FC16_FIELD(write_hot_rejoin_wait_runtime)),
              unsigned(THERMIA_FC16_FIELD(write_resume_started) && !THERMIA_FC16_FIELD(write_resume_done))); } } while (false);
#else
            ESP_LOGE("thermia_native_alarm",
              "\033[38;5;130m[NATIVE_ALARM] ===== 085F_CONTEXT_ACK_EXECUTED payload=%s "
              "contextAckCount=%u freshApproval=%u recovery=%u hotRejoin=%u "
              "waitRuntime=%u resume=%u =====\033[0m",
              local_085f_zero ? "ZERO" : "0861_0800",
              unsigned(THERMIA_FC16_FIELD(exp419_085f_context_ack_count)),
              unsigned(THERMIA_FC16_FIELD(write_tx_used)),
              unsigned(THERMIA_FC16_FIELD(write_recovery_in_progress)),
              unsigned(THERMIA_FC16_FIELD(write_hot_rejoin_in_progress)),
              unsigned(THERMIA_FC16_FIELD(write_hot_rejoin_wait_runtime)),
              unsigned(THERMIA_FC16_FIELD(write_resume_started) && !THERMIA_FC16_FIELD(write_resume_done)));
#endif
          }
          THERMIA_FC16_OBJECT(thermia_write_runtime_fc16_ack_sensor).publish_state(float(THERMIA_FC16_FIELD(write_runtime_fc16_ack_count)));

          if(resume_page) ESP_LOGE("thermia_write","[WRITE] EXPORT_RESUME_PAGE_ACK_EXECUTED start=%04X count=%u DE=LOW",unsigned(st),unsigned(ct));
          else { ESP_LOGD("thermia_write","[WRITE] RUNTIME_FC16_ACK_EXECUTED start=%04X count=%u DE=LOW",unsigned(st),unsigned(ct)); }

          if (local_config) {
            THERMIA_FC16_FIELD(exp420_config_owned_ack_count)++;
            if (config_ack_owner_code==2)
              THERMIA_FC16_FIELD(exp420_config_autonomous_03e8_count)++;

            const char *owner=
              config_ack_owner_code==15 ? "SVC28_EXACT_SERVICE_READ_ACK" :
#if !defined(THERMIA_FC16_MIGRATION_BODY) || defined(THERMIA_SERVICE_MIGRATION)
              config_ack_owner_code==14 ? "SVC36_SERVICE_WRITE_CONFIRM_ACK" :
#endif
              config_ack_owner_code==13 ? "SVC5_USER_0410_SCOPED_ACK" :
              config_ack_owner_code==12 ? "M6_CALENDAR_6PAGE" :
              config_ack_owner_code==11 ? "M6_CURRENT_4PAGE" :
              config_ack_owner_code==1 ? "03E8_TRANSACTION" :
              config_ack_owner_code==2 ? "03E8_AUTONOMOUS_IDLE" :
              config_ack_owner_code==3 ? "042E_EXP378" :
              config_ack_owner_code==4 ? "0442_EXP379" :
              config_ack_owner_code==5 ? "0546_EXP380" :
              config_ack_owner_code==6 ? "EXP410_CALENDAR" :
              config_ack_owner_code==7 ? "ORDERED_RESUME" :
              config_ack_owner_code==8 ? "GENERIC_EXP431" :
              config_ack_owner_code==10 ? "CALENDAR_READER_HW_CALENDAR_EDITOR" :
              "UNKNOWN";

            // CURRENT 4-page and calendar 12-page routine ACKs are
            // high-frequency telemetry, not ERROR events.
            if(config_ack_owner_code==11 || config_ack_owner_code==12) {
              ESP_LOGD("thermia_config_ack", "[CONFIG_ACK/443] CONFIG_OWNED_ACK_EXECUTED page=%04X ownerCode=%u count=%u",unsigned(st),unsigned(config_ack_owner_code),unsigned(THERMIA_FC16_FIELD(exp420_config_owned_ack_count)));
            } else ESP_LOGE("thermia_config_ack",
              "\033[38;5;130m[CONFIG_ACK/443] ===== CONFIG_OWNED_ACK_EXECUTED "
              "start=%04X count=%u owner=%s ownerCode=%u ownedAckCount=%u "
              "auto03E8=%u =====\033[0m",
              unsigned(st),unsigned(ct),owner,unsigned(config_ack_owner_code),
              unsigned(THERMIA_FC16_FIELD(exp420_config_owned_ack_count)),
              unsigned(THERMIA_FC16_FIELD(exp420_config_autonomous_03e8_count)));

            if (config_ack_owner_code==10) {
              ESP_LOGE("thermia_calendar_reader",
                "\033[38;5;130m[CALENDAR_READER] ===== OWNED_ACK_EXECUTED start=%04X count=%u stateBefore=%u stateNow=%u action=%u =====\033[0m",
                unsigned(st),unsigned(ct),unsigned(calendar_reader_state_before),
                unsigned(THERMIA_FC16_FIELD(exp452_state)),unsigned(THERMIA_FC16_FIELD(exp452_action)));
            }
          }

          // RUNTIME_ACK ownership changes happen only after the ACK
          // has actually been transmitted.
          if (local_085f_zero || (st==0x0864 && ct==4)) {
            THERMIA_FC16_FIELD(exp418_0870_token)=true;
            THERMIA_FC16_FIELD(exp418_0870_token_source)=local_085f_zero ? 1 : 2;
            THERMIA_FC16_FIELD(exp418_0870_token_set_count)++;
            THERMIA_RUNTIME_TRACE_E("thermia_runtime_ack",
              "\033[38;5;130m[RUNTIME_ACK] ===== 0870_TOKEN_SET source=%s "
              "setCount=%u token=1 0708_PRESERVES=1 =====\033[0m",
              local_085f_zero ? "085F_ZERO_ACK" : "0864_ACK",
              unsigned(THERMIA_FC16_FIELD(exp418_0870_token_set_count)));
          }

          if (runtime_ack_is_0870) {
            if (THERMIA_FC16_FIELD(exp418_0870_token)) {
              const uint8_t source=THERMIA_FC16_FIELD(exp418_0870_token_source);
              THERMIA_FC16_FIELD(exp418_0870_token)=false;
              THERMIA_FC16_FIELD(exp418_0870_token_source)=0;
              THERMIA_FC16_FIELD(exp418_0870_token_consume_count)++;
              THERMIA_RUNTIME_TRACE_E("thermia_runtime_ack",
                "\033[38;5;130m[RUNTIME_ACK] ===== 0870_TOKEN_CONSUMED source=%s "
                "consumeCount=%u token=0 ACK_EXECUTED=1 =====\033[0m",
                source==1 ? "085F_ZERO_ACK" : (source==2 ? "0864_ACK" : "UNKNOWN"),
                unsigned(THERMIA_FC16_FIELD(exp418_0870_token_consume_count)));
            } else if (runtime_ack_0870_recovery_passthrough) {
              THERMIA_FC16_FIELD(exp418_0870_recovery_bypass_count)++;
              ESP_LOGE("thermia_runtime_ack",
                "\033[38;5;130m[RUNTIME_ACK] ===== 0870_RECOVERY_PASSTHROUGH "
                "bypassCount=%u token=0 ACK_EXECUTED=1 recovery=%u hotRejoin=%u resume=%u =====\033[0m",
                unsigned(THERMIA_FC16_FIELD(exp418_0870_recovery_bypass_count)),
                unsigned(THERMIA_FC16_FIELD(write_recovery_in_progress)),
                unsigned(THERMIA_FC16_FIELD(write_hot_rejoin_wait_runtime)),
                unsigned(THERMIA_FC16_FIELD(write_resume_started) && !THERMIA_FC16_FIELD(write_resume_done)));
            }
          }

          if (resume_page && THERMIA_FC16_FIELD(c5ac_cold_join_sparse)) {
            static const uint16_t jst[22]={0x04BA,0x04D8,0x04F6,0x050A,0x051E,0x0532,0x0546,0x055A,0x057B,0x059C,0x05BD,0x05DE,0x05FF,0x0620,0x0641,0x0662,0x0683,0x06A4,0x06C5,0x06EA,0x06F1,0x06F4};
            static const uint16_t jct[22]={22,27,14,19,10,18,20,33,33,33,33,33,33,33,33,33,33,33,33,7,3,19};
            for (uint8_t j=0;j<22;j++) if (st==jst[j] && ct==jct[j]) {
              THERMIA_FC16_FIELD(c5ac_join_page_mask)|=(uint32_t(1)<<j); break;
            }
            const uint32_t mask=THERMIA_FC16_FIELD(c5ac_join_page_mask);
            uint8_t unique=0;
            for (uint8_t j=0;j<22;j++) unique+=uint8_t((mask>>j)&1U);
            THERMIA_FC16_FIELD(write_resume_pages_acked)=unique;
            ESP_LOGE("thermia_write","[C5AC] JOIN_PAGE_ACK %04X/%u unique=%u/22 repeats=%u mask=%06lX OWNER_NOT_QUALIFIED",unsigned(st),unsigned(ct),unsigned(unique),unsigned(THERMIA_FC16_FIELD(c5ac_join_page_repeats)),(unsigned long)mask);
            if (mask==0x003FFFFFUL) {
              // Complete page collection is distinct from session qualification.
              // FC03/current snapshots and accepted owner still required.
              THERMIA_FC16_FIELD(write_resume_done)=true;
              THERMIA_FC16_OBJECT(thermia_write_status).publish_state("RUNNING / C5AC cold join 22 unique pages ACKed / awaiting session acceptance and FC03");
              THERMIA_FC16_OBJECT(thermia_write_last_event).publish_state("C5AC pages collected; no ownership or cache-freshness inferred");
            } else {
              char msg[112]; snprintf(msg,sizeof(msg),"RUNNING / C5AC cold join %u/22 known pages ACKed / NOT QUALIFIED",unsigned(unique));
              THERMIA_FC16_OBJECT(thermia_write_status).publish_state(msg);
            }
          } else if (resume_page) {
            THERMIA_FC16_FIELD(write_resume_pages_acked)++; THERMIA_FC16_FIELD(write_resume_expected_index)++;
            if (st==0x06F4 && ct==19 && THERMIA_FC16_FIELD(write_resume_expected_index)==22) {
              THERMIA_FC16_FIELD(write_resume_done)=true;
              THERMIA_FC16_OBJECT(thermia_write_status).publish_state(THERMIA_FC16_FIELD(main01_m7_0662_tail_active)?
                "RUNNING / C5AJ 0662 tail reached 06F4; await FC03/config sync":
                "COMPLETE / POSITIVE / stalled export resumed 04A6 -> 06F4 with runtime interleaving");
              THERMIA_FC16_OBJECT(thermia_write_last_event).publish_state(THERMIA_FC16_FIELD(main01_m7_0662_tail_active)?
                "C5AJ_TAIL_COMPLETE: 06F4 ACKed; FC03/config not yet qualified":
                "EXPORT_RESUME_POSITIVE: ordered continuation reached and ACKed 06F4/count19");
              ESP_LOGE("thermia_write","\033[31m[WRITE] ===== EXPORT_RESUME_POSITIVE pagesAfter04A6=%u runtimeInterleaves=%u duration=%ums challenges=%u R1used=%u resync=%u drops=%u DE=LOW =====\033[0m",unsigned(THERMIA_FC16_FIELD(write_resume_pages_acked)),unsigned(THERMIA_FC16_FIELD(write_resume_runtime_interleaves)),unsigned(now_ms-THERMIA_FC16_FIELD(write_resume_start_ms)),unsigned(THERMIA_FC16_FIELD(write_challenge_count)),unsigned(THERMIA_FC16_FIELD(write_tx_used)),unsigned(THERMIA_FC16_FIELD(thermia_parser_resync_count)-THERMIA_FC16_FIELD(write_resync_baseline)),unsigned(THERMIA_FC16_FIELD(thermia_rx_buffer_drop_count)-THERMIA_FC16_FIELD(write_drop_baseline)));
            } else {
              static const uint16_t nst[22]={0x04BA,0x04D8,0x04F6,0x050A,0x051E,0x0532,0x0546,0x055A,0x057B,0x059C,0x05BD,0x05DE,0x05FF,0x0620,0x0641,0x0662,0x0683,0x06A4,0x06C5,0x06EA,0x06F1,0x06F4};
              static const uint16_t nct[22]={22,27,14,19,10,18,20,33,33,33,33,33,33,33,33,33,33,33,33,7,3,19};
              const uint8_t ni=THERMIA_FC16_FIELD(write_resume_expected_index);
              char msg[96]; snprintf(msg,sizeof(msg),"RUNNING / export resume %u/22 ACKed / next %04X-count%u",unsigned(THERMIA_FC16_FIELD(write_resume_pages_acked)),unsigned(nst[ni]),unsigned(nct[ni]));
              THERMIA_FC16_OBJECT(thermia_write_status).publish_state(msg);
            }
          }
        }
      } else if (THERMIA_FC16_FIELD(write_stage)==40 && !s92_runtime_fc16_owner &&
                 s92_runtime_known_shape && !local_runtime_ack_proven) {
        // FIX39 R1: after an ESP-only restart or retained runtime,
        // this XTR-known geometry is OBSERVED, not an unknown
        // frame and never native-owner proof. FIX34 LIVE's
        // 0820/count18 must not poison later cold recovery.
        // No ACK, no TX and no increment of unknown-frame guard.
        if (THERMIA_FC16_FIELD(write_fc16_seen)==1 || (THERMIA_FC16_FIELD(write_fc16_seen)%16U)==0)
          ESP_LOGE("thermia_write",
            "\033[38;5;130m[FIX39] KNOWN_FC16_NO_OWNER start=%04X count=%u NO_ACK TX_LOCKED DE_LOW\033[0m",
            unsigned(st),unsigned(ct));
      } else {
        THERMIA_FC16_FIELD(write_runtime_unknown_fc16_count)++;

#if defined(THERMIA_FC16_MIGRATION_BODY)
        do { if (private_diagnostics) { ESP_LOGE("thermia_write","\033[31m[WRITE] ===== RUNTIME_UNKNOWN_FC16 start=%04X count=%u bc=%u len=%u NO_ACK RAW=%s =====\033[0m",
          unsigned(st),unsigned(ct),unsigned(bc),unsigned(bytes.size()),raw325); } } while (false);
#else
        ESP_LOGE("thermia_write","\033[31m[WRITE] ===== RUNTIME_UNKNOWN_FC16 start=%04X count=%u bc=%u len=%u NO_ACK RAW=%s =====\033[0m",
          unsigned(st),unsigned(ct),unsigned(bc),unsigned(bytes.size()),raw325);
#endif
        write_stop("COMPLETE / INCONCLUSIVE / unknown runtime FC16 shape",
                    "unknown runtime FC16 captured; no ACK");
      }
    }
  }
}
#endif // THERMIA_FC16_BODY_ACTIVE

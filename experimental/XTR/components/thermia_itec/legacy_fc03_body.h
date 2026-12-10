// Private shared legacy FC03 statement body. Deliberately no include guard: included only
// by a profile wrapper within its existing frame callback. The inactive top-level include
// (ESPHome includes copies this header) emits no declarations.
#if defined(THERMIA_FC03_BODY_ACTIVE)
      if ((THERMIA_FC03_FIELD(write_stage)>=4) && fc==0x03 && bytes.size()==8) {
        const uint16_t st=(uint16_t(bytes[2])<<8)|bytes[3], ct=(uint16_t(bytes[4])<<8)|bytes[5];
        using FC03Cleanup=::thermia_clean::read_transaction::CleanupRule;
        const auto send_fc03=[&](const uint8_t* frame,size_t len,FC03Cleanup cleanup){
          return ::thermia_clean::read_transaction::send_owned_response_with_cleanup(cleanup,
            [&](){delay_microseconds_safe(1000);},
            [&](){return s92_tx_owner_send(frame,len);},
            [&](){delay_microseconds_safe(1000); THERMIA_FC03_OBJECT(waveshare_rs485_direction).turn_off();});
        };
        if (THERMIA_FC03_FIELD(write_stage)==4) {
          do { if (private_diagnostics) { ESP_LOGE("thermia_write","\033[31m[WRITE] ===== ALTERNATE_AFTER_03E8_ACK FC03 start=%04X count=%u sinceACK=%ums NO_TX RAW=%s =====\033[0m",
            unsigned(st),unsigned(ct),unsigned(now_ms-THERMIA_FC03_FIELD(native_startup_ack_ms)[0]),raw325); } } while (false);
          write_stop("COMPLETE / INCONCLUSIVE / FC03 appeared before 03FC ACK","post-03E8-ACK FC03 captured; no response");
        } else if (THERMIA_FC03_FIELD(write_stage)==5) {
          do { if (private_diagnostics) { ESP_LOGE("thermia_write","\033[31m[WRITE] ===== ALTERNATE_AFTER_03FC_ACK FC03 start=%04X count=%u sinceACK=%ums NO_TX RAW=%s =====\033[0m",
            unsigned(st),unsigned(ct),unsigned(now_ms-THERMIA_FC03_FIELD(native_startup_ack_ms)[1]),raw325); } } while (false);
          write_stop("COMPLETE / INCONCLUSIVE / FC03 appeared after 03FC ACK","post-03FC-ACK FC03 captured; no response");
        } else if (THERMIA_FC03_FIELD(write_stage)==40 &&
                   THERMIA_FC03_FIELD(svcclk_state)==1u && st==0x0708u && ct==6u &&
                   !THERMIA_FC03_FIELD(native_app_flags)[0] &&
                   THERMIA_FC03_FIELD(native_app_masks)[2]==0u) {
          // One controller-offered 0708 slot, one OEM request-bit
          // selector. NO unsolicited TX. The S92 sender independently
          // verifies exact selector, CRC, session and one-shot budget.
          const uint32_t epoch=THERMIA_FC03_FIELD(write_arm_ms);
          const uint32_t t=millis();
          const bool ok=!THERMIA_FC03_FIELD(w2r36_abort_latched) && !THERMIA_FC03_FIELD(w2r79f_write_user_manual_lockout) &&
            (!THERMIA_FC03_FIELD(svcclk_daily_pending) || THERMIA_FC03_OBJECT(svcclk_auto_sync_enable).state) &&
            THERMIA_FC03_FIELD(svcclk_epoch)==epoch && epoch!=0u &&
            THERMIA_FC03_FIELD(main01_m6_session_state)==5u &&
            THERMIA_FC03_FIELD(main01_m6_session_epoch)==epoch &&
            THERMIA_FC03_FIELD(main01_native_accepted_epoch)==epoch &&
            THERMIA_FC03_FIELD(svcclk_arm_ms)!=0u && uint32_t(t-THERMIA_FC03_FIELD(svcclk_arm_ms))<=45000u &&
            THERMIA_FC03_FIELD(svcclk_attempts)==0u &&
            THERMIA_FC03_FIELD(native_physical_ledger_idle)(THERMIA_FC03_FIELD(native_transaction_state)[1],THERMIA_FC03_FIELD(oemw_alert_pending),THERMIA_FC03_FIELD(oemw_read_pending)) &&
            !THERMIA_FC03_FIELD(native_app_flags)[0] &&
            THERMIA_FC03_FIELD(native_app_masks)[2]==0u &&
            !THERMIA_FC03_FIELD(main01_m6_refresh_active) &&
            !THERMIA_FC03_FIELD(write_pending_valid) && THERMIA_FC03_FIELD(write_write_state)==0u &&
            THERMIA_FC03_FIELD(write_dirty_mask)==0u &&
            !THERMIA_FC03_FIELD(write_recovery_in_progress) &&
            !THERMIA_FC03_FIELD(write_hot_rejoin_in_progress) &&
            THERMIA_FC03_FIELD(thermia_parser_resync_count)==THERMIA_FC03_FIELD(write_resync_baseline) &&
            THERMIA_FC03_FIELD(thermia_rx_buffer_drop_count)==THERMIA_FC03_FIELD(write_drop_baseline);
          if (!ok) {
            THERMIA_FC03_FIELD(svcclk_state)=5u;
            THERMIA_FC03_OBJECT(service_clock_sync_status).publish_state("COMPLETE / INCONCLUSIVE / clock selector guards failed / NO TX");
            return;
          }
          uint8_t f[17]={0x0F,0x03,0x0C,0x20,0,0,0,0x20,0,0,0,0,0,0,6,0,0};
          [[maybe_unused]] const uint16_t crc=::thermia_clean::read_transaction::WireMatch::seal_read_reply(f,sizeof(f),crc16_modbus);
          const bool sent=send_fc03(f,sizeof(f),FC03Cleanup::always);
          if (!sent) {
            THERMIA_FC03_FIELD(svcclk_state)=5u;
            THERMIA_FC03_OBJECT(service_clock_sync_status).publish_state("COMPLETE / INCONCLUSIVE / S92 denied clock selector");
            return;
          }
          THERMIA_FC03_FIELD(svcclk_state)=2u;
          THERMIA_FC03_FIELD(svcclk_selector_ms)=millis();
          THERMIA_FC03_OBJECT(service_clock_sync_status).publish_state("RUNNING / W0+W2 bit13 selector sent / waiting exact 06EA/7 pull");
          do { if (private_diagnostics) { ESP_LOGW("service_clock","[Service-dev004] CLOCK_SELECTOR_TX W0=2000 W2=2000 S92=SOLE noRTCConfirmation=1"); } } while (false);
          return;
        } else if (THERMIA_FC03_FIELD(write_stage)==40 &&
                   THERMIA_FC03_FIELD(svcclk_state)==2u && st==0x06EAu && ct==7u) {
          // OEM asks for the seven clock words after our scoped selector.
          // Return exactly one user-frozen local HA time image.
          const uint32_t t=millis();
          const bool ok=!THERMIA_FC03_FIELD(w2r36_abort_latched) && !THERMIA_FC03_FIELD(w2r79f_write_user_manual_lockout) &&
            (!THERMIA_FC03_FIELD(svcclk_daily_pending) || THERMIA_FC03_OBJECT(svcclk_auto_sync_enable).state) &&
            THERMIA_FC03_FIELD(svcclk_epoch)!=0u &&
            THERMIA_FC03_FIELD(svcclk_epoch)==THERMIA_FC03_FIELD(write_arm_ms) &&
            THERMIA_FC03_FIELD(svcclk_selector_ms)!=0u &&
            uint32_t(t-THERMIA_FC03_FIELD(svcclk_selector_ms))<=15000u &&
            THERMIA_FC03_FIELD(svcclk_attempts)==0u &&
            THERMIA_FC03_FIELD(main01_m6_session_state)==5u &&
            THERMIA_FC03_FIELD(main01_native_accepted_epoch)==THERMIA_FC03_FIELD(write_arm_ms) &&
            THERMIA_FC03_FIELD(thermia_parser_resync_count)==THERMIA_FC03_FIELD(write_resync_baseline) &&
            THERMIA_FC03_FIELD(thermia_rx_buffer_drop_count)==THERMIA_FC03_FIELD(write_drop_baseline);
          if (!ok) {
            THERMIA_FC03_FIELD(svcclk_state)=5u;
            THERMIA_FC03_OBJECT(service_clock_sync_status).publish_state("COMPLETE / INCONCLUSIVE / clock page pull guard denied / NO TX");
            return;
          }
          // Refresh clock right at the real OEM data pull rather
          // than using the earlier HA click as a timestamp.
          const auto ha_live=THERMIA_FC03_OBJECT(service_ha_time).now();
          if (!THERMIA_FC03_FIELD(service_ha_time_synced) || !ha_live.is_valid() ||
              ha_live.year<2000 || ha_live.year>2099 ||
              ha_live.month<1 || ha_live.month>12 ||
              ha_live.day_of_month<1 || ha_live.day_of_month>31 ||
              ha_live.hour>23 || ha_live.minute>59 || ha_live.second>59 ||
              ha_live.day_of_week<1 || ha_live.day_of_week>7) {
            THERMIA_FC03_FIELD(svcclk_state)=5u;
            THERMIA_FC03_OBJECT(service_clock_sync_status).publish_state("COMPLETE / INCONCLUSIVE / HA time became invalid / NO CLOCK DATA TX");
            return;
          }
          // Service-dev006: ONLY the physical write payload uses
          // UTC fields. In dev005 the native controller returned a
          // +1h30s local time after the HA local-hour payload on a
          // UTC+1 installation. UTC input is a bounded hypothesis,
          // NOT proof of how other controllers/timezones behave.
          // The existing independent controller FC16 semantic
          // comparison still uses local wall-clock time.
          const time_t ha_epoch_utc=ha_live.timestamp;
          struct tm ha_utc{};
          if(gmtime_r(&ha_epoch_utc,&ha_utc)==nullptr ||
             ha_utc.tm_year<100 || ha_utc.tm_year>199 ||
             ha_utc.tm_sec<0 || ha_utc.tm_sec>59 ||
             ha_utc.tm_min<0 || ha_utc.tm_min>59 ||
             ha_utc.tm_hour<0 || ha_utc.tm_hour>23 ||
             ha_utc.tm_mday<1 || ha_utc.tm_mday>31 ||
             ha_utc.tm_mon<0 || ha_utc.tm_mon>11 ||
             ha_utc.tm_wday<0 || ha_utc.tm_wday>6) {
            THERMIA_FC03_FIELD(svcclk_state)=5u;
            THERMIA_FC03_OBJECT(service_clock_sync_status).publish_state("COMPLETE / INCONCLUSIVE / invalid UTC clock input / NO CLOCK DATA TX");
            return;
          }
          THERMIA_FC03_FIELD(svcclk_desired)[0]=uint16_t(ha_utc.tm_sec);
          THERMIA_FC03_FIELD(svcclk_desired)[1]=uint16_t(ha_utc.tm_min);
          THERMIA_FC03_FIELD(svcclk_desired)[2]=uint16_t(ha_utc.tm_hour);
          THERMIA_FC03_FIELD(svcclk_desired)[3]=uint16_t(ha_utc.tm_mday);
          THERMIA_FC03_FIELD(svcclk_desired)[4]=uint16_t(ha_utc.tm_mon+1);
          THERMIA_FC03_FIELD(svcclk_desired)[5]=uint16_t(ha_utc.tm_year-100);
          THERMIA_FC03_FIELD(svcclk_desired)[6]=uint16_t((ha_utc.tm_wday+6)%7);
          uint8_t rsp[19]={};
          ::thermia_clean::read_transaction::WireMatch::encode_read_reply(rsp,7u,THERMIA_FC03_FIELD(svcclk_desired),crc16_modbus);
          const bool sent=send_fc03(rsp,sizeof(rsp),FC03Cleanup::always);
          if (!sent) {
            THERMIA_FC03_FIELD(svcclk_state)=5u;
            THERMIA_FC03_OBJECT(service_clock_sync_status).publish_state("COMPLETE / INCONCLUSIVE / S92 denied clock data page");
            return;
          }
          THERMIA_FC03_FIELD(svcclk_attempts)=1u;
          THERMIA_FC03_FIELD(svcclk_sent_ms)=millis();
          THERMIA_FC03_FIELD(svcclk_state)=3u;
          THERMIA_FC03_OBJECT(service_clock_sync_status).publish_state("RUNNING / one seven-word clock page physically sent / waiting controller FC16");
          ESP_LOGW("service_clock", "[Service-dev025] CLOCK_PAGE_TX_UTC_RESTORED 06EA/7 hour=%u minute=%u second=%u date=%u-%02u-%02u singleShot=1 wait=CONTROLLER_FC16",
            unsigned(THERMIA_FC03_FIELD(svcclk_desired)[2]),unsigned(THERMIA_FC03_FIELD(svcclk_desired)[1]),unsigned(THERMIA_FC03_FIELD(svcclk_desired)[0]),
            unsigned(2000u+THERMIA_FC03_FIELD(svcclk_desired)[5]),unsigned(THERMIA_FC03_FIELD(svcclk_desired)[4]),unsigned(THERMIA_FC03_FIELD(svcclk_desired)[3]));
          return;
        } else if (THERMIA_FC03_FIELD(write_stage)==40) {
          const uint8_t ws=THERMIA_FC03_FIELD(write_write_state);

          // NATIVE_PAGE_TX — generic desired-page response core.
          // W2R72: masked page-image constructor. This is the only
          // place allowed to create a multi-word FC03 image.
          // No new physical TX is authorized by this helper;
          // caller-owned semantic state must account for every bit.
          auto w2r72_build_masked_parameter_page =
            [&](uint8_t count, const uint16_t *baseline,
                uint32_t changed_mask, const uint16_t *desired,
                uint8_t *frame, size_t capacity)->size_t {
              if (baseline==nullptr || desired==nullptr || frame==nullptr ||
                  count==0u || count>20u || changed_mask==0u ||
                  (changed_mask>>count)!=0u ||
                  capacity<size_t(5u+2u*count)) return 0u;
              // This builder deliberately accepts only controller
              // parameter page geometries, never calendar or 0708.
              if (count!=14u && count!=15u && count!=13u && count!=20u)
                return 0u;
              const size_t n=size_t(5u+2u*count);
              frame[0]=0x0Fu; frame[1]=0x03u;
              frame[2]=uint8_t(count*2u);
              for(uint8_t i=0u;i<count;i++) {
                const uint16_t v=(changed_mask&(uint32_t(1u)<<i)) ?
                  desired[i] : baseline[i];
                frame[3u+2u*i]=uint8_t(v>>8);
                frame[4u+2u*i]=uint8_t(v);
              }
              ::thermia_clean::read_transaction::WireMatch::seal_read_reply(frame,n,crc16_modbus);
              return n;
            };

          auto native_page_tx_build_desired_page =
            [&](uint8_t count,
                const uint16_t *source_words,
                uint8_t target_word,
                uint16_t target_value,
                uint8_t *frame,
                size_t frame_capacity,
                uint16_t &original,
                uint16_t &crc_out,
                char *hex_out,
                size_t hex_capacity)->size_t {
              const size_t frame_len=size_t(5) + size_t(count)*2;
              if (count==0 || count>33 || target_word>=count ||
                  frame_capacity<frame_len ||
                  hex_capacity<(frame_len*2 + 1)) {
                THERMIA_FC03_FIELD(native_generic_build_fail_count)++;
                return 0;
              }

              original=source_words[target_word];
              frame[0]=0x0F;
              frame[1]=0x03;
              frame[2]=uint8_t(count*2);

              // Keep calendar's 33-word image source-identical;
              // parameters now use the shared mask-aware builder,
              // deliberately with a singleton mask in W2R72.
              bool built_masked=false;
              if (count==14u || count==15u || count==13u || count==20u) {
                uint16_t desired_words[20]={};
                uint32_t mask=uint32_t(1u)<<target_word;
                desired_words[target_word]=target_value;
                const size_t made=w2r72_build_masked_parameter_page(
                  count,source_words,mask,
                  desired_words,frame,frame_capacity);
                if(made!=frame_len) {
                  THERMIA_FC03_FIELD(native_generic_build_fail_count)++;
                  return 0u;
                }
                built_masked=true;
              }
              if(!built_masked) {
                for (uint8_t i=0;i<count;i++) {
                  const uint16_t v=(i==target_word) ? target_value : source_words[i];
                  frame[3+size_t(i)*2]=uint8_t((v>>8)&0xFF);
                  frame[4+size_t(i)*2]=uint8_t(v&0xFF);
                }
                ::thermia_clean::read_transaction::WireMatch::seal_read_reply(frame,frame_len,crc16_modbus);
              }
              crc_out=uint16_t(frame[frame_len-2]) |
                (uint16_t(frame[frame_len-1])<<8);

              static const char hx421[]="0123456789ABCDEF";
              size_t hp=0;
              for (size_t i=0;i<frame_len;i++) {
                hex_out[hp++]=hx421[(frame[i]>>4)&0x0F];
                hex_out[hp++]=hx421[frame[i]&0x0F];
              }
              hex_out[hp]='\0';
              return frame_len;
            };

          auto native_page_tx_tx_desired_page =
            [&](const uint8_t *frame, size_t frame_len,
                uint16_t page_start, uint8_t count) -> bool {
              if (!send_fc03(frame,frame_len,FC03Cleanup::success_only)) { write_stop("ABORTED / native TX owner refused response", "S92 guarded native send refused; no next stage"); return false; }

              THERMIA_FC03_FIELD(native_generic_page_tx_count)++;
              THERMIA_FC03_FIELD(native_generic_last_page)=page_start;
              ESP_LOGE("thermia_native_page_tx",
                "\033[38;5;130m[NATIVE_PAGE_TX] ===== GENERIC_PAGE_TX_EXECUTED "
                "page=%04X count=%u frameLen=%u txCount=%u DE=LOW =====\033[0m",
                unsigned(page_start),unsigned(count),unsigned(frame_len),
                unsigned(THERMIA_FC03_FIELD(native_generic_page_tx_count)));
              return true;
            };

          // W2R49: the three legacy CURRENT-page selectors and refresh requests
          // use one owner-indexed native 0708 emitter *inside* the existing S92 RX
          // callback. These are byte-for-byte the already present six frames;
          // this helper creates no second TX path, new lease, or setting permission.
          // Owner 0 = 042E (15), 1 = 0442 (13), 2 = 0546 (20).
          // action 0 = CURRENT refresh, 1 = DESIRED selector.
          auto native_legacy_emit_0708 = [&](uint8_t owner, uint8_t action)->bool {
            static const uint8_t frames[3][2][17] = {
              {
                {0x0F,0x03,0x0C,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x08,0x00,0x00,0x00,0x06,0x7C,0xB7},
                {0x0F,0x03,0x0C,0x00,0x00,0x00,0x08,0x00,0x00,0x00,0x08,0x00,0x00,0x00,0x06,0x1B,0x77}
              },
              {
                {0x0F,0x03,0x0C,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x10,0x00,0x00,0x00,0x06,0x5C,0xB5},
                {0x0F,0x03,0x0C,0x00,0x00,0x00,0x10,0x00,0x00,0x00,0x10,0x00,0x00,0x00,0x06,0x91,0x75}
              },
              {
                {0x0F,0x03,0x0C,0x00,0x00,0x00,0x00,0x00,0x01,0x00,0x00,0x00,0x00,0x00,0x06,0x8D,0xB6},
                {0x0F,0x03,0x0C,0x00,0x01,0x00,0x00,0x00,0x01,0x00,0x00,0x00,0x00,0x00,0x06,0x89,0x4A}
              }
            };
            // Compile-time owned callsites pass 0..2 and action 0..1.
            if (owner>=3u || action>=2u) return false;
            if (!send_fc03(frames[owner][action],sizeof(frames[owner][action]),FC03Cleanup::success_only)) {
              write_stop("ABORTED / native TX owner refused response", "S92 guarded native send refused; no next stage");
              return false;
            }
            return true;
          };
          // Same qualification as the original DHW_NATIVE/379/380 refresh branches.
          // Individual owner 0442 retains its additional 042E state guard.
          auto native_legacy_refresh_ready = [&]()->bool {
            const uint32_t runtime_age=THERMIA_FC03_FIELD(write_runtime_enter_ms)?millis()-THERMIA_FC03_FIELD(write_runtime_enter_ms):0;
            return THERMIA_FC03_FIELD(write_active) && THERMIA_FC03_FIELD(write_stage)==40 &&
              THERMIA_FC03_FIELD(write_runtime_fc16_ack_count)>=1 && THERMIA_FC03_FIELD(write_runtime_0708_reply_count)>=1 &&
              THERMIA_FC03_FIELD(write_runtime_unknown_fc16_count)==0 && THERMIA_FC03_FIELD(write_runtime_unknown_fc03_count)==0 &&
              THERMIA_FC03_FIELD(write_peer_fc17_count)==0 && THERMIA_FC03_FIELD(write_peer_fc16_ack_count)==0 &&
              THERMIA_FC03_FIELD(thermia_parser_resync_count)==THERMIA_FC03_FIELD(write_resync_baseline) &&
              THERMIA_FC03_FIELD(thermia_rx_buffer_drop_count)==THERMIA_FC03_FIELD(write_drop_baseline) &&
              runtime_age>=10000UL && THERMIA_FC03_FIELD(write_write_state)==0 && THERMIA_FC03_FIELD(write_dirty_mask)==0;
          };

          // W2R51: ONE shared DHW_NATIVE/379/380 legacy selector/desired transaction
          // preflight, phase, and NATIVE_PAGE_TX page builder IN THE EXISTING S92 RX owner.
          // No state inference from an ACK, second UART, new TX lease or new frame.
          // Owner index 0=042E/15, 1=0442/13, 2=0546/20.
          auto native_legacy_cached_age = [&](uint8_t owner, uint32_t at_ms)->uint32_t {
            if (owner==0u) return THERMIA_FC03_FIELD(native_cfg_dhw_cache_ms)?at_ms-THERMIA_FC03_FIELD(native_cfg_dhw_cache_ms):0xFFFFFFFFUL;
            if (owner==1u) return THERMIA_FC03_FIELD(native_cfg_cooling_cache_ms)?at_ms-THERMIA_FC03_FIELD(native_cfg_cooling_cache_ms):0xFFFFFFFFUL;
            if (owner==2u) return THERMIA_FC03_FIELD(native_cfg_mode_cache_ms)?at_ms-THERMIA_FC03_FIELD(native_cfg_mode_cache_ms):0xFFFFFFFFUL;
            return 0xFFFFFFFFUL;
          };
          auto native_legacy_selector_ready = [&](uint8_t owner, uint32_t age)->bool {
            return owner<3u && age<=15000UL &&
              THERMIA_FC03_FIELD(write_write_state)==0u && THERMIA_FC03_FIELD(write_dirty_mask)==0u;
          };
          auto native_legacy_desired_ready = [&](uint8_t owner, uint32_t age)->bool {
            if (!native_legacy_selector_ready(owner,age)) return false;
            const uint32_t responses=owner==0u?THERMIA_FC03_FIELD(native_cfg_dhw_semantic_responses):
              (owner==1u?THERMIA_FC03_FIELD(native_cfg_cooling_semantic_responses):THERMIA_FC03_FIELD(native_cfg_mode_semantic_responses));
            if (responses>=1u) return false;
            if (owner>=1u && !::thermia_clean::read_transaction::ConfigTransactionLifecycle::prior_owner_terminal(
                THERMIA_FC03_FIELD(native_legacy_lifecycle_state)[0])) return false;
            if (owner==2u && !::thermia_clean::read_transaction::ConfigTransactionLifecycle::prior_owner_terminal(
                THERMIA_FC03_FIELD(native_legacy_lifecycle_state)[1])) return false;
            return true;
          };
          using ConfigLifecycle=::thermia_clean::read_transaction::ConfigTransactionLifecycle;
          auto native_legacy_disable = [&](uint8_t owner) {
            ConfigLifecycle::disable(owner,THERMIA_FC03_FIELD(native_legacy_lifecycle_state),
              THERMIA_FC03_FIELD(native_legacy_lifecycle_queue_ms),THERMIA_FC03_FIELD(native_cfg_cooling_dirty_mask));
          };
          auto native_legacy_begin_current = [&](uint8_t owner)->bool {
            if (owner>=3u) return false;
            auto& refresh=owner==0u?THERMIA_FC03_FIELD(native_cfg_dhw_refresh_for_write):
              owner==1u?THERMIA_FC03_FIELD(native_cfg_cooling_refresh_for_write):THERMIA_FC03_FIELD(native_cfg_mode_refresh_for_write);
            return ConfigLifecycle::begin_current(THERMIA_FC03_FIELD(native_legacy_lifecycle_state)[owner],
              refresh,THERMIA_FC03_FIELD(native_legacy_selector_ms)[owner],millis());
          };
          auto native_legacy_begin_selector = [&](uint8_t owner) {
            if (owner>=3u) return;
            ConfigLifecycle::begin_selector(THERMIA_FC03_FIELD(native_legacy_lifecycle_state)[owner],
              THERMIA_FC03_FIELD(native_legacy_selector_ms)[owner],millis());
          };
          auto native_legacy_begin_desired = [&](uint8_t owner) {
            if (owner>=3u) return;
            auto& responses=owner==0u?THERMIA_FC03_FIELD(native_cfg_dhw_semantic_responses):
              owner==1u?THERMIA_FC03_FIELD(native_cfg_cooling_semantic_responses):THERMIA_FC03_FIELD(native_cfg_mode_semantic_responses);
            ConfigLifecycle::begin_desired(THERMIA_FC03_FIELD(native_legacy_lifecycle_state)[owner],
              responses,THERMIA_FC03_FIELD(native_legacy_desired_ms)[owner],millis());
          };
          // Byte/CRC stay owned by existing already verified NATIVE_PAGE_TX builder;
          // the three per-page frozen CURRENT arrays are the ONLY data source.
          auto native_legacy_build_desired = [&](uint8_t owner,
                uint8_t *rsp, size_t rsp_cap, uint16_t &original,
                uint16_t &crc, char *hex, size_t hex_cap)->size_t {
            static const uint8_t counts[3]={15u,13u,20u};
            if (owner>=3u) return 0u;
            const uint8_t count=counts[owner];
            uint16_t snapshot[20]={};
            for (uint8_t i=0;i<count;i++) {
              snapshot[i]=owner==0u?THERMIA_FC03_FIELD(native_current_042e_words)[i]:
                (owner==1u?THERMIA_FC03_FIELD(native_current_0442_words)[i]:THERMIA_FC03_FIELD(native_current_0546_words)[i]);
            }
            return native_page_tx_build_desired_page(count,snapshot,
              THERMIA_FC03_FIELD(native_legacy_target_word)[owner],THERMIA_FC03_FIELD(native_legacy_target_value)[owner],
              rsp,rsp_cap,original,crc,hex,hex_cap);
          };
          // Identical pre-existing 0708 idle frame and exact same S92
          // guarded send/deassert timing on deferred/refused selectors.
          auto native_legacy_emit_idle = [&]()->bool {
            static const uint8_t idle[17]={0x0F,0x03,0x0C,0,0,0,0,0,0,0,0,0,0,0,6,0x9D,0x76};
            if (!send_fc03(idle,sizeof(idle),FC03Cleanup::success_only)) {
              write_stop("ABORTED / native TX owner refused response", "S92 guarded native send refused; no next stage");
              return false;
            }
            return true;
          };

        // SVC13: a real controller FC03 pull for the exact descriptor page
        // is the ONLY point at which the one-word desired page can be sent.
        // Never respond to unsolicited requests or cross-session pulls.
        if(THERMIA_FC03_FIELD(write_stage)==40u && THERMIA_FC03_FIELD(svc13_state)==2u &&
           ((THERMIA_FC03_FIELD(svc36_offset)==13u && (THERMIA_FC03_OBJECT(svc36_stop_trial_enable).state && THERMIA_FC03_FIELD(svc40_permission_ms) && THERMIA_FC03_FIELD(svc40_permission_epoch)==THERMIA_FC03_FIELD(write_arm_ms))) || (THERMIA_FC03_FIELD(svc38_is_trial)(THERMIA_FC03_FIELD(svc36_offset)) && (THERMIA_FC03_OBJECT(svc36_stop_trial_enable).state && THERMIA_FC03_FIELD(svc40_permission_ms) && THERMIA_FC03_FIELD(svc40_permission_epoch)==THERMIA_FC03_FIELD(write_arm_ms)) && THERMIA_FC03_FIELD(main01_cm930_shadow_epoch)==THERMIA_FC03_FIELD(write_arm_ms) && THERMIA_FC03_FIELD(main01_cm930_shadow_version)==242u && THERMIA_FC03_FIELD(main01_cm930_info_product_epoch)==THERMIA_FC03_FIELD(write_arm_ms) && THERMIA_FC03_FIELD(main01_cm930_info_product_code)==23u && !THERMIA_FC03_FIELD(w2r79f_write_user_manual_lockout) && ((THERMIA_FC03_FIELD(svc36_offset)<15u || THERMIA_FC03_FIELD(svc36_offset)>17u) || ((THERMIA_FC03_FIELD(svc1_words).size()>0x6Eu && THERMIA_FC03_FIELD(native_register_metadata)[0].size()>0x6Eu && THERMIA_FC03_FIELD(native_register_metadata)[1].size()>0x6Eu && THERMIA_FC03_FIELD(native_register_metadata)[1][0x6Eu]==THERMIA_FC03_FIELD(write_arm_ms) && THERMIA_FC03_FIELD(native_register_metadata)[0][0x6Eu] && uint32_t(millis()-THERMIA_FC03_FIELD(native_register_metadata)[0][0x6Eu])<=210000u && THERMIA_FC03_FIELD(svc1_words)[0x6Eu]>=1u && THERMIA_FC03_FIELD(svc1_words)[0x6Eu]<=6u) && (THERMIA_FC03_FIELD(native_current_page_epoch)[3]==THERMIA_FC03_FIELD(write_arm_ms) && THERMIA_FC03_FIELD(native_current_page_rx_ms)[3] && uint32_t(millis()-THERMIA_FC03_FIELD(native_current_page_rx_ms)[3])<=300000u && THERMIA_FC03_FIELD(native_current_register_bank)[0][3].size()==20u && (THERMIA_FC03_FIELD(native_current_register_bank)[0][3][13u]==1u || THERMIA_FC03_FIELD(native_current_register_bank)[0][3][13u]==3u)))))) && st==THERMIA_FC03_FIELD(svc43_page)(THERMIA_FC03_FIELD(svc36_offset)) && ct==THERMIA_FC03_FIELD(svc43_count)(THERMIA_FC03_FIELD(svc36_offset)) && bytes[0]==0x0Fu) {
          const uint32_t t=millis(),epoch=THERMIA_FC03_FIELD(write_arm_ms);
          const uint8_t phase=THERMIA_FC03_FIELD(svc13_state);
          const unsigned npage=0u;
          bool clean=epoch && THERMIA_FC03_FIELD(svc13_epoch)==epoch &&
            THERMIA_FC03_FIELD(svc13_used) && THERMIA_FC03_FIELD(svc13_tx_pages)==npage &&
            (([&]()->bool { const unsigned d=unsigned(THERMIA_FC03_FIELD(svc36_offset)); const uint16_t target=uint16_t(THERMIA_FC03_FIELD(svc15_target)); const uint32_t e=THERMIA_FC03_FIELD(write_arm_ms), now=millis(); return ::thermia_clean::service_adapter::applicable(d,target,e,now,THERMIA_FC03_OBJECT(svc58_topology_permission).state,THERMIA_FC03_FIELD(svc58_topology_epoch),THERMIA_FC03_FIELD(svc1_words),THERMIA_FC03_FIELD(native_register_metadata),THERMIA_FC03_FIELD(c5dn_hydraulic_rx_ms),THERMIA_FC03_FIELD(w2r65_0820_ms),THERMIA_FC03_FIELD(native_session_order_floor),THERMIA_FC03_FIELD(c5dn_hydraulic_words),THERMIA_FC03_FIELD(w2r65_0820_words),[](){return millis();}); }()) && (THERMIA_FC03_FIELD(svc38_valid)(THERMIA_FC03_FIELD(svc36_offset),THERMIA_FC03_FIELD(svc15_target),THERMIA_FC03_FIELD(svc15_original),THERMIA_FC03_FIELD(svc13_snapshot)[13u],THERMIA_FC03_FIELD(svc13_snapshot)[20u]) && (!THERMIA_FC03_FIELD(svc52_is_optimum)(THERMIA_FC03_FIELD(svc36_offset)) || THERMIA_FC03_FIELD(svc52_pair_valid)(THERMIA_FC03_FIELD(svc36_offset),THERMIA_FC03_FIELD(svc15_target),THERMIA_FC03_FIELD(svc13_snapshot).data())))) &&
            THERMIA_FC03_FIELD(svc13_snapshot)[THERMIA_FC03_FIELD(svc43_word)(THERMIA_FC03_FIELD(svc36_offset))]==THERMIA_FC03_FIELD(svc15_original) &&
            THERMIA_FC03_FIELD(svc13_selector_ms)!=0u &&
            uint32_t(t-THERMIA_FC03_FIELD(svc13_selector_ms))<=15000u &&
            THERMIA_FC03_FIELD(write_active) && THERMIA_FC03_FIELD(main01_m6_session_state)==5u &&
            THERMIA_FC03_FIELD(main01_native_accepted_epoch)==epoch &&
            THERMIA_FC03_FIELD(main01_m6_session_epoch)==epoch &&
            THERMIA_FC03_OBJECT(thermia_bus_healthy).state && !THERMIA_FC03_FIELD(w2r36_abort_latched) &&
            !THERMIA_FC03_FIELD(write_recovery_in_progress) && !THERMIA_FC03_FIELD(write_hot_rejoin_in_progress) &&
            !THERMIA_FC03_FIELD(write_pending_valid) && THERMIA_FC03_FIELD(write_write_state)==0u &&
            THERMIA_FC03_FIELD(write_dirty_mask)==0u &&
            // Recheck the other lanes at the actual desired pull, not only at HA admission.
            THERMIA_FC03_FIELD(native_clock_terminal)(THERMIA_FC03_FIELD(svcclk_state)) &&
            THERMIA_FC03_FIELD(native_calendar_read_state)==0u &&
            !THERMIA_FC03_FIELD(native_app_flags)[0] && !THERMIA_FC03_FIELD(native_app_masks)[2] &&
            !THERMIA_FC03_FIELD(native_app_times)[1] && !THERMIA_FC03_FIELD(main01_m6_refresh_active) &&
            THERMIA_FC03_FIELD(native_transaction_state)[0]==0u &&
            !THERMIA_FC03_FIELD(w1_curve_armed) && !THERMIA_FC03_FIELD(w2_curve_desired_pending) &&
            !THERMIA_FC03_FIELD(svc9_0410_auto_pending) &&
            THERMIA_FC03_FIELD(native_physical_ledger_idle)(THERMIA_FC03_FIELD(native_transaction_state)[1],THERMIA_FC03_FIELD(oemw_alert_pending),THERMIA_FC03_FIELD(oemw_read_pending)) &&
            THERMIA_FC03_FIELD(native_bus_counters_clean)(THERMIA_FC03_FIELD(thermia_parser_resync_count),THERMIA_FC03_FIELD(write_resync_baseline),THERMIA_FC03_FIELD(thermia_rx_buffer_drop_count),THERMIA_FC03_FIELD(write_drop_baseline),THERMIA_FC03_FIELD(s92_v5_crc_shadow_disagreements),THERMIA_FC03_FIELD(s92_v5_ambiguous_count));
          const unsigned base=THERMIA_FC03_FIELD(svc43_page)(THERMIA_FC03_FIELD(svc36_offset))-0x03E8u;
          const bool heating=THERMIA_FC03_FIELD(svc48_is_current)(THERMIA_FC03_FIELD(svc36_offset));
          const bool cooling=THERMIA_FC03_FIELD(svc43_page)(THERMIA_FC03_FIELD(svc36_offset))==0x0442u;
          const bool optimum=THERMIA_FC03_FIELD(svc52_is_optimum)(THERMIA_FC03_FIELD(svc36_offset));
          const bool defrost=THERMIA_FC03_FIELD(svc54_is_defrost)(THERMIA_FC03_FIELD(svc36_offset));
          const bool auxiliary=THERMIA_FC03_FIELD(svc55_is_aux)(THERMIA_FC03_FIELD(svc36_offset));
          const bool calibration=THERMIA_FC03_FIELD(svc57_is_cal)(THERMIA_FC03_FIELD(svc36_offset));
          const bool installation=THERMIA_FC03_FIELD(svc58_is_install)(THERMIA_FC03_FIELD(svc36_offset));
          for(unsigned i=0u;i<THERMIA_FC03_FIELD(svc43_count)(THERMIA_FC03_FIELD(svc36_offset)) && clean;i++) {
            if(THERMIA_FC03_FIELD(native_register_metadata)[1][base+i]!=epoch ||
               (THERMIA_FC03_FIELD(svc38_is_trial)(THERMIA_FC03_FIELD(svc36_offset)) && THERMIA_FC03_FIELD(native_register_metadata)[0][base+i]!=THERMIA_FC03_FIELD(native_register_metadata)[0][base]) ||
               THERMIA_FC03_FIELD(svc1_words)[base+i]!=THERMIA_FC03_FIELD(svc13_snapshot)[i] ||
               (heating && (!THERMIA_FC03_FIELD(native_register_metadata)[0][base+i] || uint32_t(t-THERMIA_FC03_FIELD(native_register_metadata)[0][base+i])>300000u || (cooling?THERMIA_FC03_FIELD(native_current_register_bank)[0][2].size()!=13u:THERMIA_FC03_FIELD(native_current_register_bank)[0][1].size()!=15u) || (cooling?THERMIA_FC03_FIELD(native_current_register_bank)[0][2][i]:THERMIA_FC03_FIELD(native_current_register_bank)[0][1][i])!=THERMIA_FC03_FIELD(svc13_snapshot)[i]))) clean=false;
          }
          const bool source=installation ? ([&]()->bool { if(!epoch)return false; if(base==0x0546u-0x03E8u){ if(THERMIA_FC03_FIELD(native_current_register_bank)[0][3].size()!=20u)return false; return THERMIA_FC03_FIELD(native_owned_page_fresh)(base,20u,epoch,t,THERMIA_FC03_FIELD(native_current_page_epoch)[3],THERMIA_FC03_FIELD(native_current_page_rx_ms)[3],THERMIA_FC03_FIELD(native_current_register_bank)[0][3].data(),THERMIA_FC03_FIELD(svc1_words),THERMIA_FC03_FIELD(native_register_metadata)); } return THERMIA_FC03_FIELD(native_owned_page_fresh)(base,18u,epoch,t,THERMIA_FC03_FIELD(native_service_owned_metadata)[0][4],THERMIA_FC03_FIELD(native_service_owned_metadata)[1][4],(::thermia_clean::ReferenceServiceLayout::page(THERMIA_FC03_FIELD(native_service_owned_words),4u).data()),THERMIA_FC03_FIELD(svc1_words),THERMIA_FC03_FIELD(native_register_metadata)); }()) : calibration ? THERMIA_FC03_FIELD(native_owned_page_fresh)(base,18u,epoch,t,THERMIA_FC03_FIELD(native_service_owned_metadata)[0][3],THERMIA_FC03_FIELD(native_service_owned_metadata)[1][3],(::thermia_clean::ReferenceServiceLayout::page(THERMIA_FC03_FIELD(native_service_owned_words),3u).data()),THERMIA_FC03_FIELD(svc1_words),THERMIA_FC03_FIELD(native_register_metadata)) : auxiliary ? THERMIA_FC03_FIELD(native_owned_page_fresh)(base,12u,epoch,t,THERMIA_FC03_FIELD(native_service_owned_metadata)[0][2],THERMIA_FC03_FIELD(native_service_owned_metadata)[1][2],(::thermia_clean::ReferenceServiceLayout::page(THERMIA_FC03_FIELD(native_service_owned_words),2u).data()),THERMIA_FC03_FIELD(svc1_words),THERMIA_FC03_FIELD(native_register_metadata)) : defrost ? THERMIA_FC03_FIELD(native_owned_page_fresh)(base,19u,epoch,t,THERMIA_FC03_FIELD(native_service_owned_metadata)[0][1],THERMIA_FC03_FIELD(native_service_owned_metadata)[1][1],(::thermia_clean::ReferenceServiceLayout::page(THERMIA_FC03_FIELD(native_service_owned_words),1u).data()),THERMIA_FC03_FIELD(svc1_words),THERMIA_FC03_FIELD(native_register_metadata)) : optimum ? THERMIA_FC03_FIELD(native_owned_page_fresh)(base,11u,epoch,t,THERMIA_FC03_FIELD(native_service_owned_metadata)[0][0],THERMIA_FC03_FIELD(native_service_owned_metadata)[1][0],(::thermia_clean::ReferenceServiceLayout::page(THERMIA_FC03_FIELD(native_service_owned_words),0u).data()),THERMIA_FC03_FIELD(svc1_words),THERMIA_FC03_FIELD(native_register_metadata)) : heating ? (cooling ? (THERMIA_FC03_FIELD(native_current_page_epoch)[2]==epoch && THERMIA_FC03_FIELD(native_current_page_rx_ms)[2] && uint32_t(t-THERMIA_FC03_FIELD(native_current_page_rx_ms)[2])<=300000u && THERMIA_FC03_FIELD(native_current_register_bank)[0][2].size()==13u) : (THERMIA_FC03_FIELD(native_current_page_epoch)[1]==epoch && THERMIA_FC03_FIELD(native_current_page_rx_ms)[1] && uint32_t(t-THERMIA_FC03_FIELD(native_current_page_rx_ms)[1])<=300000u && THERMIA_FC03_FIELD(native_current_register_bank)[0][1].size()==15u)) : (THERMIA_FC03_FIELD(svc5_0410_22_rx_ms)!=0u &&
            uint32_t(t-THERMIA_FC03_FIELD(svc5_0410_22_rx_ms))<=210000u);
          if(!clean || !source) {
            THERMIA_FC03_FIELD(svc13_state)=8u;
            THERMIA_FC03_OBJECT(svc13_trial_status).publish_state(
              "COMPLETE / INCONCLUSIVE / source or S92 guard changed before physical Service page; NO TX");
            ESP_LOGW("thermia_service","[SVC13] PAGE_DENIED phase=%u noSettingTX=1",unsigned(phase));
            return;
          }
          uint8_t response[49]={0};char outhex[112]={0};
          uint16_t original=0u,crc=0u;
          const uint16_t desired=THERMIA_FC03_FIELD(svc15_target);
          const size_t made=native_page_tx_build_desired_page(
            THERMIA_FC03_FIELD(svc43_count)(THERMIA_FC03_FIELD(svc36_offset)),THERMIA_FC03_FIELD(svc13_snapshot).data(),THERMIA_FC03_FIELD(svc43_word)(THERMIA_FC03_FIELD(svc36_offset)),desired,
            response,sizeof(response),original,crc,outhex,sizeof(outhex));
          if(made!=5u+2u*THERMIA_FC03_FIELD(svc43_count)(THERMIA_FC03_FIELD(svc36_offset)) || original!=THERMIA_FC03_FIELD(svc15_original)) {
            THERMIA_FC03_FIELD(svc13_state)=8u;
            THERMIA_FC03_OBJECT(svc13_trial_status).publish_state("COMPLETE / INCONCLUSIVE / desired-page geometry refused; NO TX");
            return;
          }
          // Exactly one S92 owner send in the selected controller slot.
          // The grant was consumed by the user button; no second
          // attempt on failure or timeout.
          if(!native_page_tx_tx_desired_page(response,made,st,uint8_t(ct))) {
            THERMIA_FC03_FIELD(svc13_state)=8u;
            THERMIA_FC03_OBJECT(svc13_trial_status).publish_state("COMPLETE / INCONCLUSIVE / S92 refused page; NO RETRY");
            return;
          }
          THERMIA_FC03_FIELD(svc13_tx_pages)=uint8_t(npage+1u);
          THERMIA_FC03_FIELD(svc13_tx_ms)=millis();
          THERMIA_FC03_FIELD(svc13_stage_ms)=THERMIA_FC03_FIELD(svc13_tx_ms);
          THERMIA_FC03_FIELD(svc13_state)=3u;
          THERMIA_FC03_OBJECT(svc13_trial_status).publish_state(
            "RUNNING / desired Service page sent; await genuine exact controller FC16 + ACK");
          ESP_LOGW("thermia_service", "[SVC36] DESIRED_PAGE_SENT reg=%04X original=%u desired=%u used=%u/1 WAIT_CONTROLLER_FC16 ACK_REQUIRED=1 noRetry=1",
            unsigned(st+THERMIA_FC03_FIELD(svc43_word)(THERMIA_FC03_FIELD(svc36_offset))),unsigned(original),unsigned(desired),unsigned(THERMIA_FC03_FIELD(svc13_tx_pages)));
          return;
        }
          // C5CP-R1: unqualified retained FC03 is arbitrated by
          // the SAME transport lease as ordinary controller FC16.
          // Never permit a legacy first-page selector to bypass
          // a denied lease. Fully qualified CURRENT refresh retains
          // its independently proven existing owner/phase rules.
          if (st==0x0708 && ct==6 &&
              c5cp_retained_transport_context() &&
              THERMIA_FC03_FIELD(main01_m6_session_state)==2 &&
              !c5cp_retained_transport_scope() &&
              !c5df_alarm_transport_lease()) {
            ESP_LOGW("thermia_write",
              "[C5CP-R1] NATIVE_FC03_SCOPE_DENIED 0708/6 NO_TX DE_LOW");
            return;
          }
          // FIX17: fail closed on the *normal controller poll* when
          // retained ownership has not been proved by an owned,
          // actually sent FC16 ACK. This is intentionally nonfatal:
          // a subsequent genuine controller cold-start can still
          // use the existing guarded stage1 fallback.
          // This test is BEFORE every legacy 0708 selector path.
          // MAIN02/M6/FIX21: mirror the sole UART owner's
          // native FULL export provenance guard at the RX selector.
          // A warm 0848/count23 ACK alone is never enough.
          const bool m6_native_export_path =
            (THERMIA_FC03_FIELD(write_tx_used) && THERMIA_FC03_FIELD(native_startup_ack_used)[31] &&
             THERMIA_FC03_FIELD(write_runtime_enter_ms)!=0) ||
            (THERMIA_FC03_FIELD(write_hot_rejoin_export_complete) &&
             THERMIA_FC03_FIELD(write_hot_rejoin_complete_ms)!=0 &&
             THERMIA_FC03_FIELD(write_hot_rejoin_complete_ms)>=THERMIA_FC03_FIELD(write_arm_ms)) ||
            (THERMIA_FC03_FIELD(write_resume_started) && THERMIA_FC03_FIELD(write_resume_done) &&
             THERMIA_FC03_FIELD(write_resume_pages_acked)>=22) ||
            (THERMIA_FC03_FIELD(c5v_07e4_handoff_epoch)!=0 && THERMIA_FC03_FIELD(c5v_07e4_handoff_epoch)==THERMIA_FC03_FIELD(write_arm_ms)) ||
            // C5CE: the same actual 0870/0708/INFO/0884 exchange was
            // transport-qualified by the sole M6 lifecycle engine.
            (THERMIA_FC03_FIELD(c5bo_auto_rejoin_attempted) &&
             THERMIA_FC03_FIELD(c5ce_retained_0884_ack_epoch)!=0 &&
             THERMIA_FC03_FIELD(c5ce_retained_0884_ack_epoch)==THERMIA_FC03_FIELD(write_arm_ms) &&
             THERMIA_FC03_FIELD(main01_native_accepted_epoch)==THERMIA_FC03_FIELD(write_arm_ms) &&
             (THERMIA_FC03_FIELD(main01_m6_session_state)==4 || THERMIA_FC03_FIELD(main01_m6_session_state)==5) &&
             c5di_setup_or_qualified_runtime() && !THERMIA_FC03_FIELD(write_tx_used));
          // C5AV: original Connect can internally accept a
          // qualifying *incoming* FC16 then request missing
          // read-only data at a *future* controller FC03 poll.
          // One physical ACK in this manually authorized epoch is
          // still NOT proof of native Online acceptance. This is
          // a bounded invitation to export four known CURRENT pages.
          // C5BI: PHYSICALLY ACKed 04A6 then known 04BA in this manual epoch.
          // No semantic ownership; a genuine later controller 0708 remains mandatory.
          const bool c5bi_04a6_partial_resume = c5bj_proven_partial_04a6_resume();
          const bool c5cg_first_0884_read_offer =
            st==0x0708 && ct==6 &&
            THERMIA_FC03_FIELD(c5cg_first_0884_ack_epoch)!=0 &&
            THERMIA_FC03_FIELD(c5cg_first_0884_ack_epoch)==THERMIA_FC03_FIELD(write_arm_ms) &&
            THERMIA_FC03_FIELD(c5bo_auto_rejoin_attempted) &&
            THERMIA_FC03_FIELD(main01_m6_session_state)==2 &&
            THERMIA_FC03_FIELD(write_runtime_fc16_ack_count)>=1 &&
            !THERMIA_FC03_FIELD(c5av_first_join_read_used) &&
            !THERMIA_FC03_FIELD(c5av_first_join_read_pending) &&
            (c5di_setup_or_qualified_runtime() ||
             svc6f8_manual_phase_lease()) &&
            !THERMIA_FC03_FIELD(write_tx_used) && !THERMIA_FC03_FIELD(write_resume_started) &&
            ((millis()-THERMIA_FC03_FIELD(write_arm_ms))<=55000UL ||
              svc6f8_manual_phase_lease());
          const bool c5cp_fc03_bounded_offer =
            st==0x0708 && ct==6 &&
            (THERMIA_FC03_FIELD(c5aw_runtime_first_ack_used) ||
             (THERMIA_FC03_FIELD(w2r33_trial_used) && THERMIA_FC03_FIELD(w2r33_trial_0884_sent) &&
              THERMIA_FC03_FIELD(w2r33_trial_epoch)==THERMIA_FC03_FIELD(write_arm_ms) &&
              c5df_alarm_transport_lease())) &&
            THERMIA_FC03_FIELD(write_runtime_fc16_ack_count)>0 &&
            !THERMIA_FC03_FIELD(c5av_first_join_read_used) &&
            !THERMIA_FC03_FIELD(c5av_first_join_read_pending) &&
            (c5cp_retained_transport_scope() ||
             (THERMIA_FC03_FIELD(w2r33_trial_used) && THERMIA_FC03_FIELD(w2r33_trial_0884_sent) &&
              THERMIA_FC03_FIELD(w2r33_trial_epoch)==THERMIA_FC03_FIELD(write_arm_ms) &&
              c5df_alarm_transport_lease()));
          const bool c5av_first_join_qualified_offer =
            ((THERMIA_FC03_FIELD(c5ac_cold_join_sparse) && THERMIA_FC03_FIELD(c5ad_first_join_used) && THERMIA_FC03_FIELD(c5ag_origin)==3u) || THERMIA_FC03_FIELD(c5aw_runtime_first_ack_used) || c5bi_04a6_partial_resume ||
             (THERMIA_FC03_FIELD(c5az_first_normal_ack_ms)!=0 && THERMIA_FC03_FIELD(c5ay_prefix_epoch)==THERMIA_FC03_FIELD(write_arm_ms) && (THERMIA_FC03_FIELD(c5ay_prefix_tx_count)>0 || (THERMIA_FC03_FIELD(c5cf_042e_ack_epoch)!=0 && THERMIA_FC03_FIELD(c5cf_042e_ack_epoch)==THERMIA_FC03_FIELD(write_arm_ms))))) &&
            ((THERMIA_FC03_FIELD(write_resume_started) && !THERMIA_FC03_FIELD(write_resume_done) && THERMIA_FC03_FIELD(write_resume_pages_acked)>=1) || THERMIA_FC03_FIELD(c5aw_runtime_first_ack_used) ||
             (THERMIA_FC03_FIELD(c5az_first_normal_ack_ms)!=0 && THERMIA_FC03_FIELD(c5ay_prefix_epoch)==THERMIA_FC03_FIELD(write_arm_ms) && (THERMIA_FC03_FIELD(c5ay_prefix_tx_count)>0 || (THERMIA_FC03_FIELD(c5cf_042e_ack_epoch)!=0 && THERMIA_FC03_FIELD(c5cf_042e_ack_epoch)==THERMIA_FC03_FIELD(write_arm_ms))))) &&
            THERMIA_FC03_FIELD(write_runtime_fc16_ack_count)>=1 &&
            ((THERMIA_FC03_FIELD(write_resume_start_ms)!=0 && (millis()-THERMIA_FC03_FIELD(write_resume_start_ms))<=120000UL) ||
             (THERMIA_FC03_FIELD(c5aw_runtime_first_ack_used) && THERMIA_FC03_FIELD(write_arm_ms)!=0 && (millis()-THERMIA_FC03_FIELD(write_arm_ms))<=55000UL) ||
             (THERMIA_FC03_FIELD(c5az_first_normal_ack_ms)!=0 && THERMIA_FC03_FIELD(c5ay_prefix_epoch)==THERMIA_FC03_FIELD(write_arm_ms) &&
              (millis()-THERMIA_FC03_FIELD(c5az_first_normal_ack_ms))<=55000UL &&
              (millis()-THERMIA_FC03_FIELD(write_arm_ms))<=55000UL)) &&
            !THERMIA_FC03_FIELD(c5av_first_join_read_used) &&
            !THERMIA_FC03_FIELD(c5av_first_join_read_pending) &&
            !THERMIA_FC03_FIELD(write_tx_used) && !THERMIA_FC03_FIELD(write_config_synced) &&
            THERMIA_FC03_FIELD(write_write_state)==0 && !THERMIA_FC03_FIELD(write_pending_valid) &&
            THERMIA_FC03_FIELD(write_dirty_mask)==0 &&
            0u==0 && THERMIA_FC03_FIELD(native_cfg_cooling_dirty_mask)==0 &&
            !false && !false;
          const uint32_t c5ba_now=millis();
          const uint8_t c5ba_mask=THERMIA_FC03_FIELD(c5ax_info_acked_mask);
          const bool c5ba_info_followup_offer =
            st==0x0708 && ct==6 &&
            THERMIA_FC03_FIELD(c5av_first_join_read_used) && !THERMIA_FC03_FIELD(c5av_first_join_read_pending) &&
            THERMIA_FC03_FIELD(c5ax_info_request_ms)!=0 &&
            (c5ba_mask!=0x1Fu || wu11_info_completion_offer()) &&
            THERMIA_FC03_FIELD(c5ba_followup_count)<12u &&
            (((THERMIA_FC03_FIELD(c5aw_runtime_first_ack_used) || c5df_alarm_transport_lease()) &&
              THERMIA_FC03_FIELD(write_runtime_fc16_ack_count)>0) ||
             (THERMIA_FC03_FIELD(c5cg_first_0884_ack_epoch)!=0 &&
              THERMIA_FC03_FIELD(c5cg_first_0884_ack_epoch)==THERMIA_FC03_FIELD(write_arm_ms) &&
              THERMIA_FC03_FIELD(c5bo_auto_rejoin_attempted)) ||
             (THERMIA_FC03_FIELD(c5az_first_normal_ack_ms)!=0 &&
              THERMIA_FC03_FIELD(c5ay_prefix_epoch)==THERMIA_FC03_FIELD(write_arm_ms) &&
              (THERMIA_FC03_FIELD(c5ay_prefix_tx_count)>0 || (THERMIA_FC03_FIELD(c5cf_042e_ack_epoch)!=0 && THERMIA_FC03_FIELD(c5cf_042e_ack_epoch)==THERMIA_FC03_FIELD(write_arm_ms)))) ||
             (THERMIA_FC03_FIELD(c5ce_retained_0884_ack_epoch)!=0 &&
              THERMIA_FC03_FIELD(c5ce_retained_0884_ack_epoch)==THERMIA_FC03_FIELD(write_arm_ms) &&
              THERMIA_FC03_FIELD(c5aw_runtime_first_ack_used) &&
              THERMIA_FC03_FIELD(c5bo_auto_rejoin_attempted))) &&
            THERMIA_FC03_FIELD(write_arm_ms)!=0 &&
            c5ba_now>=THERMIA_FC03_FIELD(c5ax_info_request_ms) &&
            (c5ba_now-THERMIA_FC03_FIELD(c5ax_info_request_ms))<=55000UL &&
            ((c5ba_now-THERMIA_FC03_FIELD(write_arm_ms))<=55000UL ||
              svc6f8_manual_phase_lease()) &&
            THERMIA_FC03_FIELD(write_active) && THERMIA_FC03_FIELD(write_stage)==40 &&
            THERMIA_FC03_FIELD(main01_m6_session_epoch)==THERMIA_FC03_FIELD(write_arm_ms) &&
            (THERMIA_FC03_FIELD(main01_m6_session_state)==2 || THERMIA_FC03_FIELD(main01_m6_session_state)==4) &&
            THERMIA_FC03_FIELD(s92_rejoin_approved) &&
            !THERMIA_FC03_FIELD(write_tx_used) && !THERMIA_FC03_FIELD(write_resume_started) &&
            !THERMIA_FC03_FIELD(write_recovery_in_progress) && !THERMIA_FC03_FIELD(write_hot_rejoin_in_progress) &&
            THERMIA_FC03_FIELD(write_write_state)==0 && !THERMIA_FC03_FIELD(write_pending_valid) &&
            THERMIA_FC03_FIELD(write_dirty_mask)==0 && 0u==0 &&
            THERMIA_FC03_FIELD(native_cfg_cooling_dirty_mask)==0 && !false &&
            !false &&
            THERMIA_FC03_FIELD(write_runtime_unknown_fc16_count)==0 &&
            THERMIA_FC03_FIELD(write_runtime_unknown_fc03_count)==0 &&
            THERMIA_FC03_FIELD(write_peer_fc17_count)==0 && THERMIA_FC03_FIELD(write_peer_fc16_ack_count)==0 &&
            THERMIA_FC03_FIELD(thermia_parser_resync_count)==THERMIA_FC03_FIELD(write_resync_baseline) &&
            THERMIA_FC03_FIELD(thermia_rx_buffer_drop_count)==THERMIA_FC03_FIELD(write_drop_baseline);
          // C5BB: original Connect RTU slave remains FC03-readable
          // even when a sole received 085F did not accept handshake.
          // Allow ONE zero-request answer to an actually offered
          // controller 0708, only in the manually armed S92 epoch.
          const bool c5bb_alarm_first_offer =
            st==0x0708 && ct==6 &&
            THERMIA_FC03_FIELD(c5an_oem_085f_first_ack_used) &&
            !THERMIA_FC03_FIELD(c5bb_alarm_read_used) && !THERMIA_FC03_FIELD(c5bb_alarm_read_pending) &&
            THERMIA_FC03_FIELD(write_runtime_fc16_ack_count)==1u &&
            THERMIA_FC03_FIELD(write_runtime_last_ack_start)==0x085Fu &&
            THERMIA_FC03_FIELD(write_runtime_085f_acked)==1u &&
            THERMIA_FC03_FIELD(c5az_first_normal_ack_ms)==0u &&
            THERMIA_FC03_FIELD(c5ay_prefix_tx_count)==0u &&
            THERMIA_FC03_FIELD(c5ax_info_request_ms)==0u &&
            !THERMIA_FC03_FIELD(c5av_first_join_read_used) &&
            !THERMIA_FC03_FIELD(write_config_synced) && !THERMIA_FC03_FIELD(write_tx_used) &&
            THERMIA_FC03_FIELD(write_active) && THERMIA_FC03_FIELD(write_stage)==40 &&
            THERMIA_FC03_FIELD(s92_rejoin_approved) &&
            THERMIA_FC03_FIELD(write_arm_ms)!=0 && THERMIA_FC03_FIELD(main01_m6_session_epoch)==THERMIA_FC03_FIELD(write_arm_ms) &&
            THERMIA_FC03_FIELD(main01_m6_session_state)==2 &&
            (millis()-THERMIA_FC03_FIELD(write_arm_ms))<=55000UL &&
            THERMIA_FC03_FIELD(write_write_state)==0 && !THERMIA_FC03_FIELD(write_pending_valid) &&
            THERMIA_FC03_FIELD(write_dirty_mask)==0 && 0u==0 &&
            THERMIA_FC03_FIELD(native_cfg_cooling_dirty_mask)==0 && !false &&
            !false &&
            !THERMIA_FC03_FIELD(write_recovery_in_progress) && !THERMIA_FC03_FIELD(write_hot_rejoin_in_progress) &&
            THERMIA_FC03_FIELD(write_runtime_unknown_fc16_count)==0 &&
            THERMIA_FC03_FIELD(write_runtime_unknown_fc03_count)==0 &&
            THERMIA_FC03_FIELD(write_peer_fc17_count)==0 && THERMIA_FC03_FIELD(write_peer_fc16_ack_count)==0 &&
            THERMIA_FC03_FIELD(thermia_parser_resync_count)==THERMIA_FC03_FIELD(write_resync_baseline) &&
            THERMIA_FC03_FIELD(thermia_rx_buffer_drop_count)==THERMIA_FC03_FIELD(write_drop_baseline) &&
            THERMIA_FC03_FIELD(thermia_last_valid_frame_ms)!=0 &&
            (millis()-THERMIA_FC03_FIELD(thermia_last_valid_frame_ms))<=1500UL;
          // C5BC: preserve exact C5BB manual session provenance for
          // repeated genuine controller polls, capped within 55s.
          const bool c5bc_alarm_idle_offer =
            st==0x0708 && ct==6 &&
            THERMIA_FC03_FIELD(c5bb_alarm_read_used) && !THERMIA_FC03_FIELD(c5bb_alarm_read_pending) &&
            !THERMIA_FC03_FIELD(c5bc_idle_repeat_pending) &&
            THERMIA_FC03_FIELD(c5bc_idle_repeat_count)<12u &&
            THERMIA_FC03_FIELD(c5an_oem_085f_first_ack_used) &&
            THERMIA_FC03_FIELD(write_runtime_fc16_ack_count)==1u &&
            THERMIA_FC03_FIELD(write_runtime_last_ack_start)==0x085Fu &&
            THERMIA_FC03_FIELD(write_runtime_085f_acked)==1u &&
            THERMIA_FC03_FIELD(c5az_first_normal_ack_ms)==0u &&
            THERMIA_FC03_FIELD(c5ay_prefix_tx_count)==0u &&
            THERMIA_FC03_FIELD(c5ax_info_request_ms)==0u &&
            !THERMIA_FC03_FIELD(c5av_first_join_read_used) &&
            !THERMIA_FC03_FIELD(write_config_synced) && !THERMIA_FC03_FIELD(write_tx_used) &&
            THERMIA_FC03_FIELD(write_active) && THERMIA_FC03_FIELD(write_stage)==40 &&
            THERMIA_FC03_FIELD(s92_rejoin_approved) &&
            THERMIA_FC03_FIELD(write_arm_ms)!=0 && THERMIA_FC03_FIELD(main01_m6_session_epoch)==THERMIA_FC03_FIELD(write_arm_ms) &&
            THERMIA_FC03_FIELD(main01_m6_session_state)==2 &&
            (millis()-THERMIA_FC03_FIELD(write_arm_ms))<=55000UL &&
            THERMIA_FC03_FIELD(write_write_state)==0 && !THERMIA_FC03_FIELD(write_pending_valid) &&
            THERMIA_FC03_FIELD(write_dirty_mask)==0 && 0u==0 &&
            THERMIA_FC03_FIELD(native_cfg_cooling_dirty_mask)==0 && !false &&
            !false &&
            !THERMIA_FC03_FIELD(write_recovery_in_progress) && !THERMIA_FC03_FIELD(write_hot_rejoin_in_progress) &&
            THERMIA_FC03_FIELD(write_runtime_unknown_fc16_count)==0 &&
            THERMIA_FC03_FIELD(write_runtime_unknown_fc03_count)==0 &&
            THERMIA_FC03_FIELD(write_peer_fc17_count)==0 && THERMIA_FC03_FIELD(write_peer_fc16_ack_count)==0 &&
            THERMIA_FC03_FIELD(thermia_parser_resync_count)==THERMIA_FC03_FIELD(write_resync_baseline) &&
            THERMIA_FC03_FIELD(thermia_rx_buffer_drop_count)==THERMIA_FC03_FIELD(write_drop_baseline) &&
            THERMIA_FC03_FIELD(thermia_last_valid_frame_ms)!=0 &&
            (millis()-THERMIA_FC03_FIELD(thermia_last_valid_frame_ms))<=1500UL;
          // Post-qualification upkeep is the same guarded native
          // FC03 role, not another first-read/INFO experiment.
          // No unsolicited poll, new payload or owner is created.
          const bool c5cz_qualified_runtime_0708 =
            st==0x0708 && ct==6 &&
            THERMIA_FC03_FIELD(main01_native_accepted_epoch)==THERMIA_FC03_FIELD(write_arm_ms) &&
            (THERMIA_FC03_FIELD(main01_m6_session_state)==4 || THERMIA_FC03_FIELD(main01_m6_session_state)==5) &&
            THERMIA_FC03_FIELD(c5ce_retained_0884_ack_epoch)!=0 &&
            THERMIA_FC03_FIELD(c5ce_retained_0884_ack_epoch)==THERMIA_FC03_FIELD(write_arm_ms) &&
            c5cp_retained_transport_scope();
          const bool m6_0708_has_prior_owned_fc16 =
            (c5cz_qualified_runtime_0708 || m6_native_export_path || c5cp_fc03_bounded_offer || c5cg_first_0884_read_offer || c5av_first_join_qualified_offer || c5ba_info_followup_offer || c5bb_alarm_first_offer || c5bc_alarm_idle_offer) &&
            THERMIA_FC03_FIELD(write_active) && THERMIA_FC03_FIELD(write_stage)==40 &&
            (THERMIA_FC03_FIELD(s92_rejoin_approved) ||
             (THERMIA_FC03_FIELD(c5v_07e4_handoff_epoch)!=0 &&
              THERMIA_FC03_FIELD(c5v_07e4_handoff_epoch)==THERMIA_FC03_FIELD(write_arm_ms)) ||
             (THERMIA_FC03_FIELD(write_recovery_in_progress) && THERMIA_FC03_FIELD(write_recovery_attempted) &&
              THERMIA_FC03_FIELD(write_silence_seen)) ||
             (THERMIA_FC03_FIELD(s92_recovery_runtime_epoch)!=0 &&
              THERMIA_FC03_FIELD(s92_recovery_runtime_epoch)==THERMIA_FC03_FIELD(write_arm_ms) &&
              THERMIA_FC03_FIELD(main01_native_accepted_epoch)==THERMIA_FC03_FIELD(write_arm_ms))) && THERMIA_FC03_FIELD(write_arm_ms)!=0 &&
            THERMIA_FC03_FIELD(main01_m6_session_epoch)==THERMIA_FC03_FIELD(write_arm_ms) &&
            THERMIA_FC03_FIELD(write_runtime_fc16_ack_count)>0 &&
            THERMIA_FC03_FIELD(write_runtime_unknown_fc16_count)==0 &&
            THERMIA_FC03_FIELD(write_runtime_unknown_fc03_count)==0 &&
            THERMIA_FC03_FIELD(write_peer_fc17_count)==0 &&
            THERMIA_FC03_FIELD(write_peer_fc16_ack_count)==0 &&
            THERMIA_FC03_FIELD(thermia_parser_resync_count)==THERMIA_FC03_FIELD(write_resync_baseline) &&
            THERMIA_FC03_FIELD(thermia_rx_buffer_drop_count)==THERMIA_FC03_FIELD(write_drop_baseline);
          if (st==0x0708 && ct==6 && !m6_0708_has_prior_owned_fc16) {
            THERMIA_FC03_FIELD(main01_m6_0708_no_owner_count)++;
            const uint32_t denied=THERMIA_FC03_FIELD(main01_m6_0708_no_owner_count);
            if (denied==1 || (denied%16U)==0) {
              do { if (private_diagnostics) { ESP_LOGE("thermia_write",
                "\033[38;5;130m[FIX21] 0708_UNQUALIFIED_NO_REPLY polls=%u physicalTXthisSession=%u fc16ACK=%u retained=%u gateStage40=%u approval=%u ownerEpoch=%u rxClean=%u peerClean=%u DE=LOW\033[0m",
                unsigned(denied),unsigned(THERMIA_FC03_FIELD(main01_m6_physical_tx_total)-THERMIA_FC03_FIELD(main01_m6_physical_tx_at_start)),
                unsigned(THERMIA_FC03_FIELD(write_runtime_fc16_ack_count)),
                unsigned(THERMIA_FC03_FIELD(main01_m6_session_state)==2),
                unsigned(THERMIA_FC03_FIELD(write_active) && THERMIA_FC03_FIELD(write_stage)==40),
                unsigned(THERMIA_FC03_FIELD(s92_rejoin_approved)),
                unsigned(THERMIA_FC03_FIELD(write_arm_ms)!=0 && THERMIA_FC03_FIELD(main01_m6_session_epoch)==THERMIA_FC03_FIELD(write_arm_ms)),
                unsigned(THERMIA_FC03_FIELD(write_runtime_unknown_fc16_count)==0 && THERMIA_FC03_FIELD(write_runtime_unknown_fc03_count)==0 &&
                         THERMIA_FC03_FIELD(thermia_parser_resync_count)==THERMIA_FC03_FIELD(write_resync_baseline) &&
                         THERMIA_FC03_FIELD(thermia_rx_buffer_drop_count)==THERMIA_FC03_FIELD(write_drop_baseline)),
                unsigned(THERMIA_FC03_FIELD(write_peer_fc17_count)==0 && THERMIA_FC03_FIELD(write_peer_fc16_ack_count)==0)); } else { ESP_LOGW("cm930_beta", "Protocol guard or timeout event (private details withheld); inspect Native Session and Recovery Status"); } } while (false);
            }
          } else if (st==0x0708 && ct==6) {
            // C5BB: OEM RTU slave returns its currently empty read
            // request words even with LOCAL handshake NOT_ACCEPTED.
            // No synthetic controller init, no pending INFO bits and
            // no session owner transition. Exactly ONE user-armed TX.
            if (c5bb_alarm_first_offer) {
              uint8_t f[17]={0x0F,0x03,0x0C,0,0,0,0,0,0,0,0,0,0,0,0,0,0};
              [[maybe_unused]] const uint16_t crc=::thermia_clean::read_transaction::WireMatch::seal_read_reply(f,sizeof(f),crc16_modbus);
              THERMIA_FC03_FIELD(c5bb_alarm_read_pending)=true;
              const bool sent=send_fc03(f,sizeof(f),FC03Cleanup::always);
              THERMIA_FC03_FIELD(c5bb_alarm_read_pending)=false;
              THERMIA_FC03_FIELD(c5bb_alarm_read_used)=true;
              if (!sent) {
                write_stop("ABORTED / C5BB alarm-only FC03 TX denied",
                  "S92 sole UART/DE owner rejected; DE LOW");
                return;
              }
              ESP_LOGE("thermia_write",
                "[C5BB] ALARM_ONLY_ZERO_READ_SENT 085F_ACK=1 normalPrefix=0 pendingINFO=0 owner=UNPROVEN DE_LOW");
              return;
            }
            // C5BC: OEM slave repeats empty register replies on
            // successive real 0708 polls. Never grant owner or request INFO.
            if (c5bc_alarm_idle_offer) {
              uint8_t f[17]={0x0F,0x03,0x0C,0,0,0,0,0,0,0,0,0,0,0,0,0,0};
              [[maybe_unused]] const uint16_t crc=::thermia_clean::read_transaction::WireMatch::seal_read_reply(f,sizeof(f),crc16_modbus);
              THERMIA_FC03_FIELD(c5bc_idle_repeat_pending)=true;
              const bool sent=send_fc03(f,sizeof(f),FC03Cleanup::always);
              THERMIA_FC03_FIELD(c5bc_idle_repeat_pending)=false;
              if (!sent) {
                write_stop("ABORTED / C5BC empty FC03 continuation TX denied",
                  "S92 sole UART/DE owner rejected; DE LOW");
                return;
              }
              THERMIA_FC03_FIELD(c5bc_idle_repeat_count)++;
              ESP_LOGE("thermia_write",
                "[C5BC] ALARM_IDLE_0708_REPEAT_SENT count=%u/12 pendingINFO=0 owner=UNPROVEN DE_LOW",
                unsigned(THERMIA_FC03_FIELD(c5bc_idle_repeat_count)));
              return;
            }
            // C5BA: OEM request flags are pending until the actual
            // page arrives. C5BL: repeat remaining pending flags on
            // each real later controller 0708 poll, even without a NEW
            // receipt, up to 12 replies in the original <=55s scope.
            // Never re-request already ACKed pages.
            if (c5ba_info_followup_offer) {
              const uint8_t have=THERMIA_FC03_FIELD(c5ax_info_acked_mask);
              uint8_t f[17]={0x0F,0x03,0x0C,0,0,0,0,
                uint8_t((have&0x02u)?0x00u:0x40u),0,
                uint8_t((have&0x01u)?0x00u:0x80u),0,
                0,uint8_t(0x0Bu & ~((have&0x04u)?0x01u:0u) &
                                ~((have&0x08u)?0x02u:0u) &
                                ~((have&0x10u)?0x08u:0u)),
                0,0x06,0,0};
              // Original OEM W5 request context is retained. Exact
              // W2/W3/W4 page flags are sourced, not guessed.
              [[maybe_unused]] const uint16_t crc=::thermia_clean::read_transaction::WireMatch::seal_read_reply(f,sizeof(f),crc16_modbus);
              (void)0;
              const bool sent=send_fc03(f,sizeof(f),FC03Cleanup::always);
              (void)0;
              if (!sent) {
                write_stop("ABORTED / C5BA pending INFO FC03 TX refused",
                  "sole S92 UART/DE owner refused; DE LOW");
                return;
              }
              THERMIA_FC03_FIELD(c5ba_followup_last_mask)=have;
              THERMIA_FC03_FIELD(c5ba_followup_count)++;
              if (have==0x1Fu)
                ESP_LOGW("thermia_write","[WU11-RC05] INFO_CLEAR_PHYSICAL_SENT mask=1F reply=%u/12 owner=UNPROVEN DE_LOW",
                  unsigned(THERMIA_FC03_FIELD(c5ba_followup_count)));
              else
                ESP_LOGE("thermia_write",
                  "[C5BA] INFO_PENDING_READ_SENT have=%02X/1F reply=%u/12 outstanding=%02X owner=UNPROVEN DE_LOW",
                  unsigned(have),unsigned(THERMIA_FC03_FIELD(c5ba_followup_count)),unsigned((~have)&0x1Fu));
              return;
            }
            // SVC13: an explicitly started single fixed 041D trial.
            // Use the existing 0708/S92 owner. No app/clock/calendar
            // selector is preempted, and there is no timed retry.
            if(THERMIA_FC03_FIELD(svc13_state)==1u && ((THERMIA_FC03_FIELD(svc36_offset)==13u && (THERMIA_FC03_OBJECT(svc36_stop_trial_enable).state && THERMIA_FC03_FIELD(svc40_permission_ms) && THERMIA_FC03_FIELD(svc40_permission_epoch)==THERMIA_FC03_FIELD(write_arm_ms))) || (THERMIA_FC03_FIELD(svc38_is_trial)(THERMIA_FC03_FIELD(svc36_offset)) && (THERMIA_FC03_OBJECT(svc36_stop_trial_enable).state && THERMIA_FC03_FIELD(svc40_permission_ms) && THERMIA_FC03_FIELD(svc40_permission_epoch)==THERMIA_FC03_FIELD(write_arm_ms)) && THERMIA_FC03_FIELD(main01_cm930_shadow_epoch)==THERMIA_FC03_FIELD(write_arm_ms) && THERMIA_FC03_FIELD(main01_cm930_shadow_version)==242u && THERMIA_FC03_FIELD(main01_cm930_info_product_epoch)==THERMIA_FC03_FIELD(write_arm_ms) && THERMIA_FC03_FIELD(main01_cm930_info_product_code)==23u && !THERMIA_FC03_FIELD(w2r79f_write_user_manual_lockout) && ((THERMIA_FC03_FIELD(svc36_offset)<15u || THERMIA_FC03_FIELD(svc36_offset)>17u) || ((THERMIA_FC03_FIELD(svc1_words).size()>0x6Eu && THERMIA_FC03_FIELD(native_register_metadata)[0].size()>0x6Eu && THERMIA_FC03_FIELD(native_register_metadata)[1].size()>0x6Eu && THERMIA_FC03_FIELD(native_register_metadata)[1][0x6Eu]==THERMIA_FC03_FIELD(write_arm_ms) && THERMIA_FC03_FIELD(native_register_metadata)[0][0x6Eu] && uint32_t(millis()-THERMIA_FC03_FIELD(native_register_metadata)[0][0x6Eu])<=210000u && THERMIA_FC03_FIELD(svc1_words)[0x6Eu]>=1u && THERMIA_FC03_FIELD(svc1_words)[0x6Eu]<=6u) && (THERMIA_FC03_FIELD(native_current_page_epoch)[3]==THERMIA_FC03_FIELD(write_arm_ms) && THERMIA_FC03_FIELD(native_current_page_rx_ms)[3] && uint32_t(millis()-THERMIA_FC03_FIELD(native_current_page_rx_ms)[3])<=300000u && THERMIA_FC03_FIELD(native_current_register_bank)[0][3].size()==20u && (THERMIA_FC03_FIELD(native_current_register_bank)[0][3][13u]==1u || THERMIA_FC03_FIELD(native_current_register_bank)[0][3][13u]==3u))))))) {
              const uint32_t t=millis(),epoch=THERMIA_FC03_FIELD(write_arm_ms);
              const bool eligible=THERMIA_FC03_FIELD(svc13_used) && (([&]()->bool { const unsigned d=unsigned(THERMIA_FC03_FIELD(svc36_offset)); const uint16_t target=uint16_t(THERMIA_FC03_FIELD(svc15_target)); const uint32_t e=THERMIA_FC03_FIELD(write_arm_ms), now=millis(); return ::thermia_clean::service_adapter::applicable(d,target,e,now,THERMIA_FC03_OBJECT(svc58_topology_permission).state,THERMIA_FC03_FIELD(svc58_topology_epoch),THERMIA_FC03_FIELD(svc1_words),THERMIA_FC03_FIELD(native_register_metadata),THERMIA_FC03_FIELD(c5dn_hydraulic_rx_ms),THERMIA_FC03_FIELD(w2r65_0820_ms),THERMIA_FC03_FIELD(native_session_order_floor),THERMIA_FC03_FIELD(c5dn_hydraulic_words),THERMIA_FC03_FIELD(w2r65_0820_words),[](){return millis();}); }()) && (THERMIA_FC03_FIELD(svc38_valid)(THERMIA_FC03_FIELD(svc36_offset),THERMIA_FC03_FIELD(svc15_target),THERMIA_FC03_FIELD(svc15_original),THERMIA_FC03_FIELD(svc13_snapshot)[13u],THERMIA_FC03_FIELD(svc13_snapshot)[20u]) && (!THERMIA_FC03_FIELD(svc52_is_optimum)(THERMIA_FC03_FIELD(svc36_offset)) || THERMIA_FC03_FIELD(svc52_pair_valid)(THERMIA_FC03_FIELD(svc36_offset),THERMIA_FC03_FIELD(svc15_target),THERMIA_FC03_FIELD(svc13_snapshot).data())))) && THERMIA_FC03_FIELD(svc13_epoch)==epoch &&
                epoch!=0u && THERMIA_FC03_FIELD(write_active) && THERMIA_FC03_FIELD(write_stage)==40u &&
                THERMIA_FC03_FIELD(main01_m6_session_state)==5u &&
                THERMIA_FC03_FIELD(main01_native_accepted_epoch)==epoch &&
                THERMIA_FC03_FIELD(main01_m6_session_epoch)==epoch &&
                THERMIA_FC03_FIELD(write_config_synced) && THERMIA_FC03_OBJECT(thermia_bus_healthy).state &&
                !THERMIA_FC03_FIELD(w2r36_abort_latched) &&
                uint32_t(t-THERMIA_FC03_FIELD(svc13_arm_ms))<=120000u &&
                THERMIA_FC03_FIELD(svc13_state)==1u &&
                !THERMIA_FC03_FIELD(native_app_flags)[0] && !THERMIA_FC03_FIELD(native_app_masks)[2] &&
                !THERMIA_FC03_FIELD(native_app_times)[1] &&
                !THERMIA_FC03_FIELD(main01_m6_refresh_active) &&
                !THERMIA_FC03_FIELD(write_recovery_in_progress) && !THERMIA_FC03_FIELD(write_hot_rejoin_in_progress) &&
                !THERMIA_FC03_FIELD(write_pending_valid) && THERMIA_FC03_FIELD(write_write_state)==0u &&
                THERMIA_FC03_FIELD(write_dirty_mask)==0u && THERMIA_FC03_FIELD(native_calendar_read_state)==0u &&
                THERMIA_FC03_FIELD(native_clock_terminal)(THERMIA_FC03_FIELD(svcclk_state)) &&
                0u==0u &&
                THERMIA_FC03_FIELD(native_transaction_state)[0]==0u &&
                THERMIA_FC03_FIELD(native_physical_ledger_idle)(THERMIA_FC03_FIELD(native_transaction_state)[1],THERMIA_FC03_FIELD(oemw_alert_pending),THERMIA_FC03_FIELD(oemw_read_pending)) &&
                !THERMIA_FC03_FIELD(w1_curve_armed) && !THERMIA_FC03_FIELD(w2_curve_desired_pending) &&
                !THERMIA_FC03_FIELD(svc9_0410_auto_pending) &&
                THERMIA_FC03_FIELD(native_bus_counters_clean)(THERMIA_FC03_FIELD(thermia_parser_resync_count),THERMIA_FC03_FIELD(write_resync_baseline),THERMIA_FC03_FIELD(thermia_rx_buffer_drop_count),THERMIA_FC03_FIELD(write_drop_baseline),THERMIA_FC03_FIELD(s92_v5_crc_shadow_disagreements),THERMIA_FC03_FIELD(s92_v5_ambiguous_count));
              if(eligible) {
                const uint8_t state=THERMIA_FC03_FIELD(svc13_state);
                const uint8_t pages=THERMIA_FC03_FIELD(svc13_tx_pages);
                if(pages!=0u) {
                  THERMIA_FC03_FIELD(svc13_state)=8u;
                  THERMIA_FC03_OBJECT(svc13_trial_status).publish_state("COMPLETE / INCONCLUSIVE / physical TX budget mismatch / NO TX");
                  return;
                }
                const uint16_t bit=uint16_t(THERMIA_FC03_FIELD(svc43_mask)(THERMIA_FC03_FIELD(svc36_offset)));
                const uint16_t a=THERMIA_FC03_FIELD(svc36_offset)==140u?bit:0u,b=THERMIA_FC03_FIELD(svc36_offset)==140u?0u:bit;
                uint8_t f[17]={0x0F,0x03,0x0C,uint8_t(a>>8u),uint8_t(a),uint8_t(b>>8u),uint8_t(b),uint8_t(a>>8u),uint8_t(a),uint8_t(b>>8u),uint8_t(b),0,0,0,6,0,0};
                [[maybe_unused]] const uint16_t crc=::thermia_clean::read_transaction::WireMatch::seal_read_reply(f,sizeof(f),crc16_modbus);
                const bool sent=send_fc03(f,sizeof(f),FC03Cleanup::always);
                if(!sent) {
                  THERMIA_FC03_FIELD(svc13_state)=8u;
                  THERMIA_FC03_OBJECT(svc13_trial_status).publish_state("COMPLETE / INCONCLUSIVE / S92 selector refused / NO RETRY");
                  return;
                }
                THERMIA_FC03_FIELD(svc13_selector_ms)=millis();
                THERMIA_FC03_FIELD(svc13_stage_ms)=THERMIA_FC03_FIELD(svc13_selector_ms);
                THERMIA_FC03_FIELD(svc13_state)=2u;
                THERMIA_FC03_OBJECT(svc13_trial_status).publish_state(
                  "RUNNING / requested one exact controller desired pull; no page TX yet");
                ESP_LOGW("thermia_service","[SVC15] SELECTOR_SENT phase=%u W0=%04X W1=%04X W2=%04X W3=%04X used=%u/1 WAIT_PAGE_PULL noRetry=1",
                  unsigned(state),unsigned(a),unsigned(b),unsigned(a),unsigned(b),unsigned(pages));
                return;
              }
            }
            // C5AX: SINGLE OEM INFO-FIRST request, not CURRENT.
            // 2.1.105 info-2.4.2.json significant registers mapped
            // via original modbus-flags.json to FIVE existing XTR
            // geometries. Only response to genuine offered FC03.
            // OEM-local handshake != XTR session owner. W0/W1 ZERO.
            if (c5cp_fc03_bounded_offer || c5av_first_join_qualified_offer || c5cg_first_0884_read_offer) {
              uint8_t f[17]={0x0F,0x03,0x0C,0x00,0x00,0x00,0x00,
                0x40,0x00,0x80,0x00,0x00,0x0B,0x00,0x06,0,0};
              [[maybe_unused]] const uint16_t crc=::thermia_clean::read_transaction::WireMatch::seal_read_reply(f,sizeof(f),crc16_modbus);
              THERMIA_FC03_FIELD(c5av_first_join_read_pending)=true;
              const bool sent=send_fc03(f,sizeof(f),FC03Cleanup::always);
              THERMIA_FC03_FIELD(c5av_first_join_read_pending)=false;
              THERMIA_FC03_FIELD(c5av_first_join_read_used)=true;
              if (sent) {
                if (THERMIA_FC03_FIELD(w2r33_trial_used) && THERMIA_FC03_FIELD(w2r33_trial_epoch)==THERMIA_FC03_FIELD(write_arm_ms)) {
                  (void)0;
                  ESP_LOGE("thermia_write","[W2R33] INFO_FIRST_PHYS_SENT / 085F-ANCHORED / owner still UNPROVEN");
                }
                THERMIA_FC03_FIELD(c5ax_info_request_ms)=millis();
                // C5CH: INFO transport receipts include physical first 07D0 ACK
                // in this exact S92 epoch; no fake page or owner credit.
                if (!c5cp_fc03_bounded_offer) {
                  THERMIA_FC03_FIELD(c5ax_info_acked_mask)=
                    (THERMIA_FC03_FIELD(c5ch_first_07d0_ack_epoch)!=0 &&
                     THERMIA_FC03_FIELD(c5ch_first_07d0_ack_epoch)==THERMIA_FC03_FIELD(write_arm_ms)) ? 0x04u : 0u;
                }
                // C5CP-R1: first-read request NEVER erases real
                // same-epoch INFO receipts (including 0532/06F1).
                // A receipt does not count toward H/D/C/M freshness.
                if (THERMIA_FC03_FIELD(c5ax_info_acked_mask)!=0)
                  ESP_LOGE("thermia_write","[C5CH] INFO_CARRY_FIRST_07D0_ACK mask=04/1F transport-only");
                (void)0;
                THERMIA_FC03_FIELD(c5ba_followup_last_mask)=0;
                THERMIA_FC03_FIELD(c5ba_followup_count)=0;
THERMIA_FC03_FIELD(c5bb_alarm_read_pending)=false;
THERMIA_FC03_FIELD(c5bb_alarm_read_used)=false;
THERMIA_FC03_FIELD(c5bc_idle_repeat_pending)=false;
THERMIA_FC03_FIELD(c5bc_idle_repeat_count)=0;
              }
              // Only source-based transport probe was sent;
              // physical send does not establish an owned epoch.
              THERMIA_FC03_OBJECT(thermia_write_runtime_active_sensor).publish_state(false);
              if (!sent) {
                write_stop("ABORTED / C5AV first-attach read TX refused",
                  "S92 UART/DE owner refused read-only 0708; DE LOW");
                return;
              }
              THERMIA_FC03_OBJECT(thermia_write_last_event).publish_state(
                "C5AX one INFO-FIRST request sent; await five qualifying controller FC16; owner UNPROVEN");
              ESP_LOGE("thermia_write",
                "[C5AX] INFO_FIRST_READ_SENT requested=5 source=OEM_INFO_242 W0W1=0 owner=UNPROVEN DE_LOW");
              return;
            }
            // FIX14: transport credit, runtime promotion, hot-rejoin
            // and recovery success are now committed by the ONE
            // s92_tx_owner_send owner after UART flush / DE LOW.
            // A request alone MUST NOT advance the native session.
            // FIX15: one bounded, USER-INITIATED four-page CURRENT
            // request is dispatched before idle legacy DHW_NATIVE/379/380
            // selectors. Never transmit from passive detection.
            const uint32_t m6_now=millis();
            const uint32_t m6_arm=THERMIA_FC03_FIELD(main01_m3_refresh_armed_ms);
            // FIX47: the user arms a FUTURE controller-owned 0708,
            // never an unsolicited FC03 or a reused past poll.
            // 60s is the already prepared FIX43 bounded window.
            const bool m6_manual_pending=m6_arm && m6_now>=m6_arm &&
              (m6_now-m6_arm)<=60000UL &&
              THERMIA_FC03_FIELD(main01_m3_refresh_session_epoch)==THERMIA_FC03_FIELD(write_arm_ms);
            // AUTO is only a qualified intent; not a timer-granted
            // TX owner. The SAME exact physical m6_scoped guards and
            // real controller 0708 below remain mandatory.
            const bool m6_auto_pending=
              THERMIA_FC03_FIELD(c5dk_auto_current_pending_kind)!=0 &&
              THERMIA_FC03_FIELD(c5dk_auto_current_pending_epoch)==THERMIA_FC03_FIELD(write_arm_ms) &&
              ((THERMIA_FC03_FIELD(c5dk_auto_current_pending_kind)==1 &&
                THERMIA_FC03_FIELD(c5cu_auto_current_epoch)!=THERMIA_FC03_FIELD(write_arm_ms) &&
                !(THERMIA_FC03_FIELD(m6s_epoch)==THERMIA_FC03_FIELD(write_arm_ms) &&
                  THERMIA_FC03_FIELD(m6s_generation)>0 && THERMIA_FC03_FIELD(m6s_oldest_ms)!=0 &&
                  m6_now-THERMIA_FC03_FIELD(m6s_oldest_ms)<300000UL)) ||
               (THERMIA_FC03_FIELD(c5dk_auto_current_pending_kind)==2 &&
                THERMIA_FC03_OBJECT(c5dh_periodic_current_enabled).state &&
                THERMIA_FC03_FIELD(m6s_epoch)==THERMIA_FC03_FIELD(write_arm_ms) &&
                THERMIA_FC03_FIELD(c5dk_auto_current_pending_generation)==THERMIA_FC03_FIELD(m6s_generation) &&
                THERMIA_FC03_FIELD(m6s_generation)>0));
            // MAIN04-B: one still-pending retry of an incomplete
            // physically SENT AUTO read. It carries no new owner
            // authority and must match the exact snapshot generation.
            const bool m6_retry_pending=m04_inline_main04b_retry_matches(
              THERMIA_FC03_FIELD(main04b_retry_pending_kind),THERMIA_FC03_FIELD(main04b_retry_pending_epoch),
              THERMIA_FC03_FIELD(write_arm_ms),THERMIA_FC03_FIELD(main04b_retry_pending_generation),
              THERMIA_FC03_FIELD(m6s_generation),THERMIA_FC03_OBJECT(c5dh_periodic_current_enabled).state) &&
              !THERMIA_FC03_FIELD(main04b_retry_consumed);
            const bool m6_scoped=(m6_manual_pending || m6_auto_pending || m6_retry_pending) &&
              THERMIA_FC03_FIELD(write_active) && THERMIA_FC03_FIELD(write_stage)==40 &&
              // C5U OEM parity: existing, PHYSICALLY qualified native
              // owner is sufficient to service its already-authorized APP
              // read demand. Rejoin-approval is a one-shot arm, not a
              // permanent condition of a proven live owned session.
              // All epoch, profile, ACK, integrity and idle guards below
              // remain mandatory; this never authorizes boot RX-only.
              THERMIA_FC03_FIELD(main01_native_accepted_epoch)==THERMIA_FC03_FIELD(write_arm_ms) &&
              THERMIA_FC03_FIELD(main01_m6_session_epoch)==THERMIA_FC03_FIELD(write_arm_ms) &&
              THERMIA_FC03_FIELD(main01_m6_refresh_attempts)<12 &&
              (THERMIA_FC03_FIELD(main01_m6_refresh_last_tx_ms)==0 ||
               (m6_now-THERMIA_FC03_FIELD(main01_m6_refresh_last_tx_ms))>=45000UL) &&
              (THERMIA_FC03_FIELD(main01_m6_session_state)==4 || THERMIA_FC03_FIELD(main01_m6_session_state)==5) &&
              THERMIA_FC03_FIELD(main01_cm930_shadow_epoch)==THERMIA_FC03_FIELD(write_arm_ms) &&
              THERMIA_FC03_FIELD(main01_cm930_shadow_version)==242 &&
              (THERMIA_FC03_FIELD(main01_cm930_shadow_state)==1 || THERMIA_FC03_FIELD(main01_cm930_shadow_state)==2) &&
              THERMIA_FC03_FIELD(write_runtime_fc16_ack_count)>0 && THERMIA_FC03_FIELD(write_runtime_0708_reply_count)>0 &&
              !THERMIA_FC03_FIELD(main01_m6_refresh_active) &&
              !THERMIA_FC03_FIELD(native_app_flags)[0] &&
              !THERMIA_FC03_FIELD(native_app_times)[1] && THERMIA_FC03_FIELD(write_write_state)==0 &&
              !THERMIA_FC03_FIELD(write_pending_valid) && THERMIA_FC03_FIELD(write_dirty_mask)==0 &&
              THERMIA_FC03_FIELD(native_transaction_state)[0]==0 && 0u==0 &&
              0u==0 && THERMIA_FC03_FIELD(native_calendar_read_state)==0 &&
              (THERMIA_FC03_FIELD(native_legacy_lifecycle_state)[0]==0 || THERMIA_FC03_FIELD(native_legacy_lifecycle_state)[0]==5 || THERMIA_FC03_FIELD(native_legacy_lifecycle_state)[0]==7) &&
              0u==0 &&
              (THERMIA_FC03_FIELD(native_legacy_lifecycle_state)[1]==0 || THERMIA_FC03_FIELD(native_legacy_lifecycle_state)[1]==5 || THERMIA_FC03_FIELD(native_legacy_lifecycle_state)[1]==7) &&
              THERMIA_FC03_FIELD(native_cfg_cooling_dirty_mask)==0 &&
              (THERMIA_FC03_FIELD(native_legacy_lifecycle_state)[2]==0 || THERMIA_FC03_FIELD(native_legacy_lifecycle_state)[2]==5 || THERMIA_FC03_FIELD(native_legacy_lifecycle_state)[2]==7) &&
              !false && !false &&
              !THERMIA_FC03_FIELD(write_recovery_in_progress) &&
              !(THERMIA_FC03_FIELD(write_resume_started) && !THERMIA_FC03_FIELD(write_resume_done)) &&
              THERMIA_FC03_FIELD(write_runtime_unknown_fc16_count)==0 &&
              THERMIA_FC03_FIELD(write_runtime_unknown_fc03_count)==0 &&
              THERMIA_FC03_FIELD(write_peer_fc17_count)==0 && THERMIA_FC03_FIELD(write_peer_fc16_ack_count)==0 &&
              THERMIA_FC03_FIELD(thermia_rx_buffer_drop_count)==THERMIA_FC03_FIELD(write_drop_baseline) &&
              THERMIA_FC03_FIELD(thermia_parser_resync_count)==THERMIA_FC03_FIELD(write_resync_baseline);
            if (m6_arm && !m6_scoped) {
              // A denied or stale 4-page user arm NEVER falls back
              // to the legacy single-page TX route below.
              THERMIA_FC03_FIELD(main01_m3_refresh_armed_ms)=0;
              THERMIA_FC03_FIELD(main01_m3_refresh_session_epoch)=0;
              THERMIA_FC03_FIELD(main01_refresh_last_result)="REVOKED / M6 GUARDS / NO FOUR-PAGE TX";
              ESP_LOGE("main01_m6","\033[38;5;130m[M6] FOUR_PAGE_ARM_REVOKED NO_CURRENT_SELECTOR_TX=1\033[0m");
            }
            // FIX27: SOURCE 2.1.105 request words for 33 mapped
            // pages, but ONLY in one explicitly user-initiated
            // session-scoped pending request / 60 s / 48-poll physical TX window.
             if (THERMIA_FC03_FIELD(w104_paged_active) &&
                 (THERMIA_FC03_FIELD(native_app_times)[3]!=THERMIA_FC03_FIELD(write_arm_ms) ||
                  !THERMIA_FC03_FIELD(write_active) || THERMIA_FC03_FIELD(write_stage)!=40u ||
                  THERMIA_FC03_FIELD(w2r36_abort_latched))) {
               THERMIA_FC03_OBJECT(w104_paged_resync_status).publish_state("ABORTED / native owner changed / NO RETRY");
               THERMIA_FC03_FIELD(w104_paged_active)=false;
               THERMIA_FC03_FIELD(w104_paged_batch_mask)=0u;
               THERMIA_FC03_FIELD(w104_paged_batch_started_ms)=0u;
             }
             const uint32_t app_arm=THERMIA_FC03_FIELD(native_app_times)[1];
            // CAL10 / OEM request-bit parity: unsent read demand
            // remains queued for this accepted session. The old
            // 12-second timer was wrongly used as request TTL.
            // NO new physical TX lease is granted by this queue.
            // First TX remains on a future real 0708 through S92.
            const bool app_new=app_arm!=0 &&
              THERMIA_FC03_FIELD(native_app_times)[3]==THERMIA_FC03_FIELD(write_arm_ms) &&
              THERMIA_FC03_FIELD(native_app_times)[0]==THERMIA_FC03_FIELD(write_arm_ms);
            // Once physically sent, original 60s / 48-poll lease
            // still governs every subsequent read response.
            const bool app_continue=THERMIA_FC03_FIELD(native_app_flags)[0] &&
              THERMIA_FC03_FIELD(native_app_times)[2]!=0 &&
              (m6_now-THERMIA_FC03_FIELD(native_app_times)[2])<=60000UL;
            const bool svc28_app_queue_clear=THERMIA_FC03_FIELD(native_write_queue_empty)(THERMIA_FC03_FIELD(w2r78_queue_descriptor));
            const bool app_owner=(app_new || app_continue) &&
              (THERMIA_FC03_FIELD(svc28_index)>=12u || THERMIA_FC03_FIELD(svc28_epoch)!=THERMIA_FC03_FIELD(write_arm_ms) ||
               THERMIA_FC03_FIELD(native_app_masks)[0]!=(uint64_t(1)<<THERMIA_FC03_FIELD(svc28_ledger_index)) ||
               (app_new && THERMIA_FC03_FIELD(native_app_phase)[1]==0u && THERMIA_FC03_OBJECT(svc28_refresh_enable).state &&
                svc28_app_queue_clear && !THERMIA_FC03_FIELD(w2r36_abort_latched) && !THERMIA_FC03_FIELD(svc22_delete_pending) &&
                !THERMIA_FC03_FIELD(cal32_batch_active) && !THERMIA_FC03_FIELD(w2r56_batch_active) &&
                THERMIA_FC03_FIELD(native_clock_terminal)(THERMIA_FC03_FIELD(svcclk_state)) &&
                !THERMIA_FC03_FIELD(native_service_transaction_busy)(THERMIA_FC03_FIELD(svc13_state)) &&
                !THERMIA_FC03_FIELD(oemw_alert_pending) && !THERMIA_FC03_FIELD(oemw_read_pending) &&
                THERMIA_FC03_FIELD(native_transaction_state)[1]==0u)) &&
              (!THERMIA_FC03_FIELD(w104_paged_active) || (!THERMIA_FC03_FIELD(w2r36_abort_latched) &&
               !THERMIA_FC03_FIELD(cal32_batch_active) && !THERMIA_FC03_FIELD(w2r56_batch_active) &&
               !THERMIA_FC03_FIELD(oemw_alert_pending) && !THERMIA_FC03_FIELD(oemw_read_pending) &&
               THERMIA_FC03_FIELD(native_transaction_state)[1]==0u &&
               !THERMIA_FC03_FIELD(native_service_transaction_busy)(THERMIA_FC03_FIELD(svc13_state)) &&
               THERMIA_FC03_FIELD(native_clock_terminal)(THERMIA_FC03_FIELD(svcclk_state)))) &&
              THERMIA_FC03_FIELD(native_app_times)[3]==THERMIA_FC03_FIELD(write_arm_ms) &&
              THERMIA_FC03_FIELD(native_app_times)[0]==THERMIA_FC03_FIELD(write_arm_ms) &&
              THERMIA_FC03_FIELD(native_app_phase)[1]<48 &&
              THERMIA_FC03_FIELD(native_app_masks)[2]!=0 &&
              THERMIA_FC03_FIELD(write_active) && THERMIA_FC03_FIELD(write_stage)==40 &&
              // Either explicit manual session, or this SAME fully-qualified
              // recovered runtime. Never revive the old rejoin latch.
              // CAL9: rejoin approval is one-shot, not a runtime latch.
              // The existing accepted native epoch/session and all
              // electrical, RX, profile and collision guards below apply.
              THERMIA_FC03_FIELD(main01_m6_session_epoch)==THERMIA_FC03_FIELD(write_arm_ms) &&
              THERMIA_FC03_FIELD(main01_native_accepted_epoch)!=0 &&
              THERMIA_FC03_FIELD(main01_native_accepted_epoch)==THERMIA_FC03_FIELD(write_arm_ms) &&
              (THERMIA_FC03_FIELD(main01_m6_session_state)==4 || THERMIA_FC03_FIELD(main01_m6_session_state)==5) &&
              THERMIA_FC03_FIELD(main01_cm930_shadow_epoch)==THERMIA_FC03_FIELD(write_arm_ms) &&
              THERMIA_FC03_FIELD(main01_cm930_shadow_version)==242 &&
              (THERMIA_FC03_FIELD(main01_cm930_shadow_state)==1 || THERMIA_FC03_FIELD(main01_cm930_shadow_state)==2) &&
              THERMIA_FC03_FIELD(write_runtime_fc16_ack_count)>0 &&
              THERMIA_FC03_FIELD(write_runtime_0708_reply_count)>0 &&
              !THERMIA_FC03_FIELD(main01_m6_refresh_active) &&
              !THERMIA_FC03_FIELD(main01_m3_refresh_armed_ms) &&
              THERMIA_FC03_FIELD(write_write_state)==0 &&
              !THERMIA_FC03_FIELD(write_pending_valid) && THERMIA_FC03_FIELD(write_dirty_mask)==0 &&
              !THERMIA_FC03_FIELD(write_delayed_refresh_pending) &&
              THERMIA_FC03_FIELD(native_transaction_state)[0]==0 && 0u==0 &&
              0u==0 && THERMIA_FC03_FIELD(native_calendar_read_state)==0 &&
              (THERMIA_FC03_FIELD(native_legacy_lifecycle_state)[0]==0 || THERMIA_FC03_FIELD(native_legacy_lifecycle_state)[0]==5 || THERMIA_FC03_FIELD(native_legacy_lifecycle_state)[0]==7) &&
              0u==0 &&
              (THERMIA_FC03_FIELD(native_legacy_lifecycle_state)[1]==0 || THERMIA_FC03_FIELD(native_legacy_lifecycle_state)[1]==5 || THERMIA_FC03_FIELD(native_legacy_lifecycle_state)[1]==7) &&
              THERMIA_FC03_FIELD(native_cfg_cooling_dirty_mask)==0 &&
              (THERMIA_FC03_FIELD(native_legacy_lifecycle_state)[2]==0 || THERMIA_FC03_FIELD(native_legacy_lifecycle_state)[2]==5 || THERMIA_FC03_FIELD(native_legacy_lifecycle_state)[2]==7) &&
              !false && !false &&
              !THERMIA_FC03_FIELD(write_recovery_in_progress) &&
              !THERMIA_FC03_FIELD(write_hot_rejoin_in_progress) &&
              !THERMIA_FC03_FIELD(write_hot_rejoin_wait_runtime) &&
              !(THERMIA_FC03_FIELD(write_resume_started) && !THERMIA_FC03_FIELD(write_resume_done)) &&
              THERMIA_FC03_FIELD(write_runtime_unknown_fc16_count)==0 &&
              THERMIA_FC03_FIELD(write_runtime_unknown_fc03_count)==0 &&
              THERMIA_FC03_FIELD(write_peer_fc17_count)==0 && THERMIA_FC03_FIELD(write_peer_fc16_ack_count)==0 &&
              THERMIA_FC03_FIELD(thermia_rx_buffer_drop_count)==THERMIA_FC03_FIELD(write_drop_baseline) &&
              THERMIA_FC03_FIELD(thermia_parser_resync_count)==THERMIA_FC03_FIELD(write_resync_baseline);
            // CAL10: a transient busy/guard-denied 0708 does not
            // destroy OEM pending bits. Only a lost/replaced native
            // session invalidates an UNSENT request. STOP/ABORT,
            // controller restart and OTA/recovery also revoke it
            // through the pre-existing M6 lifecycle fences.
            const bool app_epoch_lost=(app_arm!=0 || THERMIA_FC03_FIELD(native_app_flags)[0]) &&
              (!THERMIA_FC03_FIELD(write_active) || THERMIA_FC03_FIELD(write_stage)!=40 ||
               THERMIA_FC03_FIELD(write_arm_ms)==0 ||
               THERMIA_FC03_FIELD(native_app_times)[3]!=THERMIA_FC03_FIELD(write_arm_ms) ||
               THERMIA_FC03_FIELD(native_app_times)[0]!=THERMIA_FC03_FIELD(write_arm_ms) ||
               THERMIA_FC03_FIELD(main01_m6_session_epoch)!=THERMIA_FC03_FIELD(write_arm_ms) ||
               THERMIA_FC03_FIELD(main01_native_accepted_epoch)!=THERMIA_FC03_FIELD(write_arm_ms));
            if (app_epoch_lost) {
              THERMIA_FC03_FIELD(native_app_transition)(3u /* STOP_TX */,0u,0u,0u,THERMIA_FC03_FIELD(native_app_masks),THERMIA_FC03_FIELD(native_app_times),THERMIA_FC03_FIELD(native_app_phase),THERMIA_FC03_FIELD(native_app_flags),THERMIA_FC03_FIELD(main01_m6_app_page_ms));
              THERMIA_FC03_FIELD(native_app_transition)(22u /* CLEAR_DEFER_NOTICE */,0u,0u,0u,THERMIA_FC03_FIELD(native_app_masks),THERMIA_FC03_FIELD(native_app_times),THERMIA_FC03_FIELD(native_app_phase),THERMIA_FC03_FIELD(native_app_flags),THERMIA_FC03_FIELD(main01_m6_app_page_ms));
              ESP_LOGE("main01_m6","[CAL10] APP_PENDING_CANCELLED_SESSION_LOST / NO TX / ABORT_SCOPE");
            } else if (app_arm && !app_owner && !THERMIA_FC03_FIELD(native_app_flags)[1]) {
              THERMIA_FC03_FIELD(native_app_transition)(21u /* REQUEST_DEFERRED */,0u,0u,0u,THERMIA_FC03_FIELD(native_app_masks),THERMIA_FC03_FIELD(native_app_times),THERMIA_FC03_FIELD(native_app_phase),THERMIA_FC03_FIELD(native_app_flags),THERMIA_FC03_FIELD(main01_m6_app_page_ms));
              ESP_LOGW("main01_m6","[CAL10] APP_PENDING_DEFERRED guardOrBusy=1 pending=%u / sameSession=1 / NO TX / future0708Only=1",
                unsigned(__builtin_popcountll(THERMIA_FC03_FIELD(native_app_masks)[2])));
            }
            if (app_owner) {
              // Verified exact original 1802-1804 package-to-bit map.
              // Original request_read_all_registers skips W4 bit8.
              static constexpr uint8_t word[39]={3,3,3,3,3,3,3,3,3,3,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,4,4,4,4,4,4,4,4,3,3,3,3,3,3};
              static constexpr uint8_t bit[39]={0,1,2,3,4,5,6,9,10,15,0,1,2,3,4,5,6,7,8,9,10,11,12,13,15,0,1,2,3,4,6,8,9,7,8,11,12,13,14};
              uint16_t w2=0,w3=0,w4=0;
              const uint64_t pending=THERMIA_FC03_FIELD(native_app_masks)[2];
              // WU108: in explicitly armed paged mode, do not repeat
              // a request while awaiting any of its four owned FC16 ACKs.
              // Every response still uses THIS S92 owner and current 0708 slot.
              if (THERMIA_FC03_FIELD(w104_paged_active) && THERMIA_FC03_FIELD(w104_paged_batch_mask)!=0u) {
                const uint64_t waiting=pending & THERMIA_FC03_FIELD(w104_paged_batch_mask);
                if (waiting!=0u) {
                  if (!THERMIA_FC03_FIELD(w104_paged_batch_started_ms) ||
                      uint32_t(m6_now-THERMIA_FC03_FIELD(w104_paged_batch_started_ms))>20000u) {
                    THERMIA_FC03_FIELD(w104_paged_active)=false;
                    THERMIA_FC03_FIELD(w104_paged_batch_mask)=0u;
                    THERMIA_FC03_FIELD(w104_paged_batch_started_ms)=0u;
                    THERMIA_FC03_FIELD(native_app_transition)(3u /* STOP_TX */,0u,0u,0u,THERMIA_FC03_FIELD(native_app_masks),THERMIA_FC03_FIELD(native_app_times),THERMIA_FC03_FIELD(native_app_phase),THERMIA_FC03_FIELD(native_app_flags),THERMIA_FC03_FIELD(main01_m6_app_page_ms));
                    THERMIA_FC03_FIELD(native_app_transition)(19u /* PAGED_INCOMPLETE */,0u,0u,0u,THERMIA_FC03_FIELD(native_app_masks),THERMIA_FC03_FIELD(native_app_times),THERMIA_FC03_FIELD(native_app_phase),THERMIA_FC03_FIELD(native_app_flags),THERMIA_FC03_FIELD(main01_m6_app_page_ms));
                    THERMIA_FC03_FIELD(main01_refresh_last_result)="WU108 PAGED TIMEOUT / OWNED PAGES INCOMPLETE / NO RETRY";
                    THERMIA_FC03_OBJECT(w104_paged_resync_status).publish_state("INCOMPLETE / batch receipt timeout / NO RETRY");
                    ESP_LOGW("main01_m6","[WU108] PAGED_TIMEOUT waiting=%u noRetry=1 NO_SETTING_TX=1",
                      unsigned(__builtin_popcountll(waiting)));
                  }
                  static const uint8_t idle[17]={0x0F,0x03,0x0C,0,0,0,0,0,0,0,0,0,0,0,0x06,0x9D,0x76};
                  if (!send_fc03(idle,sizeof(idle),FC03Cleanup::success_only)) {
                    write_stop("ABORTED / paged app idle owner denied","DE LOW");return;
                  }
                  return;
                }
                THERMIA_FC03_FIELD(w104_paged_batch_mask)=0u;
                THERMIA_FC03_FIELD(w104_paged_batch_started_ms)=0u;
              }
              unsigned batch_selected=0u;
              uint64_t batch_bits=0u;
              for (unsigned k=0;k<39;k++) {
                if(k>=33u && (THERMIA_FC03_FIELD(svc28_index)<6u || THERMIA_FC03_FIELD(svc28_index)>=12u || THERMIA_FC03_FIELD(svc28_ledger_index)!=k || pending!=(uint64_t(1)<<k)))continue;
                if ((pending&(uint64_t(1)<<k))==0) continue;
                if (word[k]==4 && bit[k]==8) continue;
                if (THERMIA_FC03_FIELD(w104_paged_active) && batch_selected>=4u) break;
                ++batch_selected;
                batch_bits|=(uint64_t(1)<<k);
                const uint16_t flag=uint16_t(1U<<bit[k]);
                if (word[k]==2) w2|=flag;
                else if (word[k]==3) w3|=flag;
                else if (word[k]==4) w4|=flag;
              }
              if ((w2|w3|w4)!=0) {
                uint8_t req[17]={0x0F,0x03,0x0C,0,0,0,0,
                  uint8_t(w2>>8),uint8_t(w2),uint8_t(w3>>8),uint8_t(w3),
                  uint8_t(w4>>8),uint8_t(w4),0x00,0x06,0,0};
                [[maybe_unused]] const uint16_t crc=::thermia_clean::read_transaction::WireMatch::seal_read_reply(req,sizeof(req),crc16_modbus);
                THERMIA_FC03_FIELD(native_app_transition)(20u /* CONSUME_ARM */,0u,0u,0u,THERMIA_FC03_FIELD(native_app_masks),THERMIA_FC03_FIELD(native_app_times),THERMIA_FC03_FIELD(native_app_phase),THERMIA_FC03_FIELD(native_app_flags),THERMIA_FC03_FIELD(main01_m6_app_page_ms));
                if (!::thermia_clean::read_transaction::dispatch_owned_response(
                  [&](){return send_fc03(req,sizeof(req),FC03Cleanup::always);},
                  [&](){
                    if (!THERMIA_FC03_FIELD(native_app_flags)[0]) {
                      // Receipt observer begins only after successful physical send.
                      THERMIA_FC03_FIELD(native_app_transition)(2u /* SENT */,0u,0u,millis(),THERMIA_FC03_FIELD(native_app_masks),THERMIA_FC03_FIELD(native_app_times),THERMIA_FC03_FIELD(native_app_phase),THERMIA_FC03_FIELD(native_app_flags),THERMIA_FC03_FIELD(main01_m6_app_page_ms));
                    }
                    THERMIA_FC03_FIELD(native_app_transition)(23u /* POLL_CREDIT */,0u,0u,0u,THERMIA_FC03_FIELD(native_app_masks),THERMIA_FC03_FIELD(native_app_times),THERMIA_FC03_FIELD(native_app_phase),THERMIA_FC03_FIELD(native_app_flags),THERMIA_FC03_FIELD(main01_m6_app_page_ms));
                    if (THERMIA_FC03_FIELD(w104_paged_active)) {
                      THERMIA_FC03_FIELD(w104_paged_batch_mask)=batch_bits;
                      THERMIA_FC03_FIELD(w104_paged_batch_started_ms)=millis();
                      char paged_status[96];
                      snprintf(paged_status,sizeof(paged_status),"RUNNING / %u/24 owned pages / batch %u / awaiting FC16",
                        unsigned(__builtin_popcountll(THERMIA_FC03_FIELD(native_app_masks)[1]&((uint64_t(1)<<24)-1u))),unsigned(THERMIA_FC03_FIELD(native_app_phase)[1]));
                      THERMIA_FC03_OBJECT(w104_paged_resync_status).publish_state(paged_status);
                      ESP_LOGI("main01_m6","[WU108] APP_PAGED_BATCH_SENT pages=%u poll=%u/48 pending=%u noParamWrites=1",
                        unsigned(batch_selected),unsigned(THERMIA_FC03_FIELD(native_app_phase)[1]),
                        unsigned(__builtin_popcountll(THERMIA_FC03_FIELD(native_app_masks)[2])));
                    }
                    do { if (private_diagnostics) { ESP_LOGE("main01_m6","\033[31m[FIX27] APP_READ_REQUEST W2=%04X W3=%04X W4=%04X poll=%u/48 userArm=1 W0W1=0 noSettingTX=1 DE=LOW\033[0m",
                      unsigned(w2),unsigned(w3),unsigned(w4),
                      unsigned(THERMIA_FC03_FIELD(native_app_phase)[1])); } } while (false);
                  },
                  [&](){
                    THERMIA_FC03_FIELD(native_app_transition)(18u /* TX_INACTIVE */,0u,0u,0u,THERMIA_FC03_FIELD(native_app_masks),THERMIA_FC03_FIELD(native_app_times),THERMIA_FC03_FIELD(native_app_phase),THERMIA_FC03_FIELD(native_app_flags),THERMIA_FC03_FIELD(main01_m6_app_page_ms));
                    write_stop("ABORTED / CM930 APP read owner refused TX",
                      "No app request credit; native owner refused read response");
                  })) return;
                return;
              }
              // Only a skipped/unsupported source flag remains.
              THERMIA_FC03_FIELD(native_app_transition)(3u /* STOP_TX */,0u,0u,0u,THERMIA_FC03_FIELD(native_app_masks),THERMIA_FC03_FIELD(native_app_times),THERMIA_FC03_FIELD(native_app_phase),THERMIA_FC03_FIELD(native_app_flags),THERMIA_FC03_FIELD(main01_m6_app_page_ms));
            }
            // W2R97/RC09FC: bounded read-only alarm request (manual or auto-armed),
            // after OEM APP priority, before idle generic selector. No independent
            // UART/DE owner; W4 bit7 from original Connect 930 flags.json.
            // A physically served controller 0708 slot and the full native owner
            // are mandatory; other current/calendar/write requests take priority.
            const bool w2r97_pending=THERMIA_FC03_FIELD(w2r97_alarm_read_state)==1u &&
              THERMIA_FC03_FIELD(w2r97_alarm_read_epoch)==THERMIA_FC03_FIELD(write_arm_ms) &&
              THERMIA_FC03_FIELD(w2r97_alarm_read_arm_ms)!=0u &&
              m6_now>=THERMIA_FC03_FIELD(w2r97_alarm_read_arm_ms) &&
              (m6_now-THERMIA_FC03_FIELD(w2r97_alarm_read_arm_ms))<=45000u;
            const bool w2r97_queue_idle=THERMIA_FC03_FIELD(native_write_queue_empty)(THERMIA_FC03_FIELD(w2r78_queue_descriptor));
            const bool w2r97_send_now=w2r97_pending &&
              !THERMIA_FC03_FIELD(w2r36_abort_latched) &&
              !m6_manual_pending && !m6_auto_pending && !m6_retry_pending &&
              !app_new && !app_continue &&
              THERMIA_FC03_FIELD(write_active) && THERMIA_FC03_FIELD(write_stage)==40u &&
              THERMIA_FC03_FIELD(main01_native_accepted_epoch)==THERMIA_FC03_FIELD(write_arm_ms) &&
              THERMIA_FC03_FIELD(main01_m6_session_epoch)==THERMIA_FC03_FIELD(write_arm_ms) &&
              THERMIA_FC03_FIELD(main01_m6_session_state)==5u &&
              THERMIA_FC03_FIELD(write_config_synced) &&
              THERMIA_FC03_FIELD(m6s_epoch)==THERMIA_FC03_FIELD(write_arm_ms) && THERMIA_FC03_FIELD(m6s_generation)!=0u &&
              THERMIA_FC03_FIELD(m6s_oldest_ms)!=0u && (m6_now-THERMIA_FC03_FIELD(m6s_oldest_ms))<300000u &&
              THERMIA_FC03_FIELD(main01_cm930_shadow_epoch)==THERMIA_FC03_FIELD(write_arm_ms) &&
              THERMIA_FC03_FIELD(main01_cm930_shadow_version)==242u &&
              (THERMIA_FC03_FIELD(main01_cm930_shadow_state)==1u || THERMIA_FC03_FIELD(main01_cm930_shadow_state)==2u) &&
              THERMIA_FC03_FIELD(thermia_last_valid_frame_ms)!=0u &&
              (m6_now-THERMIA_FC03_FIELD(thermia_last_valid_frame_ms))<2000u &&
              THERMIA_FC03_FIELD(write_runtime_fc16_ack_count)>0u &&
              THERMIA_FC03_FIELD(write_runtime_0708_reply_count)>0u &&
              !THERMIA_FC03_FIELD(main01_m6_refresh_active) && !THERMIA_FC03_FIELD(main01_m3_refresh_armed_ms) &&
              !THERMIA_FC03_FIELD(native_app_flags)[0] && !THERMIA_FC03_FIELD(native_app_times)[1] &&
              THERMIA_FC03_FIELD(native_calendar_read_state)==0u && 0u==0u &&
              !THERMIA_FC03_FIELD(w2r83_auto_f1_pending) &&
              THERMIA_FC03_FIELD(native_transaction_state)[0]==0u &&
              THERMIA_FC03_FIELD(native_transaction_state)[1]==0u &&
              THERMIA_FC03_FIELD(write_write_state)==0u && !THERMIA_FC03_FIELD(write_pending_valid) &&
              THERMIA_FC03_FIELD(write_dirty_mask)==0u && !THERMIA_FC03_FIELD(write_delayed_refresh_pending) &&
              !THERMIA_FC03_FIELD(oemw_alert_pending) && !THERMIA_FC03_FIELD(oemw_read_pending) &&
              !THERMIA_FC03_FIELD(w1_curve_armed) && !THERMIA_FC03_FIELD(w2_curve_desired_pending) &&
              0u==0u && THERMIA_FC03_FIELD(native_cfg_cooling_dirty_mask)==0u &&
              !false && !false &&
              !THERMIA_FC03_FIELD(w2r56_batch_active) && w2r97_queue_idle &&
              !THERMIA_FC03_FIELD(write_recovery_in_progress) && !THERMIA_FC03_FIELD(write_hot_rejoin_in_progress) &&
              !THERMIA_FC03_FIELD(write_hot_rejoin_wait_runtime) &&
              !(THERMIA_FC03_FIELD(write_resume_started) && !THERMIA_FC03_FIELD(write_resume_done)) &&
              THERMIA_FC03_FIELD(write_runtime_unknown_fc16_count)==0u &&
              THERMIA_FC03_FIELD(write_runtime_unknown_fc03_count)==0u &&
              THERMIA_FC03_FIELD(write_peer_fc17_count)==0u && THERMIA_FC03_FIELD(write_peer_fc16_ack_count)==0u &&
              THERMIA_FC03_FIELD(native_bus_counters_clean)(THERMIA_FC03_FIELD(thermia_parser_resync_count),THERMIA_FC03_FIELD(write_resync_baseline),THERMIA_FC03_FIELD(thermia_rx_buffer_drop_count),THERMIA_FC03_FIELD(write_drop_baseline),THERMIA_FC03_FIELD(s92_v5_crc_shadow_disagreements),THERMIA_FC03_FIELD(s92_v5_ambiguous_count));
            if (w2r97_send_now) {
              // 0708 FC03 6-word reply: W0=W1=W2=W3=0, W4=0x0080,
              // W5=6. NO setting/desired flags, no fabricated page.
              uint8_t f[17]={0x0F,0x03,0x0C,
                0,0,0,0, 0,0, 0,0, 0,0x80, 0,6, 0,0};
              [[maybe_unused]] const uint16_t crc=::thermia_clean::read_transaction::WireMatch::seal_read_reply(f,sizeof(f),crc16_modbus);
              // Single attempt is consumed even on owner denial.
              THERMIA_FC03_FIELD(w2r97_alarm_read_attempt_epoch)=THERMIA_FC03_FIELD(write_arm_ms);
              THERMIA_FC03_FIELD(w2r97_alarm_read_arm_ms)=0u;
              if (!::thermia_clean::read_transaction::dispatch_owned_response(
                [&](){return send_fc03(f,sizeof(f),FC03Cleanup::always);},
                [&](){
                  THERMIA_FC03_FIELD(w2r97_alarm_read_tx_ms)=millis();
                  THERMIA_FC03_FIELD(w2r97_alarm_read_state)=2u;
                  do { if (private_diagnostics) { ESP_LOGW("thermia_alarm","[W2R97] ALARM_READ_ONESHOT_TX W4=0080 page=085F count=5 W0W1=0000 noSettingTX=1 crc=%04X epoch=%u",
                    unsigned(crc), unsigned(THERMIA_FC03_FIELD(write_arm_ms))); } } while (false);
                },
                [&](){
                  THERMIA_FC03_FIELD(w2r97_alarm_read_state)=4u;
                  ESP_LOGE("thermia_alarm","[W2R97] COMPLETE_INCONCLUSIVE native S92 owner denied alarm read NO_RETRY DE_LOW");
                  write_stop("ABORTED / alarm FC03 owner refused read", "W2R97 one-shot request denied; no setting TX");
                })) return;
              return;
            }
            if (m6_scoped) {
              // Original 2.1.105 flags.json: W2bit0=0546,
              // W3bits 0/3/4=03E8/042E/0442. Local XTR
              // page starts/counts independently established.
              // W0/W1=ZERO: never advertise a desired/setting page.
              uint8_t request[17]={
                0x0F,0x03,0x0C,
                0x00,0x00, 0x00,0x00,
                0x00,0x01, 0x00,0x19,
                0x00,0x00, 0x00,0x06,
                0x00,0x00
              };
              [[maybe_unused]] const uint16_t crc=::thermia_clean::read_transaction::WireMatch::seal_read_reply(request,sizeof(request),crc16_modbus);
              // Consume arm even if the sole physical TX owner refuses.
              THERMIA_FC03_FIELD(main01_m3_refresh_armed_ms)=0;
              THERMIA_FC03_FIELD(main01_m3_refresh_session_epoch)=0;
              THERMIA_FC03_FIELD(main01_refresh_last_result)="CONSUMED / REAL CONTROLLER 0708 / CURRENT TX INTENT";
              if (!::thermia_clean::read_transaction::dispatch_owned_response(
                [&](){return send_fc03(request,sizeof(request),FC03Cleanup::always);},
                [&](){
                  const uint32_t served_at=millis();
                  // MAIN04-B: single automatically retried CURRENT request.
                  // The SAME frame has just passed S92 owner-send and
                  // the ORIGINAL m6_scoped gates, including 45s cooldown.
                  // A manual request wins over an outstanding retry.
                  const uint8_t m04b_kind=m6_manual_pending?0u:
                    (m6_retry_pending?3u:(m6_auto_pending?
                     THERMIA_FC03_FIELD(c5dk_auto_current_pending_kind):0u));
                  THERMIA_FC03_FIELD(main04b_auto_inflight_kind)=m04b_kind;
                  if (m6_retry_pending || m6_manual_pending) {
                    THERMIA_FC03_FIELD(main04b_retry_pending_kind)=0u;
                    THERMIA_FC03_FIELD(main04b_retry_pending_epoch)=0u;
                    THERMIA_FC03_FIELD(main04b_retry_pending_generation)=0u;
                  }
                  if (m6_retry_pending) {
                    THERMIA_FC03_FIELD(main04b_retry_consumed)=true;
                    THERMIA_FC03_FIELD(main01_refresh_last_result)="RETRY SENT / ONE SAME-FRAME AUTO CURRENT READ";
                    ESP_LOGW("main01_m6","[MAIN04-B] CURRENT_RETRY_REAL_TX sent=1 retryMax=1 epoch=%u gen=%u FC03=UNCHANGED noHAWrites=1",
                      unsigned(THERMIA_FC03_FIELD(write_arm_ms)),unsigned(THERMIA_FC03_FIELD(m6s_generation)));
                  }
                  // One REAL S92 physical FC03 send consumes an auto
                  // intent; a timer arm or absent 0708 never does.
                  if (m6_auto_pending) {
                    if (THERMIA_FC03_FIELD(c5dk_auto_current_pending_kind)==1)
                      THERMIA_FC03_FIELD(c5cu_auto_current_epoch)=THERMIA_FC03_FIELD(write_arm_ms);
                    else if (THERMIA_FC03_FIELD(c5dk_auto_current_pending_kind)==2) {
                      THERMIA_FC03_FIELD(c5dh_periodic_arm_epoch)=THERMIA_FC03_FIELD(write_arm_ms);
                      THERMIA_FC03_FIELD(c5dh_periodic_arm_generation)=THERMIA_FC03_FIELD(c5dk_auto_current_pending_generation);
                    }
                    ESP_LOGI("main01_m6", "[C5DK] AUTO_CURRENT_SENT kind=%u epoch=%u gen=%u REAL_0708=1 guardedTX=1",
                      unsigned(THERMIA_FC03_FIELD(c5dk_auto_current_pending_kind)),
                      unsigned(THERMIA_FC03_FIELD(write_arm_ms)),unsigned(THERMIA_FC03_FIELD(m6s_generation)));
                    THERMIA_FC03_FIELD(c5dk_auto_current_pending_kind)=0;
                    THERMIA_FC03_FIELD(c5dk_auto_current_pending_epoch)=0;
                    THERMIA_FC03_FIELD(c5dk_auto_current_pending_generation)=0;
                  }
                  THERMIA_FC03_FIELD(main01_m6_refresh_attempts)++;
                  THERMIA_FC03_FIELD(main01_m6_refresh_last_tx_ms)=served_at;
                  THERMIA_FC03_FIELD(write_refresh_request_ms)=served_at;
                  THERMIA_FC03_FIELD(native_current_refresh_begin)(THERMIA_FC03_FIELD(write_arm_ms), THERMIA_FC03_FIELD(m6s_generation), THERMIA_FC03_FIELD(main01_m6_refresh_active), THERMIA_FC03_FIELD(main01_m6_refresh_epoch), THERMIA_FC03_FIELD(main01_m6_refresh_ack_mask), THERMIA_FC03_FIELD(main01_m6_refresh_base_generation));
                  // FIX27: original CM930 request/receive pattern:
                  // W2bit0 and W3bits0/3/4 are pending until real FC16
                  // ACK after this manual request; do NOT promote cache.
                  if (THERMIA_FC03_FIELD(native_app_times)[0]==THERMIA_FC03_FIELD(write_arm_ms) &&
                      THERMIA_FC03_FIELD(main01_m6_app_page_ms).size()==39) {
                    constexpr uint64_t four=(uint64_t(1)<<0)|
                      (uint64_t(1)<<3)|(uint64_t(1)<<4)|(uint64_t(1)<<10);
                    THERMIA_FC03_FIELD(native_app_transition)(24u /* EXTEND_SCOPE */,four,0u,0u,THERMIA_FC03_FIELD(native_app_masks),THERMIA_FC03_FIELD(native_app_times),THERMIA_FC03_FIELD(native_app_phase),THERMIA_FC03_FIELD(native_app_flags),THERMIA_FC03_FIELD(main01_m6_app_page_ms));
                    THERMIA_FC03_FIELD(native_app_transition)(16u /* RECONCILE_PENDING */,0u,0u,0u,THERMIA_FC03_FIELD(native_app_masks),THERMIA_FC03_FIELD(native_app_times),THERMIA_FC03_FIELD(native_app_phase),THERMIA_FC03_FIELD(native_app_flags),THERMIA_FC03_FIELD(main01_m6_app_page_ms));
                    for (unsigned i : {0U,3U,4U,10U})
                      THERMIA_FC03_FIELD(native_app_transition)(35u /* CLEAR_PAGE_STAMP */,i,0u,0u,THERMIA_FC03_FIELD(native_app_masks),THERMIA_FC03_FIELD(native_app_times),THERMIA_FC03_FIELD(native_app_phase),THERMIA_FC03_FIELD(native_app_flags),THERMIA_FC03_FIELD(main01_m6_app_page_ms));
                  }
                  THERMIA_FC03_FIELD(write_refresh_request_count)++;

                  THERMIA_FC03_FIELD(write_write_state)=8;
                  // Invalidate old receipts only AFTER successful send.
                  THERMIA_FC03_FIELD(native_current_page_rx_ms).fill(0u); THERMIA_FC03_FIELD(native_current_page_epoch).fill(0u);
                  // MAIN03-C1C3: stage is new, but last fully ACKed
                  // snapshot stays available while <300s and owned.
                  // Only a complete NEW H/D/C/M commit replaces it.
                  THERMIA_FC03_FIELD(m6s_stage_mask)=0; THERMIA_FC03_FIELD(m6s_stage_epoch)=0;
                  THERMIA_FC03_FIELD(main01_native_sync_needed)=true;
                  THERMIA_FC03_FIELD(main01_refresh_last_result)="SENT / WAIT FOUR CURRENT FC16 ACKS";
                  do { if (private_diagnostics) { ESP_LOGE("main01_m6","\033[31m[M6] FOUR_PAGE_CURRENT_REQUEST_TX W2=0001 W3=0019 W0W1=0 crc=%04X sessionAutoOrManual=1 epoch=%u DE=LOW noSettingTX=1\033[0m",
                    unsigned(crc),unsigned(THERMIA_FC03_FIELD(write_arm_ms))); } } while (false);
                },
                [&](){
                  THERMIA_FC03_FIELD(main01_refresh_last_result)="FAILED / TX OWNER REFUSED";
                  write_stop("ABORTED / four-page CURRENT owner refused TX",
                    "No request credit, no cache promotion");
                })) return;
            } else if (THERMIA_FC03_FIELD(main01_m6_refresh_active) && THERMIA_FC03_FIELD(write_write_state)==8) {
              // Following native 0708 polls belong to the SAME
              // explicitly armed, bounded transaction: serve idle,
              // do not let legacy selector branches reassert W bits.
              const bool ok=THERMIA_FC03_FIELD(main01_m6_refresh_epoch)==THERMIA_FC03_FIELD(write_arm_ms) &&
                THERMIA_FC03_FIELD(write_refresh_request_ms)!=0 &&
                m6_now>=THERMIA_FC03_FIELD(write_refresh_request_ms) &&
                (m6_now-THERMIA_FC03_FIELD(write_refresh_request_ms))<10000UL &&
                THERMIA_FC03_FIELD(write_active) && THERMIA_FC03_FIELD(write_stage)==40 &&
                THERMIA_FC03_FIELD(thermia_rx_buffer_drop_count)==THERMIA_FC03_FIELD(write_drop_baseline) &&
                THERMIA_FC03_FIELD(thermia_parser_resync_count)==THERMIA_FC03_FIELD(write_resync_baseline);
              if (!ok) {
                // FIX42 R2: the read-only 10-second deadline is a
                // refresh FAILURE, not a native session FAILURE.
                // On a still-qualified SAME-owner 0708, serve only
                // the already-existing idle response. Any owner,
                // integrity or semantic guard failure still ABORTS.
                const bool expired=THERMIA_FC03_FIELD(write_refresh_request_ms)!=0 &&
                  m6_now>=THERMIA_FC03_FIELD(write_refresh_request_ms) &&
                  (m6_now-THERMIA_FC03_FIELD(write_refresh_request_ms))>=10000UL;
                const bool safe_idle=expired &&
                  THERMIA_FC03_FIELD(main01_m6_refresh_epoch)==THERMIA_FC03_FIELD(write_arm_ms) &&
                  THERMIA_FC03_FIELD(main01_m6_session_epoch)==THERMIA_FC03_FIELD(write_arm_ms) &&
                  THERMIA_FC03_FIELD(main01_native_accepted_epoch)==THERMIA_FC03_FIELD(write_arm_ms) &&
                  THERMIA_FC03_FIELD(main01_cm930_shadow_epoch)==THERMIA_FC03_FIELD(write_arm_ms) &&
                  THERMIA_FC03_FIELD(main01_cm930_shadow_version)==242 &&
                  (THERMIA_FC03_FIELD(main01_cm930_shadow_state)==1 || THERMIA_FC03_FIELD(main01_cm930_shadow_state)==2) &&
                  THERMIA_FC03_FIELD(write_write_state)==8 && !THERMIA_FC03_FIELD(write_pending_valid) &&
                  THERMIA_FC03_FIELD(write_dirty_mask)==0 && !THERMIA_FC03_FIELD(write_recovery_in_progress) &&
                  THERMIA_FC03_FIELD(thermia_rx_buffer_drop_count)==THERMIA_FC03_FIELD(write_drop_baseline) &&
                  THERMIA_FC03_FIELD(thermia_parser_resync_count)==THERMIA_FC03_FIELD(write_resync_baseline);
                if (!safe_idle) {
                  THERMIA_FC03_FIELD(main01_m6_refresh_active)=false;
                  THERMIA_FC03_FIELD(main01_refresh_last_result)="REVOKED / SESSION OR INTEGRITY";
                  write_stop("ABORTED / four-page CURRENT session revoked",
                    "Owner/integrity mismatch; no 0708 response");
                  return;
                }
                // MAIN04-B: only after the safe-idle owner gate,
                // record a bounded intent for a LATER genuine 0708.
                // MAIN04-B: a failed automatic CURRENT read gets at
                // most ONE scoped retry with no new frame/selector. No manual
                // retry, no retry for a broken session or after a physical retry.
                const bool m04b_owned=m04_inline_main04a_owner_epoch(
                  THERMIA_FC03_FIELD(write_active),THERMIA_FC03_FIELD(write_stage),THERMIA_FC03_FIELD(write_arm_ms),
                  THERMIA_FC03_FIELD(main01_m6_session_epoch),THERMIA_FC03_FIELD(main01_native_accepted_epoch),
                  THERMIA_FC03_FIELD(main01_m6_session_state)) &&
                  m04_inline_main04a_clean_bus(
                    THERMIA_FC03_FIELD(thermia_rx_buffer_drop_count),THERMIA_FC03_FIELD(write_drop_baseline),
                    THERMIA_FC03_FIELD(thermia_parser_resync_count),THERMIA_FC03_FIELD(write_resync_baseline),
                    THERMIA_FC03_FIELD(write_peer_fc17_count),THERMIA_FC03_FIELD(write_peer_fc16_ack_count),
                    THERMIA_FC03_FIELD(write_runtime_unknown_fc16_count),THERMIA_FC03_FIELD(write_runtime_unknown_fc03_count)) &&
                  m04_inline_main04a_profile_242(
                    THERMIA_FC03_FIELD(main01_cm930_shadow_epoch),THERMIA_FC03_FIELD(write_arm_ms),
                    THERMIA_FC03_FIELD(main01_cm930_shadow_version),THERMIA_FC03_FIELD(main01_cm930_shadow_state));
                ::thermia_clean::read_transaction::MaintenanceCoordinator::reference_current_timeout(refs,
                  m04_inline_main04b_eligible_after_incomplete(
                    THERMIA_FC03_FIELD(main04b_auto_inflight_kind),THERMIA_FC03_FIELD(main04b_retry_consumed),
                    m04b_owned,THERMIA_FC03_FIELD(main01_m6_refresh_attempts),
                    THERMIA_FC03_OBJECT(c5dh_periodic_current_enabled).state),
                  [&](){
                    ESP_LOGW("main01_m6","[MAIN04-B] AUTO_CURRENT_TIMEOUT_RETRY_ARMED mask=%02X/0F next0708=REQUIRED cooldown=45s maxOne=1 noDirectTX=1",
                      unsigned(THERMIA_FC03_FIELD(main01_m6_refresh_ack_mask)));
                  },[&](){
                    THERMIA_FC03_FIELD(write_write_state)=0;
                    THERMIA_FC03_FIELD(write_refresh_request_ms)=0;
                  });
                THERMIA_FC03_OBJECT(thermia_write_status).publish_state(
                  "RUNTIME / CURRENT read expired / native service preserved / no auto-retry");
                ESP_LOGE("main01_m6","\033[38;5;130m[FIX42] CURRENT_TIMEOUT_RUNTIME_PRESERVED ackMask=%02X/0F owner=1 DE=LOW\033[0m",
                  unsigned(THERMIA_FC03_FIELD(main01_m6_refresh_ack_mask)));
              }
              static const uint8_t idle[17]={0x0F,0x03,0x0C,0,0,0,0,0,0,0,0,0,0,0,6,0x9D,0x76};
              if (!send_fc03(idle,sizeof(idle),FC03Cleanup::success_only)) {
                THERMIA_FC03_FIELD(main01_m6_refresh_active)=false;
                write_stop("ABORTED / four-page idle response owner denied",
                  "FC03 followup refused; DE LOW");
                return;
              }
            } else if((THERMIA_FC03_FIELD(oemw_descriptor)==22u || THERMIA_FC03_FIELD(oemw_descriptor)==23u) && THERMIA_FC03_FIELD(native_transaction_state)[1]==1u) {
              // OEMW calendar role consumes precisely one genuine 0708,
              // never creates a separate UART driver/reader.
              const uint32_t n=millis();
              const bool editor42=THERMIA_FC03_FIELD(oemw_descriptor)==23u;
              // W2R88F2: W2R88F1 supported F2/F3/F4 in the
              // desired-page owner, but this earlier 0708 selector
              // still required the selected F1 editor program.
              // Qualify the same frozen CAL32 batch before the
              // selector; do not broaden legacy F1 permissions.
              const bool cal32_selector_guard=[&]()->bool {
                const unsigned sel=THERMIA_FC03_FIELD(cal32_selected);
                const uint32_t epoch=THERMIA_FC03_FIELD(write_arm_ms);
                if(!editor42 || sel<=8u || sel>32u || epoch==0u ||
                   !THERMIA_FC03_FIELD(cal32_batch_active) || THERMIA_FC03_FIELD(w2r56_batch_active) ||
                   THERMIA_FC03_FIELD(cal32_batch_count)==0u || THERMIA_FC03_FIELD(cal32_batch_count)>5u ||
                   THERMIA_FC03_FIELD(cal32_batch_index)>=THERMIA_FC03_FIELD(cal32_batch_count) ||
                   !THERMIA_FC03_FIELD(cal32_batch_wait) || THERMIA_FC03_FIELD(cal32_batch_sends)>=5u ||
                   THERMIA_FC03_FIELD(cal32_batch_epoch)!=epoch ||
                   THERMIA_FC03_FIELD(cal32_source_epoch)!=epoch ||
                   !THERMIA_FC03_FIELD(cal32_loaded) || !THERMIA_FC03_FIELD(cal32_programmed) ||
                   THERMIA_FC03_FIELD(cal32_mode)!=1u || THERMIA_FC03_FIELD(cal32_source_ms)==0u ||
                   uint32_t(n-THERMIA_FC03_FIELD(cal32_source_ms))>=300000u ||
                   uint32_t(n-THERMIA_FC03_FIELD(cal32_batch_started_ms))>300000u ||
                   THERMIA_FC03_FIELD(cal32_batch_step_ms)==0u ||
                   uint32_t(n-THERMIA_FC03_FIELD(cal32_batch_step_ms))>60000u ||
                   THERMIA_FC03_FIELD(oemw_descriptor)!=23u || THERMIA_FC03_FIELD(native_semantic_descriptor)!=23u ||
                   THERMIA_FC03_FIELD(oemw_count)!=33u || THERMIA_FC03_FIELD(oemw_word)>=33u ||
                   THERMIA_FC03_FIELD(oemw_epoch)!=epoch ||
                   THERMIA_FC03_FIELD(oemw_alert_register)!=1800u ||
                   THERMIA_FC03_FIELD(oemw_read_register)!=1802u ||
                   THERMIA_FC03_FIELD(w2r42_editor_commit_ms)==0u ||
                   uint32_t(n-THERMIA_FC03_FIELD(w2r42_editor_commit_ms))>60000u)
                  return false;
                const unsigned domain=(sel-1u)/8u;
                const unsigned prog=(sel-1u)%8u+1u;
                const unsigned base=(domain==1u?0x05BCu:
                  (domain==2u?0x061Eu:0x0680u))+12u*(prog-1u);
                static const unsigned offset[5]={1u,2u,6u,7u,11u};
                const unsigned f=THERMIA_FC03_FIELD(cal32_batch_order)[THERMIA_FC03_FIELD(cal32_batch_index)];
                if(f>=5u)return false;
                const unsigned reg=base+offset[f];
                const unsigned page=THERMIA_FC03_FIELD(oemw_page);
                if(page<0x05BDu || page>0x06C5u ||
                   ((page-0x055Au)%33u)!=0u ||
                   reg!=page+THERMIA_FC03_FIELD(oemw_word) ||
                   THERMIA_FC03_FIELD(w2r42_editor_page)!=page ||
                   THERMIA_FC03_FIELD(w2r42_editor_reg)!=reg ||
                   THERMIA_FC03_FIELD(w2r42_editor_program)!=prog ||
                   THERMIA_FC03_FIELD(oemw_original)!=THERMIA_FC03_FIELD(w2r42_editor_original) ||
                   THERMIA_FC03_FIELD(oemw_desired)!=THERMIA_FC03_FIELD(w2r42_editor_desired) ||
                   THERMIA_FC03_FIELD(oemw_original)==THERMIA_FC03_FIELD(oemw_desired) ||
                   THERMIA_FC03_FIELD(oemw_desired)!=THERMIA_FC03_FIELD(cal32_batch_target)[f] ||
                   THERMIA_FC03_FIELD(oemw_page_snapshot)[THERMIA_FC03_FIELD(oemw_word)]!=THERMIA_FC03_FIELD(oemw_original) ||
                   THERMIA_FC03_FIELD(oemw_alert_mask)!=uint16_t(2u<<((page-0x055Au)/33u)) ||
                   THERMIA_FC03_FIELD(oemw_read_mask)!=THERMIA_FC03_FIELD(oemw_alert_mask))return false;
                for(unsigned k=0u;k<5u;k++)
                  if(THERMIA_FC03_FIELD(cal32_stage)[k]!=THERMIA_FC03_FIELD(cal32_batch_target)[k])return false;
                return true;
              }();
              const bool svc25_delete_selector_guard=[&]()->bool {
                const uint32_t now=n,epoch=THERMIA_FC03_FIELD(write_arm_ms);
                const unsigned p=THERMIA_FC03_FIELD(svc22_delete_slot);
                if(!THERMIA_FC03_FIELD(svc22_delete_pending) || THERMIA_FC03_FIELD(svc25_delete_phase)!=1u || p<1u || p>32u ||
                   p!=THERMIA_FC03_FIELD(cal32_selected) || THERMIA_FC03_FIELD(svc22_delete_epoch)!=epoch || !THERMIA_FC03_FIELD(cal26_step_ms) ||
                   uint32_t(now-THERMIA_FC03_FIELD(cal26_step_ms))>=60000u || THERMIA_FC03_FIELD(cal26_sends)>=2u ||
                   THERMIA_FC03_FIELD(oemw_descriptor)!=23u || THERMIA_FC03_FIELD(native_semantic_descriptor)!=23u || THERMIA_FC03_FIELD(oemw_count)!=33u ||
                   THERMIA_FC03_FIELD(oemw_word)>=33u || THERMIA_FC03_FIELD(oemw_epoch)!=epoch || THERMIA_FC03_FIELD(oemw_physical_attempts)!=0u ||
                   !THERMIA_FC03_FIELD(oemw_alert_pending) || !THERMIA_FC03_FIELD(oemw_read_pending) ||
                   THERMIA_FC03_FIELD(w2r56_batch_active) || THERMIA_FC03_FIELD(cal32_batch_active) || THERMIA_FC03_FIELD(w2r68_fast_active) ||
                   THERMIA_FC03_FIELD(native_calendar_read_state)!=0u || THERMIA_FC03_FIELD(main01_m6_refresh_active) || THERMIA_FC03_FIELD(native_app_flags)[0] ||
                   THERMIA_FC03_FIELD(native_app_times)[1] || THERMIA_FC03_FIELD(write_recovery_in_progress) || THERMIA_FC03_FIELD(write_hot_rejoin_in_progress))return false;
                const bool owner=epoch && !THERMIA_FC03_FIELD(w2r36_abort_latched) && !THERMIA_FC03_FIELD(w2r79f_write_user_manual_lockout) &&
                THERMIA_FC03_FIELD(write_active) && THERMIA_FC03_FIELD(write_stage)==40u && THERMIA_FC03_FIELD(write_config_synced) &&
                THERMIA_FC03_FIELD(main01_m6_session_state)==5u && THERMIA_FC03_FIELD(main01_m6_session_epoch)==epoch &&
                THERMIA_FC03_FIELD(main01_native_accepted_epoch)==epoch && THERMIA_FC03_FIELD(m6s_epoch)==epoch && THERMIA_FC03_FIELD(m6s_generation)!=0u &&
                THERMIA_FC03_FIELD(main01_cm930_shadow_epoch)==epoch && THERMIA_FC03_FIELD(main01_cm930_shadow_version)==242u &&
                (THERMIA_FC03_FIELD(main01_cm930_shadow_state)==1u || THERMIA_FC03_FIELD(main01_cm930_shadow_state)==2u) &&
                THERMIA_FC03_FIELD(w2r25_heating_session_active) && THERMIA_FC03_FIELD(w2r25_heating_session_epoch)==epoch &&
                THERMIA_FC03_OBJECT(thermia_bus_healthy).state && THERMIA_FC03_OBJECT(w2r59_write_user_enabled).state;
                const bool clean=THERMIA_FC03_FIELD(thermia_last_valid_frame_ms) && uint32_t(now-THERMIA_FC03_FIELD(thermia_last_valid_frame_ms))<=1500u &&
                THERMIA_FC03_FIELD(native_bus_counters_clean)(THERMIA_FC03_FIELD(thermia_parser_resync_count),THERMIA_FC03_FIELD(write_resync_baseline),THERMIA_FC03_FIELD(thermia_rx_buffer_drop_count),THERMIA_FC03_FIELD(write_drop_baseline),THERMIA_FC03_FIELD(s92_v5_crc_shadow_disagreements),THERMIA_FC03_FIELD(s92_v5_ambiguous_count)) &&
                THERMIA_FC03_FIELD(write_peer_fc17_count)==0u && THERMIA_FC03_FIELD(write_peer_fc16_ack_count)==0u &&
                THERMIA_FC03_FIELD(write_runtime_unknown_fc16_count)==0u && THERMIA_FC03_FIELD(write_runtime_unknown_fc03_count)==0u;
                if(!owner || !clean)return false;
                const unsigned d=(p-1u)/8u,slot=(p-1u)%8u,db=98u*d+12u*slot,meta=98u*d+96u;
                const auto raw=::thermia_clean::reference_calendar_view(
                  THERMIA_FC03_FIELD(native_cal_f1_words),THERMIA_FC03_FIELD(c5do_evu1_words),THERMIA_FC03_FIELD(c5do_evu2_words),THERMIA_FC03_FIELD(c5do_evu3_words),
                  THERMIA_FC03_FIELD(c5do_silent1_words),THERMIA_FC03_FIELD(c5do_silent2_words),THERMIA_FC03_FIELD(c5do_silent3_words),
                  THERMIA_FC03_FIELD(c5do_reduct1_words),THERMIA_FC03_FIELD(c5do_reduct2_words),THERMIA_FC03_FIELD(c5do_reduct3_words));
                if(!::thermia_clean::reference_calendar_unchanged(raw,THERMIA_FC03_FIELD(svc25_delete_baseline),d,slot))return false;
                const unsigned page=THERMIA_FC03_FIELD(oemw_page);
                if(page<0x055Au || page>0x06C5u || (page-0x055Au)%33u)return false;
                const unsigned pg=(page-0x055Au)/33u,ix=pg*33u+THERMIA_FC03_FIELD(oemw_word);
                if((THERMIA_FC03_FIELD(cal26_page_done)&(1u<<pg)) || ix<db || ix>=db+12u ||
                   THERMIA_FC03_FIELD(oemw_alert_register)!=1800u || THERMIA_FC03_FIELD(oemw_read_register)!=1802u ||
                   THERMIA_FC03_FIELD(oemw_alert_mask)!=uint16_t(2u<<pg) || THERMIA_FC03_FIELD(oemw_read_mask)!=THERMIA_FC03_FIELD(oemw_alert_mask) ||
                   THERMIA_FC03_FIELD(oemw_original)!=raw(ix) || THERMIA_FC03_FIELD(oemw_desired)!=THERMIA_FC03_FIELD(cal26_target)[ix-db] ||
                   THERMIA_FC03_FIELD(oemw_original)==THERMIA_FC03_FIELD(oemw_desired) || THERMIA_FC03_FIELD(w2r42_editor_page)!=page ||
                   THERMIA_FC03_FIELD(w2r42_editor_reg)!=page+THERMIA_FC03_FIELD(oemw_word) || THERMIA_FC03_FIELD(w2r42_editor_commit_ms)!=THERMIA_FC03_FIELD(cal26_step_ms))return false;
                for(unsigned k=0;k<33u;k++)if(THERMIA_FC03_FIELD(oemw_page_snapshot)[k]!=raw(pg*33u+k))return false;
                return true;
              }();
              const bool valid=(!THERMIA_FC03_FIELD(svc22_delete_pending) || svc25_delete_selector_guard) && THERMIA_FC03_FIELD(oemw_epoch)==THERMIA_FC03_FIELD(write_arm_ms) &&
                THERMIA_FC03_FIELD(main01_m6_session_state)==5u &&
                THERMIA_FC03_FIELD(main01_native_accepted_epoch)==THERMIA_FC03_FIELD(write_arm_ms) &&
                THERMIA_FC03_FIELD(write_active) && THERMIA_FC03_FIELD(write_stage)==40u &&
                THERMIA_FC03_FIELD(thermia_parser_resync_count)==THERMIA_FC03_FIELD(write_resync_baseline) &&
                THERMIA_FC03_FIELD(thermia_rx_buffer_drop_count)==THERMIA_FC03_FIELD(write_drop_baseline) &&
                THERMIA_FC03_FIELD(oemw_physical_attempts)==0u &&
                THERMIA_FC03_FIELD(native_calendar_read_state)==0u &&
                (editor42 ?
                  (svc25_delete_selector_guard || cal32_selector_guard ||
                  (THERMIA_FC03_FIELD(w2r42_editor_commit_ms)!=0u &&
                   uint32_t(n-THERMIA_FC03_FIELD(w2r42_editor_commit_ms))<=60000UL &&
                   THERMIA_FC03_FIELD(oemw_page)==THERMIA_FC03_FIELD(w2r42_editor_page) &&
                   THERMIA_FC03_FIELD(oemw_word)<33u &&
                   THERMIA_FC03_FIELD(w2r42_editor_reg)==THERMIA_FC03_FIELD(oemw_page)+THERMIA_FC03_FIELD(oemw_word) &&
                   THERMIA_FC03_FIELD(native_calendar_read_selected_program)==THERMIA_FC03_FIELD(w2r42_editor_program) &&
                   THERMIA_FC03_FIELD(oemw_page_snapshot)[size_t(THERMIA_FC03_FIELD(oemw_word))]==THERMIA_FC03_FIELD(oemw_original))) :
                  (THERMIA_FC03_FIELD(w2r39_calendar_trial_used) &&
                   THERMIA_FC03_FIELD(w2r39_calendar_trial_arm_ms)!=0u &&
                   uint32_t(n-THERMIA_FC03_FIELD(w2r39_calendar_trial_arm_ms))<=60000UL &&
                   THERMIA_FC03_FIELD(oemw_page)==0x057Bu && THERMIA_FC03_FIELD(oemw_word)==9u &&
                   THERMIA_FC03_FIELD(native_calendar_read_selected_program)==4u &&
                   THERMIA_FC03_FIELD(w2r38_calendar_plan_count)==1u &&
                   THERMIA_FC03_FIELD(w2r38_calendar_plan_epoch)==THERMIA_FC03_FIELD(write_arm_ms) &&
                   THERMIA_FC03_FIELD(w2r38_calendar_field_plan)[0u]==0x0584u &&
                   THERMIA_FC03_FIELD(w2r38_calendar_field_plan)[2u]==THERMIA_FC03_FIELD(oemw_desired) &&
                   THERMIA_FC03_FIELD(oemw_page_snapshot)[9u]==THERMIA_FC03_FIELD(oemw_original)));
              if(!valid) {
                native_transition(11u /* OEM_CANCEL */);
                THERMIA_FC03_OBJECT(exp452_status).publish_state("TRIAL ABORT / expired or lost owner / no value TX");
                ESP_LOGE("thermia_w2r39","CAL_TRIAL_SELECTOR_ABORT NO_TX DE_LOW");
                return;
              }
              // Bits are per 33-word F1 page, original OEM CM930
              // pages 055A/057B/059C => flags 2/4/8.
              uint16_t calbit=4u;
              if(editor42) {
                const uint16_t pag=THERMIA_FC03_FIELD(oemw_page);
                const bool page_ok=svc25_delete_selector_guard ? (pag>=0x055Au && pag<=0x06C5u && (pag-0x055Au)%33u==0u) : cal32_selector_guard ?
                  (pag>=0x05BDu && pag<=0x06C5u &&
                   ((pag-0x055Au)%33u)==0u) :
                  (pag>=0x055Au && pag<=0x059Cu &&
                   ((pag-0x055Au)%33u)==0u);
                if(!page_ok || THERMIA_FC03_FIELD(oemw_word)>=33u) {
                  native_transition(15u /* OEM_RELEASE_FLAGS */);
                  THERMIA_FC03_OBJECT(exp452_status).publish_state("EDITOR ABORT / calendar page flag geometry / NO TX");
                  return;
                }
                calbit=uint16_t(2u<<((pag-0x055Au)/33u));
              }
              if(cal32_selector_guard)
                ESP_LOGW("thermia_cal32","[W2R88F2] CAL32_SELECTOR_QUALIFIED slot=%u page=%04X bit=%04X reg=%04X new=%u singleOwner=1",
                  unsigned(THERMIA_FC03_FIELD(cal32_selected)),unsigned(THERMIA_FC03_FIELD(oemw_page)),unsigned(calbit),
                  unsigned(THERMIA_FC03_FIELD(oemw_page)+THERMIA_FC03_FIELD(oemw_word)),unsigned(THERMIA_FC03_FIELD(oemw_desired)));
              uint16_t wcal[6]={calbit,0u,calbit,0u,0u,6u};
              uint8_t fcal[17]={};
              [[maybe_unused]] const uint16_t crc=::thermia_clean::read_transaction::WireMatch::encode_read_reply(fcal,6u,wcal,crc16_modbus);
              if(!send_fc03(fcal,sizeof(fcal),FC03Cleanup::success_only)) {
                write_stop("ABORTED / calendar OEMW selector denied","S92 sole owner refused calendar selector");
                return;
              }
              native_transition(24u /* OEM_ALERT_DELIVERED */);
              THERMIA_FC03_OBJECT(exp452_status).publish_state(
                "TRIAL SELECTOR SENT / wait exact controller 057B/33 / no desired page yet");
              ESP_LOGW("thermia_w2r39","CAL_OEMW_ALERT_SENT reg=0584 real0708=1 DE_LOW wait057B33=1");
            } else if (THERMIA_FC03_FIELD(native_calendar_read_state)==1) {
              // W2R38 calendar CALENDAR_READER is read-only: no legacy 33-word
              // desired-page selector or value TX can be activated.
              const uint32_t r452=THERMIA_FC03_FIELD(thermia_parser_resync_count)-THERMIA_FC03_FIELD(native_calendar_read_resync_base);
              const uint32_t d452=THERMIA_FC03_FIELD(thermia_rx_buffer_drop_count)-THERMIA_FC03_FIELD(native_calendar_read_drop_base);
              const bool normal_idle=
                THERMIA_FC03_FIELD(write_active) && THERMIA_FC03_FIELD(write_stage)==40 && THERMIA_FC03_FIELD(write_config_synced) &&
                THERMIA_FC03_FIELD(native_transaction_state)[0]==0 && 0u==0 &&
                THERMIA_FC03_FIELD(write_write_state)==0 && THERMIA_FC03_FIELD(write_dirty_mask)==0 && !THERMIA_FC03_FIELD(write_pending_valid) &&
                (THERMIA_FC03_FIELD(native_legacy_lifecycle_state)[0]==0 || THERMIA_FC03_FIELD(native_legacy_lifecycle_state)[0]==5 || THERMIA_FC03_FIELD(native_legacy_lifecycle_state)[0]==7) && 0u==0 &&
                (THERMIA_FC03_FIELD(native_legacy_lifecycle_state)[1]==0 || THERMIA_FC03_FIELD(native_legacy_lifecycle_state)[1]==5 || THERMIA_FC03_FIELD(native_legacy_lifecycle_state)[1]==7) && THERMIA_FC03_FIELD(native_cfg_cooling_dirty_mask)==0 &&
                (THERMIA_FC03_FIELD(native_legacy_lifecycle_state)[2]==0 || THERMIA_FC03_FIELD(native_legacy_lifecycle_state)[2]==5 || THERMIA_FC03_FIELD(native_legacy_lifecycle_state)[2]==7) && !false &&
                !false &&
                !(THERMIA_FC03_FIELD(write_resume_started) && !THERMIA_FC03_FIELD(write_resume_done)) &&
                !THERMIA_FC03_FIELD(write_recovery_in_progress) &&
                !THERMIA_FC03_FIELD(write_hot_rejoin_in_progress) &&
                !THERMIA_FC03_FIELD(write_hot_rejoin_wait_runtime) &&
                THERMIA_FC03_FIELD(write_runtime_unknown_fc16_count)==0 &&
                THERMIA_FC03_FIELD(write_runtime_unknown_fc03_count)==0 &&
                THERMIA_FC03_FIELD(write_peer_fc17_count)==0 &&
                THERMIA_FC03_FIELD(write_peer_fc16_ack_count)==0 &&
                r452==0 && d452==0;

              if (!normal_idle) {
                const uint8_t old=THERMIA_FC03_FIELD(native_calendar_read_state);
                THERMIA_FC03_FIELD(native_calendar_read_state)=13;
                THERMIA_FC03_FIELD(native_calendar_read_phase_ms)=0;
                THERMIA_FC03_OBJECT(exp452_status).publish_state(
                  "ABORT / calendar selector guard failed / NO semantic TX");
                ESP_LOGE("thermia_calendar_reader",
                  "\033[31m[CALENDAR_READER] ===== SELECTOR_ABORT oldState=%u action=%u e430=%u e410=%u writeState=%u dirty=%04X resyncDelta=%u dropDelta=%u NO_VALUE_TX=1 =====\033[0m",
                  unsigned(old),unsigned(THERMIA_FC03_FIELD(native_calendar_read_action)),unsigned(THERMIA_FC03_FIELD(native_transaction_state)[0]),
                  unsigned(0u),unsigned(THERMIA_FC03_FIELD(write_write_state)),
                  unsigned(THERMIA_FC03_FIELD(write_dirty_mask)),unsigned(r452),unsigned(d452));
                static const uint8_t idle452[17]={
                  0x0F,0x03,0x0C,0,0,0,0,0,0,0,0,0,0,0,6,0x9D,0x76
                };
                if (!send_fc03(idle452,sizeof(idle452),FC03Cleanup::success_only)) { write_stop("ABORTED / native TX owner refused response", "S92 guarded native send refused; no next stage"); return; } /* S92: owner already flushed */
              } else {
                const uint8_t s452=THERMIA_FC03_FIELD(native_calendar_read_state);
                uint16_t w[6]={0,0,0,0,0,6};
                const char *phase="UNKNOWN";
                uint16_t page=0;
                bool semantic=false;

                if (s452==1) {
                  // Full current F1 window: 055A + 057B + 059C.
                  w[2]=0x000E;
                  phase="CURRENT_FULL_F1";
                  page=0x055A;
                  THERMIA_FC03_FIELD(native_calendar_read_state)=2;
                  THERMIA_FC03_FIELD(native_calendar_read_seen_mask)=0;
                  THERMIA_FC03_FIELD(native_calendar_read_snapshot_valid)=false;
                }

                uint8_t f[17]={};
                const uint16_t crc=::thermia_clean::read_transaction::WireMatch::encode_read_reply(f,6u,w,crc16_modbus);
                THERMIA_FC03_FIELD(native_calendar_read_phase_ms)=millis();

                do { if (private_diagnostics) { ESP_LOGE("thermia_calendar_reader",
                  "\033[31m[CALENDAR_READER] ===== SELECTOR_TX phase=%s words=%04X,%04X,%04X,%04X,%04X,%04X targetPage=%04X count=33 semanticValueTX=%u crc=%04X =====\033[0m",
                  phase,unsigned(w[0]),unsigned(w[1]),unsigned(w[2]),unsigned(w[3]),
                  unsigned(w[4]),unsigned(w[5]),unsigned(page),unsigned(semantic),unsigned(crc)); } } while (false);
                if (!send_fc03(f,sizeof(f),FC03Cleanup::success_only)) { write_stop("ABORTED / native TX owner refused response", "S92 guarded native send refused; no next stage"); return; } /* S92: owner already flushed */
              }
            } else if (((((THERMIA_FC03_FIELD(native_semantic_descriptor)==1u || ((THERMIA_FC03_FIELD(native_semantic_descriptor)>=4u && THERMIA_FC03_FIELD(native_semantic_descriptor)<=18u) || (THERMIA_FC03_FIELD(native_semantic_descriptor)==20u || THERMIA_FC03_FIELD(native_semantic_descriptor)==2u || THERMIA_FC03_FIELD(native_semantic_descriptor)==3u || THERMIA_FC03_FIELD(native_semantic_descriptor)==24u || THERMIA_FC03_FIELD(native_semantic_descriptor)==25u))) &&
                         ::thermia_clean::native_build_policy::user_parameter_control && THERMIA_FC03_FIELD(w2r20_heating_group_used)) &&
                       THERMIA_FC03_FIELD(native_transaction_state)[1]==1u && THERMIA_FC03_FIELD(oemw_descriptor)==THERMIA_FC03_FIELD(native_semantic_descriptor) &&
                       ((THERMIA_FC03_FIELD(oemw_page)==0x03E8u && THERMIA_FC03_FIELD(oemw_count)==14u) ||
                        (THERMIA_FC03_FIELD(oemw_page)==0x042Eu && THERMIA_FC03_FIELD(oemw_count)==15u) ||
                         (THERMIA_FC03_FIELD(oemw_page)==0x0442u && THERMIA_FC03_FIELD(oemw_count)==13u) ||
                         (THERMIA_FC03_FIELD(oemw_page)==0x0546u && THERMIA_FC03_FIELD(oemw_count)==20u)) &&
                       THERMIA_FC03_FIELD(w2r6_descriptor_geometry).size()==175u &&
                       THERMIA_FC03_FIELD(native_semantic_descriptor)>=1u && THERMIA_FC03_FIELD(native_semantic_descriptor)<=25u &&
                       THERMIA_FC03_FIELD(oemw_word)==THERMIA_FC03_FIELD(w2r6_descriptor_geometry)[7u*(size_t(THERMIA_FC03_FIELD(native_semantic_descriptor))-1u)+2u] &&
                       THERMIA_FC03_FIELD(oemw_epoch)==THERMIA_FC03_FIELD(write_arm_ms) &&
                       THERMIA_FC03_FIELD(oemw_alert_pending) && THERMIA_FC03_FIELD(oemw_read_pending) &&
                       THERMIA_FC03_FIELD(w1_curve_armed) && THERMIA_FC03_FIELD(w2_curve_desired_pending) &&
                       (THERMIA_FC03_FIELD(native_transaction_state)[0]==1u ||
                        (THERMIA_FC03_FIELD(native_transaction_state)[0]==3u && THERMIA_FC03_FIELD(oemw_word)==THERMIA_FC03_FIELD(native_semantic_word)))) ||
                      ((THERMIA_FC03_FIELD(native_semantic_descriptor)>=2u && THERMIA_FC03_FIELD(native_semantic_descriptor)<=25u) &&
                       !((THERMIA_FC03_FIELD(native_semantic_descriptor)>=4u && THERMIA_FC03_FIELD(native_semantic_descriptor)<=18u) || (THERMIA_FC03_FIELD(native_semantic_descriptor)==20u || THERMIA_FC03_FIELD(native_semantic_descriptor)==2u || THERMIA_FC03_FIELD(native_semantic_descriptor)==3u || THERMIA_FC03_FIELD(native_semantic_descriptor)==24u || THERMIA_FC03_FIELD(native_semantic_descriptor)==25u)) &&
                       (THERMIA_FC03_FIELD(native_transaction_state)[0]==1u || THERMIA_FC03_FIELD(native_transaction_state)[0]==3u)))) {
              // W2R11: the physically authorized curve selector is owned by
              // the OEM register ledger. NATIVE_WRITE only stores page snapshot and
              // services disabled descriptor compatibility paths.
              bool desired=(((THERMIA_FC03_FIELD(native_semantic_descriptor)==1u || ((THERMIA_FC03_FIELD(native_semantic_descriptor)>=4u && THERMIA_FC03_FIELD(native_semantic_descriptor)<=18u) || (THERMIA_FC03_FIELD(native_semantic_descriptor)==20u || THERMIA_FC03_FIELD(native_semantic_descriptor)==2u || THERMIA_FC03_FIELD(native_semantic_descriptor)==3u || THERMIA_FC03_FIELD(native_semantic_descriptor)==24u || THERMIA_FC03_FIELD(native_semantic_descriptor)==25u))) &&
                ::thermia_clean::native_build_policy::user_parameter_control && THERMIA_FC03_FIELD(w2r20_heating_group_used)) ?
                (THERMIA_FC03_FIELD(native_transaction_state)[1]==1u && THERMIA_FC03_FIELD(native_semantic_cache_ms)!=0u &&
                 THERMIA_FC03_FIELD(native_semantic_original)==THERMIA_FC03_FIELD(oemw_original)) :
                THERMIA_FC03_FIELD(native_transaction_state)[0]==3u);

              // Resolve geometry exactly once, on the CURRENT-selector slot.
              // HA controls/legacy queues provide descriptor ID + target raw value.
              if (!desired) {
                const uint8_t d=THERMIA_FC03_FIELD(native_semantic_descriptor);
                const uint16_t tv=THERMIA_FC03_FIELD(native_semantic_target);
                bool descriptor_ok=false;

                auto signed5 = [&](uint16_t v) {
                  const int16_t sv=int16_t(v); return sv>=-5 && sv<=5;
                };

                if (d==1 && tv>=22 && tv<=56)
                  descriptor_ok=true;
                else if (d==2 && tv>=5 && tv<=50 && THERMIA_FC03_FIELD(native_legacy_lifecycle_sync_valid)[1])
                  descriptor_ok=true;
                else if (d==3 && tv<=4u && THERMIA_FC03_FIELD(native_legacy_lifecycle_sync_valid)[2])
                  descriptor_ok=true;
                else if (d==4 && tv>=10 && tv<=50 && THERMIA_FC03_FIELD(svc61_heat_cool_pair)(4u,tv,THERMIA_FC03_FIELD(write_arm_ms),millis(),THERMIA_FC03_FIELD(native_session_order_floor),THERMIA_FC03_FIELD(svc1_words),THERMIA_FC03_FIELD(native_register_metadata)[0],THERMIA_FC03_FIELD(native_register_metadata)[1]))
                  descriptor_ok=true;
                else if (d==5 && tv>=40 && tv<=85 && THERMIA_FC03_FIELD(svc61_heat_cool_pair)(5u,tv,THERMIA_FC03_FIELD(write_arm_ms),millis(),THERMIA_FC03_FIELD(native_session_order_floor),THERMIA_FC03_FIELD(svc1_words),THERMIA_FC03_FIELD(native_register_metadata)[0],THERMIA_FC03_FIELD(native_register_metadata)[1]))
                  descriptor_ok=true;
                else if (d==6 && signed5(tv))
                  descriptor_ok=true;
                else if (d==7 && signed5(tv))
                  descriptor_ok=true;
                else if (d==8 && signed5(tv))
                  descriptor_ok=true;
                else if (d==9 && tv<=30 && THERMIA_FC03_FIELD(svc61_heat_cool_pair)(9u,tv,THERMIA_FC03_FIELD(write_arm_ms),millis(),THERMIA_FC03_FIELD(native_session_order_floor),THERMIA_FC03_FIELD(svc1_words),THERMIA_FC03_FIELD(native_register_metadata)[0],THERMIA_FC03_FIELD(native_register_metadata)[1]))
                  descriptor_ok=true;
                else if (d==10 && tv>=10 && tv<=30)
                  descriptor_ok=true;
                else if (d==11 && tv<=4)
                  descriptor_ok=true;
                else if (d==12 && tv>=10 && tv<=30)
                  descriptor_ok=true;
                else if (d==13 && tv<=2u && THERMIA_FC03_FIELD(native_legacy_lifecycle_sync_valid)[0])
                  descriptor_ok=true;
                else if (d==24 && tv<=1u && THERMIA_FC03_FIELD(native_legacy_lifecycle_sync_valid)[0])
                  descriptor_ok=true;
                else if (d==25 && tv==1u && THERMIA_FC03_FIELD(native_legacy_lifecycle_sync_valid)[0])
                  descriptor_ok=true;
                else if (d==14 && tv>=1 && tv<=30 && THERMIA_FC03_FIELD(native_legacy_lifecycle_sync_valid)[0])
                  descriptor_ok=true;
                else if (d==15 && tv<=1 && THERMIA_FC03_FIELD(native_legacy_lifecycle_sync_valid)[1])
                  descriptor_ok=true;
                else if (d==16 && tv>=7 && tv<=40 && THERMIA_FC03_FIELD(native_legacy_lifecycle_sync_valid)[1])
                  descriptor_ok=true;
                else if (d==17 && tv>=10 && tv<=50 && THERMIA_FC03_FIELD(native_legacy_lifecycle_sync_valid)[1] &&
                         THERMIA_FC03_FIELD(write_config_synced) &&
                         tv>=uint16_t((int(THERMIA_FC03_FIELD(native_heating_cache_words)[6])+3)>10 ? (int(THERMIA_FC03_FIELD(native_heating_cache_words)[6])+3) : 10) && THERMIA_FC03_FIELD(svc61_heat_cool_pair)(17u,tv,THERMIA_FC03_FIELD(write_arm_ms),millis(),THERMIA_FC03_FIELD(native_session_order_floor),THERMIA_FC03_FIELD(svc1_words),THERMIA_FC03_FIELD(native_register_metadata)[0],THERMIA_FC03_FIELD(native_register_metadata)[1]))
                  descriptor_ok=true;
                else if (d==18 && tv>=5 && tv<=40 && THERMIA_FC03_FIELD(native_legacy_lifecycle_sync_valid)[1])
                  descriptor_ok=true;
                else if (d==19 && tv<=1 && THERMIA_FC03_FIELD(native_legacy_lifecycle_sync_valid)[1])
                  descriptor_ok=true;
                else if (d==20 && tv>=5 && tv<=50 && THERMIA_FC03_FIELD(native_legacy_lifecycle_sync_valid)[1])
                  descriptor_ok=true;
                else descriptor_ok=false;
                if (descriptor_ok) {
                  // Single YAML canonical geometry table (seven words per descriptor).
                  if (d < 1 || d > 25 || THERMIA_FC03_FIELD(w2r6_descriptor_geometry).size() != 175u) descriptor_ok=false;
                  else {
                    const size_t g = 7u * (size_t(d) - 1u);
                    THERMIA_FC03_FIELD(native_semantic_page)=THERMIA_FC03_FIELD(w2r6_descriptor_geometry)[g+0];
                    THERMIA_FC03_FIELD(native_semantic_page_count)=THERMIA_FC03_FIELD(w2r6_descriptor_geometry)[g+1];
                    THERMIA_FC03_FIELD(native_semantic_word)=THERMIA_FC03_FIELD(w2r6_descriptor_geometry)[g+2];
                    THERMIA_FC03_FIELD(native_semantic_current_selector_word)=THERMIA_FC03_FIELD(w2r6_descriptor_geometry)[g+3];
                    THERMIA_FC03_FIELD(native_semantic_current_selector_mask)=THERMIA_FC03_FIELD(w2r6_descriptor_geometry)[g+4];
                    THERMIA_FC03_FIELD(native_semantic_desired_selector_word)=THERMIA_FC03_FIELD(w2r6_descriptor_geometry)[g+5];
                    THERMIA_FC03_FIELD(native_semantic_desired_selector_mask)=THERMIA_FC03_FIELD(w2r6_descriptor_geometry)[g+6];
                  }
                }

                if (!descriptor_ok) {
                  THERMIA_FC03_FIELD(native_semantic_current_selector_word)=0xFF;
                  THERMIA_FC03_FIELD(native_semantic_desired_selector_word)=0xFF;
                  ESP_LOGE("thermia_cached_write",
                    "\033[31m[CACHED_WRITE] ===== DESCRIPTOR_ABORT id=%u target=%u config=%u sync378=%u sync379=%u sync380=%u DEFER_TO_EXISTING_SELECTOR_ABORT=1 NO_SETTING_TX=1 =====\033[0m",
                    unsigned(d),unsigned(tv),unsigned(THERMIA_FC03_FIELD(write_config_synced)),
                    unsigned(THERMIA_FC03_FIELD(native_legacy_lifecycle_sync_valid)[0]),unsigned(THERMIA_FC03_FIELD(native_legacy_lifecycle_sync_valid)[1]),unsigned(THERMIA_FC03_FIELD(native_legacy_lifecycle_sync_valid)[2]));
                } else ESP_LOGE("thermia_cached_write",
                  "\033[38;5;130m[CACHED_WRITE] ===== DESCRIPTOR_RESOLVED id=%u page=%04X count=%u reg=%04X word=%u target=%u currentSel=W%u:%04X desiredSel=W%u:%04X =====\033[0m",
                  unsigned(d),unsigned(THERMIA_FC03_FIELD(native_semantic_page)),unsigned(THERMIA_FC03_FIELD(native_semantic_page_count)),
                  unsigned(THERMIA_FC03_FIELD(native_semantic_page)+THERMIA_FC03_FIELD(native_semantic_word)),unsigned(THERMIA_FC03_FIELD(native_semantic_word)),
                  unsigned(tv),unsigned(THERMIA_FC03_FIELD(native_semantic_current_selector_word)),
                  unsigned(THERMIA_FC03_FIELD(native_semantic_current_selector_mask)),unsigned(THERMIA_FC03_FIELD(native_semantic_desired_selector_word)),
                  unsigned(THERMIA_FC03_FIELD(native_semantic_desired_selector_mask)));

                // Cached-authoritative fast path, now page-driven.
                const uint32_t now444=millis();
                // W2R8: single descriptor-scoped native CURRENT provenance.
                // This is an in-memory source qualification, not permission to transmit.
                // The existing only user-authorized Heating Curve TX gate is unchanged.
                const uint8_t w2r8_d = THERMIA_FC03_FIELD(native_semantic_descriptor);
                const uint8_t w2r8_word = THERMIA_FC03_FIELD(native_semantic_word);
                const uint16_t w2r8_page = THERMIA_FC03_FIELD(native_semantic_page);
                const uint8_t w2r8_count = THERMIA_FC03_FIELD(native_semantic_page_count);
                // Borrow a const view by value; the register storage remains in the bank.
                const auto& w2r8_bank=THERMIA_FC03_FIELD(native_current_register_bank)[1];
                decltype(w2r8_bank[0]) w2r8_owned{};
                uint16_t w2r8_rx_word_value = 0xFFFFu;
                bool w2r8_rx_word_available = false;
                uint32_t w2r8_rx_ms = 0u;
                bool w2r8_rx_valid = false;
                // M6-owned CURRENT pages use fixed-geometry borrowed views;
                // RX caches use different fixed-size std::array<uint16_t,N>.
                // Read only the indexed cache word, without incompatible pointers.
                switch (w2r8_page) {
                  case 0x03E8:
                    if (w2r8_count==14u && w2r8_word<14u) {
                      w2r8_owned=w2r8_bank[0];
                      w2r8_rx_word_value=THERMIA_FC03_FIELD(observed_03e8_words)[w2r8_word];
                      w2r8_rx_word_available=true;
                      w2r8_rx_ms=THERMIA_FC03_FIELD(native_rx_page_ms)[0];
                      w2r8_rx_valid=THERMIA_FC03_FIELD(native_rx_page_valid)[0];
                    }
                    break;
                  case 0x042E:
                    if (w2r8_count==15u && w2r8_word<15u) {
                      w2r8_owned=w2r8_bank[1];
                      w2r8_rx_word_value=THERMIA_FC03_FIELD(observed_042e_words)[w2r8_word];
                      w2r8_rx_word_available=true;
                      w2r8_rx_ms=THERMIA_FC03_FIELD(native_rx_page_ms)[1];
                      w2r8_rx_valid=THERMIA_FC03_FIELD(native_rx_page_valid)[1];
                    }
                    break;
                  case 0x0442:
                    if (w2r8_count==13u && w2r8_word<13u) {
                      w2r8_owned=w2r8_bank[2];
                      w2r8_rx_word_value=THERMIA_FC03_FIELD(observed_0442_words)[w2r8_word];
                      w2r8_rx_word_available=true;
                      w2r8_rx_ms=THERMIA_FC03_FIELD(native_rx_page_ms)[2];
                      w2r8_rx_valid=THERMIA_FC03_FIELD(native_rx_page_valid)[2];
                    }
                    break;
                  case 0x0546:
                    if (w2r8_count==20u && w2r8_word<20u) {
                      w2r8_owned=w2r8_bank[3];
                      w2r8_rx_word_value=THERMIA_FC03_FIELD(observed_0546_words)[w2r8_word];
                      w2r8_rx_word_available=true;
                      w2r8_rx_ms=THERMIA_FC03_FIELD(native_rx_page_ms)[3];
                      w2r8_rx_valid=THERMIA_FC03_FIELD(native_rx_page_valid)[3];
                    }
                    break;
                  default: break; // id21/page057B is not a four-page native CURRENT source
                }
                const bool w2r8_native_source = descriptor_ok && w2r8_d>=1u && w2r8_d<=20u &&
                  THERMIA_FC03_FIELD(w2r6_descriptor_geometry).size()==175u &&
                  THERMIA_FC03_FIELD(w2r6_descriptor_geometry)[7u*(size_t(w2r8_d)-1u)]==w2r8_page &&
                  THERMIA_FC03_FIELD(w2r6_descriptor_geometry)[7u*(size_t(w2r8_d)-1u)+1u]==w2r8_count &&
                  THERMIA_FC03_FIELD(w2r6_descriptor_geometry)[7u*(size_t(w2r8_d)-1u)+2u]==w2r8_word &&
                  THERMIA_FC03_FIELD(main01_m6_session_state)==5u &&
                  THERMIA_FC03_FIELD(main01_m6_session_epoch)==THERMIA_FC03_FIELD(write_arm_ms) &&
                  THERMIA_FC03_FIELD(main01_native_accepted_epoch)==THERMIA_FC03_FIELD(write_arm_ms) &&
                  THERMIA_FC03_FIELD(m6s_epoch)==THERMIA_FC03_FIELD(write_arm_ms) && THERMIA_FC03_FIELD(m6s_generation)!=0u &&
                  THERMIA_FC03_FIELD(m6s_oldest_ms)!=0u && (now444-THERMIA_FC03_FIELD(m6s_oldest_ms))<300000UL &&
                  w2r8_rx_valid && w2r8_rx_ms!=0u && (now444-w2r8_rx_ms)<300000UL &&
                  static_cast<bool>(w2r8_owned) && w2r8_rx_word_available &&
                  w2r8_owned.size()==w2r8_count &&
                  w2r8_word<w2r8_count &&
                  (w2r8_owned[w2r8_word]==w2r8_rx_word_value ||
                   uint32_t(now444-w2r8_rx_ms)<uint32_t(now444-THERMIA_FC03_FIELD(m6s_oldest_ms)));
                // W2R4: the owner-ACKed native 4/4 snapshot (300s TTL)
                // supersedes CACHED_WRITE's cold-only 15s fast-cache TTL for
                // this explicit one-shot 03E8 experiment, NOT other writes.
                const bool w2_owned_curve_source=
                  w2r8_native_source &&
                  (THERMIA_FC03_FIELD(native_semantic_descriptor)==1 || ((THERMIA_FC03_FIELD(native_semantic_descriptor)>=4 && THERMIA_FC03_FIELD(native_semantic_descriptor)<=18) || (THERMIA_FC03_FIELD(native_semantic_descriptor)==20 || THERMIA_FC03_FIELD(native_semantic_descriptor)==2 || THERMIA_FC03_FIELD(native_semantic_descriptor)==3 || THERMIA_FC03_FIELD(native_semantic_descriptor)==24 || THERMIA_FC03_FIELD(native_semantic_descriptor)==25))) &&
                  ::thermia_clean::native_build_policy::user_parameter_control && THERMIA_FC03_FIELD(w2r20_heating_group_used) && THERMIA_FC03_FIELD(w1_curve_armed) &&
                  THERMIA_FC03_FIELD(w2_curve_desired_pending) &&
                  THERMIA_FC03_FIELD(w1_curve_session_epoch)==THERMIA_FC03_FIELD(write_arm_ms) &&
                  THERMIA_FC03_FIELD(main01_m6_session_state)==5u &&
                  THERMIA_FC03_FIELD(main01_m6_session_epoch)==THERMIA_FC03_FIELD(write_arm_ms) &&
                  THERMIA_FC03_FIELD(main01_native_accepted_epoch)==THERMIA_FC03_FIELD(write_arm_ms) &&
                  THERMIA_FC03_FIELD(m6s_epoch)==THERMIA_FC03_FIELD(write_arm_ms) && THERMIA_FC03_FIELD(m6s_generation)!=0u &&
                  THERMIA_FC03_FIELD(m6s_oldest_ms)!=0u &&
                  (now444-THERMIA_FC03_FIELD(m6s_oldest_ms))<300000UL &&
                  ((THERMIA_FC03_FIELD(native_semantic_page)==0x03E8u && THERMIA_FC03_FIELD(native_current_register_bank)[1][0].size()>=14u &&
                    THERMIA_FC03_FIELD(native_rx_page_valid)[0] && THERMIA_FC03_FIELD(native_rx_page_ms)[0]!=0u &&
                    uint32_t(now444-THERMIA_FC03_FIELD(native_rx_page_ms)[0])<300000UL &&
                    THERMIA_FC03_FIELD(native_semantic_word)<14u &&
                    (THERMIA_FC03_FIELD(observed_03e8_words)[THERMIA_FC03_FIELD(native_semantic_word)]==THERMIA_FC03_FIELD(native_current_register_bank)[1][0][THERMIA_FC03_FIELD(native_semantic_word)] ||
                     uint32_t(now444-THERMIA_FC03_FIELD(native_rx_page_ms)[0])<uint32_t(now444-THERMIA_FC03_FIELD(m6s_oldest_ms)))) ||
                   (THERMIA_FC03_FIELD(native_semantic_page)==0x042Eu && THERMIA_FC03_FIELD(native_current_register_bank)[1][1].size()==15u &&
                    THERMIA_FC03_FIELD(native_rx_page_valid)[1] && THERMIA_FC03_FIELD(native_rx_page_ms)[1]!=0u &&
                    uint32_t(now444-THERMIA_FC03_FIELD(native_rx_page_ms)[1])<300000UL &&
                    THERMIA_FC03_FIELD(native_semantic_word)<15u &&
                    (THERMIA_FC03_FIELD(observed_042e_words)[THERMIA_FC03_FIELD(native_semantic_word)]==THERMIA_FC03_FIELD(native_current_register_bank)[1][1][THERMIA_FC03_FIELD(native_semantic_word)] ||
                     uint32_t(now444-THERMIA_FC03_FIELD(native_rx_page_ms)[1])<uint32_t(now444-THERMIA_FC03_FIELD(m6s_oldest_ms)))) ||
                    (THERMIA_FC03_FIELD(native_semantic_page)==0x0442u && THERMIA_FC03_FIELD(native_current_register_bank)[1][2].size()==13u &&
                     THERMIA_FC03_FIELD(native_rx_page_valid)[2] && THERMIA_FC03_FIELD(native_rx_page_ms)[2]!=0u &&
                     uint32_t(now444-THERMIA_FC03_FIELD(native_rx_page_ms)[2])<300000UL &&
                     THERMIA_FC03_FIELD(native_semantic_word)<13u &&
                     (THERMIA_FC03_FIELD(observed_0442_words)[THERMIA_FC03_FIELD(native_semantic_word)]==THERMIA_FC03_FIELD(native_current_register_bank)[1][2][THERMIA_FC03_FIELD(native_semantic_word)] ||
                      uint32_t(now444-THERMIA_FC03_FIELD(native_rx_page_ms)[2])<uint32_t(now444-THERMIA_FC03_FIELD(m6s_oldest_ms)))) ||
                   (THERMIA_FC03_FIELD(native_semantic_page)==0x0546u && THERMIA_FC03_FIELD(native_current_register_bank)[1][3].size()==20u &&
                    THERMIA_FC03_FIELD(native_rx_page_valid)[3] && THERMIA_FC03_FIELD(native_rx_page_ms)[3]!=0u &&
                    uint32_t(now444-THERMIA_FC03_FIELD(native_rx_page_ms)[3])<300000UL &&
                    THERMIA_FC03_FIELD(native_semantic_word)==13u &&
                    (THERMIA_FC03_FIELD(observed_0546_words)[13u]==THERMIA_FC03_FIELD(native_current_register_bank)[1][3][13u] ||
                     uint32_t(now444-THERMIA_FC03_FIELD(native_rx_page_ms)[3])<uint32_t(now444-THERMIA_FC03_FIELD(m6s_oldest_ms))))) &&
                  THERMIA_FC03_FIELD(main01_cm930_shadow_epoch)==THERMIA_FC03_FIELD(write_arm_ms) &&
                  THERMIA_FC03_FIELD(main01_cm930_shadow_version)==242u &&
                  (THERMIA_FC03_FIELD(main01_cm930_shadow_state)==1u || THERMIA_FC03_FIELD(main01_cm930_shadow_state)==2u);
                bool cache_valid=false;
                uint32_t cache_age=0xFFFFFFFFUL;
                if (THERMIA_FC03_FIELD(native_semantic_page)==0x03E8 && THERMIA_FC03_FIELD(native_rx_page_valid)[0] && THERMIA_FC03_FIELD(native_rx_page_ms)[0]) {
                  cache_age=now444-THERMIA_FC03_FIELD(native_rx_page_ms)[0];
                  cache_valid=cache_age<=(w2_owned_curve_source?300000UL:15000UL);
                } else if (THERMIA_FC03_FIELD(native_semantic_page)==0x042E && THERMIA_FC03_FIELD(native_rx_page_valid)[1] && THERMIA_FC03_FIELD(native_rx_page_ms)[1]) {
                  cache_age=now444-THERMIA_FC03_FIELD(native_rx_page_ms)[1]; cache_valid=cache_age<=(w2_owned_curve_source?300000UL:15000UL);
                } else if (THERMIA_FC03_FIELD(native_semantic_page)==0x0442 && THERMIA_FC03_FIELD(native_rx_page_valid)[2] && THERMIA_FC03_FIELD(native_rx_page_ms)[2]) {
                  cache_age=now444-THERMIA_FC03_FIELD(native_rx_page_ms)[2]; cache_valid=cache_age<=(w2_owned_curve_source?300000UL:15000UL);
                } else if (THERMIA_FC03_FIELD(native_semantic_page)==0x0546 && THERMIA_FC03_FIELD(native_rx_page_valid)[3] && THERMIA_FC03_FIELD(native_rx_page_ms)[3]) {
                  cache_age=now444-THERMIA_FC03_FIELD(native_rx_page_ms)[3]; cache_valid=cache_age<=(w2_owned_curve_source?300000UL:15000UL);
                } else if (THERMIA_FC03_FIELD(native_semantic_page)==0x057B && (THERMIA_FC03_FIELD(native_cal_f1_rx_ms)[1u]!=0u) && THERMIA_FC03_FIELD(native_cal_f1_rx_ms)[1u]) {
                  cache_age=now444-THERMIA_FC03_FIELD(native_cal_f1_rx_ms)[1u]; cache_valid=cache_age<=15000UL;
                }

                if (cache_valid && descriptor_ok) {
                  uint16_t cur444=0xFFFF;
                  const uint8_t wi=THERMIA_FC03_FIELD(native_semantic_word);
                  if (THERMIA_FC03_FIELD(native_semantic_page)==0x03E8) {
                    for (uint8_t i=0;i<14;i++) THERMIA_FC03_FIELD(oemw_page_snapshot)[i]=THERMIA_FC03_FIELD(observed_03e8_words)[i];
                    cur444=THERMIA_FC03_FIELD(observed_03e8_words)[wi];
                  } else if (THERMIA_FC03_FIELD(native_semantic_page)==0x042E) {
                    for (uint8_t i=0;i<15;i++) THERMIA_FC03_FIELD(oemw_page_snapshot)[i]=THERMIA_FC03_FIELD(observed_042e_words)[i];
                    cur444=THERMIA_FC03_FIELD(observed_042e_words)[wi];
                  } else if (THERMIA_FC03_FIELD(native_semantic_page)==0x0442) {
                    for (uint8_t i=0;i<13;i++) THERMIA_FC03_FIELD(oemw_page_snapshot)[i]=THERMIA_FC03_FIELD(observed_0442_words)[i];
                    cur444=THERMIA_FC03_FIELD(observed_0442_words)[wi];
                  } else if (THERMIA_FC03_FIELD(native_semantic_page)==0x0546) {
                    for (uint8_t i=0;i<20;i++) THERMIA_FC03_FIELD(oemw_page_snapshot)[i]=THERMIA_FC03_FIELD(observed_0546_words)[i];
                    cur444=THERMIA_FC03_FIELD(observed_0546_words)[wi];
                  } else if (THERMIA_FC03_FIELD(native_semantic_page)==0x057B) {
                    for (uint8_t i=0;i<33;i++) THERMIA_FC03_FIELD(oemw_page_snapshot)[i]=THERMIA_FC03_FIELD(native_cal_f1_words)[33u+i];
                    cur444=THERMIA_FC03_FIELD(native_cal_f1_words)[33u+wi];
                  }
                  bool source_ok=true;
                  if (d==1) source_ok=cur444>=22 && cur444<=56;
                  else if (d==2 || d==20) source_ok=cur444>=5 && cur444<=50;
                  else if (d==3) source_ok=cur444<=4u;
                  else if (d==4) source_ok=cur444>=10 && cur444<=50;
                  else if (d==5) source_ok=cur444>=40 && cur444<=85;
                  else if (d==6 || d==7 || d==8) { const int16_t sv=int16_t(cur444); source_ok=sv>=-5 && sv<=5; }
                  else if (d==9) source_ok=cur444<=30;
                  else if (d==10 || d==12) source_ok=cur444>=10 && cur444<=30;
                  else if (d==11) source_ok=cur444<=4;
                  else if (d==13) source_ok=cur444<=2u;
                  else if (d==24) source_ok=cur444<=1u;
                  else if (d==25) source_ok=cur444==0u;
                  else if (d==14) source_ok=cur444>=1 && cur444<=30;
                  else if (d==15 || d==19) source_ok=cur444<=1;
                  else if (d==16) source_ok=cur444>=7 && cur444<=40;
                  else if (d==17) source_ok=cur444>=10 && cur444<=50;
                  else if (d==18) source_ok=cur444>=5 && cur444<=40;
                  if (!source_ok) {
                    THERMIA_FC03_FIELD(native_semantic_fast_fallback_count)++;
                    ESP_LOGE("thermia_cached_write",
                      "\033[38;5;130m[CACHED_WRITE] ===== FAST_SOURCE_INVALID id=%u page=%04X word=%u current=%u age=%ums FALLBACK_TO_CURRENT=1 NO_SETTING_TX=1 =====\033[0m",
                      unsigned(d),unsigned(THERMIA_FC03_FIELD(native_semantic_page)),unsigned(wi),unsigned(cur444),unsigned(cache_age));
                  } else if (cur444==tv) {
                    THERMIA_FC03_FIELD(native_semantic_fast_fallback_count)++;
                    ESP_LOGE("thermia_cached_write",
                      "\033[38;5;130m[CACHED_WRITE] ===== FAST_FALLBACK id=%u page=%04X word=%u current=%u target=%u age=%ums reason=NOOP_USE_PROVEN_CURRENT_PATH =====\033[0m",
                      unsigned(d),unsigned(THERMIA_FC03_FIELD(native_semantic_page)),unsigned(wi),unsigned(cur444),unsigned(tv),unsigned(cache_age));
                  } else {
                    THERMIA_FC03_FIELD(native_semantic_original)=cur444;
                    if (THERMIA_FC03_FIELD(native_semantic_page)==0x03E8) THERMIA_FC03_FIELD(native_semantic_cache_ms)=THERMIA_FC03_FIELD(native_rx_page_ms)[0];
                    else if (THERMIA_FC03_FIELD(native_semantic_page)==0x042E) THERMIA_FC03_FIELD(native_semantic_cache_ms)=THERMIA_FC03_FIELD(native_rx_page_ms)[1];
                    else if (THERMIA_FC03_FIELD(native_semantic_page)==0x0442) THERMIA_FC03_FIELD(native_semantic_cache_ms)=THERMIA_FC03_FIELD(native_rx_page_ms)[2];
                    else if (THERMIA_FC03_FIELD(native_semantic_page)==0x0546) THERMIA_FC03_FIELD(native_semantic_cache_ms)=THERMIA_FC03_FIELD(native_rx_page_ms)[3];
                    else THERMIA_FC03_FIELD(native_semantic_cache_ms)=THERMIA_FC03_FIELD(native_cal_f1_rx_ms)[1u];
                    native_transition(7u /* SEMANTIC_CACHED_SOURCE_READY */, now444); desired=true;
                    ESP_LOGE("thermia_cached_write",
                      "\033[31m[CACHED_WRITE] ===== FAST_HIT id=%u page=%04X count=%u reg=%04X word=%u original=%u target=%u cacheAge=%ums SKIP_CURRENT_SELECTOR=1 =====\033[0m",
                      unsigned(d),unsigned(THERMIA_FC03_FIELD(native_semantic_page)),unsigned(THERMIA_FC03_FIELD(native_semantic_page_count)),
                      unsigned(THERMIA_FC03_FIELD(native_semantic_page)+wi),unsigned(wi),unsigned(cur444),unsigned(tv),unsigned(cache_age));
                  }
                } else if (descriptor_ok) {
                  THERMIA_FC03_FIELD(native_semantic_fast_fallback_count)++;
                  ESP_LOGE("thermia_cached_write",
                    "\033[38;5;130m[CACHED_WRITE] ===== FAST_FALLBACK id=%u page=%04X cacheValid=%u cacheAge=%ums reason=STALE_OR_MISSING use=CURRENT_SELECTOR =====\033[0m",
                    unsigned(d),unsigned(THERMIA_FC03_FIELD(native_semantic_page)),unsigned(cache_valid),unsigned(cache_age));
                }
              }

              const uint32_t rt_age=THERMIA_FC03_FIELD(write_runtime_enter_ms)?millis()-THERMIA_FC03_FIELD(write_runtime_enter_ms):0;
              const uint32_t resync_delta=THERMIA_FC03_FIELD(thermia_parser_resync_count)-THERMIA_FC03_FIELD(write_resync_baseline);
              const uint32_t drop_delta=THERMIA_FC03_FIELD(thermia_rx_buffer_drop_count)-THERMIA_FC03_FIELD(write_drop_baseline);
              const bool legacy_idle=
                THERMIA_FC03_FIELD(write_write_state)==0 && THERMIA_FC03_FIELD(write_dirty_mask)==0 &&
                (THERMIA_FC03_FIELD(native_legacy_lifecycle_state)[0]==0 || THERMIA_FC03_FIELD(native_legacy_lifecycle_state)[0]==5) &&
                (THERMIA_FC03_FIELD(native_legacy_lifecycle_state)[1]==0 || THERMIA_FC03_FIELD(native_legacy_lifecycle_state)[1]==5) &&
                (THERMIA_FC03_FIELD(native_legacy_lifecycle_state)[2]==0 || THERMIA_FC03_FIELD(native_legacy_lifecycle_state)[2]==5);
              // W1R1: a late, fresher cached full page may differ from
              // the value staged at ARM. Keep ordinary read-only 0708 allowed,
              // but abort this desired transaction without semantic TX.
              const bool w1_baseline_changed=THERMIA_FC03_FIELD(w1_curve_armed) &&
                (THERMIA_FC03_FIELD(native_semantic_descriptor)==1 ||
                 ((THERMIA_FC03_FIELD(native_semantic_descriptor)>=4 && THERMIA_FC03_FIELD(native_semantic_descriptor)<=18) || (THERMIA_FC03_FIELD(native_semantic_descriptor)==20 || THERMIA_FC03_FIELD(native_semantic_descriptor)==2 || THERMIA_FC03_FIELD(native_semantic_descriptor)==3 || THERMIA_FC03_FIELD(native_semantic_descriptor)==24 || THERMIA_FC03_FIELD(native_semantic_descriptor)==25))) &&
                (THERMIA_FC03_FIELD(native_semantic_page)==0x03E8 || THERMIA_FC03_FIELD(native_semantic_page)==0x042E || THERMIA_FC03_FIELD(native_semantic_page)==0x0442 || THERMIA_FC03_FIELD(native_semantic_page)==0x0546) &&
                THERMIA_FC03_FIELD(native_transaction_state)[0]==3 &&
                THERMIA_FC03_FIELD(native_semantic_original)!=THERMIA_FC03_FIELD(w1_curve_original_at_arm);
              if (w1_baseline_changed) {
                THERMIA_FC03_FIELD(w1_curve_armed)=false;
                THERMIA_FC03_FIELD(w1_curve_selector_sent)=false;
                THERMIA_FC03_FIELD(w1_curve_session_epoch)=0u;
                THERMIA_FC03_FIELD(w2_curve_desired_pending)=false;
                THERMIA_FC03_OBJECT(thermia_write_last_event).publish_state(
                  "W2 ABORT / refreshed controller curve differs from ARM / NO TX");
                ESP_LOGE("main04_e","[W1R1] FAST_CACHE_BASELINE_CHANGED arm=%u fresh=%u noDesiredTX=1",
                  unsigned(THERMIA_FC03_FIELD(w1_curve_original_at_arm)),unsigned(THERMIA_FC03_FIELD(native_semantic_original)));
              }
              const uint32_t w2_source_now=millis();
              const bool w2_native_source=(THERMIA_FC03_FIELD(native_semantic_descriptor)==1 ||
                ((THERMIA_FC03_FIELD(native_semantic_descriptor)>=4 && THERMIA_FC03_FIELD(native_semantic_descriptor)<=18) || (THERMIA_FC03_FIELD(native_semantic_descriptor)==20 || THERMIA_FC03_FIELD(native_semantic_descriptor)==2 || THERMIA_FC03_FIELD(native_semantic_descriptor)==3 || THERMIA_FC03_FIELD(native_semantic_descriptor)==24 || THERMIA_FC03_FIELD(native_semantic_descriptor)==25))) &&
                ::thermia_clean::native_build_policy::user_parameter_control && THERMIA_FC03_FIELD(w2r20_heating_group_used) &&
                THERMIA_FC03_FIELD(main01_m6_session_state)==5u &&
                THERMIA_FC03_FIELD(m6s_epoch)==THERMIA_FC03_FIELD(write_arm_ms) && THERMIA_FC03_FIELD(m6s_generation)!=0u &&
                THERMIA_FC03_FIELD(m6s_oldest_ms)!=0u &&
                (w2_source_now-THERMIA_FC03_FIELD(m6s_oldest_ms))<300000UL &&
                ((THERMIA_FC03_FIELD(oemw_page)==0x03E8u && THERMIA_FC03_FIELD(native_current_register_bank)[1][0].size()>=14u &&
                  THERMIA_FC03_FIELD(native_rx_page_valid)[0] && THERMIA_FC03_FIELD(native_rx_page_ms)[0]!=0u &&
                  uint32_t(w2_source_now-THERMIA_FC03_FIELD(native_rx_page_ms)[0])<300000UL &&
                  THERMIA_FC03_FIELD(oemw_word)<14u &&
                  (THERMIA_FC03_FIELD(observed_03e8_words)[THERMIA_FC03_FIELD(oemw_word)]==THERMIA_FC03_FIELD(native_current_register_bank)[1][0][THERMIA_FC03_FIELD(oemw_word)] ||
                   uint32_t(w2_source_now-THERMIA_FC03_FIELD(native_rx_page_ms)[0])<uint32_t(w2_source_now-THERMIA_FC03_FIELD(m6s_oldest_ms)))) ||
                 (THERMIA_FC03_FIELD(oemw_page)==0x042Eu && THERMIA_FC03_FIELD(native_current_register_bank)[1][1].size()==15u &&
                  THERMIA_FC03_FIELD(native_rx_page_valid)[1] && THERMIA_FC03_FIELD(native_rx_page_ms)[1]!=0u &&
                  uint32_t(w2_source_now-THERMIA_FC03_FIELD(native_rx_page_ms)[1])<300000UL &&
                  THERMIA_FC03_FIELD(oemw_word)<15u &&
                  (THERMIA_FC03_FIELD(observed_042e_words)[THERMIA_FC03_FIELD(oemw_word)]==THERMIA_FC03_FIELD(native_current_register_bank)[1][1][THERMIA_FC03_FIELD(oemw_word)] ||
                   uint32_t(w2_source_now-THERMIA_FC03_FIELD(native_rx_page_ms)[1])<uint32_t(w2_source_now-THERMIA_FC03_FIELD(m6s_oldest_ms)))) ||
                 (THERMIA_FC03_FIELD(oemw_page)==0x0442u && THERMIA_FC03_FIELD(native_current_register_bank)[1][2].size()==13u &&
                  THERMIA_FC03_FIELD(native_rx_page_valid)[2] && THERMIA_FC03_FIELD(native_rx_page_ms)[2]!=0u &&
                  uint32_t(w2_source_now-THERMIA_FC03_FIELD(native_rx_page_ms)[2])<300000UL &&
                  THERMIA_FC03_FIELD(oemw_word)<13u &&
                  (THERMIA_FC03_FIELD(observed_0442_words)[THERMIA_FC03_FIELD(oemw_word)]==THERMIA_FC03_FIELD(native_current_register_bank)[1][2][THERMIA_FC03_FIELD(oemw_word)] ||
                   uint32_t(w2_source_now-THERMIA_FC03_FIELD(native_rx_page_ms)[2])<uint32_t(w2_source_now-THERMIA_FC03_FIELD(m6s_oldest_ms)))) ||
                 (THERMIA_FC03_FIELD(oemw_page)==0x0546u && THERMIA_FC03_FIELD(native_current_register_bank)[1][3].size()==20u &&
                  THERMIA_FC03_FIELD(native_rx_page_valid)[3] && THERMIA_FC03_FIELD(native_rx_page_ms)[3]!=0u &&
                  uint32_t(w2_source_now-THERMIA_FC03_FIELD(native_rx_page_ms)[3])<300000UL &&
                  THERMIA_FC03_FIELD(oemw_word)==13u &&
                  (THERMIA_FC03_FIELD(observed_0546_words)[13u]==THERMIA_FC03_FIELD(native_current_register_bank)[1][3][13u] ||
                   uint32_t(w2_source_now-THERMIA_FC03_FIELD(native_rx_page_ms)[3])<uint32_t(w2_source_now-THERMIA_FC03_FIELD(m6s_oldest_ms))))) &&
                THERMIA_FC03_FIELD(main01_cm930_shadow_epoch)==THERMIA_FC03_FIELD(write_arm_ms) &&
                THERMIA_FC03_FIELD(main01_cm930_shadow_version)==242u &&
                (THERMIA_FC03_FIELD(main01_cm930_shadow_state)==1u || THERMIA_FC03_FIELD(main01_cm930_shadow_state)==2u);
              // Cold NATIVE_WRITE's write_runtime_enter_ms is never set in a
              // valid retained M6 session (rt_age=0), and its legacy
              // idle checker rejects DHW_NATIVE read-only state 7.
              // Native W2 uses the ALREADY owned/ACKed M6 epoch and
              // no concurrent dirty/physical writer instead; the
              // original cold selectors keep their existing gates.
              const bool w2_curve_request=(THERMIA_FC03_FIELD(native_semantic_descriptor)==1 ||
                ((THERMIA_FC03_FIELD(native_semantic_descriptor)>=4 && THERMIA_FC03_FIELD(native_semantic_descriptor)<=18) || (THERMIA_FC03_FIELD(native_semantic_descriptor)==20 || THERMIA_FC03_FIELD(native_semantic_descriptor)==2 || THERMIA_FC03_FIELD(native_semantic_descriptor)==3 || THERMIA_FC03_FIELD(native_semantic_descriptor)==24 || THERMIA_FC03_FIELD(native_semantic_descriptor)==25))) &&
                ::thermia_clean::native_build_policy::user_parameter_control && THERMIA_FC03_FIELD(w2r20_heating_group_used) &&
                THERMIA_FC03_FIELD(w1_curve_armed) && THERMIA_FC03_FIELD(w2_curve_desired_pending);
              const bool w2_native_idle=
                THERMIA_FC03_FIELD(write_write_state)==0 && THERMIA_FC03_FIELD(write_dirty_mask)==0 &&
                !THERMIA_FC03_FIELD(write_pending_valid) &&
                0u==0 && THERMIA_FC03_FIELD(native_cfg_cooling_dirty_mask)==0 &&
                !false && !false &&
                0u==0 && 0u==0 && THERMIA_FC03_FIELD(native_calendar_read_state)==0 &&
                !THERMIA_FC03_FIELD(main01_m6_refresh_active) && !THERMIA_FC03_FIELD(native_app_flags)[0];
              // W2R9 authoritative OEM register-edit context. No free-running
              // legacy NATIVE_WRITE transaction may drive a DESIRED selector.
              // D1 reg1000 previously validated; W2R19 prepares one
              // user-armed D4 reg1001 exception with separate live proof pending.
              const bool oemw_selector_lease=THERMIA_FC03_FIELD(native_transaction_state)[1]==1u &&
                THERMIA_FC03_FIELD(wu11_user_descriptor_allowed)(THERMIA_FC03_FIELD(oemw_descriptor)) &&
                ::thermia_clean::native_build_policy::user_parameter_control && THERMIA_FC03_FIELD(w2r20_heating_group_used) &&
                THERMIA_FC03_FIELD(w2r25_heating_session_active) &&
                THERMIA_FC03_FIELD(w2r25_heating_session_epoch)==THERMIA_FC03_FIELD(write_arm_ms) &&
                THERMIA_FC03_FIELD(oemw_descriptor)==THERMIA_FC03_FIELD(native_semantic_descriptor) &&
                THERMIA_FC03_FIELD(oemw_word)==THERMIA_FC03_FIELD(native_semantic_word) &&
                ((THERMIA_FC03_FIELD(oemw_page)==0x03E8u && THERMIA_FC03_FIELD(oemw_count)==14u) ||
                        (THERMIA_FC03_FIELD(oemw_page)==0x042Eu && THERMIA_FC03_FIELD(oemw_count)==15u) ||
                 (THERMIA_FC03_FIELD(oemw_page)==0x0442u && THERMIA_FC03_FIELD(oemw_count)==13u) ||
                         (THERMIA_FC03_FIELD(oemw_page)==0x0546u && THERMIA_FC03_FIELD(oemw_count)==20u)) &&
                THERMIA_FC03_FIELD(oemw_original)==THERMIA_FC03_FIELD(w1_curve_original_at_arm) &&
                THERMIA_FC03_FIELD(oemw_desired)==THERMIA_FC03_FIELD(native_semantic_target) &&
                THERMIA_FC03_FIELD(oemw_epoch)==THERMIA_FC03_FIELD(write_arm_ms) &&
                THERMIA_FC03_FIELD(oemw_generation)!=0u && THERMIA_FC03_FIELD(m6s_generation)>=THERMIA_FC03_FIELD(oemw_generation) &&
                ((THERMIA_FC03_FIELD(oemw_page)==0x0546u && THERMIA_FC03_FIELD(oemw_alert_register)==1800u && THERMIA_FC03_FIELD(oemw_read_register)==1802u) ||
                 (THERMIA_FC03_FIELD(oemw_page)!=0x0546u && THERMIA_FC03_FIELD(oemw_alert_register)==1801u && THERMIA_FC03_FIELD(oemw_read_register)==1803u)) &&
                ((THERMIA_FC03_FIELD(oemw_page)==0x03E8u && THERMIA_FC03_FIELD(oemw_alert_mask)==1u && THERMIA_FC03_FIELD(oemw_read_mask)==1u) ||
                 (THERMIA_FC03_FIELD(oemw_page)==0x042Eu && THERMIA_FC03_FIELD(oemw_alert_mask)==8u && THERMIA_FC03_FIELD(oemw_read_mask)==8u) ||
                 (THERMIA_FC03_FIELD(oemw_page)==0x0442u && THERMIA_FC03_FIELD(oemw_alert_mask)==16u && THERMIA_FC03_FIELD(oemw_read_mask)==16u) ||
                 (THERMIA_FC03_FIELD(oemw_page)==0x0546u && THERMIA_FC03_FIELD(oemw_alert_mask)==1u && THERMIA_FC03_FIELD(oemw_read_mask)==1u)) &&
                THERMIA_FC03_FIELD(oemw_physical_attempts)==0u &&
                THERMIA_FC03_FIELD(oemw_alert_pending) && THERMIA_FC03_FIELD(oemw_read_pending);
              const bool selector_ok=
                oemw_selector_lease && !w1_baseline_changed &&
                THERMIA_FC03_FIELD(write_active) && THERMIA_FC03_FIELD(write_stage)==40 &&
                (THERMIA_FC03_FIELD(write_config_synced) || w2_native_source) &&
                THERMIA_FC03_FIELD(write_runtime_fc16_ack_count)>=1 && THERMIA_FC03_FIELD(write_runtime_0708_reply_count)>=1 &&
                THERMIA_FC03_FIELD(write_runtime_unknown_fc16_count)==0 && THERMIA_FC03_FIELD(write_runtime_unknown_fc03_count)==0 &&
                THERMIA_FC03_FIELD(write_peer_fc17_count)==0 && THERMIA_FC03_FIELD(write_peer_fc16_ack_count)==0 &&
                resync_delta==0 && drop_delta==0 &&
                (w2_curve_request ? (w2_native_source && w2_native_idle) :
                  (rt_age>=10000UL && legacy_idle)) &&
                THERMIA_FC03_FIELD(native_semantic_current_selector_word)<5 && THERMIA_FC03_FIELD(native_semantic_desired_selector_word)<5;

              if (!selector_ok) {
                native_transition(4u /* SEMANTIC_ABORT_COUNTED */);
                if ((THERMIA_FC03_FIELD(native_semantic_descriptor)==1 || ((THERMIA_FC03_FIELD(native_semantic_descriptor)>=4 && THERMIA_FC03_FIELD(native_semantic_descriptor)<=18) || (THERMIA_FC03_FIELD(native_semantic_descriptor)==20 || THERMIA_FC03_FIELD(native_semantic_descriptor)==2 || THERMIA_FC03_FIELD(native_semantic_descriptor)==3 || THERMIA_FC03_FIELD(native_semantic_descriptor)==24 || THERMIA_FC03_FIELD(native_semantic_descriptor)==25))) &&
                  THERMIA_FC03_FIELD(w2_curve_desired_pending)) {
                  THERMIA_FC03_FIELD(w1_curve_armed)=false;
                  THERMIA_FC03_FIELD(w1_curve_selector_sent)=false;
                  THERMIA_FC03_FIELD(w1_curve_session_epoch)=0u;
                  THERMIA_FC03_FIELD(w2_curve_desired_pending)=false;
                  (void)0;
                  THERMIA_FC03_OBJECT(thermia_write_last_event).publish_state("W2 ABORT / selector prerequisites lost / no desired TX");
                }
                if (THERMIA_FC03_FIELD(native_semantic_page)==0x03E8 && THERMIA_FC03_FIELD(native_semantic_word)==0 && THERMIA_FC03_FIELD(write_config_synced))
                  ([&](){ if (!ha_oemw_value_pending(0x03E8u,0u)) THERMIA_FC03_OBJECT(thermia_write_heating_curve_target_control).publish_state(float(THERMIA_FC03_FIELD(native_heating_cache_words)[0])); }());
                if (THERMIA_FC03_FIELD(native_semantic_page)==0x0546 && THERMIA_FC03_FIELD(native_legacy_lifecycle_sync_valid)[2]) {
                  if (THERMIA_FC03_FIELD(native_cfg_mode_confirmed_mode)==1) ([&](){ if (!ha_oemw_value_pending(0x0546u,13u)) THERMIA_FC03_OBJECT(exp380_operation_mode_control).publish_state("Auto"); }());
                  else if (THERMIA_FC03_FIELD(native_cfg_mode_confirmed_mode)==2) ([&](){ if (!ha_oemw_value_pending(0x0546u,13u)) THERMIA_FC03_OBJECT(exp380_operation_mode_control).publish_state("Compressor"); }());
                }
                static const uint8_t idle430[17]={0x0F,0x03,0x0C,0,0,0,0,0,0,0,0,0,0,0,6,0x9D,0x76};
                ESP_LOGE("thermia_native_write","\033[31m[NATIVE_WRITE] ===== SELECTOR_ABORT state=%u page=%04X desired=%u legacyIdle=%u rtAge=%ums resyncDelta=%u dropDelta=%u NO_SETTING_TX=1 =====\033[0m",
                  unsigned(THERMIA_FC03_FIELD(native_transaction_state)[0]),unsigned(THERMIA_FC03_FIELD(native_semantic_page)),unsigned(desired),unsigned(legacy_idle),unsigned(rt_age),unsigned(resync_delta),unsigned(drop_delta));
                if (!send_fc03(idle430,sizeof(idle430),FC03Cleanup::success_only)) { write_stop("ABORTED / native TX owner refused response", "S92 guarded native send refused; no next stage"); return; } /* S92: owner already flushed */
              } else {
                uint16_t words430[6]={0,0,0,0,0,6};
                words430[THERMIA_FC03_FIELD(native_semantic_current_selector_word)] |= THERMIA_FC03_FIELD(native_semantic_current_selector_mask);
                if (desired && THERMIA_FC03_FIELD(native_transaction_state)[1]==1u &&
                    THERMIA_FC03_FIELD(wu11_user_descriptor_allowed)(THERMIA_FC03_FIELD(oemw_descriptor)) &&
                    THERMIA_FC03_FIELD(oemw_descriptor)==THERMIA_FC03_FIELD(native_semantic_descriptor) &&
                    ::thermia_clean::native_build_policy::user_parameter_control && THERMIA_FC03_FIELD(w2r20_heating_group_used) &&
                    ((THERMIA_FC03_FIELD(oemw_page)==0x0546u && THERMIA_FC03_FIELD(oemw_alert_register)==1800u && THERMIA_FC03_FIELD(oemw_read_register)==1802u) ||
                 (THERMIA_FC03_FIELD(oemw_page)!=0x0546u && THERMIA_FC03_FIELD(oemw_alert_register)==1801u && THERMIA_FC03_FIELD(oemw_read_register)==1803u)) &&
                    THERMIA_FC03_FIELD(oemw_alert_pending) && THERMIA_FC03_FIELD(oemw_read_pending)) {
                  // OEM Connect: alert bit requests the controller to poll
                  // the desired register page, current read bit follows
                  // standard native page refresh; no invented TX.
                  words430[THERMIA_FC03_FIELD(oemw_alert_register)==1801u?1u:0u] |= THERMIA_FC03_FIELD(oemw_alert_mask);
                } else if (desired) {
                  // All physical settings other than D1 and the
                  // user-armed exact D4 one-shot remain disallowed.
                  ESP_LOGE("thermia_oemw","[OEMW] UNOWNED_SELECTOR_DENIED NO_SETTING_TX");
                  return;
                }
                uint8_t frame430[17]={};
                const uint16_t crc430=::thermia_clean::read_transaction::WireMatch::encode_read_reply(frame430,6u,words430,crc16_modbus);
                do { if (private_diagnostics) { ESP_LOGE("thermia_native_write","\033[31m[NATIVE_WRITE] ===== %s_SELECTOR_TX page=%04X count=%u reg=%04X word=%u words=%04X,%04X,%04X,%04X,%04X,%04X crc=%04X =====\033[0m",
                  desired?"DESIRED":"CURRENT",unsigned(THERMIA_FC03_FIELD(native_semantic_page)),unsigned(THERMIA_FC03_FIELD(native_semantic_page_count)),
                  unsigned(THERMIA_FC03_FIELD(native_semantic_page)+THERMIA_FC03_FIELD(native_semantic_word)),unsigned(THERMIA_FC03_FIELD(native_semantic_word)),
                  unsigned(words430[0]),unsigned(words430[1]),unsigned(words430[2]),
                  unsigned(words430[3]),unsigned(words430[4]),unsigned(words430[5]),unsigned(crc430)); } } while (false);
                if (!send_fc03(frame430,sizeof(frame430),FC03Cleanup::success_only)) { write_stop("ABORTED / native TX owner refused response", "S92 guarded native send refused; no next stage"); return; } /* S92: owner already flushed */
                native_transition(9u /* SEMANTIC_SELECTOR_DELIVERED */, millis(), desired);
                if (desired) {
                  native_transition(24u /* OEM_ALERT_DELIVERED */); // alert actually delivered; wait controller FC03.
                  ESP_LOGW("thermia_oemw",
                    "[OEMW] ALERT_SENT reg=%04X desired=%u controllerFC03=WAIT owner=S92 SAME_TX_PATH",
                    unsigned(THERMIA_FC03_FIELD(oemw_page)+THERMIA_FC03_FIELD(oemw_word)),unsigned(THERMIA_FC03_FIELD(oemw_desired)));
                }
              }
            } else if ((THERMIA_FC03_FIELD(native_legacy_lifecycle_state)[0]==7 || THERMIA_FC03_FIELD(native_legacy_lifecycle_state)[0]==1) && (THERMIA_FC03_FIELD(native_legacy_lifecycle_state)[1]==0 || THERMIA_FC03_FIELD(native_legacy_lifecycle_state)[1]==7 || THERMIA_FC03_FIELD(native_legacy_lifecycle_state)[1]==5)) {
              // DHW_NATIVE v3 CURRENT-page refresh for 0x042E/count15.
              // Exact controlled change vs v2: do not wait for a spontaneous 042E FC16.
              // W1=0000 => no desired page advertised / no setting value transmitted.
              // W3 bit3 (0008) CURRENT refresh is now locally confirmed by DHW_NATIVE v4;
              // W1/W3 bit3 desired selector was locally confirmed by EXP377.
              const uint32_t rt_age=THERMIA_FC03_FIELD(write_runtime_enter_ms)?millis()-THERMIA_FC03_FIELD(write_runtime_enter_ms):0;
              const bool refresh_ok=native_legacy_refresh_ready();
              if (!refresh_ok) {
                if (!native_legacy_emit_idle()) return;
                ESP_LOGD("thermia_native_dhw","\033[38;5;130m[DHW_NATIVE] ===== CURRENT_REFRESH_DEFERRED state=%u runtimeAge=%ums idle0708=1 NO_SETTING_TX=1 =====\033[0m",
                  unsigned(THERMIA_FC03_FIELD(native_legacy_lifecycle_state)[0]),unsigned(rt_age));
              } else {

                const bool for_write=native_legacy_begin_current(0u);
                THERMIA_FC03_OBJECT(exp378_status).publish_state(for_write ?
                  "RUNNING / requested fresh current 042E page / wait controller FC16" :
                  "RUNNING / startup Hot Water synchronization / wait controller FC16 042E");
                do { if (private_diagnostics) { ESP_LOGE("thermia_native_dhw","\033[31m[DHW_NATIVE] ===== CURRENT_042E_REFRESH_TX_INTENT frame=0F030C0000000000000008000000067CB7 words=0000,0000,0000,0008,0000,0006 W1=0000 W3bit3=1 forWrite=%u NO_DESIRED_PAGE=1 NO_SETTING_VALUE_TX=1 RAWREQ=%s =====\033[0m",
                  unsigned(for_write),raw325); } } while (false);
                if (!native_legacy_emit_0708(0u,0u)) return;
                ESP_LOGE("thermia_native_dhw","\033[31m[DHW_NATIVE] ===== CURRENT_042E_REFRESH_TX_EXECUTED DE=LOW wait=controller_FC16_042E_15 semanticSettingTX=DISABLED =====\033[0m");
              }
            } else if (THERMIA_FC03_FIELD(native_legacy_lifecycle_state)[0]==2) {
              // DHW_NATIVE desired-page selector for 0x042E/count15.
              // W1/W3 bit3 (0x0008) desired-page selector is locally proven
              // on this XTR M by EXP377/DHW_NATIVE.

              const uint32_t cache_age=native_legacy_cached_age(0u,millis());
              if (!native_legacy_selector_ready(0u,cache_age)) {
                native_legacy_disable(0u);
                if (THERMIA_FC03_FIELD(native_legacy_lifecycle_sync_valid)[0]) {
                  ([&](){ if (!ha_oemw_value_pending(0x042Eu,0u)) THERMIA_FC03_OBJECT(exp378_sww_enabled_control).publish_state(THERMIA_FC03_FIELD(native_current_042e_confirmed_words)[0]==1); }());
                  if (THERMIA_FC03_FIELD(native_current_042e_confirmed_words)[1]==0) ([&](){ if (!ha_oemw_value_pending(0x042Eu,1u)) THERMIA_FC03_OBJECT(exp378_sww_mode_control).publish_state("Comfort"); }());
                  else if (THERMIA_FC03_FIELD(native_current_042e_confirmed_words)[1]==1) ([&](){ if (!ha_oemw_value_pending(0x042Eu,1u)) THERMIA_FC03_OBJECT(exp378_sww_mode_control).publish_state("Eco"); }());
                  else if (THERMIA_FC03_FIELD(native_current_042e_confirmed_words)[1]==2) ([&](){ if (!ha_oemw_value_pending(0x042Eu,1u)) THERMIA_FC03_OBJECT(exp378_sww_mode_control).publish_state("Away"); }());
                }
                THERMIA_FC03_OBJECT(exp378_status).publish_state("COMPLETE / INCONCLUSIVE / selector guard failed / DHW_NATIVE disabled");
                ESP_LOGE("thermia_native_dhw","\033[31m[DHW_NATIVE] ===== SELECTOR_REFUSED cacheAge=%ums writeState=%u dirtyMask=%04X NO_TX DHW_NATIVE_DISABLED =====\033[0m",
                  unsigned(cache_age),unsigned(THERMIA_FC03_FIELD(write_write_state)),unsigned(THERMIA_FC03_FIELD(write_dirty_mask)));
                if (!native_legacy_emit_idle()) return;
              } else {
                native_legacy_begin_selector(0u);
                do { if (private_diagnostics) { ESP_LOGE("thermia_native_dhw","\033[31m[DHW_NATIVE] ===== 0708_SELECTOR_TX_INTENT page=042E count=15 frame=0F030C0000000800000008000000061B77 words=0000,0008,0000,0008,0000,0006 reg=%04X word=%u original=%u target=%u cacheAge=%ums RAWREQ=%s =====\033[0m",
                  unsigned(0x042E + THERMIA_FC03_FIELD(native_legacy_target_word)[0]),unsigned(THERMIA_FC03_FIELD(native_legacy_target_word)[0]),unsigned(THERMIA_FC03_FIELD(native_legacy_original_value)[0]),unsigned(THERMIA_FC03_FIELD(native_legacy_target_value)[0]),unsigned(cache_age),raw325); } } while (false);
                if (!native_legacy_emit_0708(0u,1u)) return;
                ESP_LOGE("thermia_native_dhw","\033[31m[DHW_NATIVE] ===== 0708_SELECTOR_TX_EXECUTED DE=LOW wait=FC03_042E_15 NO_RETRY =====\033[0m");
              }

            } else if ((THERMIA_FC03_FIELD(native_legacy_lifecycle_state)[1]==7 || THERMIA_FC03_FIELD(native_legacy_lifecycle_state)[1]==1) && (THERMIA_FC03_FIELD(native_legacy_lifecycle_state)[0]==0 || THERMIA_FC03_FIELD(native_legacy_lifecycle_state)[0]==5)) {
              // COOLING_NATIVE CURRENT-page refresh hypothesis for 0x0442/count13.
              // W1=0000: no desired page; W3 bit4=0010 is the only new selector variable.
              const uint32_t rt_age=THERMIA_FC03_FIELD(write_runtime_enter_ms)?millis()-THERMIA_FC03_FIELD(write_runtime_enter_ms):0;
              const bool refresh_ok=native_legacy_refresh_ready() &&
                THERMIA_FC03_FIELD(native_legacy_lifecycle_state)[0]!=1 && THERMIA_FC03_FIELD(native_legacy_lifecycle_state)[0]!=2 &&
                THERMIA_FC03_FIELD(native_legacy_lifecycle_state)[0]!=3 && THERMIA_FC03_FIELD(native_legacy_lifecycle_state)[0]!=4 &&
                THERMIA_FC03_FIELD(native_legacy_lifecycle_state)[0]!=6;
              if (!refresh_ok) {
                if (!native_legacy_emit_idle()) return;
                ESP_LOGE("thermia_native_cooling","\033[38;5;130m[COOLING_NATIVE] ===== CURRENT_REFRESH_DEFERRED state=%u runtimeAge=%ums NO_SETTING_TX=1 =====\033[0m",unsigned(THERMIA_FC03_FIELD(native_legacy_lifecycle_state)[1]),unsigned(rt_age));
              } else {

                const bool for_write=native_legacy_begin_current(1u);
                THERMIA_FC03_OBJECT(exp379_status).publish_state(for_write ?
                  "RUNNING / requested fresh current 0442 page / wait controller FC16" :
                  "RUNNING / startup cooling synchronization / test W3 bit4 -> 0442");
                do { if (private_diagnostics) { ESP_LOGE("thermia_native_cooling","\033[31m[COOLING_NATIVE] ===== CURRENT_0442_REFRESH_TX_INTENT frame=0F030C0000000000000010000000065CB5 words=0000,0000,0000,0010,0000,0006 W1=0000 W3bit4=1 forWrite=%u selectorMapping=HYPOTHESIS NO_SETTING_VALUE_TX=1 RAWREQ=%s =====\033[0m",unsigned(for_write),raw325); } } while (false);
                if (!native_legacy_emit_0708(1u,0u)) return;
                ESP_LOGE("thermia_native_cooling","\033[31m[COOLING_NATIVE] ===== CURRENT_0442_REFRESH_TX_EXECUTED DE=LOW wait=controller_FC16_0442_13 semanticSettingTX=DISABLED =====\033[0m");
              }
            } else if (THERMIA_FC03_FIELD(native_legacy_lifecycle_state)[1]==2 && (THERMIA_FC03_FIELD(native_legacy_lifecycle_state)[0]==0 || THERMIA_FC03_FIELD(native_legacy_lifecycle_state)[0]==5)) {

              const uint32_t cache_age=native_legacy_cached_age(1u,millis());
              if (!native_legacy_selector_ready(1u,cache_age)) {
                const uint8_t tw=THERMIA_FC03_FIELD(native_legacy_target_word)[1];
                const uint16_t target=THERMIA_FC03_FIELD(native_legacy_target_value)[1];
                const uint16_t bit=(tw<16)?uint16_t(1u<<tw):0;

                if (bit!=0) {
                  if (THERMIA_FC03_FIELD(native_cfg_cooling_dirty_mask)==0) THERMIA_FC03_FIELD(native_legacy_lifecycle_queue_ms)[1]=millis();
                  THERMIA_FC03_FIELD(native_cfg_cooling_dirty_mask)|=bit;
                }

                THERMIA_FC03_FIELD(native_legacy_lifecycle_state)[1]=0;
                THERMIA_FC03_FIELD(native_cfg_cooling_refresh_for_write)=false;
                THERMIA_FC03_FIELD(native_cfg_cooling_arm_ms)=0;
                THERMIA_FC03_FIELD(native_legacy_selector_ms)[1]=0;
                THERMIA_FC03_FIELD(native_legacy_desired_ms)[1]=0;
                THERMIA_FC03_FIELD(native_cfg_cooling_cache_ms)=0;
                THERMIA_FC03_FIELD(native_cfg_cooling_semantic_responses)=0;

                THERMIA_FC03_OBJECT(exp379_status).publish_state("QUEUED / EXP390 cooling deferred / fresh 0442 required after production writer idle");
                ESP_LOGE("thermia_native_cooling","\033[38;5;130m[EXP390] ===== SELECTOR_DEFERRED_REQUEUED reg=%04X word=%u target=%u cacheAge=%ums writeState=%u prodDirty=%04X requeuedMask=%04X NO_SEMANTIC_TX=1 FRESH_0442_REQUIRED=1 =====\033[0m",
                  unsigned(0x0442 + tw),unsigned(tw),unsigned(target),unsigned(cache_age),
                  unsigned(THERMIA_FC03_FIELD(write_write_state)),unsigned(THERMIA_FC03_FIELD(write_dirty_mask)),unsigned(THERMIA_FC03_FIELD(native_cfg_cooling_dirty_mask)));

                if (!native_legacy_emit_idle()) return;
              } else {
                native_legacy_begin_selector(1u);
                do { if (private_diagnostics) { ESP_LOGE("thermia_native_cooling","\033[31m[COOLING_NATIVE] ===== 0708_SELECTOR_TX_INTENT page=0442 count=13 frame=0F030C0000001000000010000000069175 words=0000,0010,0000,0010,0000,0006 reg=%04X word=%u original=%u target=%u cacheAge=%ums selectorMapping=HYPOTHESIS RAWREQ=%s =====\033[0m",
                  unsigned(0x0442 + THERMIA_FC03_FIELD(native_legacy_target_word)[1]),unsigned(THERMIA_FC03_FIELD(native_legacy_target_word)[1]),unsigned(THERMIA_FC03_FIELD(native_legacy_original_value)[1]),unsigned(THERMIA_FC03_FIELD(native_legacy_target_value)[1]),unsigned(cache_age),raw325); } } while (false);
                if (!native_legacy_emit_0708(1u,1u)) return;
                ESP_LOGE("thermia_native_cooling","\033[31m[COOLING_NATIVE] ===== 0708_SELECTOR_TX_EXECUTED DE=LOW wait=FC03_0442_13 NO_RETRY =====\033[0m");
              }
            } else if ((THERMIA_FC03_FIELD(native_legacy_lifecycle_state)[2]==7 || THERMIA_FC03_FIELD(native_legacy_lifecycle_state)[2]==1) &&
                       (THERMIA_FC03_FIELD(native_legacy_lifecycle_state)[0]==0 || THERMIA_FC03_FIELD(native_legacy_lifecycle_state)[0]==5) &&
                       (THERMIA_FC03_FIELD(native_legacy_lifecycle_state)[1]==0 || THERMIA_FC03_FIELD(native_legacy_lifecycle_state)[1]==5)) {
              // OPERATION_NATIVE CURRENT page request for 0x0546/count20.
              // 32-page bitmap model: 0x0546 is first page in high half.
              // CURRENT bitmap = W2:W3, therefore W2 bit0; W0/W1 is desired bitmap.
              const uint32_t rt_age=THERMIA_FC03_FIELD(write_runtime_enter_ms)?millis()-THERMIA_FC03_FIELD(write_runtime_enter_ms):0;
              const bool refresh_ok=native_legacy_refresh_ready();
              if (!refresh_ok) {
                if (!native_legacy_emit_idle()) return;
                ESP_LOGE("thermia_native_operation","\033[38;5;130m[OPERATION_NATIVE] ===== CURRENT_REFRESH_DEFERRED state=%u runtimeAge=%ums NO_SETTING_TX=1 =====\033[0m",
                  unsigned(THERMIA_FC03_FIELD(native_legacy_lifecycle_state)[2]),unsigned(rt_age));
              } else {

                const bool for_write=native_legacy_begin_current(2u);
                THERMIA_FC03_OBJECT(exp380_status).publish_state(for_write ?
                  "RUNNING / requested fresh current 0546 page / wait controller FC16" :
                  "RUNNING / startup Operation Mode synchronization / wait controller FC16 0546");
                do { if (private_diagnostics) { ESP_LOGE("thermia_native_operation","\033[31m[OPERATION_NATIVE] ===== CURRENT_0546_REFRESH_TX_INTENT frame=0F030C0000000000010000000000068DB6 words=0000,0000,0001,0000,0000,0006 W2bit0=1 forWrite=%u NO_DESIRED_PAGE=1 NO_SETTING_VALUE_TX=1 RAWREQ=%s =====\033[0m",
                  unsigned(for_write),raw325); } } while (false);
                if (!native_legacy_emit_0708(2u,0u)) return;
                ESP_LOGE("thermia_native_operation","\033[31m[OPERATION_NATIVE] ===== CURRENT_0546_REFRESH_TX_EXECUTED DE=LOW wait=controller_FC16_0546_20 semanticSettingTX=DISABLED =====\033[0m");
              }
            } else if (THERMIA_FC03_FIELD(native_legacy_lifecycle_state)[2]==2 &&
                       (THERMIA_FC03_FIELD(native_legacy_lifecycle_state)[0]==0 || THERMIA_FC03_FIELD(native_legacy_lifecycle_state)[0]==5) &&
                       (THERMIA_FC03_FIELD(native_legacy_lifecycle_state)[1]==0 || THERMIA_FC03_FIELD(native_legacy_lifecycle_state)[1]==5)) {
              // Desired selector mirrors high-half page bit in W0 and CURRENT/PUSH in W2.

              const uint32_t cache_age=native_legacy_cached_age(2u,millis());
              if (!native_legacy_selector_ready(2u,cache_age)) {
                native_legacy_disable(2u);
                if (THERMIA_FC03_FIELD(native_legacy_lifecycle_sync_valid)[2]) {
                  if (THERMIA_FC03_FIELD(native_cfg_mode_confirmed_mode)==0) ([&](){ if (!ha_oemw_value_pending(0x0546u,13u)) THERMIA_FC03_OBJECT(exp380_operation_mode_control).publish_state("Off"); }());
                  else if (THERMIA_FC03_FIELD(native_cfg_mode_confirmed_mode)==1) ([&](){ if (!ha_oemw_value_pending(0x0546u,13u)) THERMIA_FC03_OBJECT(exp380_operation_mode_control).publish_state("Auto"); }());
                  else if (THERMIA_FC03_FIELD(native_cfg_mode_confirmed_mode)==2) ([&](){ if (!ha_oemw_value_pending(0x0546u,13u)) THERMIA_FC03_OBJECT(exp380_operation_mode_control).publish_state("Compressor"); }());
                  else if (THERMIA_FC03_FIELD(native_cfg_mode_confirmed_mode)==3) ([&](){ if (!ha_oemw_value_pending(0x0546u,13u)) THERMIA_FC03_OBJECT(exp380_operation_mode_control).publish_state("Auxiliary Heater"); }());
                  else if (THERMIA_FC03_FIELD(native_cfg_mode_confirmed_mode)==4) ([&](){ if (!ha_oemw_value_pending(0x0546u,13u)) THERMIA_FC03_OBJECT(exp380_operation_mode_control).publish_state("Hot Water"); }());
                }
                THERMIA_FC03_OBJECT(exp380_status).publish_state("COMPLETE / INCONCLUSIVE / selector guard failed / OPERATION_NATIVE disabled");
                ESP_LOGE("thermia_native_operation","\033[31m[OPERATION_NATIVE] ===== SELECTOR_REFUSED cacheAge=%ums writeState=%u prodDirty=%04X NO_TX OPERATION_NATIVE_DISABLED =====\033[0m",
                  unsigned(cache_age),unsigned(THERMIA_FC03_FIELD(write_write_state)),unsigned(THERMIA_FC03_FIELD(write_dirty_mask)));
                if (!native_legacy_emit_idle()) return;
              } else {
                native_legacy_begin_selector(2u);
                do { if (private_diagnostics) { ESP_LOGE(THERMIA_FC03_FIELD(native_legacy_target_word)[2]==19 ? "thermia_native_optional" : "thermia_native_operation","\033[31m[OPTIONAL_CONFIG] ===== 0708_SELECTOR_TX_INTENT page=0546 count=20 frame=0F030C000100000001000000000006894A reg=%04X word=%u original=%u target=%u cacheAge=%ums RAWREQ=%s =====\033[0m",
                  unsigned(0x0546+THERMIA_FC03_FIELD(native_legacy_target_word)[2]),unsigned(THERMIA_FC03_FIELD(native_legacy_target_word)[2]),unsigned(THERMIA_FC03_FIELD(native_legacy_original_value)[2]),unsigned(THERMIA_FC03_FIELD(native_legacy_target_value)[2]),unsigned(cache_age),raw325); } } while (false);
                if (!native_legacy_emit_0708(2u,1u)) return;
                ESP_LOGE("thermia_native_operation","\033[31m[OPERATION_NATIVE] ===== 0708_SELECTOR_TX_EXECUTED DE=LOW wait=FC03_0546_20 NO_RETRY =====\033[0m");
              }
            } else if (ws==1) {
              // Existing proven semantic selector retained; NOT part of Thermia Write.
              static const uint8_t select03e8[17]={
                0x0F,0x03,0x0C,
                0x00,0x00, 0x00,0x01, 0x00,0x00,
                0x00,0x01, 0x00,0x00, 0x00,0x06,
                0xAD,0x26
              };
              THERMIA_FC03_FIELD(write_selector_ms)=millis();
              THERMIA_FC03_FIELD(write_write_state)=2;
              const uint16_t selector_vals[14]={THERMIA_FC03_FIELD(native_heating_cache_words)[0],THERMIA_FC03_FIELD(native_heating_cache_words)[1],THERMIA_FC03_FIELD(native_heating_cache_words)[2],THERMIA_FC03_FIELD(native_heating_cache_words)[3],THERMIA_FC03_FIELD(native_heating_cache_words)[4],THERMIA_FC03_FIELD(native_heating_cache_words)[5],THERMIA_FC03_FIELD(native_heating_cache_words)[6],THERMIA_FC03_FIELD(native_heating_cache_words)[7],THERMIA_FC03_FIELD(native_heating_cache_words)[8],THERMIA_FC03_FIELD(native_heating_cache_words)[9],THERMIA_FC03_FIELD(native_heating_cache_words)[10],THERMIA_FC03_FIELD(native_heating_cache_words)[11],THERMIA_FC03_FIELD(native_heating_cache_words)[12],THERMIA_FC03_FIELD(native_heating_cache_words)[13]};
              const uint8_t selector_wi=THERMIA_FC03_FIELD(write_write_word_index);
              do { if (private_diagnostics) { ESP_LOGE("thermia_write","\033[31m[WRITE] ===== 0708_SELECTOR_TX_INTENT phase=%s n=%u reg=%04X word=%u frame=0F030C000000010000000100000006AD26 words=0000,0001,0000,0001,0000,0006 selectedCurrent=%u selectedTarget=%u semanticResponses=%u RAWREQ=%s =====\033[0m",
                "WRITE",unsigned(THERMIA_FC03_FIELD(write_runtime_0708_reply_count)),unsigned(THERMIA_FC03_FIELD(write_write_register)),unsigned(selector_wi),
                unsigned(selector_vals[selector_wi]),unsigned(THERMIA_FC03_FIELD(write_target_value)),
                unsigned(THERMIA_FC03_FIELD(write_semantic_response_count)),raw325); } } while (false);
              if (!send_fc03(select03e8,sizeof(select03e8),FC03Cleanup::success_only)) { write_stop("ABORTED / native TX owner refused response", "S92 guarded native send refused; no next stage"); return; } /* S92: owner already flushed */
              ESP_LOGE("thermia_write","\033[31m[WRITE] ===== 0708_SELECTOR_TX_EXECUTED phase=%s DE=LOW wait=FC03_03E8_14 =====\033[0m",
                "WRITE");
            } else if (ws==5) {
              // Thermia Write active action: request only a fresh CURRENT
              // 03E8 page. W1=0 => no desired-page pull advertised.
              static const uint8_t refresh03e8[17]={
                0x0F,0x03,0x0C,
                0x00,0x00, 0x00,0x00, 0x00,0x00,
                0x00,0x01, 0x00,0x00, 0x00,0x06,
                0xA0,0xB6
              };
              do { if (private_diagnostics) { ESP_LOGE("thermia_write","\033[31m[WRITE] ===== REFRESH_0708_TX_INTENT refreshNo=%u frame=0F030C000000000000000100000006A0B6 words=0000,0000,0000,0001,0000,0006 evidence=GENUINE_DCM_PUSH_BITMAP_STRONGLY_SUPPORTED localXTR=NOT_YET_PROVEN W1=0000 W3bit0=1 selectedTarget=%u RAWREQ=%s =====\033[0m",
                unsigned(THERMIA_FC03_FIELD(write_refresh_request_count))+1U,unsigned(THERMIA_FC03_FIELD(write_target_value)),raw325); } } while (false);
              const bool current_refresh_sent=send_fc03(refresh03e8,sizeof(refresh03e8),FC03Cleanup::always);
              if (!current_refresh_sent) {
                THERMIA_FC03_FIELD(write_refresh_request_ms)=0;
                write_stop("ABORTED / CURRENT refresh owner denied TX", "FC03 CURRENT request refused; no refresh credit");
                return;
              }
              THERMIA_FC03_FIELD(write_refresh_request_ms)=millis();
              THERMIA_FC03_FIELD(write_refresh_request_count)++;

              THERMIA_FC03_FIELD(write_write_state)=6;
              ESP_LOGE("thermia_write","\033[31m[WRITE] ===== REFRESH_0708_TX_EXECUTED DE=LOW wait=controller_FC16_03E8_14 NO_SEMANTIC_PAGE_TX=1 =====\033[0m");
            } else if (ws==7 && THERMIA_FC03_FIELD(write_delayed_refresh_pending)) {
              // EXP387 controlled change: the previous 30 s pre-TX wait may
              // expire simply because persistent-runtime 0708 requests are sparse.
              // Re-arm ONLY on a genuine controller 0708 request, and only by
              // sending the already-used CURRENT-page refresh selector. No desired
              // page/value is transmitted here.
              static const uint8_t delayed_refresh03e8[17]={
                0x0F,0x03,0x0C,
                0x00,0x00, 0x00,0x00, 0x00,0x00,
                0x00,0x01, 0x00,0x00, 0x00,0x06,
                0xA0,0xB6
              };
              do { if (private_diagnostics) { ESP_LOGE("thermia_write","\033[31m[WRITE] ===== EXP387_DELAYED_0708_REARM refreshNo=%u reg=%04X word=%u target=%u frame=0F030C000000000000000100000006A0B6 W1=0000 W3bit0=1 NO_SETTING_VALUE_TX=1 RAWREQ=%s =====\033[0m",
                unsigned(THERMIA_FC03_FIELD(write_refresh_request_count))+1U,unsigned(THERMIA_FC03_FIELD(write_write_register)),unsigned(THERMIA_FC03_FIELD(write_write_word_index)),unsigned(THERMIA_FC03_FIELD(write_target_value)),raw325); } } while (false);
              const bool delayed_refresh_sent=send_fc03(delayed_refresh03e8,sizeof(delayed_refresh03e8),FC03Cleanup::always);
              if (!delayed_refresh_sent) {
                THERMIA_FC03_FIELD(write_delayed_refresh_pending)=false;
                THERMIA_FC03_FIELD(write_refresh_request_ms)=0;
                write_stop("ABORTED / delayed CURRENT refresh owner denied TX", "FC03 delayed CURRENT request refused; no refresh credit");
                return;
              }
              THERMIA_FC03_FIELD(write_delayed_refresh_pending)=false;
              THERMIA_FC03_FIELD(write_refresh_request_ms)=millis();
              THERMIA_FC03_FIELD(write_refresh_request_count)++;

              THERMIA_FC03_FIELD(write_write_state)=6;
              THERMIA_FC03_OBJECT(thermia_write_status).publish_state("RUNNING / delayed 0708 arrived / fresh 03E8 requested / no setting TX");
              THERMIA_FC03_OBJECT(thermia_write_last_event).publish_state("EXP387_DELAYED_0708_REARM: request fresh authoritative 03E8 before semantic write");
              ESP_LOGE("thermia_write","\033[31m[WRITE] ===== EXP387_DELAYED_0708_REARM_TX_EXECUTED DE=LOW wait=controller_FC16_03E8_14 semanticSettingTX=DISABLED =====\033[0m");
            } else if (ws==6 || ws==7 || ws==8) {
              static const uint8_t idle0708_wait[17]={
                0x0F,0x03,0x0C,
                0x00,0x00, 0x00,0x00, 0x00,0x00,
                0x00,0x00, 0x00,0x00, 0x00,0x06,
                0x9D,0x76
              };
              do { if (private_diagnostics) { ESP_LOGE("thermia_write","\033[38;5;130m[WRITE] ===== RUNTIME_0708_IDLE_WHILE_REFRESH_STATE writeState=%u n=%u frame=0F030C0000000000000000000000069D76 =====\033[0m",
                unsigned(ws),unsigned(THERMIA_FC03_FIELD(write_runtime_0708_reply_count))); } } while (false);
              if (!send_fc03(idle0708_wait,sizeof(idle0708_wait),FC03Cleanup::success_only)) { write_stop("ABORTED / native TX owner refused response", "S92 guarded native send refused; no next stage"); return; } /* S92: owner already flushed */
            } else if (ws==0 || ws==4) {
              // Retired one-page M3 selector was permanently
              // disabled (m3_eligible=false). Keep stale manual
              // arm revocation, then respond with the existing
              // OEM idle words through the sole S92 TX owner.
              if (THERMIA_FC03_FIELD(main01_m3_refresh_armed_ms)!=0) {
                THERMIA_FC03_FIELD(main01_m3_refresh_armed_ms)=0;
                THERMIA_FC03_FIELD(main01_m3_refresh_session_epoch)=0;
                THERMIA_FC03_FIELD(main01_refresh_last_result)="EXPIRED / SUPERSEDED / NO TX";
                ESP_LOGE("main01_m3","[M3] RETIRED_ONE_PAGE_ARM_CLEARED NO_TX DE_LOW");
              }
                static const uint8_t idle0708[17]={
                  0x0F,0x03,0x0C,
                  0x00,0x00, 0x00,0x00, 0x00,0x00,
                  0x00,0x00, 0x00,0x00, 0x00,0x06,
                  0x9D,0x76
                };
                do { if (private_diagnostics) { ESP_LOGE("thermia_write","\033[31m[WRITE] ===== RUNTIME_0708_IDLE_TX_INTENT n=%u frame=0F030C0000000000000000000000069D76 words=0000,0000,0000,0000,0000,0006 writeState=%u configSynced=%u RAWREQ=%s =====\033[0m",
                  unsigned(THERMIA_FC03_FIELD(write_runtime_0708_reply_count)),unsigned(ws),unsigned(THERMIA_FC03_FIELD(write_config_synced)),raw325); } } while (false);
                if (!send_fc03(idle0708,sizeof(idle0708),FC03Cleanup::success_only)) { write_stop("ABORTED / native TX owner refused response", "S92 guarded native send refused; no next stage"); return; } /* S92: owner already flushed */
                THERMIA_RUNTIME_TRACE_E("thermia_write","\033[31m[WRITE] ===== RUNTIME_0708_IDLE_TX_EXECUTED n=%u DE=LOW =====\033[0m",
                  unsigned(THERMIA_FC03_FIELD(write_runtime_0708_reply_count)));
            } else {
              do { if (private_diagnostics) { ESP_LOGE("thermia_write","\033[31m[WRITE] ===== ABORT 0708 arrived during semantic wait state=%u NO_TX RAW=%s =====\033[0m",
                unsigned(ws),raw325); } else { ESP_LOGW("cm930_beta", "Protocol guard or timeout event (private details withheld); inspect Native Session and Recovery Status"); } } while (false);
              write_stop("COMPLETE / INCONCLUSIVE / 0708 repeated during semantic wait",
                          "unexpected mailbox poll while waiting desired-page pull/republish");
            }
          } else if (st==0x042E && ct==15 && THERMIA_FC03_FIELD(native_legacy_lifecycle_state)[0]==3) {
            const uint32_t cache_age=native_legacy_cached_age(0u,now_ms);
            if (!native_legacy_desired_ready(0u,cache_age)) {
              native_legacy_disable(0u);
              if (THERMIA_FC03_FIELD(native_legacy_lifecycle_sync_valid)[0]) {
                ([&](){ if (!ha_oemw_value_pending(0x042Eu,0u)) THERMIA_FC03_OBJECT(exp378_sww_enabled_control).publish_state(THERMIA_FC03_FIELD(native_current_042e_confirmed_words)[0]==1); }());
                if (THERMIA_FC03_FIELD(native_current_042e_confirmed_words)[1]==0) ([&](){ if (!ha_oemw_value_pending(0x042Eu,1u)) THERMIA_FC03_OBJECT(exp378_sww_mode_control).publish_state("Comfort"); }());
                else if (THERMIA_FC03_FIELD(native_current_042e_confirmed_words)[1]==1) ([&](){ if (!ha_oemw_value_pending(0x042Eu,1u)) THERMIA_FC03_OBJECT(exp378_sww_mode_control).publish_state("Eco"); }());
                else if (THERMIA_FC03_FIELD(native_current_042e_confirmed_words)[1]==2) ([&](){ if (!ha_oemw_value_pending(0x042Eu,1u)) THERMIA_FC03_OBJECT(exp378_sww_mode_control).publish_state("Away"); }());
              }
              THERMIA_FC03_OBJECT(exp378_status).publish_state("COMPLETE / INCONCLUSIVE / desired-page guard failed / DHW_NATIVE disabled");
              ESP_LOGE("thermia_native_dhw","\033[31m[DHW_NATIVE] ===== DESIRED_PAGE_REFUSED page=042E cacheAge=%ums semanticResponses=%u writeState=%u dirtyMask=%04X NO_TX =====\033[0m",
                unsigned(cache_age),unsigned(THERMIA_FC03_FIELD(native_cfg_dhw_semantic_responses)),unsigned(THERMIA_FC03_FIELD(write_write_state)),unsigned(THERMIA_FC03_FIELD(write_dirty_mask)));
            } else {
              const uint8_t tw=THERMIA_FC03_FIELD(native_legacy_target_word)[0];
              uint8_t rsp[35]={0};
              char rsphex[88]={0};
              uint16_t original=0, crc=0;
              const size_t rsp_len=native_legacy_build_desired(0u,
                rsp,sizeof(rsp),original,crc,rsphex,sizeof(rsphex));
              if (rsp_len==0) {
                native_legacy_disable(0u);
                THERMIA_FC03_OBJECT(exp378_status).publish_state("COMPLETE / INCONCLUSIVE / NATIVE_PAGE_TX generic build failed / DHW_NATIVE disabled");
                ESP_LOGE("thermia_native_page_tx","\033[31m[NATIVE_PAGE_TX] ===== GENERIC_BUILD_FAILED page=042E count=15 word=%u NO_TX =====\033[0m",unsigned(tw));
                return;
              }
              native_legacy_begin_desired(0u);
              do { if (private_diagnostics) { ESP_LOGE("thermia_native_dhw","\033[31m[DHW_NATIVE] ===== DESIRED_PAGE_TX_INTENT page=042E count=15 reg=%04X word=%u original=%u desired=%u deltaWords=1 semanticResponseThisTx=%u/1 crc=%04X frame=%s RAWREQ=%s =====\033[0m",
                unsigned(0x042E + tw),unsigned(tw),unsigned(original),unsigned(THERMIA_FC03_FIELD(native_legacy_target_value)[0]),unsigned(THERMIA_FC03_FIELD(native_cfg_dhw_semantic_responses)),unsigned(crc),rsphex,raw325); } } while (false);
              if (!native_page_tx_tx_desired_page(rsp,rsp_len,0x042E,15)) return;
              ESP_LOGE("thermia_native_dhw","\033[31m[DHW_NATIVE] ===== DESIRED_PAGE_TX_EXECUTED page=042E reg=%04X word=%u desired=%u DE=LOW wait=FC16_042E_15_REPUBLISH =====\033[0m",
                unsigned(0x042E + tw),unsigned(tw),unsigned(THERMIA_FC03_FIELD(native_legacy_target_value)[0]));
            }


          } else if((THERMIA_FC03_FIELD(oemw_descriptor)==22u || THERMIA_FC03_FIELD(oemw_descriptor)==23u) &&
                    THERMIA_FC03_FIELD(native_transaction_state)[1]==2u && st==THERMIA_FC03_FIELD(oemw_page) && ct==33u) {
            const uint32_t n=millis();
            const bool editor42=THERMIA_FC03_FIELD(oemw_descriptor)==23u;
            const bool cal32_page_send_guard=[&]()->bool {
              const uint32_t t=millis();
              const unsigned sel=THERMIA_FC03_FIELD(cal32_selected);
              if(sel<=8u || sel>32u || !THERMIA_FC03_FIELD(cal32_batch_active) ||
                 THERMIA_FC03_FIELD(w2r56_batch_active) || THERMIA_FC03_FIELD(cal32_batch_count)==0u ||
                 THERMIA_FC03_FIELD(cal32_batch_count)>5u || THERMIA_FC03_FIELD(cal32_batch_index)>=THERMIA_FC03_FIELD(cal32_batch_count) ||
                 !THERMIA_FC03_FIELD(cal32_batch_wait) || THERMIA_FC03_FIELD(cal32_batch_sends)>=5u ||
                 THERMIA_FC03_FIELD(cal32_batch_epoch)!=THERMIA_FC03_FIELD(write_arm_ms) ||
                 THERMIA_FC03_FIELD(cal32_source_epoch)!=THERMIA_FC03_FIELD(write_arm_ms) ||
                 !THERMIA_FC03_FIELD(cal32_loaded) || !THERMIA_FC03_FIELD(cal32_programmed) || THERMIA_FC03_FIELD(cal32_mode)!=1u ||
                 !THERMIA_FC03_FIELD(cal32_source_ms) || uint32_t(t-THERMIA_FC03_FIELD(cal32_source_ms))>=300000u ||
                 uint32_t(t-THERMIA_FC03_FIELD(cal32_batch_started_ms))>300000u ||
                 !THERMIA_FC03_FIELD(cal32_batch_step_ms) || uint32_t(t-THERMIA_FC03_FIELD(cal32_batch_step_ms))>60000u ||
                 THERMIA_FC03_FIELD(oemw_descriptor)!=23u || THERMIA_FC03_FIELD(oemw_count)!=33u ||
                 THERMIA_FC03_FIELD(oemw_epoch)!=THERMIA_FC03_FIELD(write_arm_ms) || THERMIA_FC03_FIELD(oemw_physical_attempts)!=0u)
                return false;
              const unsigned domain=(sel-1u)/8u,prog=(sel-1u)%8u+1u;
              const unsigned base=(domain==1u?0x05BCu:(domain==2u?0x061Eu:0x0680u))+12u*(prog-1u);
              static const unsigned off[5]={1u,2u,6u,7u,11u};
              const unsigned f=THERMIA_FC03_FIELD(cal32_batch_order)[THERMIA_FC03_FIELD(cal32_batch_index)];
              if(f>=5u || base+off[f]!=unsigned(st+THERMIA_FC03_FIELD(oemw_word)) ||
                 st!=THERMIA_FC03_FIELD(oemw_page) || THERMIA_FC03_FIELD(oemw_original)==THERMIA_FC03_FIELD(oemw_desired) ||
                 THERMIA_FC03_FIELD(oemw_desired)!=THERMIA_FC03_FIELD(cal32_batch_target)[f])return false;
              for(unsigned k=0;k<5u;k++)
                if(THERMIA_FC03_FIELD(cal32_stage)[k]!=THERMIA_FC03_FIELD(cal32_batch_target)[k])return false;
              return THERMIA_FC03_FIELD(oemw_alert_mask)==uint16_t(2u<<((st-0x055Au)/33u)) &&
                     THERMIA_FC03_FIELD(oemw_read_mask)==THERMIA_FC03_FIELD(oemw_alert_mask);
            }();
            const bool svc25_delete_page_guard=[&]()->bool {
              const uint32_t now=n,epoch=THERMIA_FC03_FIELD(write_arm_ms);
              const unsigned p=THERMIA_FC03_FIELD(svc22_delete_slot);
              if(!THERMIA_FC03_FIELD(svc22_delete_pending) || THERMIA_FC03_FIELD(svc25_delete_phase)!=1u || p<1u || p>32u ||
                 p!=THERMIA_FC03_FIELD(cal32_selected) || THERMIA_FC03_FIELD(svc22_delete_epoch)!=epoch || !THERMIA_FC03_FIELD(cal26_step_ms) ||
                 uint32_t(now-THERMIA_FC03_FIELD(cal26_step_ms))>=60000u || THERMIA_FC03_FIELD(cal26_sends)>=2u ||
                 THERMIA_FC03_FIELD(oemw_descriptor)!=23u || THERMIA_FC03_FIELD(native_semantic_descriptor)!=23u || THERMIA_FC03_FIELD(oemw_count)!=33u ||
                 THERMIA_FC03_FIELD(oemw_word)>=33u || THERMIA_FC03_FIELD(oemw_epoch)!=epoch || THERMIA_FC03_FIELD(oemw_physical_attempts)!=0u ||
                 !THERMIA_FC03_FIELD(oemw_alert_pending) || !THERMIA_FC03_FIELD(oemw_read_pending) ||
                 THERMIA_FC03_FIELD(w2r56_batch_active) || THERMIA_FC03_FIELD(cal32_batch_active) || THERMIA_FC03_FIELD(w2r68_fast_active) ||
                 THERMIA_FC03_FIELD(native_calendar_read_state)!=0u || THERMIA_FC03_FIELD(main01_m6_refresh_active) || THERMIA_FC03_FIELD(native_app_flags)[0] ||
                 THERMIA_FC03_FIELD(native_app_times)[1] || THERMIA_FC03_FIELD(write_recovery_in_progress) || THERMIA_FC03_FIELD(write_hot_rejoin_in_progress))return false;
              const bool owner=epoch && !THERMIA_FC03_FIELD(w2r36_abort_latched) && !THERMIA_FC03_FIELD(w2r79f_write_user_manual_lockout) &&
              THERMIA_FC03_FIELD(write_active) && THERMIA_FC03_FIELD(write_stage)==40u && THERMIA_FC03_FIELD(write_config_synced) &&
              THERMIA_FC03_FIELD(main01_m6_session_state)==5u && THERMIA_FC03_FIELD(main01_m6_session_epoch)==epoch &&
              THERMIA_FC03_FIELD(main01_native_accepted_epoch)==epoch && THERMIA_FC03_FIELD(m6s_epoch)==epoch && THERMIA_FC03_FIELD(m6s_generation)!=0u &&
              THERMIA_FC03_FIELD(main01_cm930_shadow_epoch)==epoch && THERMIA_FC03_FIELD(main01_cm930_shadow_version)==242u &&
              (THERMIA_FC03_FIELD(main01_cm930_shadow_state)==1u || THERMIA_FC03_FIELD(main01_cm930_shadow_state)==2u) &&
              THERMIA_FC03_FIELD(w2r25_heating_session_active) && THERMIA_FC03_FIELD(w2r25_heating_session_epoch)==epoch &&
              THERMIA_FC03_OBJECT(thermia_bus_healthy).state && THERMIA_FC03_OBJECT(w2r59_write_user_enabled).state;
              const bool clean=THERMIA_FC03_FIELD(thermia_last_valid_frame_ms) && uint32_t(now-THERMIA_FC03_FIELD(thermia_last_valid_frame_ms))<=1500u &&
              THERMIA_FC03_FIELD(native_bus_counters_clean)(THERMIA_FC03_FIELD(thermia_parser_resync_count),THERMIA_FC03_FIELD(write_resync_baseline),THERMIA_FC03_FIELD(thermia_rx_buffer_drop_count),THERMIA_FC03_FIELD(write_drop_baseline),THERMIA_FC03_FIELD(s92_v5_crc_shadow_disagreements),THERMIA_FC03_FIELD(s92_v5_ambiguous_count)) &&
              THERMIA_FC03_FIELD(write_peer_fc17_count)==0u && THERMIA_FC03_FIELD(write_peer_fc16_ack_count)==0u &&
              THERMIA_FC03_FIELD(write_runtime_unknown_fc16_count)==0u && THERMIA_FC03_FIELD(write_runtime_unknown_fc03_count)==0u;
              if(!owner || !clean)return false;
              const unsigned d=(p-1u)/8u,slot=(p-1u)%8u,db=98u*d+12u*slot,meta=98u*d+96u;
              const auto raw=::thermia_clean::reference_calendar_view(
                THERMIA_FC03_FIELD(native_cal_f1_words),THERMIA_FC03_FIELD(c5do_evu1_words),THERMIA_FC03_FIELD(c5do_evu2_words),THERMIA_FC03_FIELD(c5do_evu3_words),
                THERMIA_FC03_FIELD(c5do_silent1_words),THERMIA_FC03_FIELD(c5do_silent2_words),THERMIA_FC03_FIELD(c5do_silent3_words),
                THERMIA_FC03_FIELD(c5do_reduct1_words),THERMIA_FC03_FIELD(c5do_reduct2_words),THERMIA_FC03_FIELD(c5do_reduct3_words));
              if(!::thermia_clean::reference_calendar_unchanged(raw,THERMIA_FC03_FIELD(svc25_delete_baseline),d,slot))return false;
              const unsigned page=THERMIA_FC03_FIELD(oemw_page);
              if(page<0x055Au || page>0x06C5u || (page-0x055Au)%33u)return false;
              const unsigned pg=(page-0x055Au)/33u,ix=pg*33u+THERMIA_FC03_FIELD(oemw_word);
              if((THERMIA_FC03_FIELD(cal26_page_done)&(1u<<pg)) || ix<db || ix>=db+12u ||
                 THERMIA_FC03_FIELD(oemw_alert_register)!=1800u || THERMIA_FC03_FIELD(oemw_read_register)!=1802u ||
                 THERMIA_FC03_FIELD(oemw_alert_mask)!=uint16_t(2u<<pg) || THERMIA_FC03_FIELD(oemw_read_mask)!=THERMIA_FC03_FIELD(oemw_alert_mask) ||
                 THERMIA_FC03_FIELD(oemw_original)!=raw(ix) || THERMIA_FC03_FIELD(oemw_desired)!=THERMIA_FC03_FIELD(cal26_target)[ix-db] ||
                 THERMIA_FC03_FIELD(oemw_original)==THERMIA_FC03_FIELD(oemw_desired) || THERMIA_FC03_FIELD(w2r42_editor_page)!=page ||
                 THERMIA_FC03_FIELD(w2r42_editor_reg)!=page+THERMIA_FC03_FIELD(oemw_word) || THERMIA_FC03_FIELD(w2r42_editor_commit_ms)!=THERMIA_FC03_FIELD(cal26_step_ms))return false;
              for(unsigned k=0;k<33u;k++)if(THERMIA_FC03_FIELD(oemw_page_snapshot)[k]!=raw(pg*33u+k))return false;
              return true;
            }();
            const bool allowed=(!THERMIA_FC03_FIELD(svc22_delete_pending) || svc25_delete_page_guard) && THERMIA_FC03_FIELD(oemw_epoch)==THERMIA_FC03_FIELD(write_arm_ms) &&
              THERMIA_FC03_FIELD(main01_m6_session_state)==5u &&
              THERMIA_FC03_FIELD(main01_native_accepted_epoch)==THERMIA_FC03_FIELD(write_arm_ms) &&
              THERMIA_FC03_FIELD(write_active) && THERMIA_FC03_FIELD(write_stage)==40u &&
              THERMIA_FC03_FIELD(oemw_count)==33u && THERMIA_FC03_FIELD(oemw_word)<33u &&
              THERMIA_FC03_FIELD(oemw_page_snapshot)[size_t(THERMIA_FC03_FIELD(oemw_word))]==THERMIA_FC03_FIELD(oemw_original) &&
              THERMIA_FC03_FIELD(oemw_original)!=THERMIA_FC03_FIELD(oemw_desired) &&
              THERMIA_FC03_FIELD(oemw_physical_attempts)==0u &&
              THERMIA_FC03_FIELD(native_bus_counters_clean)(THERMIA_FC03_FIELD(thermia_parser_resync_count),THERMIA_FC03_FIELD(write_resync_baseline),THERMIA_FC03_FIELD(thermia_rx_buffer_drop_count),THERMIA_FC03_FIELD(write_drop_baseline),THERMIA_FC03_FIELD(s92_v5_crc_shadow_disagreements),THERMIA_FC03_FIELD(s92_v5_ambiguous_count)) &&
              THERMIA_FC03_FIELD(write_peer_fc17_count)==0u && THERMIA_FC03_FIELD(write_peer_fc16_ack_count)==0u &&
              THERMIA_FC03_FIELD(write_runtime_unknown_fc16_count)==0u &&
              THERMIA_FC03_FIELD(write_runtime_unknown_fc03_count)==0u &&
              THERMIA_FC03_FIELD(write_write_state)==0u && THERMIA_FC03_FIELD(write_dirty_mask)==0u &&
              !THERMIA_FC03_FIELD(write_pending_valid) && THERMIA_FC03_FIELD(native_calendar_read_state)==0u &&
              !THERMIA_FC03_FIELD(main01_m6_refresh_active) && !THERMIA_FC03_FIELD(native_app_flags)[0] &&
              (editor42 ?
                ((THERMIA_FC03_FIELD(w2r54_cal_trial_arm_ms)!=0u &&
                 THERMIA_FC03_FIELD(w2r54_cal_trial_epoch)==THERMIA_FC03_FIELD(write_arm_ms) &&
                 uint32_t(n-THERMIA_FC03_FIELD(w2r54_cal_trial_arm_ms))<=1800000UL &&
                 THERMIA_FC03_FIELD(w2r54_cal_trial_sends)<5u &&
                 ((THERMIA_FC03_FIELD(w2r56_batch_active) &&
                   THERMIA_FC03_FIELD(w2r67_batch_program)>=1u && THERMIA_FC03_FIELD(w2r67_batch_program)<=8u &&
                   THERMIA_FC03_FIELD(native_calendar_read_selected_program)==THERMIA_FC03_FIELD(w2r67_batch_program) &&
                   THERMIA_FC03_FIELD(w2r42_editor_program)==THERMIA_FC03_FIELD(w2r67_batch_program) &&
                   THERMIA_FC03_FIELD(native_cal_f1_words)[12u*(unsigned(THERMIA_FC03_FIELD(w2r67_batch_program))-1u)]==1u &&
                   (THERMIA_FC03_FIELD(native_cal_f1_words)[96u] &
                     (1u<<(THERMIA_FC03_FIELD(w2r67_batch_program)-1u)))!=0u) ||
                  (THERMIA_FC03_FIELD(native_calendar_read_selected_program)==4u &&
                   THERMIA_FC03_FIELD(w2r42_editor_program)==4u &&
                   THERMIA_FC03_FIELD(oemw_page)==0x057Bu)) &&
                 THERMIA_FC03_FIELD(w2r42_editor_commit_ms)!=0u &&
                 uint32_t(n-THERMIA_FC03_FIELD(w2r42_editor_commit_ms))<=60000UL &&
                 THERMIA_FC03_FIELD(oemw_page)==THERMIA_FC03_FIELD(w2r42_editor_page) &&
                 THERMIA_FC03_FIELD(w2r42_editor_reg)==THERMIA_FC03_FIELD(oemw_page)+THERMIA_FC03_FIELD(oemw_word) &&
                 THERMIA_FC03_FIELD(oemw_original)==THERMIA_FC03_FIELD(w2r42_editor_original) &&
                 THERMIA_FC03_FIELD(oemw_desired)==THERMIA_FC03_FIELD(w2r42_editor_desired) &&
                 THERMIA_FC03_FIELD(native_calendar_read_selected_program)==THERMIA_FC03_FIELD(w2r42_editor_program)) ||
                 cal32_page_send_guard || svc25_delete_page_guard) :
                (THERMIA_FC03_FIELD(w2r39_calendar_trial_used) &&
                 THERMIA_FC03_FIELD(w2r39_calendar_trial_arm_ms)!=0u &&
                 uint32_t(n-THERMIA_FC03_FIELD(w2r39_calendar_trial_arm_ms))<=60000UL &&
                 THERMIA_FC03_FIELD(oemw_page)==0x057Bu && THERMIA_FC03_FIELD(oemw_word)==9u &&
                 THERMIA_FC03_FIELD(native_calendar_read_selected_program)==4u &&
                 THERMIA_FC03_FIELD(w2r38_calendar_plan_count)==1u &&
                 THERMIA_FC03_FIELD(w2r38_calendar_plan_epoch)==THERMIA_FC03_FIELD(write_arm_ms) &&
                 THERMIA_FC03_FIELD(w2r38_calendar_field_plan)[0u]==0x0584u &&
                 THERMIA_FC03_FIELD(w2r38_calendar_field_plan)[1u]==THERMIA_FC03_FIELD(oemw_original) &&
                 THERMIA_FC03_FIELD(w2r38_calendar_field_plan)[2u]==THERMIA_FC03_FIELD(oemw_desired)));
            if(!allowed) {
              native_transition(11u /* OEM_CANCEL */);
              THERMIA_FC03_OBJECT(exp452_status).publish_state("TRIAL ABORT / owner or source changed / NO TX");
              ESP_LOGE("thermia_w2r39","CAL_OEMW_PAGE_DENIED reg=0584 DE_LOW NO_TX");
              return;
            }
            uint8_t resp[71]={0};char hex[144]={0};
            uint16_t original=0u,crc=0u;
            const size_t rl=native_page_tx_build_desired_page(
              33u,THERMIA_FC03_FIELD(oemw_page_snapshot).data(),THERMIA_FC03_FIELD(oemw_word),THERMIA_FC03_FIELD(oemw_desired),
              resp,sizeof(resp),original,crc,hex,sizeof(hex));
            if(rl!=71u || original!=THERMIA_FC03_FIELD(oemw_original)) {
              native_transition(11u /* OEM_CANCEL */);
              THERMIA_FC03_OBJECT(exp452_status).publish_state("TRIAL ABORT / desired page geometry / NO TX");
              return;
            }
             // W2R68: OEM-style one-page coalescing, behind explicit
             // user trial. Set only prevalidated weekly-slot words;
             // compute Modbus CRC across the complete proposed page.
             if(svc25_delete_page_guard) {
               const unsigned p=THERMIA_FC03_FIELD(svc22_delete_slot),db=98u*((p-1u)/8u)+12u*((p-1u)%8u);
               for(unsigned wi=0;wi<33u;wi++) {
                 const unsigned ix=unsigned(st-0x055Au)+wi;
                 if(ix>=db && ix<db+12u){const uint16_t v=::thermia_clean::CalendarRegisterLayout::desired_record_word(THERMIA_FC03_FIELD(oemw_page_snapshot)[wi],ix,db,THERMIA_FC03_FIELD(cal26_target));resp[3u+2u*wi]=uint8_t(v>>8);resp[4u+2u*wi]=uint8_t(v);}
               }
               uint16_t c=0xFFFFu;
               for(unsigned bi=0;bi<69u;bi++){c^=resp[bi];for(unsigned bit=0;bit<8u;bit++)c=(c&1u)?uint16_t((c>>1)^0xA001u):uint16_t(c>>1);}
               resp[69]=uint8_t(c);resp[70]=uint8_t(c>>8);
               ESP_LOGW("thermia_cal26","[CAL26] RECORD_PAGE_TX slot=%u page=%04X noBitmapWrite=1",unsigned(THERMIA_FC03_FIELD(svc22_delete_slot)),unsigned(st));
             } else if(editor42 && THERMIA_FC03_FIELD(w2r68_fast_active)) {
               const unsigned base=12u*(unsigned(THERMIA_FC03_FIELD(w2r67_batch_program))-1u);
               const unsigned fofs[5]={1u,2u,6u,7u,11u};
               uint64_t constructed=0ULL;
               bool exactfast=THERMIA_FC03_FIELD(w2r56_batch_active) &&
                 THERMIA_FC03_FIELD(w2r68_fast_page)==st &&
                 THERMIA_FC03_FIELD(w2r68_fast_changes)>=2u &&
                 THERMIA_FC03_FIELD(w2r68_fast_changes)<=5u &&
                 THERMIA_FC03_FIELD(w2r68_fast_changes)==THERMIA_FC03_FIELD(w2r56_batch_count);
               for(unsigned k=0;k<5u && exactfast;k++) {
                 if(THERMIA_FC03_FIELD(w2r56_batch_original)[k]==THERMIA_FC03_FIELD(w2r56_batch_target)[k])continue;
                 const unsigned ix=base+fofs[k];
                 if(ix>=96u || ix/33u!=unsigned((st-0x055Au)/33u)) {
                   exactfast=false;break;
                 }
                 const unsigned wi=ix%33u;
                 if(THERMIA_FC03_FIELD(oemw_page_snapshot)[wi]!=THERMIA_FC03_FIELD(w2r56_batch_original)[k]) {
                   exactfast=false;break;
                 }
                 const uint16_t tv=THERMIA_FC03_FIELD(w2r56_batch_target)[k];
                 resp[3u+2u*wi]=uint8_t(tv>>8);
                 resp[4u+2u*wi]=uint8_t(tv);
                 constructed|=uint64_t(1)<<wi;
               }
               if(!exactfast || constructed!=THERMIA_FC03_FIELD(w2r68_fast_mask) ||
                  !(constructed&(uint64_t(1)<<THERMIA_FC03_FIELD(oemw_word)))) {
                 native_transition(11u /* OEM_CANCEL */);
                 native_transition(21u /* SEMANTIC_IDLE */);
                 THERMIA_FC03_OBJECT(exp452_status).publish_state(
                   "FAST PAGE ABORT / source or mask mismatch / NO PHYSICAL TX");
                 return;
               }
               const uint16_t fcrc=::thermia_clean::read_transaction::WireMatch::seal_read_reply(resp,71u,crc16_modbus);
               do { if (private_diagnostics) { ESP_LOGW("thermia_calendar",
                 "[W2R68] OEM_FAST_PAGE_TX_INTENT page=%04X fields=%u physical=ONE CRC=%04X S92_OWNER=UNCHANGED",
                 unsigned(st),unsigned(THERMIA_FC03_FIELD(w2r68_fast_changes)),unsigned(fcrc)); } } while (false);
             }
            if(!svc25_delete_page_guard && !THERMIA_FC03_FIELD(w2r68_fast_active)) ESP_LOGW("thermia_w2r42","CAL_OEMW_ONE_WORD_TX_INTENT d=%u reg=%04X old=%u new=%u page=%04X delta=%d extendedTrial=%u",
              unsigned(THERMIA_FC03_FIELD(oemw_descriptor)),unsigned(st+THERMIA_FC03_FIELD(oemw_word)),
              unsigned(original),unsigned(THERMIA_FC03_FIELD(oemw_desired)),unsigned(st),
              int(THERMIA_FC03_FIELD(oemw_desired))-int(original),unsigned(THERMIA_FC03_FIELD(w2r85_ext_batch)));
            if(!native_page_tx_tx_desired_page(resp,rl,st,33u)) return;
            // Consume a physical-send grant only AFTER the sole
            // original sender reports successful DE_LOW completion.
            if(svc25_delete_page_guard) {
              ++THERMIA_FC03_FIELD(cal26_sends); ESP_LOGW("thermia_cal26","[CAL26] RECORD_PAGE_SENT pages=%u/2 await controller FC16",unsigned(THERMIA_FC03_FIELD(cal26_sends)));
            } else if (editor42 && THERMIA_FC03_FIELD(cal32_batch_active)) {
              ++THERMIA_FC03_FIELD(cal32_batch_sends);
              ESP_LOGW("thermia_cal32","[W2R88] CAL32_PHYSICAL_SEND used=%u/5 reg=%04X page=%04X NO_RETRY=1",unsigned(THERMIA_FC03_FIELD(cal32_batch_sends)),unsigned(st+THERMIA_FC03_FIELD(oemw_word)),unsigned(st));
            } else if (editor42) {
              THERMIA_FC03_FIELD(w2r54_cal_trial_sends)++;
              ESP_LOGW("thermia_calendar",
                "W2R67_F1_PHYSICAL_SEND used=%u/5 reg=%04X count=33 NO_AUTORETRY=1",
                unsigned(THERMIA_FC03_FIELD(w2r54_cal_trial_sends)),unsigned(st+THERMIA_FC03_FIELD(oemw_word)));
            }
            THERMIA_FC03_FIELD(oemw_physical_attempts)=1u;
            THERMIA_FC03_FIELD(oemw_delivery_ms)=millis();
            native_transition(25u /* OEM_WAIT_READBACK */);
            THERMIA_FC03_OBJECT(exp452_status).publish_state(
              "TRIAL PHYSICALLY SENT 1/1 / await real controller FC16; NO RETRY");
            if(THERMIA_FC03_FIELD(w2r68_fast_active)) ESP_LOGW("thermia_w2r42", "[W2R68] OEM_FAST_PAGE_TX_EXECUTED d=%u reg=%04X DE_LOW confirmed=0",
              unsigned(THERMIA_FC03_FIELD(oemw_descriptor)),unsigned(st+THERMIA_FC03_FIELD(oemw_word)));
            else if(!svc25_delete_page_guard) ESP_LOGW("thermia_w2r42", "CAL_OEMW_ONE_WORD_TX_EXECUTED d=%u reg=%04X DE_LOW confirmed=0",
              unsigned(THERMIA_FC03_FIELD(oemw_descriptor)),unsigned(st+THERMIA_FC03_FIELD(oemw_word)));
          } else if (((((THERMIA_FC03_FIELD(native_semantic_descriptor)==1u ||
                        ((THERMIA_FC03_FIELD(native_semantic_descriptor)>=4u && THERMIA_FC03_FIELD(native_semantic_descriptor)<=18u) || (THERMIA_FC03_FIELD(native_semantic_descriptor)==20u || THERMIA_FC03_FIELD(native_semantic_descriptor)==2u || THERMIA_FC03_FIELD(native_semantic_descriptor)==3u || THERMIA_FC03_FIELD(native_semantic_descriptor)==24u || THERMIA_FC03_FIELD(native_semantic_descriptor)==25u))) &&
                       ::thermia_clean::native_build_policy::user_parameter_control && THERMIA_FC03_FIELD(w2r20_heating_group_used)) ?
                       (THERMIA_FC03_FIELD(native_transaction_state)[1]==2u && THERMIA_FC03_FIELD(oemw_descriptor)==THERMIA_FC03_FIELD(native_semantic_descriptor) &&
                        THERMIA_FC03_FIELD(oemw_alert_pending) && THERMIA_FC03_FIELD(oemw_page)==st &&
                        THERMIA_FC03_FIELD(oemw_count)==ct && THERMIA_FC03_FIELD(oemw_epoch)==THERMIA_FC03_FIELD(write_arm_ms)) :
                       THERMIA_FC03_FIELD(native_transaction_state)[0]==4u)) &&
                     st==THERMIA_FC03_FIELD(native_semantic_page) && ct==THERMIA_FC03_FIELD(native_semantic_page_count) &&
                     (
                      (THERMIA_FC03_FIELD(native_semantic_descriptor)>=1 && THERMIA_FC03_FIELD(native_semantic_descriptor)<=25 && THERMIA_FC03_FIELD(native_semantic_descriptor)!=21u &&
              THERMIA_FC03_FIELD(w2r6_descriptor_geometry)[7*(THERMIA_FC03_FIELD(native_semantic_descriptor)-1)+0]==st &&
              THERMIA_FC03_FIELD(w2r6_descriptor_geometry)[7*(THERMIA_FC03_FIELD(native_semantic_descriptor)-1)+1]==ct &&
              THERMIA_FC03_FIELD(w2r6_descriptor_geometry)[7*(THERMIA_FC03_FIELD(native_semantic_descriptor)-1)+2]==THERMIA_FC03_FIELD(native_semantic_word)))) {
            const uint32_t cache_age=THERMIA_FC03_FIELD(native_semantic_cache_ms)?now_ms-THERMIA_FC03_FIELD(native_semantic_cache_ms):0xFFFFFFFFUL;
            // Native user-armed 03E8: same M6 owner/epoch, exact pinned
            // original, fresh 4/4 snapshot and NO competing dirty TX.
            // Keep the legacy 15s/idle rules for every other request.
            const bool w2_curve_page_request=(THERMIA_FC03_FIELD(native_semantic_descriptor)==1u ||
              ((THERMIA_FC03_FIELD(native_semantic_descriptor)>=4u && THERMIA_FC03_FIELD(native_semantic_descriptor)<=18u) || (THERMIA_FC03_FIELD(native_semantic_descriptor)==20u || THERMIA_FC03_FIELD(native_semantic_descriptor)==2u || THERMIA_FC03_FIELD(native_semantic_descriptor)==3u || THERMIA_FC03_FIELD(native_semantic_descriptor)==24u || THERMIA_FC03_FIELD(native_semantic_descriptor)==25u))) &&
              ::thermia_clean::native_build_policy::user_parameter_control && THERMIA_FC03_FIELD(w2r20_heating_group_used) &&
              THERMIA_FC03_FIELD(native_transaction_state)[1]==2u && THERMIA_FC03_FIELD(oemw_descriptor)==THERMIA_FC03_FIELD(native_semantic_descriptor) &&
              THERMIA_FC03_FIELD(oemw_alert_pending) && THERMIA_FC03_FIELD(oemw_epoch)==THERMIA_FC03_FIELD(write_arm_ms) &&
              THERMIA_FC03_FIELD(w2_curve_desired_pending);
            const bool w2_curve_page_source=w2_curve_page_request &&
              THERMIA_FC03_FIELD(w1_curve_armed) && THERMIA_FC03_FIELD(w1_curve_selector_sent) &&
              THERMIA_FC03_FIELD(w1_curve_session_epoch)==THERMIA_FC03_FIELD(write_arm_ms) &&
              THERMIA_FC03_FIELD(main01_m6_session_state)==5u &&
              THERMIA_FC03_FIELD(main01_m6_session_epoch)==THERMIA_FC03_FIELD(write_arm_ms) &&
              THERMIA_FC03_FIELD(main01_native_accepted_epoch)==THERMIA_FC03_FIELD(write_arm_ms) &&
              THERMIA_FC03_FIELD(m6s_epoch)==THERMIA_FC03_FIELD(write_arm_ms) && THERMIA_FC03_FIELD(m6s_generation)!=0u &&
              THERMIA_FC03_FIELD(m6s_oldest_ms)!=0u && (now_ms-THERMIA_FC03_FIELD(m6s_oldest_ms))<300000UL &&
              cache_age<300000UL &&
              ((st==0x03E8u && ct==14u && THERMIA_FC03_FIELD(native_current_register_bank)[1][0].size()>=14u &&
                THERMIA_FC03_FIELD(native_rx_page_valid)[0] && THERMIA_FC03_FIELD(native_rx_page_ms)[0]!=0u &&
                uint32_t(now_ms-THERMIA_FC03_FIELD(native_rx_page_ms)[0])<300000UL &&
                THERMIA_FC03_FIELD(native_semantic_word)<14u &&
                (THERMIA_FC03_FIELD(observed_03e8_words)[THERMIA_FC03_FIELD(native_semantic_word)]==THERMIA_FC03_FIELD(native_current_register_bank)[1][0][THERMIA_FC03_FIELD(native_semantic_word)] ||
                 uint32_t(now_ms-THERMIA_FC03_FIELD(native_rx_page_ms)[0])<uint32_t(now_ms-THERMIA_FC03_FIELD(m6s_oldest_ms)))) ||
               (st==0x042Eu && ct==15u && THERMIA_FC03_FIELD(native_current_register_bank)[1][1].size()==15u &&
                THERMIA_FC03_FIELD(native_rx_page_valid)[1] && THERMIA_FC03_FIELD(native_rx_page_ms)[1]!=0u &&
                uint32_t(now_ms-THERMIA_FC03_FIELD(native_rx_page_ms)[1])<300000UL &&
                THERMIA_FC03_FIELD(native_semantic_word)<15u &&
                (THERMIA_FC03_FIELD(observed_042e_words)[THERMIA_FC03_FIELD(native_semantic_word)]==THERMIA_FC03_FIELD(native_current_register_bank)[1][1][THERMIA_FC03_FIELD(native_semantic_word)] ||
                 uint32_t(now_ms-THERMIA_FC03_FIELD(native_rx_page_ms)[1])<uint32_t(now_ms-THERMIA_FC03_FIELD(m6s_oldest_ms)))) ||
                (st==0x0442u && ct==13u && THERMIA_FC03_FIELD(native_current_register_bank)[1][2].size()==13u &&
                 THERMIA_FC03_FIELD(native_rx_page_valid)[2] && THERMIA_FC03_FIELD(native_rx_page_ms)[2]!=0u &&
                 uint32_t(now_ms-THERMIA_FC03_FIELD(native_rx_page_ms)[2])<300000UL &&
                 THERMIA_FC03_FIELD(native_semantic_word)<13u &&
                 (THERMIA_FC03_FIELD(observed_0442_words)[THERMIA_FC03_FIELD(native_semantic_word)]==THERMIA_FC03_FIELD(native_current_register_bank)[1][2][THERMIA_FC03_FIELD(native_semantic_word)] ||
                  uint32_t(now_ms-THERMIA_FC03_FIELD(native_rx_page_ms)[2])<uint32_t(now_ms-THERMIA_FC03_FIELD(m6s_oldest_ms)))) ||
                (st==0x0546u && ct==20u && THERMIA_FC03_FIELD(native_current_register_bank)[1][3].size()==20u &&
                 THERMIA_FC03_FIELD(native_rx_page_valid)[3] && THERMIA_FC03_FIELD(native_rx_page_ms)[3]!=0u &&
                 uint32_t(now_ms-THERMIA_FC03_FIELD(native_rx_page_ms)[3])<300000UL &&
                 THERMIA_FC03_FIELD(native_semantic_word)==13u &&
                 (THERMIA_FC03_FIELD(observed_0546_words)[13u]==THERMIA_FC03_FIELD(native_current_register_bank)[1][3][13u] ||
                  uint32_t(now_ms-THERMIA_FC03_FIELD(native_rx_page_ms)[3])<uint32_t(now_ms-THERMIA_FC03_FIELD(m6s_oldest_ms))))) &&
              THERMIA_FC03_FIELD(native_semantic_original)==THERMIA_FC03_FIELD(w1_curve_original_at_arm) &&
              THERMIA_FC03_FIELD(oemw_page_snapshot)[THERMIA_FC03_FIELD(native_semantic_word)]==THERMIA_FC03_FIELD(w1_curve_original_at_arm) &&
              THERMIA_FC03_FIELD(main01_cm930_shadow_epoch)==THERMIA_FC03_FIELD(write_arm_ms) &&
              THERMIA_FC03_FIELD(main01_cm930_shadow_version)==242u &&
              (THERMIA_FC03_FIELD(main01_cm930_shadow_state)==1u || THERMIA_FC03_FIELD(main01_cm930_shadow_state)==2u);
            const bool w2_curve_page_idle=THERMIA_FC03_FIELD(write_write_state)==0 &&
              THERMIA_FC03_FIELD(write_dirty_mask)==0 && !THERMIA_FC03_FIELD(write_pending_valid) &&
              0u==0 && THERMIA_FC03_FIELD(native_cfg_cooling_dirty_mask)==0 &&
              !false && !false &&
              0u==0 && 0u==0 && THERMIA_FC03_FIELD(native_calendar_read_state)==0 &&
              !THERMIA_FC03_FIELD(main01_m6_refresh_active) && !THERMIA_FC03_FIELD(native_app_flags)[0];
            const bool oemw_page_lease=THERMIA_FC03_FIELD(native_transaction_state)[1]==2u &&
              THERMIA_FC03_FIELD(wu11_user_descriptor_allowed)(THERMIA_FC03_FIELD(oemw_descriptor)) &&
              ::thermia_clean::native_build_policy::user_parameter_control && THERMIA_FC03_FIELD(w2r20_heating_group_used) &&
              THERMIA_FC03_FIELD(w2r25_heating_session_active) &&
              THERMIA_FC03_FIELD(w2r25_heating_session_epoch)==THERMIA_FC03_FIELD(write_arm_ms) &&
              THERMIA_FC03_FIELD(oemw_descriptor)==THERMIA_FC03_FIELD(native_semantic_descriptor) && THERMIA_FC03_FIELD(oemw_page)==st &&
              THERMIA_FC03_FIELD(oemw_count)==ct && THERMIA_FC03_FIELD(oemw_word)==THERMIA_FC03_FIELD(native_semantic_word) &&
              THERMIA_FC03_FIELD(oemw_original)==THERMIA_FC03_FIELD(native_semantic_original) &&
              THERMIA_FC03_FIELD(oemw_original)==THERMIA_FC03_FIELD(oemw_page_snapshot)[THERMIA_FC03_FIELD(native_semantic_word)] &&
              THERMIA_FC03_FIELD(oemw_desired)==THERMIA_FC03_FIELD(native_semantic_target) &&
              THERMIA_FC03_FIELD(oemw_epoch)==THERMIA_FC03_FIELD(write_arm_ms) &&
              ((THERMIA_FC03_FIELD(oemw_page)==0x0546u && THERMIA_FC03_FIELD(oemw_alert_register)==1800u && THERMIA_FC03_FIELD(oemw_read_register)==1802u) ||
                 (THERMIA_FC03_FIELD(oemw_page)!=0x0546u && THERMIA_FC03_FIELD(oemw_alert_register)==1801u && THERMIA_FC03_FIELD(oemw_read_register)==1803u)) &&
              ((st==0x03E8u && THERMIA_FC03_FIELD(oemw_alert_mask)==1u && THERMIA_FC03_FIELD(oemw_read_mask)==1u) ||
               (st==0x042Eu && THERMIA_FC03_FIELD(oemw_alert_mask)==8u && THERMIA_FC03_FIELD(oemw_read_mask)==8u) ||
                (st==0x0442u && THERMIA_FC03_FIELD(oemw_alert_mask)==16u && THERMIA_FC03_FIELD(oemw_read_mask)==16u) ||
                (st==0x0546u && THERMIA_FC03_FIELD(oemw_alert_mask)==1u && THERMIA_FC03_FIELD(oemw_read_mask)==1u)) &&
              THERMIA_FC03_FIELD(oemw_physical_attempts)==0u && THERMIA_FC03_FIELD(oemw_alert_pending);
            const bool guard_ok=oemw_page_lease && THERMIA_FC03_FIELD(native_semantic_descriptor)!=21u &&
              (w2_curve_page_request ?
                (w2_curve_page_source && w2_curve_page_idle) :
                (cache_age<=15000UL && THERMIA_FC03_FIELD(write_write_state)==0 && THERMIA_FC03_FIELD(write_dirty_mask)==0 &&
                 (THERMIA_FC03_FIELD(native_legacy_lifecycle_state)[0]==0 || THERMIA_FC03_FIELD(native_legacy_lifecycle_state)[0]==5) &&
                 (THERMIA_FC03_FIELD(native_legacy_lifecycle_state)[1]==0 || THERMIA_FC03_FIELD(native_legacy_lifecycle_state)[1]==5) &&
                 (THERMIA_FC03_FIELD(native_legacy_lifecycle_state)[2]==0 || THERMIA_FC03_FIELD(native_legacy_lifecycle_state)[2]==5))) &&
              THERMIA_FC03_FIELD(write_runtime_unknown_fc16_count)==0 && THERMIA_FC03_FIELD(write_runtime_unknown_fc03_count)==0 &&
              THERMIA_FC03_FIELD(write_peer_fc17_count)==0 && THERMIA_FC03_FIELD(write_peer_fc16_ack_count)==0 &&
              (THERMIA_FC03_FIELD(thermia_parser_resync_count)-THERMIA_FC03_FIELD(write_resync_baseline))==0 &&
              (THERMIA_FC03_FIELD(thermia_rx_buffer_drop_count)-THERMIA_FC03_FIELD(write_drop_baseline))==0;
            if (!guard_ok) {
              native_transition(4u /* SEMANTIC_ABORT_COUNTED */);
              if ((THERMIA_FC03_FIELD(native_semantic_descriptor)==1 || ((THERMIA_FC03_FIELD(native_semantic_descriptor)>=4 && THERMIA_FC03_FIELD(native_semantic_descriptor)<=18) || (THERMIA_FC03_FIELD(native_semantic_descriptor)==20 || THERMIA_FC03_FIELD(native_semantic_descriptor)==2 || THERMIA_FC03_FIELD(native_semantic_descriptor)==3 || THERMIA_FC03_FIELD(native_semantic_descriptor)==24 || THERMIA_FC03_FIELD(native_semantic_descriptor)==25))) &&
                  THERMIA_FC03_FIELD(w2_curve_desired_pending)) {
                THERMIA_FC03_FIELD(w1_curve_armed)=false; THERMIA_FC03_FIELD(w1_curve_selector_sent)=false;
                THERMIA_FC03_FIELD(w1_curve_session_epoch)=0u; THERMIA_FC03_FIELD(w2_curve_desired_pending)=false;
                (void)0;
                THERMIA_FC03_OBJECT(thermia_write_last_event).publish_state("W2 ABORT / desired page freshness or integrity denied");
              }
              ESP_LOGE("thermia_native_write","\033[31m[NATIVE_WRITE] ===== DESIRED_PAGE_ABORT page=%04X count=%u cacheAge=%ums guard=0 NO_TX NO_RETRY =====\033[0m",
                unsigned(st),unsigned(ct),unsigned(cache_age));
            } else {
              uint16_t words430[33]={0};
              for (uint8_t i=0;i<ct;i++) words430[i]=THERMIA_FC03_FIELD(oemw_page_snapshot)[i];
              if ((THERMIA_FC03_FIELD(native_semantic_descriptor)==1u || ((THERMIA_FC03_FIELD(native_semantic_descriptor)>=4u && THERMIA_FC03_FIELD(native_semantic_descriptor)<=18u) || (THERMIA_FC03_FIELD(native_semantic_descriptor)==20u || THERMIA_FC03_FIELD(native_semantic_descriptor)==2u || THERMIA_FC03_FIELD(native_semantic_descriptor)==3u || THERMIA_FC03_FIELD(native_semantic_descriptor)==24u || THERMIA_FC03_FIELD(native_semantic_descriptor)==25u))) &&
                  THERMIA_FC03_FIELD(native_transaction_state)[1]==2u && THERMIA_FC03_FIELD(oemw_word)<ct &&
                  words430[THERMIA_FC03_FIELD(oemw_word)]!=THERMIA_FC03_FIELD(oemw_original)) {
                native_transition(11u /* OEM_CANCEL */);
                native_transition(22u /* SEMANTIC_ABORT */);
                THERMIA_FC03_FIELD(w1_curve_armed)=false; THERMIA_FC03_FIELD(w2_curve_desired_pending)=false;
                ESP_LOGE("thermia_oemw","[OEMW] SNAPSHOT_BASELINE_CHANGED reg=%04X ABORT NO_TX",unsigned(THERMIA_FC03_FIELD(oemw_page)+THERMIA_FC03_FIELD(oemw_word)));
                return;
              }
              uint8_t rsp430[75]={0}; char hex430[160]={0};
              uint16_t original430=0, crc430=0;
              const size_t rsp_len430=native_page_tx_build_desired_page(
                ct,words430,(THERMIA_FC03_FIELD(native_semantic_descriptor)==1u || ((THERMIA_FC03_FIELD(native_semantic_descriptor)>=4u && THERMIA_FC03_FIELD(native_semantic_descriptor)<=18u) || (THERMIA_FC03_FIELD(native_semantic_descriptor)==20u || THERMIA_FC03_FIELD(native_semantic_descriptor)==2u || THERMIA_FC03_FIELD(native_semantic_descriptor)==3u || THERMIA_FC03_FIELD(native_semantic_descriptor)==24u || THERMIA_FC03_FIELD(native_semantic_descriptor)==25u)))?THERMIA_FC03_FIELD(oemw_word):THERMIA_FC03_FIELD(native_semantic_word),
                (THERMIA_FC03_FIELD(native_semantic_descriptor)==1u || ((THERMIA_FC03_FIELD(native_semantic_descriptor)>=4u && THERMIA_FC03_FIELD(native_semantic_descriptor)<=18u) || (THERMIA_FC03_FIELD(native_semantic_descriptor)==20u || THERMIA_FC03_FIELD(native_semantic_descriptor)==2u || THERMIA_FC03_FIELD(native_semantic_descriptor)==3u || THERMIA_FC03_FIELD(native_semantic_descriptor)==24u || THERMIA_FC03_FIELD(native_semantic_descriptor)==25u)))?THERMIA_FC03_FIELD(oemw_desired):THERMIA_FC03_FIELD(native_semantic_target),
                rsp430,sizeof(rsp430),original430,crc430,hex430,sizeof(hex430));
              if (rsp_len430==0) {
                native_transition(4u /* SEMANTIC_ABORT_COUNTED */);
                if ((THERMIA_FC03_FIELD(native_semantic_descriptor)==1 || ((THERMIA_FC03_FIELD(native_semantic_descriptor)>=4 && THERMIA_FC03_FIELD(native_semantic_descriptor)<=18) || (THERMIA_FC03_FIELD(native_semantic_descriptor)==20 || THERMIA_FC03_FIELD(native_semantic_descriptor)==2 || THERMIA_FC03_FIELD(native_semantic_descriptor)==3 || THERMIA_FC03_FIELD(native_semantic_descriptor)==24 || THERMIA_FC03_FIELD(native_semantic_descriptor)==25))) &&
                  THERMIA_FC03_FIELD(w2_curve_desired_pending)) {
                  THERMIA_FC03_FIELD(w1_curve_armed)=false; THERMIA_FC03_FIELD(w1_curve_selector_sent)=false;
                  THERMIA_FC03_FIELD(w1_curve_session_epoch)=0u; THERMIA_FC03_FIELD(w2_curve_desired_pending)=false;
                  (void)0;
                  THERMIA_FC03_OBJECT(thermia_write_last_event).publish_state("W2 ABORT / desired page builder rejected request");
                }
                ESP_LOGE("thermia_native_write","\033[31m[NATIVE_WRITE] ===== GENERIC_BUILD_FAILED page=%04X count=%u word=%u NO_TX NO_RETRY =====\033[0m",
                  unsigned(st),unsigned(ct),unsigned(THERMIA_FC03_FIELD(native_semantic_word)));
              } else {
                do { if (private_diagnostics) { ESP_LOGE("thermia_native_write","\033[31m[NATIVE_WRITE] ===== DESIRED_PAGE_TX_INTENT page=%04X count=%u reg=%04X word=%u original=%u desired=%u deltaWords=%u crc=%04X frame=%s =====\033[0m",
                  unsigned(st),unsigned(ct),unsigned(st+THERMIA_FC03_FIELD(native_semantic_word)),unsigned(THERMIA_FC03_FIELD(native_semantic_word)),
                  unsigned(original430),unsigned(THERMIA_FC03_FIELD(native_semantic_target)),
                  1u,unsigned(crc430),hex430); } } while (false);
                if (!native_page_tx_tx_desired_page(rsp430,rsp_len430,st,ct)) return;
                THERMIA_FC03_FIELD(oemw_physical_attempts)=1u;
                THERMIA_FC03_FIELD(oemw_delivery_ms)=millis(); // actual S92-send success only
                // RC09F1: passive observation starts ONLY after the exact, once-only
                // physically delivered D25 page. No new TX path or lease.
                if(THERMIA_FC03_FIELD(oemw_descriptor)==25u && st==0x042Eu && ct==15u &&
                   THERMIA_FC03_FIELD(oemw_word)==2u && THERMIA_FC03_FIELD(oemw_original)==0u &&
                   THERMIA_FC03_FIELD(oemw_desired)==1u && THERMIA_FC03_FIELD(oemw_physical_attempts)==1u &&
                   THERMIA_FC03_FIELD(w2r65_trial_commit_descriptor)==25u &&
                   THERMIA_FC03_FIELD(w2r65_trial_commit_epoch)==THERMIA_FC03_FIELD(write_arm_ms) &&
                   THERMIA_FC03_FIELD(w2r65_trial_commit_ms)!=0u &&
                   uint32_t(THERMIA_FC03_FIELD(oemw_delivery_ms)-THERMIA_FC03_FIELD(w2r65_trial_commit_ms))<=60000u) {
                  THERMIA_FC03_FIELD(w2r65_topup_tx_ms)=THERMIA_FC03_FIELD(oemw_delivery_ms);
                  THERMIA_FC03_FIELD(w2r65_topup_tx_epoch)=THERMIA_FC03_FIELD(write_arm_ms);
                  const bool baseline_0864=THERMIA_FC03_FIELD(w2r65_0864_epoch)==THERMIA_FC03_FIELD(write_arm_ms) &&
                    THERMIA_FC03_FIELD(w2r65_0864_ms)!=0u &&
                    uint32_t(THERMIA_FC03_FIELD(oemw_delivery_ms)-THERMIA_FC03_FIELD(w2r65_0864_ms))<=45000u &&
                    (THERMIA_FC03_FIELD(w2r65_0864_words)[1u]&0x0004u)==0u;
                  THERMIA_FC03_FIELD(w2r65_topup_observation)=baseline_0864?1u:3u;
                  ESP_LOGW("thermia_topup",
                    "[RC09F1] TOPUP_OBSERVATION_ARMED delivered=1 inactiveBaseline=%u epoch=%u noExtraTX=1",
                    unsigned(baseline_0864),unsigned(THERMIA_FC03_FIELD(write_arm_ms)));
                }
                native_transition(25u /* OEM_WAIT_READBACK */); // OEM pending until true controller FC16.
                native_transition(10u /* SEMANTIC_VALUE_DELIVERED */, millis());
                ESP_LOGW("thermia_oemw",
                  "[OEMW] DESIRED_DELIVERED reg=%04X value=%u userEditCount=%u explicitUserEdit=1 physicalPagesThisEdit=1 WAIT_CONTROLLER_FC16",
                  unsigned(st+THERMIA_FC03_FIELD(oemw_word)),unsigned(THERMIA_FC03_FIELD(oemw_desired)),
                  unsigned(THERMIA_FC03_FIELD(oemw_descriptor)>=1u && THERMIA_FC03_FIELD(oemw_descriptor)<=12u ? THERMIA_FC03_FIELD(w2r25_heating_attempts)[size_t(THERMIA_FC03_FIELD(oemw_descriptor))] : 0u));
                ESP_LOGE("thermia_native_write","\033[31m[NATIVE_WRITE] ===== GENERIC_PAGE_TX page=%04X count=%u reg=%04X word=%u desired=%u wait=FC16_CONFIRM =====\033[0m",
                  unsigned(st),unsigned(ct),unsigned(st+THERMIA_FC03_FIELD(native_semantic_word)),unsigned(THERMIA_FC03_FIELD(native_semantic_word)),unsigned(THERMIA_FC03_FIELD(native_semantic_target)));
              }
            }

          } else if (st==0x0442 && ct==13 && THERMIA_FC03_FIELD(native_legacy_lifecycle_state)[1]==3) {
            const uint32_t cache_age=native_legacy_cached_age(1u,now_ms);
            if (!native_legacy_desired_ready(1u,cache_age)) {
              native_legacy_disable(1u);
              if (THERMIA_FC03_FIELD(native_legacy_lifecycle_sync_valid)[1]) {
                ([&](){ if (!ha_oemw_value_pending(0x0442u,0u)) THERMIA_FC03_OBJECT(exp379_cooling_enabled_control).publish_state(THERMIA_FC03_FIELD(native_current_0442_confirmed_words)[0]==1); }());
                ([&](){ if (!ha_oemw_value_pending(0x0442u,1u)) THERMIA_FC03_OBJECT(exp379_cooling_temp_control).publish_state(float(THERMIA_FC03_FIELD(native_current_0442_confirmed_words)[1])); }());
                ([&](){ if (!ha_oemw_value_pending(0x0442u,3u)) THERMIA_FC03_OBJECT(exp379_cooling_active_control).publish_state(float(THERMIA_FC03_FIELD(native_current_0442_confirmed_words)[3])); }());
              }
              THERMIA_FC03_OBJECT(exp379_status).publish_state("COMPLETE / INCONCLUSIVE / desired-page guard failed / COOLING_NATIVE disabled");
              ESP_LOGE("thermia_native_cooling","\033[31m[COOLING_NATIVE] ===== DESIRED_PAGE_REFUSED page=0442 cacheAge=%ums semanticResponses=%u writeState=%u prodDirty=%04X NO_TX =====\033[0m",
                unsigned(cache_age),unsigned(THERMIA_FC03_FIELD(native_cfg_cooling_semantic_responses)),unsigned(THERMIA_FC03_FIELD(write_write_state)),unsigned(THERMIA_FC03_FIELD(write_dirty_mask)));
            } else {
              const uint8_t tw=THERMIA_FC03_FIELD(native_legacy_target_word)[1];
              uint8_t rsp[31]={0};
              char rsphex[80]={0};
              uint16_t original=0, crc=0;
              const size_t rsp_len=native_legacy_build_desired(1u,
                rsp,sizeof(rsp),original,crc,rsphex,sizeof(rsphex));
              if (rsp_len==0) {
                native_legacy_disable(1u);
                THERMIA_FC03_OBJECT(exp379_status).publish_state("COMPLETE / INCONCLUSIVE / NATIVE_PAGE_TX generic build failed / COOLING_NATIVE disabled");
                ESP_LOGE("thermia_native_page_tx","\033[31m[NATIVE_PAGE_TX] ===== GENERIC_BUILD_FAILED page=0442 count=13 word=%u NO_TX =====\033[0m",unsigned(tw));
                return;
              }
              native_legacy_begin_desired(1u);
              do { if (private_diagnostics) { ESP_LOGE("thermia_native_cooling","\033[31m[COOLING_NATIVE] ===== DESIRED_PAGE_TX_INTENT page=0442 count=13 reg=%04X word=%u original=%u desired=%u deltaWords=1 semanticResponseThisTx=%u/1 crc=%04X frame=%s RAWREQ=%s =====\033[0m",
                unsigned(0x0442 + tw),unsigned(tw),unsigned(original),unsigned(THERMIA_FC03_FIELD(native_legacy_target_value)[1]),unsigned(THERMIA_FC03_FIELD(native_cfg_cooling_semantic_responses)),unsigned(crc),rsphex,raw325); } } while (false);
              if (!native_page_tx_tx_desired_page(rsp,rsp_len,0x0442,13)) return;
              ESP_LOGE("thermia_native_cooling","\033[31m[COOLING_NATIVE] ===== DESIRED_PAGE_TX_EXECUTED page=0442 reg=%04X word=%u desired=%u DE=LOW wait=FC16_0442_13_REPUBLISH =====\033[0m",
                unsigned(0x0442 + tw),unsigned(tw),unsigned(THERMIA_FC03_FIELD(native_legacy_target_value)[1]));
            }

          } else if (st==0x0546 && ct==20 && THERMIA_FC03_FIELD(native_legacy_lifecycle_state)[2]==3) {
            const uint32_t cache_age=native_legacy_cached_age(2u,now_ms);
            if (!native_legacy_desired_ready(2u,cache_age)) {
              native_legacy_disable(2u);
              if (THERMIA_FC03_FIELD(native_legacy_lifecycle_sync_valid)[2]) {
                if (THERMIA_FC03_FIELD(native_cfg_mode_confirmed_mode)==0) ([&](){ if (!ha_oemw_value_pending(0x0546u,13u)) THERMIA_FC03_OBJECT(exp380_operation_mode_control).publish_state("Off"); }());
                else if (THERMIA_FC03_FIELD(native_cfg_mode_confirmed_mode)==1) ([&](){ if (!ha_oemw_value_pending(0x0546u,13u)) THERMIA_FC03_OBJECT(exp380_operation_mode_control).publish_state("Auto"); }());
                else if (THERMIA_FC03_FIELD(native_cfg_mode_confirmed_mode)==2) ([&](){ if (!ha_oemw_value_pending(0x0546u,13u)) THERMIA_FC03_OBJECT(exp380_operation_mode_control).publish_state("Compressor"); }());
                else if (THERMIA_FC03_FIELD(native_cfg_mode_confirmed_mode)==3) ([&](){ if (!ha_oemw_value_pending(0x0546u,13u)) THERMIA_FC03_OBJECT(exp380_operation_mode_control).publish_state("Auxiliary Heater"); }());
                else if (THERMIA_FC03_FIELD(native_cfg_mode_confirmed_mode)==4) ([&](){ if (!ha_oemw_value_pending(0x0546u,13u)) THERMIA_FC03_OBJECT(exp380_operation_mode_control).publish_state("Hot Water"); }());
              }
              THERMIA_FC03_OBJECT(exp380_status).publish_state("COMPLETE / INCONCLUSIVE / desired-page guard failed / OPERATION_NATIVE disabled");
              ESP_LOGE("thermia_native_operation","\033[31m[OPERATION_NATIVE] ===== DESIRED_PAGE_REFUSED page=0546 cacheAge=%ums semanticResponses=%u writeState=%u prodDirty=%04X NO_TX =====\033[0m",
                unsigned(cache_age),unsigned(THERMIA_FC03_FIELD(native_cfg_mode_semantic_responses)),unsigned(THERMIA_FC03_FIELD(write_write_state)),unsigned(THERMIA_FC03_FIELD(write_dirty_mask)));
            } else {
              const uint8_t tw=THERMIA_FC03_FIELD(native_legacy_target_word)[2];
              if (tw!=19) {
                native_legacy_disable(2u);
                if (THERMIA_FC03_FIELD(native_legacy_lifecycle_sync_valid)[2]) {
                  if (THERMIA_FC03_FIELD(native_cfg_mode_confirmed_mode)==0) ([&](){ if (!ha_oemw_value_pending(0x0546u,13u)) THERMIA_FC03_OBJECT(exp380_operation_mode_control).publish_state("Off"); }());
                  else if (THERMIA_FC03_FIELD(native_cfg_mode_confirmed_mode)==1) ([&](){ if (!ha_oemw_value_pending(0x0546u,13u)) THERMIA_FC03_OBJECT(exp380_operation_mode_control).publish_state("Auto"); }());
                  else if (THERMIA_FC03_FIELD(native_cfg_mode_confirmed_mode)==2) ([&](){ if (!ha_oemw_value_pending(0x0546u,13u)) THERMIA_FC03_OBJECT(exp380_operation_mode_control).publish_state("Compressor"); }());
                  else if (THERMIA_FC03_FIELD(native_cfg_mode_confirmed_mode)==3) ([&](){ if (!ha_oemw_value_pending(0x0546u,13u)) THERMIA_FC03_OBJECT(exp380_operation_mode_control).publish_state("Auxiliary Heater"); }());
                  else if (THERMIA_FC03_FIELD(native_cfg_mode_confirmed_mode)==4) ([&](){ if (!ha_oemw_value_pending(0x0546u,13u)) THERMIA_FC03_OBJECT(exp380_operation_mode_control).publish_state("Hot Water"); }());
                  if (THERMIA_FC03_FIELD(native_cfg_confirmed_link)<=1) (void)0;
                }
                THERMIA_FC03_OBJECT(exp380_status).publish_state("COMPLETE / INCONCLUSIVE / invalid 0546 target word");
                return;
              }
              uint8_t rsp[45]={0};
              char rsphex[100]={0};
              uint16_t original=0, crc=0;
              const size_t rsp_len=native_legacy_build_desired(2u,
                rsp,sizeof(rsp),original,crc,rsphex,sizeof(rsphex));
              if (rsp_len==0) {
                native_legacy_disable(2u);
                THERMIA_FC03_OBJECT(exp380_status).publish_state("COMPLETE / INCONCLUSIVE / NATIVE_PAGE_TX generic build failed / OPERATION_NATIVE disabled");
                ESP_LOGE("thermia_native_page_tx","\033[31m[NATIVE_PAGE_TX] ===== GENERIC_BUILD_FAILED page=0546 count=20 word=%u NO_TX =====\033[0m",unsigned(tw));
                return;
              }

              native_legacy_begin_desired(2u);
              do { if (private_diagnostics) { ESP_LOGE("thermia_native_optional","\033[31m[OPTIONAL_CONFIG] ===== DESIRED_PAGE_TX_INTENT page=0546 count=20 reg=%04X word=%u original=%u desired=%u deltaWords=1 semanticResponseThisTx=%u/1 crc=%04X frame=%s RAWREQ=%s =====\033[0m",
                unsigned(0x0546+tw),unsigned(tw),unsigned(original),unsigned(THERMIA_FC03_FIELD(native_legacy_target_value)[2]),unsigned(THERMIA_FC03_FIELD(native_cfg_mode_semantic_responses)),unsigned(crc),rsphex,raw325); } } while (false);
              if (!native_page_tx_tx_desired_page(rsp,rsp_len,0x0546,20)) return;
              ESP_LOGE("thermia_native_optional","\033[31m[OPTIONAL_CONFIG] ===== DESIRED_PAGE_TX_EXECUTED page=0546 reg=%04X word=%u desired=%u DE=LOW wait=FC16_0546_20_REPUBLISH =====\033[0m",
                unsigned(0x0546+tw),unsigned(tw),unsigned(THERMIA_FC03_FIELD(native_legacy_target_value)[2]));
            }
          } else if (st==0x03E8 && ct==14 && ws==6) {
            do { if (private_diagnostics) { ESP_LOGE("thermia_write","\033[31m[WRITE] ===== REFRESH_UNEXPECTED_FC03_PULL start=03E8 count=14 W1_was_0000 W3bit0_was_1 NO_PAGE_RESPONSE semanticTX=DISABLED runtimeService=CONTINUE RAW=%s =====\033[0m",raw325); } } while (false);
            THERMIA_FC03_FIELD(write_write_state)=7;
            THERMIA_FC03_FIELD(write_refresh_request_ms)=0;
            THERMIA_FC03_FIELD(write_pending_valid)=false; THERMIA_FC03_FIELD(write_queue_not_before_ms)=0; THERMIA_FC03_FIELD(write_dirty_mask)=0; THERMIA_FC03_FIELD(write_dirty_queue_ms)=0;
            THERMIA_FC03_OBJECT(thermia_write_status).publish_state("COMPLETE / INCONCLUSIVE / refresh-only produced unexpected FC03 pull / runtime-only");
            THERMIA_FC03_OBJECT(thermia_write_last_event).publish_state("W3-only refresh unexpectedly produced FC03 03E8; page response withheld; semantic TX disabled");
            return;
          } else if (st==0x03E8 && ct==14 && ws==2) {
            const uint32_t cache_age=THERMIA_FC03_FIELD(write_page_cache_ms)?now_ms-THERMIA_FC03_FIELD(write_page_cache_ms):0xFFFFFFFFUL;
            const uint8_t wi=THERMIA_FC03_FIELD(write_write_word_index);
            if (!THERMIA_FC03_FIELD(write_page_cache_valid) || cache_age>300000UL || THERMIA_FC03_FIELD(write_semantic_response_count)>=1 ||
                !(wi==0 || wi==1 || wi==2 || wi==3 || wi==4 || wi==5 || wi==6 || wi==7 || wi==8 || wi==12)) {
              ESP_LOGE("thermia_write","\033[31m[WRITE] ===== DESIRED_PAGE_REFUSED cacheValid=%u cacheAge=%ums semanticResponses=%u word=%u NO_TX =====\033[0m",
                unsigned(THERMIA_FC03_FIELD(write_page_cache_valid)),unsigned(cache_age),unsigned(THERMIA_FC03_FIELD(write_semantic_response_count)),unsigned(wi));
              write_stop("COMPLETE / INCONCLUSIVE / desired-page response guard failed", "cache invalid/stale, selected word invalid, or semantic response budget exhausted");
            } else {
              uint16_t words[14]={
                THERMIA_FC03_FIELD(native_heating_cache_words)[0],THERMIA_FC03_FIELD(native_heating_cache_words)[1],THERMIA_FC03_FIELD(native_heating_cache_words)[2],THERMIA_FC03_FIELD(native_heating_cache_words)[3],
                THERMIA_FC03_FIELD(native_heating_cache_words)[4],THERMIA_FC03_FIELD(native_heating_cache_words)[5],THERMIA_FC03_FIELD(native_heating_cache_words)[6],THERMIA_FC03_FIELD(native_heating_cache_words)[7],
                THERMIA_FC03_FIELD(native_heating_cache_words)[8],THERMIA_FC03_FIELD(native_heating_cache_words)[9],THERMIA_FC03_FIELD(native_heating_cache_words)[10],THERMIA_FC03_FIELD(native_heating_cache_words)[11],
                THERMIA_FC03_FIELD(native_heating_cache_words)[12],THERMIA_FC03_FIELD(native_heating_cache_words)[13]
              };
              uint8_t rsp[33]={0};
              char rsphex[80]={0};
              uint16_t original=0, crc=0;
              const size_t rsp_len=native_page_tx_build_desired_page(
                14,words,wi,THERMIA_FC03_FIELD(write_target_value),
                rsp,sizeof(rsp),original,crc,rsphex,sizeof(rsphex));
              if (rsp_len==0) {
                ESP_LOGE("thermia_native_page_tx","\033[31m[NATIVE_PAGE_TX] ===== GENERIC_BUILD_FAILED page=03E8 count=14 word=%u NO_TX =====\033[0m",unsigned(wi));
                write_stop("COMPLETE / INCONCLUSIVE / NATIVE_PAGE_TX generic desired-page build failed",
                           "03E8 desired page not transmitted");
                return;
              }
              THERMIA_FC03_FIELD(write_semantic_response_count)++; THERMIA_FC03_FIELD(write_desired_ms)=millis(); THERMIA_FC03_FIELD(write_write_state)=3;

              do { if (private_diagnostics) { ESP_LOGE("thermia_write","\033[31m[WRITE] ===== DESIRED_PAGE_TX_INTENT reg=%04X word=%u original=%u desired=%u deltaWords=1 semanticResponseThisTx=%u/1 crc=%04X frame=%s RAWREQ=%s =====\033[0m",
                unsigned(THERMIA_FC03_FIELD(write_write_register)),unsigned(wi),unsigned(original),unsigned(THERMIA_FC03_FIELD(write_target_value)),unsigned(THERMIA_FC03_FIELD(write_semantic_response_count)),unsigned(crc),rsphex,raw325); } } while (false);
              if (!native_page_tx_tx_desired_page(rsp,rsp_len,0x03E8,14)) return;
              ESP_LOGE("thermia_write","\033[31m[WRITE] ===== DESIRED_PAGE_TX_EXECUTED reg=%04X word=%u desired=%u DE=LOW wait=FC16_03E8_14_REPUBLISH =====\033[0m",
                unsigned(THERMIA_FC03_FIELD(write_write_register)),unsigned(wi),unsigned(THERMIA_FC03_FIELD(write_target_value)));
            }

          } else {
            THERMIA_FC03_FIELD(write_runtime_unknown_fc03_count)++;

            do { if (private_diagnostics) { ESP_LOGE("thermia_write","\033[31m[WRITE] ===== RUNTIME_UNEXPECTED_FC03 start=%04X count=%u writeState=%u NO_TX RAW=%s =====\033[0m",
              unsigned(st),unsigned(ct),unsigned(ws),raw325); } } while (false);
            // A read request without an outstanding application response
            // is not by itself a native-session failure. Do not send a
            // synthetic FC03 response; the known runtime survives.
            if (ws==0 && THERMIA_FC03_FIELD(native_legacy_lifecycle_state)[0]!=3 && THERMIA_FC03_FIELD(native_legacy_lifecycle_state)[1]!=3 &&
                THERMIA_FC03_FIELD(native_legacy_lifecycle_state)[2]!=3 && 0u!=4) {
              THERMIA_FC03_FIELD(s92_r3_fc03_no_response)++;
              ESP_LOGW("s92_r3", "FC03 observed without response context: preserved native runtime; NO_TX");
            } else {
              write_stop("COMPLETE / INCONCLUSIVE / unexpected runtime FC03",
                         "FC03 appeared during a pending application transaction; no response");
            }
          }
        } else {
          do { if (private_diagnostics) { ESP_LOGE("thermia_write","\033[31m[WRITE] ===== EARLY_FC03 stage=%u start=%04X count=%u NO_TX RAW=%s =====\033[0m",
            unsigned(THERMIA_FC03_FIELD(write_stage)),unsigned(st),unsigned(ct),raw325); } } while (false);
          write_stop("COMPLETE / INCONCLUSIVE / FC03 before full tail completion","early FC03 captured; no response");
        }
      }
#endif // THERMIA_FC03_BODY_ACTIVE

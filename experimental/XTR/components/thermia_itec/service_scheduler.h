#pragma once
#include "common.h"
#include "initializers.h"
#include "runtime_state.h"
namespace thermia_clean {
using namespace esphome;
// Service-dev085.6 PRIVATE source line 35256: interval / 2 / then / 0
template <class Bindings>
inline void interval_2_then_0(Bindings& bindings) {
  Bindings& thermia_ctx = bindings;
  const uint8_t st=thermia_ctx.runtime.service.svc13_state;
  const uint32_t t=millis(), epoch=thermia_ctx.runtime.session.write_arm_ms;
  if(thermia_ctx.svc36_stop_trial_enable->state && (!thermia_ctx.runtime.service.svc40_permission_ms || thermia_ctx.runtime.service.svc40_permission_epoch!=epoch ||
     thermia_ctx.runtime.session.main01_m6_session_state!=5u || thermia_ctx.runtime.session.main01_native_accepted_epoch!=epoch ||
     thermia_ctx.runtime.session.w2r36_abort_latched)) {
    thermia_ctx.svc36_stop_trial_enable->turn_off();
    return;
  }
  if(thermia_ctx.runtime.service.svc40_wait_ms) {
    const uint32_t since=thermia_ctx.runtime.service.svc40_wait_ms;
    const bool live=epoch && thermia_ctx.runtime.service.svc40_wait_epoch==epoch && thermia_ctx.runtime.service.svc40_permission_epoch==epoch &&
      thermia_ctx.svc36_stop_trial_enable->state && thermia_ctx.runtime.session.main01_m6_session_state==5u &&
      thermia_ctx.runtime.session.main01_native_accepted_epoch==epoch && !thermia_ctx.runtime.session.w2r36_abort_latched &&
      !thermia_ctx.runtime.refresh.svc5_0410_lockout && uint32_t(t-since)<90000u;
    if(!live) {
      thermia_ctx.runtime.service.svc40_wait_ms=0u;
      thermia_ctx.svc13_trial_status->publish_state("CANCELLED / fresh-read wait expired or owner lost / NO SETTING TX");
      thermia_ctx.svc36_stop_trial_enable->turn_off();
      return;
    }
    if(!thermia_ctx.runtime.refresh.svc9_0410_auto_pending && thermia_ctx.runtime.refresh.svc9_0410_auto_success_epoch==epoch &&
       thermia_ctx.runtime.refresh.svc9_0410_auto_success_ms && int32_t(thermia_ctx.runtime.refresh.svc9_0410_auto_success_ms-since)>=0 &&
       thermia_ctx.runtime.refresh.svc8_0410_owned_ack_epoch==epoch && int32_t(thermia_ctx.runtime.refresh.svc8_0410_owned_ack_ms-since)>=0) {
      const unsigned base=0x0410u-0x03E8u;
      bool same=thermia_ctx.runtime.cache.svc1_words.size()>=base+22u && thermia_ctx.runtime.cache.native_register_metadata[0].size()>=base+22u && thermia_ctx.runtime.cache.native_register_metadata[1].size()>=base+22u;
      if(same)for(unsigned i=0;i<22u;i++)if(thermia_ctx.runtime.cache.svc1_words[base+i]!=thermia_ctx.runtime.service.svc40_wait_snapshot[i] ||
        thermia_ctx.runtime.cache.native_register_metadata[1][base+i]!=epoch || !thermia_ctx.runtime.cache.native_register_metadata[0][base+i] ||
        thermia_ctx.runtime.cache.native_register_metadata[0][base+i]!=thermia_ctx.runtime.cache.native_register_metadata[0][base] || int32_t(thermia_ctx.runtime.cache.native_register_metadata[0][base+i]-since)<0)same=false;
      const int off=thermia_ctx.runtime.service.svc40_wait_offset;const float target=float(thermia_ctx.runtime.service.svc40_wait_target);
      thermia_ctx.runtime.service.svc40_wait_ms=0u; // consume BEFORE one execution; no retry
      if(!same) {
        thermia_ctx.svc13_trial_status->publish_state("CANCELLED / controller baseline changed; re-enter desired value / NO SETTING TX");
        thermia_ctx.svc36_stop_trial_enable->turn_off();
      } else {
        ESP_LOGW("thermia_service","[SVC40] FRESH_READ_CONFIRMED / revalidate one explicit edit");
        const unsigned used=thermia_ctx.runtime.service.svc40_used_edits;
        const bool already=thermia_ctx.runtime.cache.svc1_words[base+unsigned(off)]==uint16_t(target);
        thermia_ctx.runtime.service.svc40_replaying=true;
        thermia_ctx.svc36_request->execute(off,target);
        thermia_ctx.runtime.service.svc40_replaying=false;
        if(thermia_ctx.runtime.service.svc46_count && thermia_ctx.runtime.service.svc40_used_edits==used && !already) {
          thermia_ctx.runtime.service.svc46_count=0u;thermia_ctx.runtime.service.svc46_epoch=0u;
          thermia_ctx.svc46_queue_status->publish_state("CANCELLED / fresh-read edit failed revalidation; pending edits discarded / NO further TX");
          ESP_LOGW("thermia_service","[SVC46] QUEUE_CANCELLED fresh-read edit rejected / NO TX");
        }
      }
    }
    return;
  }
  if(st==8u && !thermia_ctx.runtime.service.svc15_fault_latched) {
    thermia_ctx.runtime.service.svc15_fault_latched=true;
    thermia_ctx.svc36_stop_trial_enable->turn_off();
    return;
  }
  if(thermia_ctx.runtime.service.svc46_count && (!epoch || thermia_ctx.runtime.service.svc46_epoch!=epoch || !thermia_ctx.svc36_stop_trial_enable->state ||
     thermia_ctx.runtime.service.svc40_permission_epoch!=epoch || st==8u || thermia_ctx.runtime.service.svc15_fault_latched ||
     thermia_ctx.runtime.session.w2r36_abort_latched || !thermia_ctx.runtime.session.write_active || thermia_ctx.runtime.session.main01_m6_session_state!=5u ||
     thermia_ctx.runtime.session.main01_native_accepted_epoch!=epoch)) {
    const unsigned n=thermia_ctx.runtime.service.svc46_count;thermia_ctx.runtime.service.svc46_count=0u;thermia_ctx.runtime.service.svc46_epoch=0u;
    thermia_ctx.svc46_queue_status->publish_state("CANCELLED / previous transaction failed or session/permission lost / NO further TX");
    ESP_LOGW("thermia_service","[SVC46] QUEUE_CANCELLED terminal or owner lost / %u pending edits",n);return;
  }
  if(thermia_ctx.runtime.service.svc46_count && (st==0u || st==7u)) {
    const unsigned n=thermia_ctx.runtime.service.svc46_count,off=thermia_ctx.runtime.service.svc46_offsets[0];
    const unsigned page=::thermia_clean::initializers::svc43_page(off),base=page-0x03E8u,count=::thermia_clean::initializers::svc43_count(off),word=::thermia_clean::initializers::svc43_word(off);
    const uint16_t target=thermia_ctx.runtime.service.svc46_targets[0];
    bool same=epoch && thermia_ctx.runtime.service.svc46_epoch==epoch && thermia_ctx.svc36_stop_trial_enable->state &&
      thermia_ctx.runtime.service.svc40_permission_epoch==epoch && !thermia_ctx.runtime.service.svc15_fault_latched &&
      thermia_ctx.runtime.service.svc46_times[0] && uint32_t(t-thermia_ctx.runtime.service.svc46_times[0])<90000u &&
      thermia_ctx.runtime.cache.svc1_words.size()>=base+count && thermia_ctx.runtime.cache.native_register_metadata[1].size()>=base+count && thermia_ctx.runtime.cache.native_register_metadata[0].size()>=base+count;
    if(same)for(unsigned i=0;i<count;i++)if(thermia_ctx.runtime.cache.native_register_metadata[1][base+i]!=epoch ||
      !thermia_ctx.runtime.cache.native_register_metadata[0][base+i] || thermia_ctx.runtime.cache.native_register_metadata[0][base+i]!=thermia_ctx.runtime.cache.native_register_metadata[0][base] ||
      uint32_t(t-thermia_ctx.runtime.cache.native_register_metadata[0][base+i])>300000u || thermia_ctx.runtime.cache.svc1_words[base+i]!=thermia_ctx.runtime.service.svc46_snapshots[i])same=false;
    if(!same) {
      thermia_ctx.runtime.service.svc46_count=0u;thermia_ctx.runtime.service.svc46_epoch=0u;
      thermia_ctx.svc46_queue_status->publish_state("CANCELLED / queued source changed, expired or session lost / re-enter edits / NO TX");
      ESP_LOGW("thermia_service","[SVC46] QUEUE_CANCELLED baseline/expiry/session / %u pending edits NO TX",n);return;
    }
    const bool already=thermia_ctx.runtime.cache.svc1_words[base+word]==target;
    for(unsigned k=1;k<n;k++) {
      thermia_ctx.runtime.service.svc46_offsets[k-1]=thermia_ctx.runtime.service.svc46_offsets[k];thermia_ctx.runtime.service.svc46_targets[k-1]=thermia_ctx.runtime.service.svc46_targets[k];thermia_ctx.runtime.service.svc46_times[k-1]=thermia_ctx.runtime.service.svc46_times[k];
      for(unsigned i=0;i<22u;i++)thermia_ctx.runtime.service.svc46_snapshots[(k-1)*22u+i]=thermia_ctx.runtime.service.svc46_snapshots[k*22u+i];
    }
    thermia_ctx.runtime.service.svc46_count=uint8_t(n-1u);
    const unsigned used=thermia_ctx.runtime.service.svc40_used_edits;
    thermia_ctx.runtime.service.svc46_dispatching=true;
    thermia_ctx.svc36_request->execute(int(off),float(int16_t(target)));
    thermia_ctx.runtime.service.svc46_dispatching=false;
    const bool accepted=thermia_ctx.runtime.service.svc40_used_edits>used || thermia_ctx.runtime.service.svc40_wait_ms!=0u;
    if(!accepted && !already) {
      thermia_ctx.runtime.service.svc46_count=0u;thermia_ctx.runtime.service.svc46_epoch=0u;
      thermia_ctx.svc46_queue_status->publish_state("CANCELLED / queued edit failed revalidation; inspect Write Status / NO further TX");
      ESP_LOGW("thermia_service","[SVC46] QUEUE_REVALIDATION_FAILED reg=%04X / remaining discarded",page+word);return;
    }
    char msg[100];snprintf(msg,sizeof(msg),"%s / register %04X / %u remaining",accepted?"DISPATCHED (not confirmed)":"ALREADY SET (no TX)",page+word,unsigned(thermia_ctx.runtime.service.svc46_count));
    thermia_ctx.svc46_queue_status->publish_state(msg);
    ESP_LOGW("thermia_service","[SVC46] QUEUE_DISPATCH reg=%04X remaining=%u accepted=%u",page+word,unsigned(thermia_ctx.runtime.service.svc46_count),unsigned(accepted));
    return;
  }
  if(st==9u) {
    // DEV014 queued user initiation; no physical TX in this interval.
    // No re-arming once expired and no change of controller session.
    const bool timed=thermia_ctx.runtime.service.svc13_arm_ms!=0u &&
      uint32_t(t-thermia_ctx.runtime.service.svc13_arm_ms)<=45000u;
    if(!timed || !((thermia_ctx.runtime.service.svc36_offset==13u && (thermia_ctx.svc36_stop_trial_enable->state && thermia_ctx.runtime.service.svc40_permission_ms && thermia_ctx.runtime.service.svc40_permission_epoch==thermia_ctx.runtime.session.write_arm_ms)) || (::thermia_clean::initializers::svc38_is_trial(thermia_ctx.runtime.service.svc36_offset) && (thermia_ctx.svc36_stop_trial_enable->state && thermia_ctx.runtime.service.svc40_permission_ms && thermia_ctx.runtime.service.svc40_permission_epoch==thermia_ctx.runtime.session.write_arm_ms) && thermia_ctx.runtime.session.main01_cm930_shadow_epoch==thermia_ctx.runtime.session.write_arm_ms && thermia_ctx.runtime.session.main01_cm930_shadow_version==242u && thermia_ctx.runtime.session.main01_cm930_info_product_epoch==thermia_ctx.runtime.session.write_arm_ms && thermia_ctx.runtime.session.main01_cm930_info_product_code==23u && !thermia_ctx.runtime.transactions.w2r79f_write_user_manual_lockout && ((thermia_ctx.runtime.service.svc36_offset<15u || thermia_ctx.runtime.service.svc36_offset>17u) || ((thermia_ctx.runtime.cache.svc1_words.size()>0x6Eu && thermia_ctx.runtime.cache.native_register_metadata[0].size()>0x6Eu && thermia_ctx.runtime.cache.native_register_metadata[1].size()>0x6Eu && thermia_ctx.runtime.cache.native_register_metadata[1][0x6Eu]==thermia_ctx.runtime.session.write_arm_ms && thermia_ctx.runtime.cache.native_register_metadata[0][0x6Eu] && uint32_t(millis()-thermia_ctx.runtime.cache.native_register_metadata[0][0x6Eu])<=210000u && thermia_ctx.runtime.cache.svc1_words[0x6Eu]>=1u && thermia_ctx.runtime.cache.svc1_words[0x6Eu]<=6u) && (thermia_ctx.runtime.cache.native_current_page_epoch[3]==thermia_ctx.runtime.session.write_arm_ms && thermia_ctx.runtime.cache.native_current_page_rx_ms[3] && uint32_t(millis()-thermia_ctx.runtime.cache.native_current_page_rx_ms[3])<=300000u && thermia_ctx.runtime.cache.native_current_register_bank[0][3].size()==20u && (thermia_ctx.runtime.cache.native_current_register_bank[0][3][13u]==1u || thermia_ctx.runtime.cache.native_current_register_bank[0][3][13u]==3u)))))) || epoch==0u || thermia_ctx.runtime.service.svc13_epoch!=epoch ||
       !thermia_ctx.runtime.session.write_active || thermia_ctx.runtime.session.write_stage!=40u ||
       thermia_ctx.runtime.session.main01_m6_session_epoch!=epoch ||
       thermia_ctx.runtime.session.main01_native_accepted_epoch!=epoch ||
       thermia_ctx.runtime.session.main01_m6_session_state!=5u || thermia_ctx.runtime.session.w2r36_abort_latched) {
      thermia_ctx.runtime.service.svc13_state=8u;
      thermia_ctx.svc13_trial_status->publish_state(
        "COMPLETE / INCONCLUSIVE / qualified idle slot not available within 45s / NO Service TX");
      ESP_LOGW("thermia_service","[SVC14] WAIT_TIMEOUT_OR_OWNER_LOST NO_TX=1 waitOK=%u",unsigned(timed));
      return;
    }
    bool queue_free=true;
    if(!::thermia_clean::initializers::native_write_queue_empty(thermia_ctx.runtime.transactions.w2r78_queue_descriptor))queue_free=false;
    const bool heating=::thermia_clean::initializers::svc48_is_current(thermia_ctx.runtime.service.svc36_offset);
    const bool cooling=::thermia_clean::initializers::svc43_page(thermia_ctx.runtime.service.svc36_offset)==0x0442u;
    const bool optimum=::thermia_clean::initializers::svc52_is_optimum(thermia_ctx.runtime.service.svc36_offset);
    const bool defrost=::thermia_clean::initializers::svc54_is_defrost(thermia_ctx.runtime.service.svc36_offset);
    const bool auxiliary=::thermia_clean::initializers::svc55_is_aux(thermia_ctx.runtime.service.svc36_offset);
    const bool calibration=::thermia_clean::initializers::svc57_is_cal(thermia_ctx.runtime.service.svc36_offset);
    const bool installation=::thermia_clean::initializers::svc58_is_install(thermia_ctx.runtime.service.svc36_offset);
    const unsigned base=::thermia_clean::initializers::svc43_page(thermia_ctx.runtime.service.svc36_offset)-0x03E8u;
    const unsigned count=::thermia_clean::initializers::svc43_count(thermia_ctx.runtime.service.svc36_offset), word=::thermia_clean::initializers::svc43_word(thermia_ctx.runtime.service.svc36_offset);
    const uint32_t ttl=(heating || optimum || defrost || auxiliary || calibration || installation)?300000u:210000u;
    bool source_ok=thermia_ctx.runtime.cache.svc1_words.size()>=base+count &&
      thermia_ctx.runtime.cache.native_register_metadata[1].size()>=base+count &&
      (([&]()->bool { const unsigned d=unsigned(thermia_ctx.runtime.service.svc36_offset); const uint16_t target=uint16_t(thermia_ctx.runtime.service.svc15_target); const uint32_t e=thermia_ctx.runtime.session.write_arm_ms, now=millis(); return ::thermia_clean::service_adapter::applicable(d,target,e,now,thermia_ctx.svc58_topology_permission->state,thermia_ctx.runtime.service.svc58_topology_epoch,thermia_ctx.runtime.cache.svc1_words,thermia_ctx.runtime.cache.native_register_metadata,thermia_ctx.runtime.cache.c5dn_hydraulic_rx_ms,thermia_ctx.runtime.telemetry.w2r65_0820_ms,thermia_ctx.runtime.session.native_session_order_floor,thermia_ctx.runtime.cache.c5dn_hydraulic_words,thermia_ctx.runtime.telemetry.w2r65_0820_words,[](){return millis();}); }()) && (::thermia_clean::initializers::svc38_valid(thermia_ctx.runtime.service.svc36_offset,thermia_ctx.runtime.service.svc15_target,thermia_ctx.runtime.service.svc15_original,thermia_ctx.runtime.service.svc13_snapshot[13u],thermia_ctx.runtime.service.svc13_snapshot[20u]) && (!::thermia_clean::initializers::svc52_is_optimum(thermia_ctx.runtime.service.svc36_offset) || ::thermia_clean::initializers::svc52_pair_valid(thermia_ctx.runtime.service.svc36_offset,thermia_ctx.runtime.service.svc15_target,thermia_ctx.runtime.service.svc13_snapshot.data())))) &&
      thermia_ctx.runtime.cache.svc1_words[base+word]==thermia_ctx.runtime.service.svc15_original &&
      ((thermia_ctx.runtime.service.svc36_offset==13u && (thermia_ctx.svc36_stop_trial_enable->state && thermia_ctx.runtime.service.svc40_permission_ms && thermia_ctx.runtime.service.svc40_permission_epoch==thermia_ctx.runtime.session.write_arm_ms)) || (::thermia_clean::initializers::svc38_is_trial(thermia_ctx.runtime.service.svc36_offset) && (thermia_ctx.svc36_stop_trial_enable->state && thermia_ctx.runtime.service.svc40_permission_ms && thermia_ctx.runtime.service.svc40_permission_epoch==thermia_ctx.runtime.session.write_arm_ms) && thermia_ctx.runtime.session.main01_cm930_shadow_epoch==thermia_ctx.runtime.session.write_arm_ms && thermia_ctx.runtime.session.main01_cm930_shadow_version==242u && thermia_ctx.runtime.session.main01_cm930_info_product_epoch==thermia_ctx.runtime.session.write_arm_ms && thermia_ctx.runtime.session.main01_cm930_info_product_code==23u && !thermia_ctx.runtime.transactions.w2r79f_write_user_manual_lockout && ((thermia_ctx.runtime.service.svc36_offset<15u || thermia_ctx.runtime.service.svc36_offset>17u) || ((thermia_ctx.runtime.cache.svc1_words.size()>0x6Eu && thermia_ctx.runtime.cache.native_register_metadata[0].size()>0x6Eu && thermia_ctx.runtime.cache.native_register_metadata[1].size()>0x6Eu && thermia_ctx.runtime.cache.native_register_metadata[1][0x6Eu]==thermia_ctx.runtime.session.write_arm_ms && thermia_ctx.runtime.cache.native_register_metadata[0][0x6Eu] && uint32_t(millis()-thermia_ctx.runtime.cache.native_register_metadata[0][0x6Eu])<=210000u && thermia_ctx.runtime.cache.svc1_words[0x6Eu]>=1u && thermia_ctx.runtime.cache.svc1_words[0x6Eu]<=6u) && (thermia_ctx.runtime.cache.native_current_page_epoch[3]==thermia_ctx.runtime.session.write_arm_ms && thermia_ctx.runtime.cache.native_current_page_rx_ms[3] && uint32_t(millis()-thermia_ctx.runtime.cache.native_current_page_rx_ms[3])<=300000u && thermia_ctx.runtime.cache.native_current_register_bank[0][3].size()==20u && (thermia_ctx.runtime.cache.native_current_register_bank[0][3][13u]==1u || thermia_ctx.runtime.cache.native_current_register_bank[0][3][13u]==3u)))))) &&
      (installation ? ([&]()->bool { if(!epoch)return false; if(base==0x0546u-0x03E8u){ if(thermia_ctx.runtime.cache.native_current_register_bank[0][3].size()!=20u)return false; return ::thermia_clean::initializers::native_owned_page_fresh(base,20u,epoch,t,thermia_ctx.runtime.cache.native_current_page_epoch[3],thermia_ctx.runtime.cache.native_current_page_rx_ms[3],thermia_ctx.runtime.cache.native_current_register_bank[0][3].data(),thermia_ctx.runtime.cache.svc1_words,thermia_ctx.runtime.cache.native_register_metadata); } return ::thermia_clean::initializers::native_owned_page_fresh(base,18u,epoch,t,thermia_ctx.runtime.cache.native_service_owned_metadata[0][4],thermia_ctx.runtime.cache.native_service_owned_metadata[1][4],(thermia_ctx.runtime.cache.native_service_owned_words.data()+60u),thermia_ctx.runtime.cache.svc1_words,thermia_ctx.runtime.cache.native_register_metadata); }()) : calibration ? ::thermia_clean::initializers::native_owned_page_fresh(base,18u,epoch,t,thermia_ctx.runtime.cache.native_service_owned_metadata[0][3],thermia_ctx.runtime.cache.native_service_owned_metadata[1][3],(thermia_ctx.runtime.cache.native_service_owned_words.data()+42u),thermia_ctx.runtime.cache.svc1_words,thermia_ctx.runtime.cache.native_register_metadata) : auxiliary ? ::thermia_clean::initializers::native_owned_page_fresh(base,12u,epoch,t,thermia_ctx.runtime.cache.native_service_owned_metadata[0][2],thermia_ctx.runtime.cache.native_service_owned_metadata[1][2],(thermia_ctx.runtime.cache.native_service_owned_words.data()+30u),thermia_ctx.runtime.cache.svc1_words,thermia_ctx.runtime.cache.native_register_metadata) : defrost ? ::thermia_clean::initializers::native_owned_page_fresh(base,19u,epoch,t,thermia_ctx.runtime.cache.native_service_owned_metadata[0][1],thermia_ctx.runtime.cache.native_service_owned_metadata[1][1],(thermia_ctx.runtime.cache.native_service_owned_words.data()+11u),thermia_ctx.runtime.cache.svc1_words,thermia_ctx.runtime.cache.native_register_metadata) : optimum ? ::thermia_clean::initializers::native_owned_page_fresh(base,11u,epoch,t,thermia_ctx.runtime.cache.native_service_owned_metadata[0][0],thermia_ctx.runtime.cache.native_service_owned_metadata[1][0],(thermia_ctx.runtime.cache.native_service_owned_words.data()+0u),thermia_ctx.runtime.cache.svc1_words,thermia_ctx.runtime.cache.native_register_metadata) : heating ? (cooling ? (thermia_ctx.runtime.cache.native_current_page_epoch[2]==epoch && thermia_ctx.runtime.cache.native_current_page_rx_ms[2] && uint32_t(t-thermia_ctx.runtime.cache.native_current_page_rx_ms[2])<=300000u && thermia_ctx.runtime.cache.native_current_register_bank[0][2].size()==13u) : (thermia_ctx.runtime.cache.native_current_page_epoch[1]==epoch && thermia_ctx.runtime.cache.native_current_page_rx_ms[1] && uint32_t(t-thermia_ctx.runtime.cache.native_current_page_rx_ms[1])<=300000u && thermia_ctx.runtime.cache.native_current_register_bank[0][1].size()==15u)) : (thermia_ctx.runtime.refresh.svc5_0410_22_rx_ms!=0u &&
      uint32_t(t-thermia_ctx.runtime.refresh.svc5_0410_22_rx_ms)<=210000u));
    if(source_ok) for(unsigned i=0u;i<count;i++) {
      if(thermia_ctx.runtime.cache.native_register_metadata[1][base+i]!=epoch ||
         (::thermia_clean::initializers::svc38_is_trial(thermia_ctx.runtime.service.svc36_offset) && thermia_ctx.runtime.cache.native_register_metadata[0][base+i]!=thermia_ctx.runtime.cache.native_register_metadata[0][base]) ||
         thermia_ctx.runtime.cache.native_register_metadata[0][base+i]==0u ||
         uint32_t(t-thermia_ctx.runtime.cache.native_register_metadata[0][base+i])>ttl ||
         thermia_ctx.runtime.cache.svc1_words[base+i]!=thermia_ctx.runtime.service.svc13_snapshot[i] ||
         (heating && ((cooling?thermia_ctx.runtime.cache.native_current_register_bank[0][2].size()!=13u:thermia_ctx.runtime.cache.native_current_register_bank[0][1].size()!=15u) || (cooling?thermia_ctx.runtime.cache.native_current_register_bank[0][2][i]:thermia_ctx.runtime.cache.native_current_register_bank[0][1][i])!=thermia_ctx.runtime.service.svc13_snapshot[i])))
         source_ok=false;
    }
    if(!source_ok) {
      thermia_ctx.runtime.service.svc13_state=8u;
      thermia_ctx.svc13_trial_status->publish_state(
        "COMPLETE / INCONCLUSIVE / controller Service baseline changed while waiting / NO TX");
      ESP_LOGW("thermia_service","[SVC14] WAIT_SOURCE_CHANGED NO_TX=1");
      return;
    }
    const bool session=thermia_ctx.runtime.session.write_active && thermia_ctx.runtime.session.write_stage==40u &&
      thermia_ctx.runtime.session.main01_m6_session_state==5u &&
      ::thermia_clean::initializers::native_session_identity(epoch,thermia_ctx.runtime.session.main01_m6_session_epoch,thermia_ctx.runtime.session.main01_native_accepted_epoch,thermia_ctx.runtime.session.main01_cm930_shadow_epoch,thermia_ctx.runtime.session.main01_cm930_shadow_version) &&
      (thermia_ctx.runtime.session.main01_cm930_shadow_state==1u || thermia_ctx.runtime.session.main01_cm930_shadow_state==2u) &&
      thermia_ctx.runtime.session.write_config_synced && thermia_ctx.thermia_bus_healthy->state;
    const bool idle=!thermia_ctx.runtime.refresh.svc9_0410_auto_pending &&
      !thermia_ctx.runtime.refresh.native_app_flags[0] &&
      !thermia_ctx.runtime.refresh.native_app_times[1] &&
      !thermia_ctx.runtime.refresh.native_app_masks[2] &&
      !thermia_ctx.runtime.refresh.main01_m6_refresh_active &&
      !thermia_ctx.runtime.session.write_recovery_in_progress &&
      !thermia_ctx.runtime.session.write_hot_rejoin_in_progress &&
      !thermia_ctx.runtime.transactions.write_pending_valid && thermia_ctx.runtime.transactions.write_write_state==0u &&
      thermia_ctx.runtime.transactions.write_dirty_mask==0u && thermia_ctx.runtime.transactions.native_transaction_state[0]==0u &&
      ::thermia_clean::initializers::native_physical_ledger_idle(thermia_ctx.runtime.transactions.native_transaction_state[1],thermia_ctx.runtime.transactions.oemw_alert_pending,thermia_ctx.runtime.transactions.oemw_read_pending) &&
      !thermia_ctx.runtime.transactions.w1_curve_armed && !thermia_ctx.runtime.transactions.w2_curve_desired_pending &&
      thermia_ctx.runtime.calendar.native_calendar_read_state==0u && 0u==0u && queue_free &&
      ::thermia_clean::initializers::native_clock_terminal(thermia_ctx.runtime.clock.svcclk_state);
    const bool integrity=::thermia_clean::initializers::native_bus_counters_clean(thermia_ctx.runtime.transport.thermia_parser_resync_count,thermia_ctx.runtime.session.write_resync_baseline,thermia_ctx.runtime.transport.thermia_rx_buffer_drop_count,thermia_ctx.runtime.session.write_drop_baseline,thermia_ctx.runtime.transport.s92_v5_crc_shadow_disagreements,thermia_ctx.runtime.transport.s92_v5_ambiguous_count) &&
      thermia_ctx.runtime.transport.write_peer_fc17_count==0u && thermia_ctx.runtime.transport.write_peer_fc16_ack_count==0u;
    if(session && idle && integrity) {
      thermia_ctx.runtime.service.svc13_arm_ms=t?t:1u; // 120s TX lease starts only at owner grant
      thermia_ctx.runtime.service.svc13_stage_ms=thermia_ctx.runtime.service.svc13_arm_ms;
      thermia_ctx.runtime.service.svc13_state=1u;
      thermia_ctx.svc13_trial_status->publish_state(
        "RUNNING / qualified idle S92 owner granted; one Service page / ABORT available");
      ESP_LOGW("thermia_service",
        "[SVC15] WAIT_OWNER_GRANTED session=1 idle=1 integrity=1 source=1 120s noRetry=1");
    }
    return;
  }
  if(st<1u || st>3u) return;
  const bool owner=epoch!=0u && thermia_ctx.runtime.service.svc13_epoch==epoch &&
    thermia_ctx.runtime.session.write_active && thermia_ctx.runtime.session.write_stage==40u &&
    thermia_ctx.runtime.session.main01_m6_session_state==5u &&
    thermia_ctx.runtime.session.main01_m6_session_epoch==epoch &&
    thermia_ctx.runtime.session.main01_native_accepted_epoch==epoch &&
    thermia_ctx.thermia_bus_healthy->state && ((thermia_ctx.runtime.service.svc36_offset==13u && (thermia_ctx.svc36_stop_trial_enable->state && thermia_ctx.runtime.service.svc40_permission_ms && thermia_ctx.runtime.service.svc40_permission_epoch==thermia_ctx.runtime.session.write_arm_ms)) || (::thermia_clean::initializers::svc38_is_trial(thermia_ctx.runtime.service.svc36_offset) && (thermia_ctx.svc36_stop_trial_enable->state && thermia_ctx.runtime.service.svc40_permission_ms && thermia_ctx.runtime.service.svc40_permission_epoch==thermia_ctx.runtime.session.write_arm_ms) && thermia_ctx.runtime.session.main01_cm930_shadow_epoch==thermia_ctx.runtime.session.write_arm_ms && thermia_ctx.runtime.session.main01_cm930_shadow_version==242u && thermia_ctx.runtime.session.main01_cm930_info_product_epoch==thermia_ctx.runtime.session.write_arm_ms && thermia_ctx.runtime.session.main01_cm930_info_product_code==23u && !thermia_ctx.runtime.transactions.w2r79f_write_user_manual_lockout && ((thermia_ctx.runtime.service.svc36_offset<15u || thermia_ctx.runtime.service.svc36_offset>17u) || ((thermia_ctx.runtime.cache.svc1_words.size()>0x6Eu && thermia_ctx.runtime.cache.native_register_metadata[0].size()>0x6Eu && thermia_ctx.runtime.cache.native_register_metadata[1].size()>0x6Eu && thermia_ctx.runtime.cache.native_register_metadata[1][0x6Eu]==thermia_ctx.runtime.session.write_arm_ms && thermia_ctx.runtime.cache.native_register_metadata[0][0x6Eu] && uint32_t(millis()-thermia_ctx.runtime.cache.native_register_metadata[0][0x6Eu])<=210000u && thermia_ctx.runtime.cache.svc1_words[0x6Eu]>=1u && thermia_ctx.runtime.cache.svc1_words[0x6Eu]<=6u) && (thermia_ctx.runtime.cache.native_current_page_epoch[3]==thermia_ctx.runtime.session.write_arm_ms && thermia_ctx.runtime.cache.native_current_page_rx_ms[3] && uint32_t(millis()-thermia_ctx.runtime.cache.native_current_page_rx_ms[3])<=300000u && thermia_ctx.runtime.cache.native_current_register_bank[0][3].size()==20u && (thermia_ctx.runtime.cache.native_current_register_bank[0][3][13u]==1u || thermia_ctx.runtime.cache.native_current_register_bank[0][3][13u]==3u)))))) &&
    !thermia_ctx.runtime.session.w2r36_abort_latched && !thermia_ctx.runtime.session.write_recovery_in_progress && !thermia_ctx.runtime.session.write_hot_rejoin_in_progress &&
    ::thermia_clean::initializers::native_bus_counters_clean(thermia_ctx.runtime.transport.thermia_parser_resync_count,thermia_ctx.runtime.session.write_resync_baseline,thermia_ctx.runtime.transport.thermia_rx_buffer_drop_count,thermia_ctx.runtime.session.write_drop_baseline,thermia_ctx.runtime.transport.s92_v5_crc_shadow_disagreements,thermia_ctx.runtime.transport.s92_v5_ambiguous_count);
  const uint32_t span=st==2u?15000u:(st==3u?60000u:45000u);
  const bool time_ok=thermia_ctx.runtime.service.svc13_arm_ms!=0u &&
    uint32_t(t-thermia_ctx.runtime.service.svc13_arm_ms)<=120000u &&
    thermia_ctx.runtime.service.svc13_stage_ms!=0u &&
    uint32_t(t-thermia_ctx.runtime.service.svc13_stage_ms)<=span;
  if(!owner || !time_ok) {
    thermia_ctx.runtime.service.svc13_state=8u;
    thermia_ctx.svc13_trial_status->publish_state(
      "COMPLETE / INCONCLUSIVE / owner lost or timeout; NO RETRY; inspect actual selected setting on OEM menu");
    ESP_LOGW("thermia_service","[SVC15] COMPLETE_INCONCLUSIVE phase=%u owner=%u ttlOK=%u pages=%u/1 noRetry=1",
      unsigned(st),unsigned(owner),unsigned(time_ok),unsigned(thermia_ctx.runtime.service.svc13_tx_pages));
  }
}

} // namespace thermia_clean

#pragma once
#include "common.h"
#include "initializers.h"
#include "runtime_state.h"
namespace thermia_clean {
using namespace esphome;
// Service-dev085.6 PRIVATE source line 28265: script / 1 / then / 0
template <class Bindings, class Arg0, class Arg1>
inline void svc36_request_then_0(Bindings& bindings, Arg0& word_offset, Arg1& requested) {
  static Bindings& thermia_ctx = bindings;
  const uint32_t t=millis(), epoch=thermia_ctx.runtime.session.write_arm_ms;
  const bool heating=::thermia_clean::initializers::svc48_is_current(unsigned(word_offset));
  const bool cooling=::thermia_clean::initializers::svc43_page(unsigned(word_offset))==0x0442u;
  const bool optimum=::thermia_clean::initializers::svc52_is_optimum(unsigned(word_offset));
  const bool defrost=::thermia_clean::initializers::svc54_is_defrost(unsigned(word_offset));
  const bool auxiliary=::thermia_clean::initializers::svc55_is_aux(unsigned(word_offset));
  const bool calibration=::thermia_clean::initializers::svc57_is_cal(unsigned(word_offset));
  const bool installation=::thermia_clean::initializers::svc58_is_install(unsigned(word_offset));
  const unsigned base=::thermia_clean::initializers::svc43_page(unsigned(word_offset))-0x03E8u;
  const unsigned count=::thermia_clean::initializers::svc43_count(unsigned(word_offset)), word=::thermia_clean::initializers::svc43_word(unsigned(word_offset));
  const uint32_t ttl=(heating || optimum || defrost || auxiliary || calibration || installation)?300000u:210000u;
  const bool active=thermia_ctx.runtime.service.svc13_state==9u ||
    (thermia_ctx.runtime.service.svc13_state>=1u && thermia_ctx.runtime.service.svc13_state<=3u);
  const bool start_edit=word_offset==13,trial_edit=::thermia_clean::initializers::svc38_is_trial(unsigned(word_offset));
  const bool enabled=(start_edit || trial_edit) && (thermia_ctx.svc36_stop_trial_enable->state && thermia_ctx.runtime.service.svc40_permission_ms && thermia_ctx.runtime.service.svc40_permission_epoch==thermia_ctx.runtime.session.write_arm_ms);
  const bool number_ok=(start_edit || trial_edit) && std::isfinite(requested) &&
    (calibration ? (requested>=-5.0f && requested<=5.0f) : (word_offset==34 || word_offset==45) ? (requested>=-20.0f && requested<=0.0f) : (requested>=0.0f && requested<=(auxiliary?120.0f:(optimum?100.0f:90.0f)))) && fabsf(requested-roundf(requested))<=0.01f;
  // Terminal fault cleanup revokes the shared lease. Only a new
  // explicit permission and a fully validated edit may clear the latch.
  const bool trial_rearm=(start_edit || trial_edit) && enabled &&
    thermia_ctx.runtime.service.svc13_state==8u && thermia_ctx.runtime.service.svc15_fault_latched;
  if(!enabled ||
     (thermia_ctx.runtime.service.svc15_fault_latched && !trial_rearm) ||
     (thermia_ctx.runtime.service.svc13_state==8u && !trial_rearm) || !number_ok ||
     ((thermia_ctx.runtime.service.svc46_dispatching || thermia_ctx.runtime.service.svc40_replaying) && (active || thermia_ctx.runtime.service.svc40_wait_ms))) {
    thermia_ctx.svc13_trial_status->publish_state(
      !enabled?"DENIED / enable selected Service control / NO TX":
      !number_ok?"DENIED / invalid number or step / NO TX":
      "DENIED / owner busy or latched fault / NO TX");
    ESP_LOGW("thermia_service","[SVC46] WRITE_DENIED enabled=%u fault=%u active=%u range=%u NO_TX",
      unsigned(enabled),unsigned(thermia_ctx.runtime.service.svc15_fault_latched),unsigned(active),unsigned(number_ok));
    return;
  }
  const uint16_t desired=uint16_t(int16_t(lroundf(requested)));
  bool source=epoch!=0u && thermia_ctx.runtime.cache.svc1_words.size()>=base+count &&
    thermia_ctx.runtime.cache.native_register_metadata[1].size()>=base+count && thermia_ctx.runtime.cache.native_register_metadata[0].size()>=base+count &&
    (installation ? ([&]()->bool { if(!epoch)return false; if(base==0x0546u-0x03E8u){ if(thermia_ctx.runtime.cache.native_current_register_bank[0][3].size()!=20u)return false; return ::thermia_clean::initializers::native_owned_page_fresh(base,20u,epoch,t,thermia_ctx.runtime.cache.native_current_page_epoch[3],thermia_ctx.runtime.cache.native_current_page_rx_ms[3],thermia_ctx.runtime.cache.native_current_register_bank[0][3].data(),thermia_ctx.runtime.cache.svc1_words,thermia_ctx.runtime.cache.native_register_metadata); } return ::thermia_clean::initializers::native_owned_page_fresh(base,18u,epoch,t,thermia_ctx.runtime.cache.native_service_owned_metadata[0][4],thermia_ctx.runtime.cache.native_service_owned_metadata[1][4],(thermia_ctx.runtime.cache.native_service_owned_words.data()+60u),thermia_ctx.runtime.cache.svc1_words,thermia_ctx.runtime.cache.native_register_metadata); }()) : calibration ? ::thermia_clean::initializers::native_owned_page_fresh(base,18u,epoch,t,thermia_ctx.runtime.cache.native_service_owned_metadata[0][3],thermia_ctx.runtime.cache.native_service_owned_metadata[1][3],(thermia_ctx.runtime.cache.native_service_owned_words.data()+42u),thermia_ctx.runtime.cache.svc1_words,thermia_ctx.runtime.cache.native_register_metadata) : auxiliary ? ::thermia_clean::initializers::native_owned_page_fresh(base,12u,epoch,t,thermia_ctx.runtime.cache.native_service_owned_metadata[0][2],thermia_ctx.runtime.cache.native_service_owned_metadata[1][2],(thermia_ctx.runtime.cache.native_service_owned_words.data()+30u),thermia_ctx.runtime.cache.svc1_words,thermia_ctx.runtime.cache.native_register_metadata) : defrost ? ::thermia_clean::initializers::native_owned_page_fresh(base,19u,epoch,t,thermia_ctx.runtime.cache.native_service_owned_metadata[0][1],thermia_ctx.runtime.cache.native_service_owned_metadata[1][1],(thermia_ctx.runtime.cache.native_service_owned_words.data()+11u),thermia_ctx.runtime.cache.svc1_words,thermia_ctx.runtime.cache.native_register_metadata) : optimum ? ::thermia_clean::initializers::native_owned_page_fresh(base,11u,epoch,t,thermia_ctx.runtime.cache.native_service_owned_metadata[0][0],thermia_ctx.runtime.cache.native_service_owned_metadata[1][0],(thermia_ctx.runtime.cache.native_service_owned_words.data()+0u),thermia_ctx.runtime.cache.svc1_words,thermia_ctx.runtime.cache.native_register_metadata) : heating ? (cooling ? (thermia_ctx.runtime.cache.native_current_page_epoch[2]==epoch && thermia_ctx.runtime.cache.native_current_page_rx_ms[2] && uint32_t(t-thermia_ctx.runtime.cache.native_current_page_rx_ms[2])<=300000u && thermia_ctx.runtime.cache.native_current_register_bank[0][2].size()==13u) : (thermia_ctx.runtime.cache.native_current_page_epoch[1]==epoch && thermia_ctx.runtime.cache.native_current_page_rx_ms[1] && uint32_t(t-thermia_ctx.runtime.cache.native_current_page_rx_ms[1])<=300000u && thermia_ctx.runtime.cache.native_current_register_bank[0][1].size()==15u)) : (thermia_ctx.runtime.refresh.svc5_0410_22_rx_ms!=0u &&
    uint32_t(t-thermia_ctx.runtime.refresh.svc5_0410_22_rx_ms)<=210000u));
  if(source) for(unsigned i=0u;i<count;i++) {
    if(thermia_ctx.runtime.cache.native_register_metadata[1][base+i]!=epoch ||
       thermia_ctx.runtime.cache.native_register_metadata[0][base+i]==0u ||
       uint32_t(t-thermia_ctx.runtime.cache.native_register_metadata[0][base+i])>ttl) source=false;
  }
  const uint32_t page_ms=source?thermia_ctx.runtime.cache.native_register_metadata[0][base]:0u;
  if(trial_edit && source) {
    for(unsigned i=0u;i<count;i++)if(thermia_ctx.runtime.cache.native_register_metadata[0][base+i]!=page_ms)source=false;
    if(heating) {
      for(unsigned i=0;i<count;i++)if((cooling?thermia_ctx.runtime.cache.native_current_register_bank[0][2][i]:thermia_ctx.runtime.cache.native_current_register_bank[0][1][i])!=thermia_ctx.runtime.cache.svc1_words[base+i])source=false;
    } else if(!optimum && !defrost && !auxiliary && !calibration && !installation && (!page_ms || thermia_ctx.runtime.refresh.svc8_0410_owned_ack_epoch!=epoch || !thermia_ctx.runtime.refresh.svc8_0410_owned_ack_ms ||
       uint32_t(t-thermia_ctx.runtime.refresh.svc8_0410_owned_ack_ms)>210000u || thermia_ctx.runtime.refresh.svc5_0410_lockout))source=false;
  }
  const uint16_t current=source?thermia_ctx.runtime.cache.svc1_words[base+word]:0u;
  const uint16_t stop=source && !heating && !optimum && !defrost && !auxiliary && !calibration && !installation?thermia_ctx.runtime.cache.svc1_words[unsigned(0x0424u-0x03E8u)]:0u;
  const uint16_t start_value=source && !heating && !optimum && !defrost && !auxiliary && !calibration && !installation?thermia_ctx.runtime.cache.svc1_words[base+13u]:0u;
  const bool applicable= ([&]()->bool { const unsigned d=unsigned(word_offset); const uint16_t target=uint16_t(desired); const uint32_t e=thermia_ctx.runtime.session.write_arm_ms, now=millis(); return ::thermia_clean::service_adapter::applicable(d,target,e,now,thermia_ctx.svc58_topology_permission->state,thermia_ctx.runtime.service.svc58_topology_epoch,thermia_ctx.runtime.cache.svc1_words,thermia_ctx.runtime.cache.native_register_metadata,thermia_ctx.runtime.cache.c5dn_hydraulic_rx_ms,thermia_ctx.runtime.telemetry.w2r65_0820_ms,thermia_ctx.runtime.session.native_session_order_floor,thermia_ctx.runtime.cache.c5dn_hydraulic_words,thermia_ctx.runtime.telemetry.w2r65_0820_words,[](){return millis();}); }()) && ((word_offset<15 || word_offset>17) || ((thermia_ctx.runtime.cache.svc1_words.size()>0x6Eu && thermia_ctx.runtime.cache.native_register_metadata[0].size()>0x6Eu && thermia_ctx.runtime.cache.native_register_metadata[1].size()>0x6Eu && thermia_ctx.runtime.cache.native_register_metadata[1][0x6Eu]==thermia_ctx.runtime.session.write_arm_ms && thermia_ctx.runtime.cache.native_register_metadata[0][0x6Eu] && uint32_t(millis()-thermia_ctx.runtime.cache.native_register_metadata[0][0x6Eu])<=210000u && thermia_ctx.runtime.cache.svc1_words[0x6Eu]>=1u && thermia_ctx.runtime.cache.svc1_words[0x6Eu]<=6u) && (thermia_ctx.runtime.cache.native_current_page_epoch[3]==thermia_ctx.runtime.session.write_arm_ms && thermia_ctx.runtime.cache.native_current_page_rx_ms[3] && uint32_t(millis()-thermia_ctx.runtime.cache.native_current_page_rx_ms[3])<=300000u && thermia_ctx.runtime.cache.native_current_register_bank[0][3].size()==20u && (thermia_ctx.runtime.cache.native_current_register_bank[0][3][13u]==1u || thermia_ctx.runtime.cache.native_current_register_bank[0][3][13u]==3u))));
  const bool range=source && applicable &&
    (current==desired || (::thermia_clean::initializers::svc38_valid(unsigned(word_offset),desired,current,start_value,stop) &&
    (!start_edit || (stop>=30u && stop<=65u)) && (!optimum || ::thermia_clean::initializers::svc52_pair_valid(unsigned(word_offset),desired,(thermia_ctx.runtime.cache.native_service_owned_words.data()+0u)))));
  const bool session=epoch!=0u && (!trial_edit || (thermia_ctx.runtime.session.main01_cm930_info_product_epoch==epoch &&
    thermia_ctx.runtime.session.main01_cm930_info_product_code==23u && !thermia_ctx.runtime.transactions.w2r79f_write_user_manual_lockout)) && thermia_ctx.runtime.session.write_active && thermia_ctx.runtime.session.write_stage==40u &&
    thermia_ctx.runtime.session.main01_m6_session_state==5u &&
    ::thermia_clean::initializers::native_session_identity(epoch,thermia_ctx.runtime.session.main01_m6_session_epoch,thermia_ctx.runtime.session.main01_native_accepted_epoch,thermia_ctx.runtime.session.main01_cm930_shadow_epoch,thermia_ctx.runtime.session.main01_cm930_shadow_version) &&
    (thermia_ctx.runtime.session.main01_cm930_shadow_state==1u || thermia_ctx.runtime.session.main01_cm930_shadow_state==2u) &&
    thermia_ctx.runtime.session.write_config_synced && thermia_ctx.thermia_bus_healthy->state &&
    !thermia_ctx.runtime.session.w2r36_abort_latched && !thermia_ctx.runtime.session.write_recovery_in_progress &&
    !thermia_ctx.runtime.session.write_hot_rejoin_in_progress &&
    ::thermia_clean::initializers::native_bus_counters_clean(thermia_ctx.runtime.transport.thermia_parser_resync_count,thermia_ctx.runtime.session.write_resync_baseline,thermia_ctx.runtime.transport.thermia_rx_buffer_drop_count,thermia_ctx.runtime.session.write_drop_baseline,thermia_ctx.runtime.transport.s92_v5_crc_shadow_disagreements,thermia_ctx.runtime.transport.s92_v5_ambiguous_count) &&
    thermia_ctx.runtime.transport.write_peer_fc17_count==0u && thermia_ctx.runtime.transport.write_peer_fc16_ack_count==0u;
  // DEV056: distinguish local OFF guard from an OEM range or bus error.
  // Only the feedback changes; the existing applicability and TX checks remain authoritative.
  const bool freeze_off_blocked=word_offset==91 && desired==0u && !applicable;
  const char* freeze_denied="DENIED / Freeze Protection OFF / need fresh supply >=10 C and both outdoor >=5 C / local guard / NO TX";
  // Accept explicit edits while the single owner is busy. Never stage a
  // second physical transaction or claim success from this RAM queue.
  if(!thermia_ctx.runtime.service.svc46_dispatching && !thermia_ctx.runtime.service.svc40_replaying && (active || thermia_ctx.runtime.service.svc40_wait_ms || thermia_ctx.runtime.service.svc46_count)) {
    const unsigned n=thermia_ctx.runtime.service.svc46_count;
    bool coherent=source && session && applicable && !thermia_ctx.runtime.service.svc15_fault_latched && thermia_ctx.runtime.service.svc13_state!=8u &&
      (!n || thermia_ctx.runtime.service.svc46_epoch==epoch);
    if(coherent)for(unsigned i=0;i<count;i++)if(thermia_ctx.runtime.cache.native_register_metadata[0][base+i]!=page_ms)coherent=false;
    if(!coherent || n>=thermia_ctx.runtime.service.svc46_offsets.size()) {
      ++thermia_ctx.runtime.service.svc51_queue_rejected;thermia_ctx.runtime.service.svc51_last_rejected_reg=uint16_t(base+0x03E8u+word);
      const bool freeze_reason=source && session && freeze_off_blocked;
      thermia_ctx.svc46_queue_status->publish_state(freeze_reason?freeze_denied:(!coherent?"REJECTED / fresh coherent source or session missing / NO TX":"REJECTED / queue full / NO TX"));
      if(freeze_reason)ESP_LOGW("thermia_service","[SVC56] %s",freeze_denied);
      ESP_LOGW("thermia_service","[SVC46] QUEUE_REJECTED reg=%04X coherent=%u pending=%u / NO TX",unsigned(base+0x03E8u+word),unsigned(coherent),n);
      return;
    }
    std::array<uint16_t,22> projected{};
    for(unsigned i=0;i<count;i++)projected[i]=thermia_ctx.runtime.cache.svc1_words[base+i];
    if(active && ::thermia_clean::initializers::svc43_page(thermia_ctx.runtime.service.svc36_offset)==base+0x03E8u)
      projected[::thermia_clean::initializers::svc43_word(thermia_ctx.runtime.service.svc36_offset)]=thermia_ctx.runtime.service.svc15_target;
    if(thermia_ctx.runtime.service.svc40_wait_ms && !heating && !optimum && !defrost && !auxiliary && !calibration && !installation)projected[::thermia_clean::initializers::svc43_word(thermia_ctx.runtime.service.svc40_wait_offset)]=thermia_ctx.runtime.service.svc40_wait_target;
    for(unsigned k=0;k<n;k++)if(::thermia_clean::initializers::svc43_page(thermia_ctx.runtime.service.svc46_offsets[k])==base+0x03E8u)
      projected[::thermia_clean::initializers::svc43_word(thermia_ctx.runtime.service.svc46_offsets[k])]=thermia_ctx.runtime.service.svc46_targets[k];
    if(projected[word]!=desired && (!::thermia_clean::initializers::svc38_valid(unsigned(word_offset),desired,projected[word],(heating||optimum||defrost||auxiliary||calibration||installation)?0u:projected[13],(heating||optimum||defrost||auxiliary||calibration||installation)?0u:projected[20]) || (optimum && !::thermia_clean::initializers::svc52_pair_valid(unsigned(word_offset),desired,projected.data())))) {
      ++thermia_ctx.runtime.service.svc51_queue_rejected;thermia_ctx.runtime.service.svc51_last_rejected_reg=uint16_t(base+0x03E8u+word);
      thermia_ctx.svc46_queue_status->publish_state("REJECTED / projected OEM range / NO TX");
      ESP_LOGW("thermia_service","[SVC46] QUEUE_RANGE_DENIED reg=%04X / NO TX",unsigned(base+0x03E8u+word));return;
    }
    thermia_ctx.runtime.service.svc46_epoch=epoch;thermia_ctx.runtime.service.svc46_offsets[n]=uint8_t(word_offset);thermia_ctx.runtime.service.svc46_targets[n]=desired;thermia_ctx.runtime.service.svc46_times[n]=t?t:1u;
    for(unsigned i=0;i<count;i++)thermia_ctx.runtime.service.svc46_snapshots[22u*n+i]=thermia_ctx.runtime.cache.svc1_words[base+i];
    thermia_ctx.runtime.service.svc46_count=uint8_t(n+1u);
    char msg[120];snprintf(msg,sizeof(msg),"QUEUED / %u of %u / register %04X / awaiting previous exact receipt / NO TX YET",n+1u,unsigned(thermia_ctx.runtime.service.svc46_offsets.size()),unsigned(base+0x03E8u+word));
    thermia_ctx.svc46_queue_status->publish_state(msg);
    ESP_LOGW("thermia_service","[SVC46] QUEUED reg=%04X target=%u pending=%u NO_TX",unsigned(base+0x03E8u+word),unsigned(desired),n+1u);
    return;
  }
  if(!heating && !optimum && !defrost && !auxiliary && !calibration && !installation && !source && session && trial_edit && !thermia_ctx.runtime.refresh.svc5_0410_lockout && !thermia_ctx.runtime.service.svc40_replaying) {
    // Hold only an explicit edit based on a coherent displayed <=300s page.
    // After one successful read, compare ALL 22 old words before arming.
    bool known=thermia_ctx.runtime.cache.svc1_words.size()>=base+22u && thermia_ctx.runtime.cache.native_register_metadata[0].size()>=base+22u &&
      thermia_ctx.runtime.cache.native_register_metadata[1].size()>=base+22u && thermia_ctx.runtime.refresh.svc5_0410_22_rx_ms &&
      uint32_t(t-thermia_ctx.runtime.refresh.svc5_0410_22_rx_ms)<=300000u;
    if(known) for(unsigned i=0;i<22u;i++)if(thermia_ctx.runtime.cache.native_register_metadata[1][base+i]!=epoch ||
      !thermia_ctx.runtime.cache.native_register_metadata[0][base+i] || thermia_ctx.runtime.cache.native_register_metadata[0][base+i]!=thermia_ctx.runtime.cache.native_register_metadata[0][base] ||
      uint32_t(t-thermia_ctx.runtime.cache.native_register_metadata[0][base+i])>300000u)known=false;
    if(known && ::thermia_clean::initializers::svc38_valid(unsigned(word_offset),desired,thermia_ctx.runtime.cache.svc1_words[base+unsigned(word_offset)],thermia_ctx.runtime.cache.svc1_words[base+13u],thermia_ctx.runtime.cache.svc1_words[base+20u])) {
      for(unsigned i=0;i<22u;i++)thermia_ctx.runtime.service.svc40_wait_snapshot[i]=thermia_ctx.runtime.cache.svc1_words[base+i];
      thermia_ctx.runtime.service.svc40_wait_epoch=epoch;thermia_ctx.runtime.service.svc40_wait_offset=uint8_t(word_offset);thermia_ctx.runtime.service.svc40_wait_target=desired;
      thermia_ctx.runtime.service.svc40_wait_ms=t?t:1u;
      thermia_ctx.svc13_trial_status->publish_state("WAITING / fresh 0410 read before explicit edit / 90s / ABORT available / NO SETTING TX");
      ESP_LOGW("thermia_service","[SVC40] WAIT_FRESH reg=%04X / one explicit edit, unchanged baseline required",unsigned(0x0410u+word_offset));
      return;
    }
  }
  if(!source || !range || !session) {
    thermia_ctx.svc13_trial_status->publish_state(
      !session?"DENIED / native session or bus guard / NO TX":
      !source?"DENIED / no coherent fresh owned Service page; wait automatic read / NO TX":
      freeze_off_blocked?freeze_denied:
      "DENIED / OEM range, START < STOP or auxiliary applicability / NO TX");
    if(source && session && freeze_off_blocked) {
      ESP_LOGW("thermia_service","[SVC56] %s",freeze_denied);
      // Non-optimistic switch: republish the coherent controller value.
      if(current<=1u)thermia_ctx.svc55_freeze->publish_state(current==1u);
    }
    ESP_LOGW("thermia_service","[SVC15] SOURCE_DENIED fresh=%u range=%u session=%u old=%u stop=%u requested=%u NO_TX",
      unsigned(source),unsigned(range),unsigned(session),unsigned(current),unsigned(stop),unsigned(desired));
    return;
  }
  if(current==desired) {
    thermia_ctx.svc13_trial_status->publish_state("ALREADY SET / controller already equals requested value; NO TX");
    if(start_edit)thermia_ctx.svc15_041d_start_setting->publish_state(float(current));
    else switch(word_offset){
      case 14: thermia_ctx.svc38_time_trial->publish_state(float(current));break;
      case 15: thermia_ctx.svc38_interval_trial->publish_state(float(current));break;
      case 16: thermia_ctx.svc44_leg_duration->publish_state(float(current));break;
      case 17: thermia_ctx.svc44_leg_stop->publish_state(float(current));break;
      case 33: thermia_ctx.svc44_heat_start->publish_state(-5.0f*float(int16_t(current)));break;
      case 34: thermia_ctx.svc44_heat_stop->publish_state(-5.0f*float(int16_t(current)));break;
      case 18: thermia_ctx.svc38_influence_trial->publish_state(float(current)*5.0f);break;
      case 19: thermia_ctx.svc38_eco_influence_trial->publish_state(float(current)*5.0f);break;
      case 20: thermia_ctx.svc36_stop_trial_setting->publish_state(float(current));break;
      case 35: thermia_ctx.svc43_startup->publish_state(float(current));break;
      case 36: thermia_ctx.svc43_heating_time->publish_state(float(current));break;
      case 45: thermia_ctx.svc48_cool_start->publish_state(5.0f*float(int16_t(current)));break;
      case 46: thermia_ctx.svc48_cool_stop->publish_state(5.0f*float(int16_t(current)));break;
      case 47: thermia_ctx.svc48_cool_time->publish_state(float(current));break;
      case 51: thermia_ctx.svc48_cool_low->publish_state(float(current)/10.0f);break;
      case 52: thermia_ctx.svc48_cool_high->publish_state(float(current)/10.0f);break;
      case 50: thermia_ctx.svc48_cool_room->publish_state(current==1u);break;
      case 140: thermia_ctx.svc58_log_interval->publish_state(float(current));break;
                        case 121u: {const char* o[]={"Off","On"};if(current<2u)thermia_ctx.svc58_pool->publish_state(o[current]);}break;
                        case 122u: {const char* o[]={"Off","Heating Curve","Constant Temperature"};if(current<3u)thermia_ctx.svc58_shunt1->publish_state(o[current]);}break;
                        case 123u: {const char* o[]={"Off","Heating Curve","Constant Temperature"};if(current<3u)thermia_ctx.svc58_shunt2->publish_state(o[current]);}break;
                        case 124u: {const char* o[]={"Off","On"};if(current<2u)thermia_ctx.svc58_buffer->publish_state(o[current]);}break;
                        case 125u: {const char* o[]={"Off","On"};if(current<2u)thermia_ctx.svc58_optimum->publish_state(o[current]);}break;
                        case 136u: {const char* o[]={"Off","1 Zone","2 Zones"};if(current<3u)thermia_ctx.svc58_zoning->publish_state(o[current]);}break;
      case 100: thermia_ctx.svc57_outdoor->publish_state(float(int16_t(current)));break;
      case 101: thermia_ctx.svc57_system_supply->publish_state(float(int16_t(current)));break;
      case 102: thermia_ctx.svc57_supply->publish_state(float(int16_t(current)));break;
      case 103: thermia_ctx.svc57_return->publish_state(float(int16_t(current)));break;
      case 104: thermia_ctx.svc57_dhw_lower->publish_state(float(int16_t(current)));break;
      case 105: thermia_ctx.svc57_dhw_upper->publish_state(float(int16_t(current)));break;
      case 110: thermia_ctx.svc57_eq_tank->publish_state(float(int16_t(current)));break;
      case 111: thermia_ctx.svc57_buffer->publish_state(float(int16_t(current)));break;
      case 80: {const char* options[]={"Off","Step 1","Step 2","Step 3","Step 4","Step 5","P (potential-free relay)"};if(current<=6u)thermia_ctx.svc55_max_step->publish_state(options[current]);}break;
      case 81: thermia_ctx.svc55_start->publish_state(-15.0f*float(current));break;
      case 82: thermia_ctx.svc55_max_current->publish_state(float(current));break;
      case 83: thermia_ctx.svc55_delay->publish_state(float(current));break;
      case 91: thermia_ctx.svc55_freeze->publish_state(current==1u);break;
      case 70: thermia_ctx.svc54_compressor_stop->publish_state(current==1u);break;
      case 71: thermia_ctx.svc54_dhw_priority->publish_state(current==1u);break;
      case 60: thermia_ctx.svc52_start_flow->publish_state(float(current));break;
      case 61: thermia_ctx.svc52_idle_flow->publish_state(float(current));break;
      case 62: thermia_ctx.svc52_max_heat_flow->publish_state(float(current));break;
      case 64: thermia_ctx.svc52_min_heat_flow->publish_state(float(current));break;
      case 65: thermia_ctx.svc52_min_dhw_flow->publish_state(float(current));break;
      case 66: thermia_ctx.svc52_min_cool_flow->publish_state(float(current));break;
      case 67: thermia_ctx.svc52_min_pool_flow->publish_state(float(current));break;
      case 68: thermia_ctx.svc52_max_dhw_charge->publish_state(float(current));break;
      case 69: thermia_ctx.svc52_min_dhw_charge->publish_state(float(current));break;
    }
    return;
  }
  // Deliberate user number edit: one new setting page, no retries.
  // A temporary busy native reader is waited out, max 45 seconds.
  bool queue_free=true;
  if(!::thermia_clean::initializers::native_write_queue_empty(thermia_ctx.runtime.transactions.w2r78_queue_descriptor)) queue_free=false;
  const bool idle=!thermia_ctx.runtime.refresh.svc9_0410_auto_pending &&
    ::thermia_clean::initializers::native_clock_terminal(thermia_ctx.runtime.clock.svcclk_state) &&
    !thermia_ctx.runtime.refresh.native_app_flags[0] && !thermia_ctx.runtime.refresh.native_app_times[1] &&
    !thermia_ctx.runtime.refresh.native_app_masks[2] && !thermia_ctx.runtime.refresh.main01_m6_refresh_active &&
    !thermia_ctx.runtime.transactions.write_pending_valid && thermia_ctx.runtime.transactions.write_write_state==0u &&
    thermia_ctx.runtime.transactions.write_dirty_mask==0u && thermia_ctx.runtime.transactions.native_transaction_state[0]==0u &&
    ::thermia_clean::initializers::native_physical_ledger_idle(thermia_ctx.runtime.transactions.native_transaction_state[1],thermia_ctx.runtime.transactions.oemw_alert_pending,thermia_ctx.runtime.transactions.oemw_read_pending) &&
    !thermia_ctx.runtime.transactions.w1_curve_armed && !thermia_ctx.runtime.transactions.w2_curve_desired_pending &&
    thermia_ctx.runtime.calendar.exp452_state==0u && 0u==0u && queue_free;
  // All original session, range, snapshot and idle checks above have
  // run. Clear a completed trial fault only here on an accepted edit.
  if(trial_rearm)thermia_ctx.runtime.service.svc15_fault_latched=false;
  thermia_ctx.runtime.service.svc13_snapshot.fill(0u);
  for(unsigned i=0;i<count;i++) thermia_ctx.runtime.service.svc13_snapshot[i]=thermia_ctx.runtime.cache.svc1_words[base+i];
  thermia_ctx.runtime.service.svc36_offset=uint8_t(word_offset);
  thermia_ctx.runtime.service.svc15_original=current;
  thermia_ctx.runtime.service.svc15_target=desired;
  thermia_ctx.runtime.service.svc15_last_start_ms=t?t:1u;
  ++thermia_ctx.runtime.service.svc40_used_edits;
  thermia_ctx.runtime.service.svc13_used=true;
  thermia_ctx.runtime.service.svc13_epoch=epoch;
  thermia_ctx.runtime.service.svc13_arm_ms=t?t:1u;
  thermia_ctx.runtime.service.svc13_stage_ms=thermia_ctx.runtime.service.svc13_arm_ms;
  thermia_ctx.runtime.service.svc13_tx_pages=0u;
  thermia_ctx.runtime.service.svc13_selector_ms=0u;
  thermia_ctx.runtime.service.svc13_tx_ms=0u;
  thermia_ctx.runtime.service.svc13_state=idle?1u:9u;
  thermia_ctx.svc13_trial_status->publish_state(idle?
    "RUNNING / Service user write armed, one guarded page; wait exact controller FC16 + physical ACK" :
    "WAITING / native reader busy; at most 45s before one Service page; no TX yet");
  ESP_LOGW("thermia_service","[SVC36] WRITE_USER_ARMED reg=%04X old=%u new=%u idle=%u epoch=%u maxPages=1 timeout=120s NO_RETRY=1",
    unsigned(base+0x03E8u+word),unsigned(current),unsigned(desired),unsigned(idle),unsigned(epoch));
}

} // namespace thermia_clean

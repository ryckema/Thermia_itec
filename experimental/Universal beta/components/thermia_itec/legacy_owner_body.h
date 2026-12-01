#if defined(TH_OWNER_ACTIVE)
// Private shared owner: profile differences are intentional and compile-time selected.
static bool owner_busy=false;
#if TH_OWNER_UNIVERSAL
bool w1_sent_selector=false;
bool w1_sent_page=false;
if(modern) {
if(!engine.admit_foreign_offer(bytes,fc,payload,length,modern,owner_busy,cm930u_isolated_offer,
foreign_refs,foreign_cfg,
[&](){return TH_OWNER_REF(cm930u_xtr_selected)(TH_OWNER_REF(cm930u_install_profile),cm930_xtr_native_enabled);},
[&](){return TH_OWNER_REF(thermia_uart).available();},
[&](){return TH_OWNER_REF(waveshare_rs485_direction).state;},
u16,build_universal_fc23_response)) return false;
} else {
if (::thermia_clean::native_engine::LifecycleCoordinator::alternate_selected(cm930_modern_trial_enabled,cm930_atec_trial_enabled,TH_OWNER_REF(cm930u_trial_route))) return false; // no legacy write or recovery route in modern mode
if (!::thermia_clean::native_engine::LifecycleCoordinator::legacy_admitted(TH_OWNER_REF(cm930u_xtr_selected)(TH_OWNER_REF(cm930u_install_profile),cm930_xtr_native_enabled),TH_OWNER_REF(cm930u_native_conflict),cm930_modern_trial_enabled,cm930_atec_trial_enabled,TH_OWNER_REF(cm930u_trial_route),TH_OWNER_REF(w2r36_abort_latched))) {
s92_rx_revoke_authority();
TH_OWNER_REF(thermia_write_status).publish_state("ABORTED / CM930 discovery or non-XTR identity / TX disabled");
return false;
}
#endif
if (owner_busy || TH_OWNER_REF(svc32_peer_latched) || !TH_OWNER_REF(write_active) || TH_OWNER_REF(write_stage)==99 ||
payload==nullptr || length<5 || length>256) {
s92_rx_revoke_authority();
TH_OWNER_REF(thermia_write_status).publish_state("ABORTED / central TX owner denied request");
ESP_LOGE("thermia_write","[S92] OWNER_DENIED busy=%u active=%u stage=%u len=%u DE_LOW",
unsigned(owner_busy),unsigned(TH_OWNER_REF(write_active)),unsigned(TH_OWNER_REF(write_stage)),unsigned(length));
return false;
}
uint16_t crc=0xFFFF;
for (size_t i=0;i<length-2;i++) {
crc ^= payload[i];
for (int j=0;j<8;j++) crc=(crc&1)?uint16_t((crc>>1)^0xA001):uint16_t(crc>>1);
}
if (uint8_t(crc)!=payload[length-2] || uint8_t(crc>>8)!=payload[length-1]) {
s92_rx_revoke_authority();
TH_OWNER_REF(thermia_write_status).publish_state("ABORTED / central TX owner rejected CRC");
ESP_LOGE("thermia_write","[S92] OWNER_DENIED bad TX CRC DE_LOW");
return false;
}
#if !TH_OWNER_UNIVERSAL
bool w1_sent_selector=false;
bool w1_sent_page=false;
#endif
// W1: verify one explicit user arm and current qualified M6 session
// before permitting the exact OEM-style heating-curve response.
const uint32_t w1_now=millis();
const bool w1_guard=TH_OWNER_REF(w1_curve_armed) && TH_OWNER_REF(w1_curve_arm_ms)!=0u &&
TH_OWNER_REF(svc61_heat_cool_pair)(TH_OWNER_REF(oemw_descriptor),TH_OWNER_REF(oemw_desired),TH_OWNER_REF(write_arm_ms),millis(),TH_OWNER_REF(native_session_order_floor),TH_OWNER_REF(svc1_words),TH_OWNER_REF(native_register_metadata)[0],TH_OWNER_REF(native_register_metadata)[1]) &&
(w1_now-TH_OWNER_REF(w1_curve_arm_ms))<=60000UL &&
TH_OWNER_REF(w1_curve_session_epoch)!=0u &&
TH_OWNER_REF(w1_curve_session_epoch)==TH_OWNER_REF(write_arm_ms) &&
TH_OWNER_REF(main01_m6_session_epoch)==TH_OWNER_REF(write_arm_ms) &&
TH_OWNER_REF(main01_native_accepted_epoch)==TH_OWNER_REF(write_arm_ms) &&
TH_OWNER_REF(main01_m6_session_state)==5 &&
TH_OWNER_REF(write_active) && TH_OWNER_REF(write_stage)==40 && (
TH_OWNER_REF(write_config_synced) ||
(TH_OWNER_REF(m6s_epoch)==TH_OWNER_REF(write_arm_ms) && TH_OWNER_REF(m6s_generation)>0u &&
TH_OWNER_REF(m6s_oldest_ms)!=0u &&
(w1_now-TH_OWNER_REF(m6s_oldest_ms))<300000UL &&
TH_OWNER_REF(native_current_register_bank)[1][0].size()>=14u &&
// RX cache is stamped BEFORE physical FC16 ACK; compare AGE,
// not cache timestamp against the later snapshot ACK stamp.
TH_OWNER_REF(native_rx_page_valid)[0] && TH_OWNER_REF(native_rx_page_ms)[0]!=0u &&
(w1_now-TH_OWNER_REF(native_rx_page_ms)[0])<300000UL &&
TH_OWNER_REF(oemw_word)<14u &&
(TH_OWNER_REF(exp442_cache_03e8)[TH_OWNER_REF(oemw_word)]==TH_OWNER_REF(native_current_register_bank)[1][0][TH_OWNER_REF(oemw_word)] ||
// A newer, genuine controller-origin 03E8 FC16
// supersedes the older owned CURRENT 4/4 selected word.
// Both remain same-epoch, CRC-valid and fresh; no guessed cache mutation.
uint32_t(w1_now-TH_OWNER_REF(native_rx_page_ms)[0])<
uint32_t(w1_now-TH_OWNER_REF(m6s_oldest_ms))) &&
TH_OWNER_REF(main01_cm930_shadow_epoch)==TH_OWNER_REF(write_arm_ms) &&
TH_OWNER_REF(main01_cm930_shadow_version)==242u &&
(TH_OWNER_REF(main01_cm930_shadow_state)==1u || TH_OWNER_REF(main01_cm930_shadow_state)==2u))) &&
TH_OWNER_REF(w2_curve_desired_pending) &&
TH_OWNER_REF(w2_curve_tx_budget)==1u && TH_OWNER_REF(w1_curve_page_sent_count)==0u &&
TH_OWNER_REF(w2r25_heating_session_active) &&
TH_OWNER_REF(w2r25_heating_session_epoch)==TH_OWNER_REF(write_arm_ms) &&
(::thermia_clean::native_build_policy::user_parameter_control && TH_OWNER_REF(w2r20_heating_group_used) &&
(TH_OWNER_REF(oemw_descriptor)==1u ||
(TH_OWNER_REF(oemw_descriptor)>=4u && TH_OWNER_REF(oemw_descriptor)<=12u))) &&
TH_OWNER_REF(exp441_target_id)==TH_OWNER_REF(oemw_descriptor) &&
TH_OWNER_REF(oemw_page)==0x03E8u && TH_OWNER_REF(oemw_count)==14u &&
TH_OWNER_REF(exp430_page)==0x03E8u && TH_OWNER_REF(exp430_count)==14u &&
TH_OWNER_REF(oemw_word)<14u && TH_OWNER_REF(exp430_word)==TH_OWNER_REF(oemw_word) &&
TH_OWNER_REF(exp430_target)==TH_OWNER_REF(oemw_desired) &&
TH_OWNER_REF(exp430_original)==TH_OWNER_REF(oemw_page_snapshot)[TH_OWNER_REF(exp430_word)] &&
TH_OWNER_REF(exp430_original)==TH_OWNER_REF(w1_curve_original_at_arm) &&
TH_OWNER_REF(oemw_original)==TH_OWNER_REF(exp430_original) &&
TH_OWNER_REF(oemw_epoch)==TH_OWNER_REF(write_arm_ms) &&
TH_OWNER_REF(oemw_alert_register)==1801u && TH_OWNER_REF(oemw_alert_mask)==1u &&
TH_OWNER_REF(oemw_read_register)==1803u && TH_OWNER_REF(oemw_read_mask)==1u &&
TH_OWNER_REF(oemw_physical_attempts)==0u &&
TH_OWNER_REF(oemw_alert_pending) && TH_OWNER_REF(oemw_read_pending) &&
TH_OWNER_REF(w2r6_descriptor_geometry).size()==175u &&
TH_OWNER_REF(w2r6_descriptor_geometry)[7u*(size_t(TH_OWNER_REF(oemw_descriptor))-1u)]==0x03E8u &&
TH_OWNER_REF(w2r6_descriptor_geometry)[7u*(size_t(TH_OWNER_REF(oemw_descriptor))-1u)+1u]==14u &&
TH_OWNER_REF(w2r6_descriptor_geometry)[7u*(size_t(TH_OWNER_REF(oemw_descriptor))-1u)+2u]==TH_OWNER_REF(oemw_word) &&
TH_OWNER_REF(exp430_cache_ms)!=0u &&
(w1_now-TH_OWNER_REF(exp430_cache_ms))<300000UL && // W2: same-epoch CURRENT owned 4/4 TTL
TH_OWNER_REF(write_runtime_unknown_fc16_count)==0 &&
TH_OWNER_REF(write_runtime_unknown_fc03_count)==0 &&
TH_OWNER_REF(s92_v5_ambiguous_count)==0 &&
TH_OWNER_REF(write_peer_fc17_count)==0 && TH_OWNER_REF(write_peer_fc16_ack_count)==0 &&
TH_OWNER_REF(thermia_parser_resync_count)==TH_OWNER_REF(write_resync_baseline) &&
TH_OWNER_REF(thermia_rx_buffer_drop_count)==TH_OWNER_REF(write_drop_baseline) &&
TH_OWNER_REF(thermia_last_valid_frame_ms)!=0u &&
(w1_now-TH_OWNER_REF(thermia_last_valid_frame_ms))<=1500UL;
const bool w1_exact_page_request=
slave==0x0F && fc==0x03 && bytes.size()==8 &&
bytes[2]==0x03 && bytes[3]==0xE8 &&
bytes[4]==0x00 && bytes[5]==0x0E;
// W2R71: ONE fail-closed page-image validator for all parameter groups.
// changeMask and desiredImage represent a prospective same-page batch.
// IMPORTANT: the current OEMW singleton passes exactly ONE bit; no new
// multi-register physical TX is authorized until the selector + semantic
// FC16 transaction lifecycle owns all target words atomically.
auto w2r71_exact_parameter_image = [&](uint8_t words,
uint32_t changeMask, const uint16_t *desiredImage) -> bool {
if (desiredImage==nullptr || words==0u || words>20u ||
changeMask==0u || (changeMask>>words)!=0u ||
length!=size_t(5u+2u*words) ||
payload[0]!=0x0Fu || payload[1]!=0x03u ||
payload[2]!=uint8_t(words*2u)) return false;
for (uint8_t wi=0u;wi<words;wi++) {
const uint16_t wire=(uint16_t(payload[3u+2u*wi])<<8) |
uint16_t(payload[4u+2u*wi]);
const uint16_t expected=(changeMask&(uint32_t(1u)<<wi)) ?
desiredImage[wi] : TH_OWNER_REF(oemw_page_snapshot)[wi];
if (wire!=expected) return false;
}
return true;
};
// Standalone one-field compatibility image. The one-bit mask preserves
// the exact physical write scope of W2R70L, including all guards.
auto w2r71_single_parameter_image = [&](uint8_t words) -> bool {
if (TH_OWNER_REF(oemw_word)>=words) return false;
uint16_t target[20]={};
if(words==14u && TH_OWNER_REF(oemw_page)==0x03E8u && (TH_OWNER_REF(oemw_descriptor)==4u || TH_OWNER_REF(oemw_descriptor)==5u)) {
const unsigned lo=TH_OWNER_REF(oemw_descriptor)==4u?TH_OWNER_REF(exp430_target):TH_OWNER_REF(oemw_page_snapshot)[1];
const unsigned hi=TH_OWNER_REF(oemw_descriptor)==5u?TH_OWNER_REF(exp430_target):TH_OWNER_REF(oemw_page_snapshot)[2];
if(lo<10u || lo>50u || hi<40u || hi>85u || lo>hi)return false;
}
target[TH_OWNER_REF(oemw_word)]=TH_OWNER_REF(exp430_target);
return w2r71_exact_parameter_image(words,
uint32_t(1u)<<TH_OWNER_REF(oemw_word), target);
};
bool w1_whole_page_matches=false;
if (w1_guard && TH_OWNER_REF(w1_curve_selector_sent) &&
TH_OWNER_REF(native_transaction_state)[0]==4 && w1_exact_page_request &&
length==33 && payload[0]==0x0F && payload[1]==0x03 && payload[2]==28) {
w1_whole_page_matches=w2r71_single_parameter_image(14u);
}
// W2R27: separately qualified 042E/15, same S92 physical owner.
// Never let a 042E request borrow the Heating selector/lease.
const bool w1_hw_guard=
TH_OWNER_REF(w1_curve_armed) && TH_OWNER_REF(w1_curve_arm_ms)!=0u &&
uint32_t(w1_now-TH_OWNER_REF(w1_curve_arm_ms))<=60000UL &&
TH_OWNER_REF(w1_curve_session_epoch)==TH_OWNER_REF(write_arm_ms) && TH_OWNER_REF(write_arm_ms)!=0u &&
TH_OWNER_REF(main01_m6_session_epoch)==TH_OWNER_REF(write_arm_ms) &&
TH_OWNER_REF(main01_native_accepted_epoch)==TH_OWNER_REF(write_arm_ms) &&
TH_OWNER_REF(main01_m6_session_state)==5u && TH_OWNER_REF(write_active) && TH_OWNER_REF(write_stage)==40u &&
TH_OWNER_REF(m6s_epoch)==TH_OWNER_REF(write_arm_ms) && TH_OWNER_REF(m6s_generation)!=0u &&
TH_OWNER_REF(m6s_oldest_ms)!=0u && uint32_t(w1_now-TH_OWNER_REF(m6s_oldest_ms))<300000UL &&
TH_OWNER_REF(native_current_register_bank)[1][1].size()==15u &&
TH_OWNER_REF(native_rx_page_valid)[1] && TH_OWNER_REF(native_rx_page_ms)[1]!=0u &&
uint32_t(w1_now-TH_OWNER_REF(native_rx_page_ms)[1])<300000UL &&
TH_OWNER_REF(oemw_word)<15u &&
(TH_OWNER_REF(exp444_cache_042e)[TH_OWNER_REF(oemw_word)]==TH_OWNER_REF(native_current_register_bank)[1][1][TH_OWNER_REF(oemw_word)] ||
uint32_t(w1_now-TH_OWNER_REF(native_rx_page_ms)[1])<uint32_t(w1_now-TH_OWNER_REF(m6s_oldest_ms))) &&
TH_OWNER_REF(main01_cm930_shadow_epoch)==TH_OWNER_REF(write_arm_ms) &&
TH_OWNER_REF(main01_cm930_shadow_version)==242u &&
(TH_OWNER_REF(main01_cm930_shadow_state)==1u || TH_OWNER_REF(main01_cm930_shadow_state)==2u) &&
TH_OWNER_REF(w2_curve_desired_pending) && TH_OWNER_REF(w2_curve_tx_budget)==1u &&
TH_OWNER_REF(w1_curve_page_sent_count)==0u &&
TH_OWNER_REF(w2r25_heating_session_active) &&
TH_OWNER_REF(w2r25_heating_session_epoch)==TH_OWNER_REF(write_arm_ms) &&
::thermia_clean::native_build_policy::user_parameter_control && TH_OWNER_REF(w2r20_heating_group_used) &&
#if TH_OWNER_UNIVERSAL
(TH_OWNER_REF(oemw_descriptor)==13u || TH_OWNER_REF(oemw_descriptor)==24u || TH_OWNER_REF(oemw_descriptor)==25u) &&
#else
(TH_OWNER_REF(oemw_descriptor)==13u || TH_OWNER_REF(oemw_descriptor)==14u || TH_OWNER_REF(oemw_descriptor)==24u || TH_OWNER_REF(oemw_descriptor)==25u) &&
#endif
(TH_OWNER_REF(oemw_descriptor)!=25u ||
(TH_OWNER_REF(w2r65_trial_commit_descriptor)==25u && TH_OWNER_REF(w2r65_trial_commit_epoch)==TH_OWNER_REF(write_arm_ms) &&
TH_OWNER_REF(w2r65_trial_commit_ms)!=0u && uint32_t(w1_now-TH_OWNER_REF(w2r65_trial_commit_ms))<=60000u)) &&
(!(TH_OWNER_REF(oemw_descriptor)==24u ||
(TH_OWNER_REF(oemw_descriptor)==13u && (TH_OWNER_REF(oemw_desired)==2u || TH_OWNER_REF(oemw_original)==2u))) ||
(TH_OWNER_REF(w2r63_hw_trial_commit_descriptor)==TH_OWNER_REF(oemw_descriptor) &&
TH_OWNER_REF(w2r63_hw_trial_commit_epoch)==TH_OWNER_REF(write_arm_ms) &&
TH_OWNER_REF(w2r63_hw_trial_commit_ms)!=0u &&
uint32_t(w1_now-TH_OWNER_REF(w2r63_hw_trial_commit_ms))<=60000u)) &&
TH_OWNER_REF(exp441_target_id)==TH_OWNER_REF(oemw_descriptor) &&
TH_OWNER_REF(oemw_page)==0x042Eu && TH_OWNER_REF(oemw_count)==15u &&
TH_OWNER_REF(exp430_page)==0x042Eu && TH_OWNER_REF(exp430_count)==15u &&
TH_OWNER_REF(exp430_word)==TH_OWNER_REF(oemw_word) &&
((TH_OWNER_REF(oemw_descriptor)==13u && TH_OWNER_REF(oemw_word)==1u && TH_OWNER_REF(oemw_desired)<=2u) ||
#if !TH_OWNER_UNIVERSAL
(TH_OWNER_REF(oemw_descriptor)==14u && TH_OWNER_REF(oemw_word)==5u &&
TH_OWNER_REF(oemw_desired)>=1u && TH_OWNER_REF(oemw_desired)<=30u) ||
#endif
(TH_OWNER_REF(oemw_descriptor)==24u && TH_OWNER_REF(oemw_word)==0u &&
TH_OWNER_REF(oemw_desired)<=1u && TH_OWNER_REF(oemw_original)<=1u) ||
(TH_OWNER_REF(oemw_descriptor)==25u && TH_OWNER_REF(oemw_word)==2u &&
TH_OWNER_REF(oemw_desired)==1u && TH_OWNER_REF(oemw_original)==0u)) &&
TH_OWNER_REF(exp430_target)==TH_OWNER_REF(oemw_desired) &&
TH_OWNER_REF(oemw_page_snapshot).size()>=15u &&
TH_OWNER_REF(exp430_original)==TH_OWNER_REF(oemw_page_snapshot)[TH_OWNER_REF(exp430_word)] &&
TH_OWNER_REF(exp430_original)==TH_OWNER_REF(w1_curve_original_at_arm) &&
TH_OWNER_REF(oemw_original)==TH_OWNER_REF(exp430_original) &&
TH_OWNER_REF(oemw_epoch)==TH_OWNER_REF(write_arm_ms) &&
TH_OWNER_REF(oemw_alert_register)==1801u && TH_OWNER_REF(oemw_alert_mask)==0x0008u &&
TH_OWNER_REF(oemw_read_register)==1803u && TH_OWNER_REF(oemw_read_mask)==0x0008u &&
TH_OWNER_REF(oemw_physical_attempts)==0u &&
TH_OWNER_REF(oemw_alert_pending) && TH_OWNER_REF(oemw_read_pending) &&
TH_OWNER_REF(w2r6_descriptor_geometry).size()==175u &&
TH_OWNER_REF(w2r6_descriptor_geometry)[7u*(size_t(TH_OWNER_REF(oemw_descriptor))-1u)]==0x042Eu &&
TH_OWNER_REF(w2r6_descriptor_geometry)[7u*(size_t(TH_OWNER_REF(oemw_descriptor))-1u)+1u]==15u &&
TH_OWNER_REF(w2r6_descriptor_geometry)[7u*(size_t(TH_OWNER_REF(oemw_descriptor))-1u)+2u]==TH_OWNER_REF(oemw_word) &&
TH_OWNER_REF(exp430_cache_ms)!=0u && uint32_t(w1_now-TH_OWNER_REF(exp430_cache_ms))<300000UL &&
TH_OWNER_REF(write_runtime_unknown_fc16_count)==0u &&
TH_OWNER_REF(write_runtime_unknown_fc03_count)==0u &&
TH_OWNER_REF(s92_v5_ambiguous_count)==0u && TH_OWNER_REF(write_peer_fc17_count)==0u &&
TH_OWNER_REF(write_peer_fc16_ack_count)==0u &&
TH_OWNER_REF(thermia_parser_resync_count)==TH_OWNER_REF(write_resync_baseline) &&
TH_OWNER_REF(thermia_rx_buffer_drop_count)==TH_OWNER_REF(write_drop_baseline) &&
TH_OWNER_REF(thermia_last_valid_frame_ms)!=0u &&
uint32_t(w1_now-TH_OWNER_REF(thermia_last_valid_frame_ms))<=1500UL;
const bool w1_hw_exact_page_request=slave==0x0Fu && fc==0x03u &&
bytes.size()==8u && bytes[2]==0x04 && bytes[3]==0x2E &&
bytes[4]==0x00 && bytes[5]==0x0F;
bool w1_hw_whole_page_matches=false;
if (w1_hw_guard && TH_OWNER_REF(w1_curve_selector_sent) &&
TH_OWNER_REF(native_transaction_state)[0]==4u && w1_hw_exact_page_request &&
length==35u && payload[0]==0x0Fu && payload[1]==0x03u && payload[2]==30u) {
w1_hw_whole_page_matches=w2r71_single_parameter_image(15u);
}
// W2R28 Cooling, same sole S92 TX owner; independent exact 0442/13 frame/lease.
const bool w1_cooling_descriptor=
#if TH_OWNER_UNIVERSAL
(TH_OWNER_REF(oemw_descriptor)>=15u && TH_OWNER_REF(oemw_descriptor)<=17u);
#else
(TH_OWNER_REF(oemw_descriptor)==2u || (TH_OWNER_REF(oemw_descriptor)>=15u && TH_OWNER_REF(oemw_descriptor)<=18u) || TH_OWNER_REF(oemw_descriptor)==20u);
#endif
const bool w1_cooling_geometry=
(TH_OWNER_REF(oemw_descriptor)==15u && TH_OWNER_REF(oemw_word)==0u && TH_OWNER_REF(oemw_desired)<=1u) ||
(TH_OWNER_REF(oemw_descriptor)==16u && TH_OWNER_REF(oemw_word)==1u && TH_OWNER_REF(oemw_desired)>=7u && TH_OWNER_REF(oemw_desired)<=40u) ||
(TH_OWNER_REF(oemw_descriptor)==17u && TH_OWNER_REF(oemw_word)==3u && TH_OWNER_REF(oemw_desired)>=10u && TH_OWNER_REF(oemw_desired)<=50u &&
TH_OWNER_REF(write_config_synced) && TH_OWNER_REF(oemw_desired)>=uint16_t((int(TH_OWNER_REF(native_heating_cache_words)[6])+3)>10 ? int(TH_OWNER_REF(native_heating_cache_words)[6])+3 : 10) &&
#if TH_OWNER_UNIVERSAL
TH_OWNER_REF(svc61_heat_cool_pair)(17u,TH_OWNER_REF(oemw_desired),TH_OWNER_REF(write_arm_ms),millis(),TH_OWNER_REF(native_session_order_floor),TH_OWNER_REF(svc1_words),TH_OWNER_REF(native_register_metadata)[0],TH_OWNER_REF(native_register_metadata)[1]));
#else
TH_OWNER_REF(svc61_heat_cool_pair)(17u,TH_OWNER_REF(oemw_desired),TH_OWNER_REF(write_arm_ms),millis(),TH_OWNER_REF(native_session_order_floor),TH_OWNER_REF(svc1_words),TH_OWNER_REF(native_register_metadata)[0],TH_OWNER_REF(native_register_metadata)[1])) ||
(TH_OWNER_REF(oemw_descriptor)==18u && TH_OWNER_REF(oemw_word)==7u && TH_OWNER_REF(oemw_desired)>=5u && TH_OWNER_REF(oemw_desired)<=40u) ||
(TH_OWNER_REF(oemw_descriptor)==20u && TH_OWNER_REF(oemw_word)==12u && TH_OWNER_REF(oemw_desired)>=5u && TH_OWNER_REF(oemw_desired)<=50u) ||
(TH_OWNER_REF(oemw_descriptor)==2u && TH_OWNER_REF(oemw_word)==11u && TH_OWNER_REF(oemw_desired)>=5u && TH_OWNER_REF(oemw_desired)<=50u);
#endif
const bool w1_cool_guard=
TH_OWNER_REF(w1_curve_armed) && TH_OWNER_REF(w1_curve_arm_ms)!=0u &&
uint32_t(w1_now-TH_OWNER_REF(w1_curve_arm_ms))<=60000UL &&
TH_OWNER_REF(w1_curve_session_epoch)==TH_OWNER_REF(write_arm_ms) && TH_OWNER_REF(write_arm_ms)!=0u &&
TH_OWNER_REF(main01_m6_session_epoch)==TH_OWNER_REF(write_arm_ms) &&
TH_OWNER_REF(main01_native_accepted_epoch)==TH_OWNER_REF(write_arm_ms) &&
TH_OWNER_REF(main01_m6_session_state)==5u && TH_OWNER_REF(write_active) && TH_OWNER_REF(write_stage)==40u &&
TH_OWNER_REF(m6s_epoch)==TH_OWNER_REF(write_arm_ms) && TH_OWNER_REF(m6s_generation)!=0u &&
TH_OWNER_REF(m6s_oldest_ms)!=0u && uint32_t(w1_now-TH_OWNER_REF(m6s_oldest_ms))<300000UL &&
TH_OWNER_REF(native_current_register_bank)[1][2].size()==13u &&
TH_OWNER_REF(native_rx_page_valid)[2] && TH_OWNER_REF(native_rx_page_ms)[2]!=0u &&
uint32_t(w1_now-TH_OWNER_REF(native_rx_page_ms)[2])<300000UL &&
TH_OWNER_REF(oemw_word)<13u &&
(TH_OWNER_REF(exp442_cache_0442)[TH_OWNER_REF(oemw_word)]==TH_OWNER_REF(native_current_register_bank)[1][2][TH_OWNER_REF(oemw_word)] ||
uint32_t(w1_now-TH_OWNER_REF(native_rx_page_ms)[2])<uint32_t(w1_now-TH_OWNER_REF(m6s_oldest_ms))) &&
TH_OWNER_REF(main01_cm930_shadow_epoch)==TH_OWNER_REF(write_arm_ms) &&
TH_OWNER_REF(main01_cm930_shadow_version)==242u &&
(TH_OWNER_REF(main01_cm930_shadow_state)==1u || TH_OWNER_REF(main01_cm930_shadow_state)==2u) &&
TH_OWNER_REF(w2_curve_desired_pending) && TH_OWNER_REF(w2_curve_tx_budget)==1u &&
TH_OWNER_REF(w1_curve_page_sent_count)==0u &&
TH_OWNER_REF(w2r25_heating_session_active) &&
TH_OWNER_REF(w2r25_heating_session_epoch)==TH_OWNER_REF(write_arm_ms) &&
::thermia_clean::native_build_policy::user_parameter_control && TH_OWNER_REF(w2r20_heating_group_used) &&
w1_cooling_descriptor && w1_cooling_geometry &&
#if !TH_OWNER_UNIVERSAL
// SVC3 D18 is never a routine Write User grant.
(TH_OWNER_REF(oemw_descriptor)!=18u ||
(TH_OWNER_REF(svc3_0449_used) && TH_OWNER_REF(svc3_0449_commit_ms)!=0u &&
TH_OWNER_REF(svc3_0449_commit_epoch)==TH_OWNER_REF(write_arm_ms) &&
uint32_t(w1_now-TH_OWNER_REF(svc3_0449_commit_ms))<=60000u &&
TH_OWNER_REF(oemw_original)==TH_OWNER_REF(svc3_0449_arm_baseline) &&
TH_OWNER_REF(oemw_page)==0x0442u && TH_OWNER_REF(oemw_count)==13u &&
TH_OWNER_REF(oemw_word)==7u && !TH_OWNER_REF(w2r77_auto_lease))) &&
#endif
TH_OWNER_REF(exp441_target_id)==TH_OWNER_REF(oemw_descriptor) &&
TH_OWNER_REF(oemw_page)==0x0442u && TH_OWNER_REF(oemw_count)==13u &&
TH_OWNER_REF(exp430_page)==0x0442u && TH_OWNER_REF(exp430_count)==13u &&
TH_OWNER_REF(exp430_word)==TH_OWNER_REF(oemw_word) &&
TH_OWNER_REF(exp430_target)==TH_OWNER_REF(oemw_desired) &&
TH_OWNER_REF(oemw_page_snapshot).size()>=13u &&
TH_OWNER_REF(exp430_original)==TH_OWNER_REF(oemw_page_snapshot)[TH_OWNER_REF(exp430_word)] &&
TH_OWNER_REF(exp430_original)==TH_OWNER_REF(w1_curve_original_at_arm) &&
TH_OWNER_REF(oemw_original)==TH_OWNER_REF(exp430_original) &&
TH_OWNER_REF(oemw_epoch)==TH_OWNER_REF(write_arm_ms) &&
TH_OWNER_REF(oemw_alert_register)==1801u && TH_OWNER_REF(oemw_alert_mask)==0x0010u &&
TH_OWNER_REF(oemw_read_register)==1803u && TH_OWNER_REF(oemw_read_mask)==0x0010u &&
TH_OWNER_REF(oemw_physical_attempts)==0u &&
TH_OWNER_REF(oemw_alert_pending) && TH_OWNER_REF(oemw_read_pending) &&
TH_OWNER_REF(w2r6_descriptor_geometry).size()==175u &&
TH_OWNER_REF(w2r6_descriptor_geometry)[7u*(size_t(TH_OWNER_REF(oemw_descriptor))-1u)]==0x0442u &&
TH_OWNER_REF(w2r6_descriptor_geometry)[7u*(size_t(TH_OWNER_REF(oemw_descriptor))-1u)+1u]==13u &&
TH_OWNER_REF(w2r6_descriptor_geometry)[7u*(size_t(TH_OWNER_REF(oemw_descriptor))-1u)+2u]==TH_OWNER_REF(oemw_word) &&
TH_OWNER_REF(exp430_cache_ms)!=0u && uint32_t(w1_now-TH_OWNER_REF(exp430_cache_ms))<300000UL &&
TH_OWNER_REF(write_runtime_unknown_fc16_count)==0u &&
TH_OWNER_REF(write_runtime_unknown_fc03_count)==0u &&
TH_OWNER_REF(s92_v5_ambiguous_count)==0u && TH_OWNER_REF(write_peer_fc17_count)==0u &&
TH_OWNER_REF(write_peer_fc16_ack_count)==0u &&
TH_OWNER_REF(thermia_parser_resync_count)==TH_OWNER_REF(write_resync_baseline) &&
TH_OWNER_REF(thermia_rx_buffer_drop_count)==TH_OWNER_REF(write_drop_baseline) &&
TH_OWNER_REF(thermia_last_valid_frame_ms)!=0u &&
uint32_t(w1_now-TH_OWNER_REF(thermia_last_valid_frame_ms))<=1500UL;
const bool w1_cool_exact_page_request=slave==0x0Fu && fc==0x03u &&
bytes.size()==8u && bytes[2]==0x04 && bytes[3]==0x42 &&
bytes[4]==0x00 && bytes[5]==0x0D;
bool w1_cool_whole_page_matches=false;
if (w1_cool_guard && TH_OWNER_REF(w1_curve_selector_sent) && TH_OWNER_REF(native_transaction_state)[0]==4u &&
w1_cool_exact_page_request && length==31u &&
payload[0]==0x0Fu && payload[1]==0x03u && payload[2]==26u) {
w1_cool_whole_page_matches=w2r71_single_parameter_image(13u);
}
const bool w1_mode_guard=
TH_OWNER_REF(w1_curve_armed) && TH_OWNER_REF(w1_curve_arm_ms)!=0u &&
uint32_t(w1_now-TH_OWNER_REF(w1_curve_arm_ms))<=60000UL &&
TH_OWNER_REF(w1_curve_session_epoch)==TH_OWNER_REF(write_arm_ms) && TH_OWNER_REF(write_arm_ms)!=0u &&
TH_OWNER_REF(main01_m6_session_epoch)==TH_OWNER_REF(write_arm_ms) &&
TH_OWNER_REF(main01_native_accepted_epoch)==TH_OWNER_REF(write_arm_ms) &&
TH_OWNER_REF(main01_m6_session_state)==5u && TH_OWNER_REF(write_active) && TH_OWNER_REF(write_stage)==40u &&
TH_OWNER_REF(m6s_epoch)==TH_OWNER_REF(write_arm_ms) && TH_OWNER_REF(m6s_generation)!=0u &&
TH_OWNER_REF(m6s_oldest_ms)!=0u && uint32_t(w1_now-TH_OWNER_REF(m6s_oldest_ms))<300000UL &&
TH_OWNER_REF(native_current_register_bank)[1][3].size()==20u &&
TH_OWNER_REF(native_rx_page_valid)[3] && TH_OWNER_REF(native_rx_page_ms)[3]!=0u &&
uint32_t(w1_now-TH_OWNER_REF(native_rx_page_ms)[3])<300000UL &&
TH_OWNER_REF(oemw_word)==13u &&
(TH_OWNER_REF(exp442_cache_0546)[TH_OWNER_REF(oemw_word)]==TH_OWNER_REF(native_current_register_bank)[1][3][TH_OWNER_REF(oemw_word)] ||
uint32_t(w1_now-TH_OWNER_REF(native_rx_page_ms)[3])<uint32_t(w1_now-TH_OWNER_REF(m6s_oldest_ms))) &&
TH_OWNER_REF(main01_cm930_shadow_epoch)==TH_OWNER_REF(write_arm_ms) &&
TH_OWNER_REF(main01_cm930_shadow_version)==242u &&
(TH_OWNER_REF(main01_cm930_shadow_state)==1u || TH_OWNER_REF(main01_cm930_shadow_state)==2u) &&
TH_OWNER_REF(w2_curve_desired_pending) && TH_OWNER_REF(w2_curve_tx_budget)==1u &&
TH_OWNER_REF(w1_curve_page_sent_count)==0u &&
TH_OWNER_REF(w2r25_heating_session_active) &&
TH_OWNER_REF(w2r25_heating_session_epoch)==TH_OWNER_REF(write_arm_ms) &&
::thermia_clean::native_build_policy::user_parameter_control && TH_OWNER_REF(w2r20_heating_group_used) &&
// 0,1,2,3,4 are XTR controller-confirmed 0553 target values.
// The same sole physical TX owner and exact controller-source checks remain.
TH_OWNER_REF(oemw_descriptor)==3u && TH_OWNER_REF(oemw_desired)<=4u && TH_OWNER_REF(oemw_original)<=4u &&
TH_OWNER_REF(native_legacy_lifecycle_sync_valid)[2] &&
TH_OWNER_REF(exp441_target_id)==TH_OWNER_REF(oemw_descriptor) &&
TH_OWNER_REF(oemw_page)==0x0546u && TH_OWNER_REF(oemw_count)==20u &&
TH_OWNER_REF(exp430_page)==0x0546u && TH_OWNER_REF(exp430_count)==20u &&
TH_OWNER_REF(exp430_word)==TH_OWNER_REF(oemw_word) &&
TH_OWNER_REF(exp430_target)==TH_OWNER_REF(oemw_desired) &&
TH_OWNER_REF(oemw_page_snapshot).size()>=20u &&
TH_OWNER_REF(exp430_original)==TH_OWNER_REF(oemw_page_snapshot)[TH_OWNER_REF(exp430_word)] &&
TH_OWNER_REF(exp430_original)==TH_OWNER_REF(w1_curve_original_at_arm) &&
TH_OWNER_REF(oemw_original)==TH_OWNER_REF(exp430_original) &&
TH_OWNER_REF(oemw_epoch)==TH_OWNER_REF(write_arm_ms) &&
TH_OWNER_REF(oemw_alert_register)==1800u && TH_OWNER_REF(oemw_alert_mask)==0x0001u &&
TH_OWNER_REF(oemw_read_register)==1802u && TH_OWNER_REF(oemw_read_mask)==0x0001u &&
TH_OWNER_REF(oemw_physical_attempts)==0u &&
TH_OWNER_REF(oemw_alert_pending) && TH_OWNER_REF(oemw_read_pending) &&
TH_OWNER_REF(w2r6_descriptor_geometry).size()==175u &&
TH_OWNER_REF(w2r6_descriptor_geometry)[7u*(size_t(TH_OWNER_REF(oemw_descriptor))-1u)]==0x0546u &&
TH_OWNER_REF(w2r6_descriptor_geometry)[7u*(size_t(TH_OWNER_REF(oemw_descriptor))-1u)+1u]==20u &&
TH_OWNER_REF(w2r6_descriptor_geometry)[7u*(size_t(TH_OWNER_REF(oemw_descriptor))-1u)+2u]==TH_OWNER_REF(oemw_word) &&
TH_OWNER_REF(exp430_cache_ms)!=0u && uint32_t(w1_now-TH_OWNER_REF(exp430_cache_ms))<300000UL &&
TH_OWNER_REF(write_runtime_unknown_fc16_count)==0u &&
TH_OWNER_REF(write_runtime_unknown_fc03_count)==0u &&
TH_OWNER_REF(s92_v5_ambiguous_count)==0u && TH_OWNER_REF(write_peer_fc17_count)==0u &&
TH_OWNER_REF(write_peer_fc16_ack_count)==0u &&
TH_OWNER_REF(thermia_parser_resync_count)==TH_OWNER_REF(write_resync_baseline) &&
TH_OWNER_REF(thermia_rx_buffer_drop_count)==TH_OWNER_REF(write_drop_baseline) &&
TH_OWNER_REF(thermia_last_valid_frame_ms)!=0u &&
uint32_t(w1_now-TH_OWNER_REF(thermia_last_valid_frame_ms))<=1500UL;
const bool w1_mode_exact_page_request=slave==0x0Fu && fc==0x03u &&
bytes.size()==8u && bytes[2]==0x05 && bytes[3]==0x46 &&
bytes[4]==0x00 && bytes[5]==0x14;
bool w1_mode_whole_page_matches=false;
if (w1_mode_guard && TH_OWNER_REF(w1_curve_selector_sent) && TH_OWNER_REF(native_transaction_state)[0]==4u &&
w1_mode_exact_page_request && length==45u &&
payload[0]==0x0Fu && payload[1]==0x03u && payload[2]==40u) {
w1_mode_whole_page_matches=w2r71_single_parameter_image(20u);
}
// W2R39: one exact P4 calendar field pilot in SAME S92 owner.
// It does NOT grant other 33-word page TX or general Save rights.
const bool w1_cal_guard=!TH_OWNER_REF(native_calendar_setting_write_hold) && TH_OWNER_REF(w2r39_calendar_trial_used) &&
TH_OWNER_REF(w2r39_calendar_trial_arm_ms)!=0u &&
uint32_t(w1_now-TH_OWNER_REF(w2r39_calendar_trial_arm_ms))<=60000UL &&
TH_OWNER_REF(oemw_descriptor)==22u && TH_OWNER_REF(exp441_target_id)==22u &&
TH_OWNER_REF(oemw_page)==0x057Bu && TH_OWNER_REF(oemw_count)==33u && TH_OWNER_REF(oemw_word)==9u &&
TH_OWNER_REF(oemw_alert_register)==1800u && TH_OWNER_REF(oemw_alert_mask)==4u &&
TH_OWNER_REF(oemw_read_register)==1802u && TH_OWNER_REF(oemw_read_mask)==4u &&
TH_OWNER_REF(exp430_page)==0x057Bu && TH_OWNER_REF(exp430_count)==33u &&
TH_OWNER_REF(exp430_word)==9u && TH_OWNER_REF(exp430_original)==TH_OWNER_REF(oemw_original) &&
TH_OWNER_REF(exp430_target)==TH_OWNER_REF(oemw_desired) &&
TH_OWNER_REF(oemw_page_snapshot)[9u]==TH_OWNER_REF(oemw_original) &&
TH_OWNER_REF(oemw_desired)>=1u && TH_OWNER_REF(oemw_desired)<=59u &&
(int(TH_OWNER_REF(oemw_desired))==int(TH_OWNER_REF(oemw_original))+1 ||
int(TH_OWNER_REF(oemw_desired))==int(TH_OWNER_REF(oemw_original))-1) &&
TH_OWNER_REF(oemw_epoch)==TH_OWNER_REF(write_arm_ms) &&
TH_OWNER_REF(w2r37_calendar_snapshot_epoch)==TH_OWNER_REF(write_arm_ms) &&
TH_OWNER_REF(exp452_selected_program)==4u &&
TH_OWNER_REF(w2r38_calendar_plan_program)==4u &&
TH_OWNER_REF(w2r38_calendar_plan_count)==1u &&
TH_OWNER_REF(w2r38_calendar_plan_epoch)==TH_OWNER_REF(write_arm_ms) &&
TH_OWNER_REF(w2r38_calendar_field_plan)[0u]==0x0584u &&
TH_OWNER_REF(w2r38_calendar_field_plan)[1u]==TH_OWNER_REF(oemw_original) &&
TH_OWNER_REF(w2r38_calendar_field_plan)[2u]==TH_OWNER_REF(oemw_desired) &&
TH_OWNER_REF(write_arm_ms)!=0u && TH_OWNER_REF(write_active) && TH_OWNER_REF(write_stage)==40u &&
TH_OWNER_REF(main01_m6_session_state)==5u &&
TH_OWNER_REF(main01_m6_session_epoch)==TH_OWNER_REF(write_arm_ms) &&
TH_OWNER_REF(main01_native_accepted_epoch)==TH_OWNER_REF(write_arm_ms) &&
TH_OWNER_REF(m6s_epoch)==TH_OWNER_REF(write_arm_ms) && TH_OWNER_REF(m6s_generation)!=0u &&
TH_OWNER_REF(main01_cm930_shadow_epoch)==TH_OWNER_REF(write_arm_ms) &&
TH_OWNER_REF(main01_cm930_shadow_version)==242u &&
(TH_OWNER_REF(main01_cm930_shadow_state)==1u || TH_OWNER_REF(main01_cm930_shadow_state)==2u) &&
TH_OWNER_REF(oemw_alert_pending) && TH_OWNER_REF(oemw_read_pending) &&
TH_OWNER_REF(oemw_physical_attempts)==0u &&
TH_OWNER_REF(native_bus_counters_clean)(TH_OWNER_REF(thermia_parser_resync_count),TH_OWNER_REF(write_resync_baseline),TH_OWNER_REF(thermia_rx_buffer_drop_count),TH_OWNER_REF(write_drop_baseline),TH_OWNER_REF(s92_v5_crc_shadow_disagreements),TH_OWNER_REF(s92_v5_ambiguous_count)) &&
TH_OWNER_REF(write_peer_fc17_count)==0u && TH_OWNER_REF(write_peer_fc16_ack_count)==0u &&
TH_OWNER_REF(write_runtime_unknown_fc16_count)==0u &&
TH_OWNER_REF(write_runtime_unknown_fc03_count)==0u &&
TH_OWNER_REF(thermia_last_valid_frame_ms)!=0u &&
uint32_t(w1_now-TH_OWNER_REF(thermia_last_valid_frame_ms))<=1500UL &&
!TH_OWNER_REF(write_recovery_in_progress) && !TH_OWNER_REF(write_hot_rejoin_in_progress);
const bool w1_cal_exact_page_request=
slave==0x0Fu && fc==0x03u && bytes.size()==8u &&
bytes[2]==0x05u && bytes[3]==0x7Bu &&
bytes[4]==0x00u && bytes[5]==0x21u;
bool w1_cal_whole_page_matches=false;
if(w1_cal_guard && TH_OWNER_REF(native_transaction_state)[1]==2u &&
w1_cal_exact_page_request && length==71u &&
payload[0]==0x0Fu && payload[1]==0x03u && payload[2]==66u) {
w1_cal_whole_page_matches=true;
for (unsigned wi=0u;wi<33u;wi++) {
const uint16_t got=uint16_t(payload[3u+2u*wi])<<8 | payload[4u+2u*wi];
const uint16_t expected=wi==9u?TH_OWNER_REF(oemw_desired):TH_OWNER_REF(oemw_page_snapshot)[wi];
if(got!=expected) {w1_cal_whole_page_matches=false;break;}
}
}
// W2R42: SAME S92 physical owner, but descriptor23 is any ONE
// selected field of an already-configured DHW weekly slot.
// The existing proven P4 descriptor22 guard is unchanged.
const uint16_t cal42page=TH_OWNER_REF(oemw_page);
const bool cal42page_ok=cal42page>=0x055Au && cal42page<=0x06C5u &&
((cal42page-0x055Au)%33u)==0u;
const uint16_t cal42bit=cal42page_ok ?
uint16_t(2u<<((cal42page-0x055Au)/33u)) : 0u;
// W2R86: W2R85 extended Apply was correctly frozen at the
// editor layer but the sole physical S92 owner still imposed
// the old +/-1 / single weekday-bit rule. That made a valid
// user ARM -> Apply abort the entire native session BEFORE a
// calendar value page was sent. Authorize only the *current*
// exact preplanned batch field; all existing owner, epoch,
// framing, CRC, page, slot and receipt guards remain below.
const bool w2r86_extended_editor_value_guard = [&]() -> bool {
if(!TH_OWNER_REF(w2r85_ext_batch) || !TH_OWNER_REF(w2r56_batch_active) ||
TH_OWNER_REF(w2r68_fast_active) || !TH_OWNER_REF(w2r56_batch_wait_receipt) ||
TH_OWNER_REF(w2r56_batch_epoch)!=TH_OWNER_REF(write_arm_ms) ||
TH_OWNER_REF(w2r56_batch_started_ms)==0u ||
uint32_t(w1_now-TH_OWNER_REF(w2r56_batch_started_ms))>1800000UL ||
TH_OWNER_REF(w2r56_batch_count)==0u || TH_OWNER_REF(w2r56_batch_count)>5u ||
TH_OWNER_REF(w2r56_batch_index)>=TH_OWNER_REF(w2r56_batch_count) ||
TH_OWNER_REF(w2r54_cal_trial_arm_ms)==0u ||
TH_OWNER_REF(w2r54_cal_trial_epoch)!=TH_OWNER_REF(write_arm_ms) ||
uint32_t(w1_now-TH_OWNER_REF(w2r54_cal_trial_arm_ms))>1800000UL ||
TH_OWNER_REF(w2r54_cal_trial_sends)>=5u ||
TH_OWNER_REF(w2r37_calendar_snapshot_epoch)!=TH_OWNER_REF(write_arm_ms) ||
TH_OWNER_REF(w2r37_calendar_snapshot_ms)==0u ||
uint32_t(w1_now-TH_OWNER_REF(w2r37_calendar_snapshot_ms))>=300000UL ||
!TH_OWNER_REF(exp452_snapshot_valid) || TH_OWNER_REF(exp452_seen_mask)!=0x07u ||
TH_OWNER_REF(w2r67_batch_program)<1u || TH_OWNER_REF(w2r67_batch_program)>8u ||
TH_OWNER_REF(w2r42_editor_program)!=TH_OWNER_REF(w2r67_batch_program) ||
TH_OWNER_REF(exp452_selected_program)!=TH_OWNER_REF(w2r67_batch_program) ||
!cal42page_ok || TH_OWNER_REF(oemw_word)>=33u ||
TH_OWNER_REF(oemw_descriptor)!=23u || TH_OWNER_REF(exp441_target_id)!=23u)
return false;
const unsigned f=TH_OWNER_REF(w2r56_batch_order)[TH_OWNER_REF(w2r56_batch_index)];
if(f>=5u)return false;
static const unsigned offsets[5]={1u,2u,6u,7u,11u};
const unsigned ix=12u*(unsigned(TH_OWNER_REF(w2r67_batch_program))-1u)+offsets[f];
if(ix>=96u || uint16_t(0x055Au+ix)!=uint16_t(cal42page+TH_OWNER_REF(oemw_word)))
return false;
const auto &v=TH_OWNER_REF(w2r56_batch_target);
if(v[0]>59u || v[1]>23u || v[2]>59u || v[3]>23u ||
v[4]==0u || v[4]>0x007Fu ||
(unsigned(v[3])*60u+v[2])<=(unsigned(v[1])*60u+v[0]))
return false;
// Reject editing after Apply, even in the short window
// before the controller asks the current page.
if(uint16_t(TH_OWNER_REF(exp394_start_minute))!=v[0] ||
uint16_t(TH_OWNER_REF(exp394_start_hour))!=v[1] ||
uint16_t(TH_OWNER_REF(exp394_stop_minute))!=v[2] ||
uint16_t(TH_OWNER_REF(exp394_stop_hour))!=v[3] ||
uint16_t(TH_OWNER_REF(exp394_weekday_mask)&0x007Fu)!=v[4])
return false;
const uint16_t original=TH_OWNER_REF(w2r56_batch_original)[f];
const uint16_t desired=v[f];
if(TH_OWNER_REF(oemw_original)!=original || TH_OWNER_REF(oemw_desired)!=desired ||
original==desired ||
TH_OWNER_REF(oemw_page_snapshot)[size_t(TH_OWNER_REF(oemw_word))]!=original)
return false;
// Time values are limited to the existing valid field
// range. Weekday edits must leave at least one active day.
return f<4u ? (desired<=(f%2u?23u:59u)) :
(original<=0x007Fu && desired<=0x007Fu &&
((original^desired)&0x007Fu)!=0u);
}();
// W2R88: bounded F2/F3/F4 weekly field trial inside the SAME
// sole S92 UART owner. Distinct from the LIVE-proven F1 grant.
const bool cal32_nonf1_owner_guard=[&]()->bool {
const uint32_t t=millis(),epoch=TH_OWNER_REF(write_arm_ms);
const unsigned sel=TH_OWNER_REF(cal32_selected);
if(sel<=8u || sel>32u || !TH_OWNER_REF(cal32_batch_active) ||
TH_OWNER_REF(w2r56_batch_active) || TH_OWNER_REF(w2r68_fast_active) ||
TH_OWNER_REF(cal32_batch_epoch)!=epoch || epoch==0u ||
TH_OWNER_REF(cal32_batch_index)>=TH_OWNER_REF(cal32_batch_count) ||
TH_OWNER_REF(cal32_batch_count)==0u || TH_OWNER_REF(cal32_batch_count)>5u ||
TH_OWNER_REF(cal32_batch_sends)>=5u || !TH_OWNER_REF(cal32_batch_wait) ||
uint32_t(t-TH_OWNER_REF(cal32_batch_started_ms))>300000u ||
TH_OWNER_REF(cal32_batch_step_ms)==0u ||
uint32_t(t-TH_OWNER_REF(cal32_batch_step_ms))>60000u ||
!TH_OWNER_REF(cal32_loaded) || !TH_OWNER_REF(cal32_programmed) ||
TH_OWNER_REF(cal32_mode)!=1u || TH_OWNER_REF(cal32_source_epoch)!=epoch ||
TH_OWNER_REF(cal32_source_ms)==0u || uint32_t(t-TH_OWNER_REF(cal32_source_ms))>=300000u ||
!TH_OWNER_REF(write_active) || TH_OWNER_REF(write_stage)!=40u ||
TH_OWNER_REF(main01_m6_session_state)!=5u ||
TH_OWNER_REF(main01_m6_session_epoch)!=epoch ||
TH_OWNER_REF(main01_native_accepted_epoch)!=epoch ||
TH_OWNER_REF(main01_cm930_shadow_epoch)!=epoch ||
TH_OWNER_REF(main01_cm930_shadow_version)!=242u ||
(TH_OWNER_REF(main01_cm930_shadow_state)!=1u && TH_OWNER_REF(main01_cm930_shadow_state)!=2u) ||
TH_OWNER_REF(m6s_epoch)!=epoch || TH_OWNER_REF(m6s_generation)==0u ||
!cal42page_ok || TH_OWNER_REF(oemw_count)!=33u || TH_OWNER_REF(oemw_word)>=33u ||
TH_OWNER_REF(oemw_descriptor)!=23u || TH_OWNER_REF(exp441_target_id)!=23u ||
TH_OWNER_REF(oemw_epoch)!=epoch || TH_OWNER_REF(oemw_alert_register)!=1800u ||
TH_OWNER_REF(oemw_read_register)!=1802u ||
TH_OWNER_REF(oemw_alert_mask)!=cal42bit || TH_OWNER_REF(oemw_read_mask)!=cal42bit ||
TH_OWNER_REF(oemw_physical_attempts)!=0u ||
!TH_OWNER_REF(oemw_alert_pending) || !TH_OWNER_REF(oemw_read_pending) ||
TH_OWNER_REF(thermia_parser_resync_count)!=TH_OWNER_REF(write_resync_baseline) ||
TH_OWNER_REF(thermia_rx_buffer_drop_count)!=TH_OWNER_REF(write_drop_baseline) ||
TH_OWNER_REF(s92_v5_crc_shadow_disagreements)!=0u || TH_OWNER_REF(s92_v5_ambiguous_count)!=0u ||
TH_OWNER_REF(write_peer_fc17_count)!=0u || TH_OWNER_REF(write_peer_fc16_ack_count)!=0u ||
TH_OWNER_REF(write_runtime_unknown_fc16_count)!=0u ||
TH_OWNER_REF(write_runtime_unknown_fc03_count)!=0u ||
!TH_OWNER_REF(thermia_last_valid_frame_ms) ||
uint32_t(t-TH_OWNER_REF(thermia_last_valid_frame_ms))>1500u ||
TH_OWNER_REF(write_recovery_in_progress) || TH_OWNER_REF(write_hot_rejoin_in_progress))return false;
const unsigned domain=(sel-1u)/8u,prog=(sel-1u)%8u+1u;
const unsigned base=(domain==1u?0x05BCu:(domain==2u?0x061Eu:0x0680u))+12u*(prog-1u);
static const unsigned off[5]={1u,2u,6u,7u,11u};
const unsigned field=TH_OWNER_REF(cal32_batch_order)[TH_OWNER_REF(cal32_batch_index)];
if(field>=5u || TH_OWNER_REF(oemw_page)!=cal42page ||
base+off[field]!=unsigned(cal42page+TH_OWNER_REF(oemw_word)) ||
TH_OWNER_REF(w2r42_editor_page)!=cal42page ||
TH_OWNER_REF(w2r42_editor_reg)!=base+off[field] ||
TH_OWNER_REF(w2r42_editor_program)!=prog ||
!TH_OWNER_REF(w2r42_editor_commit_ms) ||
uint32_t(t-TH_OWNER_REF(w2r42_editor_commit_ms))>60000u ||
TH_OWNER_REF(exp430_page)!=cal42page || TH_OWNER_REF(exp430_count)!=33u ||
TH_OWNER_REF(exp430_word)!=TH_OWNER_REF(oemw_word) ||
TH_OWNER_REF(exp430_original)!=TH_OWNER_REF(oemw_original) ||
TH_OWNER_REF(exp430_target)!=TH_OWNER_REF(oemw_desired))return false;
for(unsigned k=0;k<5u;k++)
if(TH_OWNER_REF(cal32_stage)[k]!=TH_OWNER_REF(cal32_batch_target)[k])return false;
if(TH_OWNER_REF(oemw_original)!=TH_OWNER_REF(cal32_batch_original)[field] &&
TH_OWNER_REF(oemw_original)!=TH_OWNER_REF(cal32_batch_target)[field])return false;
// Earlier fields are independently controller-confirmed;
// per-field original is always the current actual baseline.
if(TH_OWNER_REF(oemw_desired)!=TH_OWNER_REF(cal32_batch_target)[field] ||
TH_OWNER_REF(oemw_original)==TH_OWNER_REF(oemw_desired) ||
TH_OWNER_REF(oemw_page_snapshot)[TH_OWNER_REF(oemw_word)]!=TH_OWNER_REF(oemw_original))return false;
// Verify entire controller-origin 33-word source page,
// not just the edited field, before S92 exposes a desired page.
const unsigned pi=(cal42page-0x055Au)/33u;
if(pi<3u || pi>11u)return false;
for(unsigned wi=0u;wi<33u;wi++) {
uint16_t current=0u;
switch(pi) {
case 3:current=TH_OWNER_REF(c5do_evu1_words)[wi];break;
case 4:current=TH_OWNER_REF(c5do_evu2_words)[wi];break;
case 5:current=TH_OWNER_REF(c5do_evu3_words)[wi];break;
case 6:current=TH_OWNER_REF(c5do_silent1_words)[wi];break;
case 7:current=TH_OWNER_REF(c5do_silent2_words)[wi];break;
case 8:current=TH_OWNER_REF(c5do_silent3_words)[wi];break;
case 9:current=TH_OWNER_REF(c5do_reduct1_words)[wi];break;
case 10:current=TH_OWNER_REF(c5do_reduct2_words)[wi];break;
case 11:current=TH_OWNER_REF(c5do_reduct3_words)[wi];break;
}
if(current!=TH_OWNER_REF(oemw_page_snapshot)[wi])return false;
}
const auto &v=TH_OWNER_REF(cal32_batch_target);
const auto &original=TH_OWNER_REF(cal32_batch_original);
const bool evu2_zero_restore=sel==10u &&
TH_OWNER_REF(cal32_programmed) && TH_OWNER_REF(cal32_mode)==1u &&
original[0]==1u && original[1]==18u &&
original[2]==1u && original[3]==20u && original[4]==1u &&
v[0]==0u && v[1]==17u && v[2]==0u && v[3]==19u && v[4]==0u &&
TH_OWNER_REF(cal32_batch_count)==5u &&
TH_OWNER_REF(cal32_batch_order)[4]==4u;
if(v[0]>59u || v[1]>23u || v[2]>59u || v[3]>23u ||
(v[4]==0u && !evu2_zero_restore) || v[4]>127u ||
(v[1]==v[3] && v[0]==v[2]))return false;
return true;
}();
const bool svc25_delete_owner_guard=[&]()->bool {
const uint32_t now=w1_now,epoch=TH_OWNER_REF(write_arm_ms);
const unsigned p=TH_OWNER_REF(svc22_delete_slot);
if(!TH_OWNER_REF(svc22_delete_pending) || TH_OWNER_REF(svc25_delete_phase)!=1u || p<1u || p>32u ||
p!=TH_OWNER_REF(cal32_selected) || TH_OWNER_REF(svc22_delete_epoch)!=epoch || !TH_OWNER_REF(cal26_step_ms) ||
uint32_t(now-TH_OWNER_REF(cal26_step_ms))>=60000u || TH_OWNER_REF(cal26_sends)>=2u ||
TH_OWNER_REF(oemw_descriptor)!=23u || TH_OWNER_REF(exp441_target_id)!=23u || TH_OWNER_REF(oemw_count)!=33u ||
TH_OWNER_REF(oemw_word)>=33u || TH_OWNER_REF(oemw_epoch)!=epoch || TH_OWNER_REF(oemw_physical_attempts)!=0u ||
!TH_OWNER_REF(oemw_alert_pending) || !TH_OWNER_REF(oemw_read_pending) ||
TH_OWNER_REF(w2r56_batch_active) || TH_OWNER_REF(cal32_batch_active) || TH_OWNER_REF(w2r68_fast_active) ||
TH_OWNER_REF(exp452_state)!=0u || TH_OWNER_REF(main01_m6_refresh_active) || TH_OWNER_REF(native_app_flags)[0] ||
TH_OWNER_REF(native_app_times)[1] || TH_OWNER_REF(write_recovery_in_progress) || TH_OWNER_REF(write_hot_rejoin_in_progress))return false;
const bool owner=epoch && !TH_OWNER_REF(w2r36_abort_latched) && !TH_OWNER_REF(w2r79f_write_user_manual_lockout) &&
TH_OWNER_REF(write_active) && TH_OWNER_REF(write_stage)==40u && TH_OWNER_REF(write_config_synced) &&
TH_OWNER_REF(main01_m6_session_state)==5u && TH_OWNER_REF(main01_m6_session_epoch)==epoch &&
TH_OWNER_REF(main01_native_accepted_epoch)==epoch && TH_OWNER_REF(m6s_epoch)==epoch && TH_OWNER_REF(m6s_generation)!=0u &&
TH_OWNER_REF(main01_cm930_shadow_epoch)==epoch && TH_OWNER_REF(main01_cm930_shadow_version)==242u &&
(TH_OWNER_REF(main01_cm930_shadow_state)==1u || TH_OWNER_REF(main01_cm930_shadow_state)==2u) &&
TH_OWNER_REF(w2r25_heating_session_active) && TH_OWNER_REF(w2r25_heating_session_epoch)==epoch &&
TH_OWNER_REF(thermia_bus_healthy).state && TH_OWNER_REF(w2r59_write_user_enabled).state;
const bool clean=TH_OWNER_REF(thermia_last_valid_frame_ms) && uint32_t(now-TH_OWNER_REF(thermia_last_valid_frame_ms))<=1500u &&
TH_OWNER_REF(native_bus_counters_clean)(TH_OWNER_REF(thermia_parser_resync_count),TH_OWNER_REF(write_resync_baseline),TH_OWNER_REF(thermia_rx_buffer_drop_count),TH_OWNER_REF(write_drop_baseline),TH_OWNER_REF(s92_v5_crc_shadow_disagreements),TH_OWNER_REF(s92_v5_ambiguous_count)) &&
TH_OWNER_REF(write_peer_fc17_count)==0u && TH_OWNER_REF(write_peer_fc16_ack_count)==0u &&
TH_OWNER_REF(write_runtime_unknown_fc16_count)==0u && TH_OWNER_REF(write_runtime_unknown_fc03_count)==0u;
if(!owner || !clean)return false;
const unsigned d=(p-1u)/8u,slot=(p-1u)%8u,db=98u*d+12u*slot,meta=98u*d+96u;
static constexpr uint16_t empty[12]={0,0,0,31,12,0,0,0,31,12,0,0};
const auto raw=[&](unsigned ix)->uint16_t {
if(ix>=396u)return 0xFFFFu;
const unsigned q=ix/33u,w=ix%33u;
switch(q){
case 0:case 1:case 2:return TH_OWNER_REF(native_cal_f1_words)[ix];
case 3:return TH_OWNER_REF(c5do_evu1_words)[w];case 4:return TH_OWNER_REF(c5do_evu2_words)[w];case 5:return TH_OWNER_REF(c5do_evu3_words)[w];
case 6:return TH_OWNER_REF(c5do_silent1_words)[w];case 7:return TH_OWNER_REF(c5do_silent2_words)[w];case 8:return TH_OWNER_REF(c5do_silent3_words)[w];
case 9:return TH_OWNER_REF(c5do_reduct1_words)[w];case 10:return TH_OWNER_REF(c5do_reduct2_words)[w];case 11:return TH_OWNER_REF(c5do_reduct3_words)[w];
}return 0xFFFFu;
};
const auto stable=[&](unsigned ignoreStart,unsigned ignoreEnd)->bool {
for(unsigned g=0;g<4u;g++){
for(unsigned k=0;k<96u;k++){
const unsigned ix=98u*g+k;
if(ix>=ignoreStart && ix<ignoreEnd)continue;
if(raw(ix)!=TH_OWNER_REF(svc25_delete_baseline)[ix])return false;
}
const unsigned mi=98u*g+96u;
if(raw(mi)>255u || raw(mi+1u)>255u)return false;
for(unsigned k=0;k<8u;k++){
if(g==d && k==slot)continue;
bool blank=true;for(unsigned w=0;w<12u;w++)if(TH_OWNER_REF(svc25_delete_baseline)[98u*g+12u*k+w]!=empty[w])blank=false;
if((!blank || g!=d) && ((raw(mi)^TH_OWNER_REF(svc25_delete_baseline)[mi])&(1u<<k)))return false;
}
}return true;
};
if(!stable(396u,396u))return false;
const unsigned page=TH_OWNER_REF(oemw_page);
if(page<0x055Au || page>0x06C5u || (page-0x055Au)%33u)return false;
const unsigned pg=(page-0x055Au)/33u,ix=pg*33u+TH_OWNER_REF(oemw_word);
if((TH_OWNER_REF(cal26_page_done)&(1u<<pg)) || ix<db || ix>=db+12u ||
TH_OWNER_REF(oemw_alert_register)!=1800u || TH_OWNER_REF(oemw_read_register)!=1802u ||
TH_OWNER_REF(oemw_alert_mask)!=uint16_t(2u<<pg) || TH_OWNER_REF(oemw_read_mask)!=TH_OWNER_REF(oemw_alert_mask) ||
TH_OWNER_REF(oemw_original)!=raw(ix) || TH_OWNER_REF(oemw_desired)!=TH_OWNER_REF(cal26_target)[ix-db] ||
TH_OWNER_REF(oemw_original)==TH_OWNER_REF(oemw_desired) || TH_OWNER_REF(w2r42_editor_page)!=page ||
TH_OWNER_REF(w2r42_editor_reg)!=page+TH_OWNER_REF(oemw_word) || TH_OWNER_REF(w2r42_editor_commit_ms)!=TH_OWNER_REF(cal26_step_ms))return false;
for(unsigned k=0;k<33u;k++)if(TH_OWNER_REF(oemw_page_snapshot)[k]!=raw(pg*33u+k))return false;
return true;
}();
const bool w1_editor_guard=svc25_delete_owner_guard || (!TH_OWNER_REF(svc22_delete_pending) && (cal32_nonf1_owner_guard || (
( svc25_delete_owner_guard || !TH_OWNER_REF(native_calendar_setting_write_hold) ||
(TH_OWNER_REF(w2r54_cal_trial_arm_ms)!=0u &&
TH_OWNER_REF(w2r54_cal_trial_epoch)==TH_OWNER_REF(write_arm_ms) &&
uint32_t(w1_now-TH_OWNER_REF(w2r54_cal_trial_arm_ms))<=1800000UL &&
TH_OWNER_REF(w2r54_cal_trial_sends)<5u &&
((TH_OWNER_REF(w2r56_batch_active) &&
TH_OWNER_REF(w2r67_batch_program)>=1u && TH_OWNER_REF(w2r67_batch_program)<=8u &&
TH_OWNER_REF(w2r42_editor_program)==TH_OWNER_REF(w2r67_batch_program) &&
TH_OWNER_REF(exp452_selected_program)==TH_OWNER_REF(w2r67_batch_program) &&
TH_OWNER_REF(native_cal_f1_words)[12u*(unsigned(TH_OWNER_REF(w2r67_batch_program))-1u)]==1u &&
(TH_OWNER_REF(native_cal_f1_words)[96u] &
(1u<<(TH_OWNER_REF(w2r67_batch_program)-1u)))!=0u) ||
(TH_OWNER_REF(w2r42_editor_program)==4u &&
TH_OWNER_REF(exp452_selected_program)==4u &&
TH_OWNER_REF(w2r42_editor_page)==0x057Bu)) &&
((uint16_t(TH_OWNER_REF(oemw_page)+TH_OWNER_REF(oemw_word))!=uint16_t(0x055Au+12u*(unsigned(TH_OWNER_REF(w2r42_editor_program))-1u)+11u) &&
(int(TH_OWNER_REF(oemw_desired))==int(TH_OWNER_REF(oemw_original))+1 ||
int(TH_OWNER_REF(oemw_desired))==int(TH_OWNER_REF(oemw_original))-1)) ||
(uint16_t(TH_OWNER_REF(oemw_page)+TH_OWNER_REF(oemw_word))==uint16_t(0x055Au+12u*(unsigned(TH_OWNER_REF(w2r42_editor_program))-1u)+11u) &&
((TH_OWNER_REF(oemw_original)^TH_OWNER_REF(oemw_desired))&0x007Fu)!=0u &&
((((TH_OWNER_REF(oemw_original)^TH_OWNER_REF(oemw_desired))&0x007Fu) &
(((TH_OWNER_REF(oemw_original)^TH_OWNER_REF(oemw_desired))&0x007Fu)-1u))==0u) &&
(TH_OWNER_REF(oemw_desired)&0x007Fu)!=0u) ||
w2r86_extended_editor_value_guard))) &&
TH_OWNER_REF(oemw_descriptor)==23u &&
TH_OWNER_REF(exp441_target_id)==23u && TH_OWNER_REF(native_transaction_state)[1]>=1u &&
TH_OWNER_REF(w2r42_editor_commit_ms)!=0u &&
uint32_t(w1_now-TH_OWNER_REF(w2r42_editor_commit_ms))<=60000UL &&
TH_OWNER_REF(w2r42_editor_program)>=1u && TH_OWNER_REF(w2r42_editor_program)<=8u &&
TH_OWNER_REF(exp452_selected_program)==TH_OWNER_REF(w2r42_editor_program) &&
cal42page_ok && TH_OWNER_REF(oemw_count)==33u && TH_OWNER_REF(oemw_word)<33u &&
TH_OWNER_REF(w2r42_editor_page)==cal42page &&
TH_OWNER_REF(w2r42_editor_reg)==cal42page+TH_OWNER_REF(oemw_word) &&
TH_OWNER_REF(oemw_original)==TH_OWNER_REF(w2r42_editor_original) &&
TH_OWNER_REF(oemw_desired)==TH_OWNER_REF(w2r42_editor_desired) &&
TH_OWNER_REF(oemw_original)!=TH_OWNER_REF(oemw_desired) &&
TH_OWNER_REF(oemw_alert_register)==1800u && TH_OWNER_REF(oemw_alert_mask)==cal42bit &&
TH_OWNER_REF(oemw_read_register)==1802u && TH_OWNER_REF(oemw_read_mask)==cal42bit &&
TH_OWNER_REF(exp430_page)==cal42page && TH_OWNER_REF(exp430_count)==33u &&
TH_OWNER_REF(exp430_word)==TH_OWNER_REF(oemw_word) &&
TH_OWNER_REF(exp430_original)==TH_OWNER_REF(oemw_original) &&
TH_OWNER_REF(exp430_target)==TH_OWNER_REF(oemw_desired) &&
TH_OWNER_REF(oemw_page_snapshot).size()>=33u &&
TH_OWNER_REF(oemw_page_snapshot)[size_t(TH_OWNER_REF(oemw_word))]==TH_OWNER_REF(oemw_original) &&
TH_OWNER_REF(oemw_epoch)==TH_OWNER_REF(write_arm_ms) &&
TH_OWNER_REF(w2r37_calendar_snapshot_epoch)==TH_OWNER_REF(write_arm_ms) &&
TH_OWNER_REF(write_arm_ms)!=0u && TH_OWNER_REF(write_active) && TH_OWNER_REF(write_stage)==40u &&
TH_OWNER_REF(main01_m6_session_state)==5u &&
TH_OWNER_REF(main01_m6_session_epoch)==TH_OWNER_REF(write_arm_ms) &&
TH_OWNER_REF(main01_native_accepted_epoch)==TH_OWNER_REF(write_arm_ms) &&
TH_OWNER_REF(m6s_epoch)==TH_OWNER_REF(write_arm_ms) && TH_OWNER_REF(m6s_generation)!=0u &&
TH_OWNER_REF(main01_cm930_shadow_epoch)==TH_OWNER_REF(write_arm_ms) &&
TH_OWNER_REF(main01_cm930_shadow_version)==242u &&
(TH_OWNER_REF(main01_cm930_shadow_state)==1u || TH_OWNER_REF(main01_cm930_shadow_state)==2u) &&
TH_OWNER_REF(oemw_alert_pending) && TH_OWNER_REF(oemw_read_pending) &&
TH_OWNER_REF(oemw_physical_attempts)==0u &&
TH_OWNER_REF(native_bus_counters_clean)(TH_OWNER_REF(thermia_parser_resync_count),TH_OWNER_REF(write_resync_baseline),TH_OWNER_REF(thermia_rx_buffer_drop_count),TH_OWNER_REF(write_drop_baseline),TH_OWNER_REF(s92_v5_crc_shadow_disagreements),TH_OWNER_REF(s92_v5_ambiguous_count)) &&
TH_OWNER_REF(write_peer_fc17_count)==0u && TH_OWNER_REF(write_peer_fc16_ack_count)==0u &&
TH_OWNER_REF(write_runtime_unknown_fc16_count)==0u &&
TH_OWNER_REF(write_runtime_unknown_fc03_count)==0u &&
TH_OWNER_REF(thermia_last_valid_frame_ms)!=0u &&
uint32_t(w1_now-TH_OWNER_REF(thermia_last_valid_frame_ms))<=1500UL &&
!TH_OWNER_REF(write_recovery_in_progress) && !TH_OWNER_REF(write_hot_rejoin_in_progress))));
const bool w1_editor_exact_page_request=cal42page_ok &&
slave==0x0Fu && fc==0x03u && bytes.size()==8u &&
bytes[2]==uint8_t(cal42page>>8) &&
bytes[3]==uint8_t(cal42page) &&
bytes[4]==0x00u && bytes[5]==0x21u;
bool w1_editor_whole_page_matches=false;
if(w1_editor_guard && TH_OWNER_REF(native_transaction_state)[1]==2u &&
w1_editor_exact_page_request && length==71u &&
payload[0]==0x0Fu && payload[1]==0x03u && payload[2]==66u) {
w1_editor_whole_page_matches=true;
const bool fast=TH_OWNER_REF(w2r68_fast_active) && TH_OWNER_REF(w2r56_batch_active) &&
TH_OWNER_REF(oemw_descriptor)==23u && TH_OWNER_REF(w2r68_fast_page)==cal42page &&
TH_OWNER_REF(w2r68_fast_changes)>=2u && TH_OWNER_REF(w2r68_fast_changes)<=5u;
const unsigned fofs[5]={1u,2u,6u,7u,11u};
const unsigned base=12u*(unsigned(TH_OWNER_REF(w2r67_batch_program))-1u);
if(TH_OWNER_REF(w2r68_fast_active) && !fast)w1_editor_whole_page_matches=false;
for(unsigned wi=0u;wi<33u && w1_editor_whole_page_matches;wi++) {
const uint16_t got=(uint16_t(payload[3u+2u*wi])<<8) |
uint16_t(payload[4u+2u*wi]);
uint16_t expected=TH_OWNER_REF(oemw_page_snapshot)[wi];
if(svc25_delete_owner_guard) {
const unsigned ix=unsigned(cal42page-0x055Au)+wi;
const unsigned p=TH_OWNER_REF(svc22_delete_slot),db=98u*((p-1u)/8u)+12u*((p-1u)%8u);
if(ix>=db && ix<db+12u)expected=TH_OWNER_REF(cal26_target)[ix-db];
} else if(fast && (TH_OWNER_REF(w2r68_fast_mask)&(uint64_t(1)<<wi))) {
bool mapped=false;
for(unsigned k=0u;k<5u;k++) {
const unsigned index=base+fofs[k];
if(index<96u && index/33u==(cal42page-0x055Au)/33u &&
index%33u==wi &&
TH_OWNER_REF(w2r56_batch_original)[k]!=TH_OWNER_REF(w2r56_batch_target)[k]) {
expected=TH_OWNER_REF(w2r56_batch_target)[k];mapped=true;break;
}
}
if(!mapped) {w1_editor_whole_page_matches=false;break;}
} else if(!fast && wi==TH_OWNER_REF(oemw_word))expected=TH_OWNER_REF(oemw_desired);
if(got!=expected) {w1_editor_whole_page_matches=false;break;}
}
}
// Service-dev004 CLOCK: exact OEM930 W0(bit13) + W2(bit13) selector
// and exactly one full seven-word 06EA desired page. No generic
// register writes, no separate UART driver, no background TX.
const uint32_t clk_now=millis();
const bool svcclk_wire_owner=TH_OWNER_REF(svcclk_epoch)!=0u &&
TH_OWNER_REF(svcclk_epoch)==TH_OWNER_REF(write_arm_ms) &&
TH_OWNER_REF(write_active) && TH_OWNER_REF(write_stage)==40u &&
TH_OWNER_REF(main01_m6_session_state)==5u &&
TH_OWNER_REF(main01_m6_session_epoch)==TH_OWNER_REF(write_arm_ms) &&
TH_OWNER_REF(main01_native_accepted_epoch)==TH_OWNER_REF(write_arm_ms) &&
TH_OWNER_REF(svcclk_arm_ms)!=0u &&
uint32_t(clk_now-TH_OWNER_REF(svcclk_arm_ms))<=60000u &&
TH_OWNER_REF(svcclk_attempts)==0u &&
TH_OWNER_REF(s92_v5_crc_shadow_disagreements)==0u &&
TH_OWNER_REF(s92_v5_ambiguous_count)==0u &&
TH_OWNER_REF(thermia_parser_resync_count)==TH_OWNER_REF(write_resync_baseline) &&
TH_OWNER_REF(thermia_rx_buffer_drop_count)==TH_OWNER_REF(write_drop_baseline) &&
TH_OWNER_REF(write_peer_fc17_count)==0u &&
TH_OWNER_REF(write_peer_fc16_ack_count)==0u &&
TH_OWNER_REF(write_runtime_unknown_fc03_count)==0u &&
TH_OWNER_REF(write_runtime_unknown_fc16_count)==0u;
const bool svcclk_wire_selector=svcclk_wire_owner &&
TH_OWNER_REF(svcclk_state)==1u &&
slave==0x0Fu && fc==0x03u && bytes.size()==8u &&
bytes[2]==0x07u && bytes[3]==0x08u &&
bytes[4]==0u && bytes[5]==6u &&
length==17u && payload[0]==0x0Fu && payload[1]==0x03u &&
payload[2]==12u && payload[3]==0x20u && payload[4]==0u &&
payload[5]==0u && payload[6]==0u &&
payload[7]==0x20u && payload[8]==0u &&
payload[9]==0u && payload[10]==0u &&
payload[11]==0u && payload[12]==0u &&
payload[13]==0u && payload[14]==6u;
bool svcclk_wire_page=svcclk_wire_owner &&
TH_OWNER_REF(svcclk_state)==2u &&
TH_OWNER_REF(svcclk_selector_ms)!=0u &&
uint32_t(clk_now-TH_OWNER_REF(svcclk_selector_ms))<=15000u &&
slave==0x0Fu && fc==0x03u && bytes.size()==8u &&
bytes[2]==0x06u && bytes[3]==0xEAu &&
bytes[4]==0u && bytes[5]==7u &&
length==19u && payload[0]==0x0Fu && payload[1]==0x03u &&
payload[2]==14u;
if (svcclk_wire_page) {
for (unsigned i=0u;i<7u;i++) {
const uint16_t v=(uint16_t(payload[3u+2u*i])<<8) | payload[4u+2u*i];
if (v!=TH_OWNER_REF(svcclk_desired)[i]) {svcclk_wire_page=false;break;}
}
}
#if !TH_OWNER_UNIVERSAL || defined(THERMIA_SERVICE_MIGRATION)
// SVC13: exact scoped 0410 trial: W1 bit2 requests ONE desired
// 0410/22 page; W3 bit2 is the already proven native read bit.
// This selector pairing is an experimental XTR hypothesis,
// not assumed semantic acceptance. Trial can only start from HA.
const uint32_t svc13_wire_now=millis();
const uint8_t svc13_wire_state=TH_OWNER_REF(svc13_state);
const bool svc13_wire_lease=(svc13_wire_state>=1u &&
#if defined(THERMIA_SERVICE_MIGRATION)
::thermia_clean::migration_service::release_page_fresh(TH_OWNER_REF(svc36_offset),svc13_wire_now,TH_OWNER_REF(write_arm_ms),TH_OWNER_REF(svc1_words),TH_OWNER_REF(native_register_metadata),TH_OWNER_REF(native_current_page_epoch),TH_OWNER_REF(native_current_page_rx_ms),TH_OWNER_REF(native_current_register_bank),TH_OWNER_REF(native_service_owned_metadata),TH_OWNER_REF(native_service_owned_words),TH_OWNER_REF(svc5_0410_22_rx_ms),TH_OWNER_REF(svc8_0410_owned_ack_epoch),TH_OWNER_REF(svc8_0410_owned_ack_ms),TH_OWNER_REF(svc5_0410_lockout),TH_OWNER_REF(svc13_snapshot)) &&
TH_OWNER_REF(thermia_last_valid_frame_ms)!=0u && uint32_t(svc13_wire_now-TH_OWNER_REF(thermia_last_valid_frame_ms))<=1500u &&
!TH_OWNER_REF(waveshare_rs485_direction).state && TH_OWNER_REF(thermia_uart).available()==0u &&
TH_OWNER_REF(main01_cm930_info_product_epoch)==TH_OWNER_REF(write_arm_ms) && TH_OWNER_REF(main01_cm930_info_product_code)==23u &&
TH_OWNER_REF(main01_cm930_shadow_epoch)==TH_OWNER_REF(write_arm_ms) && TH_OWNER_REF(main01_cm930_shadow_version)==242u &&
!TH_OWNER_REF(w2r79f_write_user_manual_lockout) &&
// Independent final-owner arbitration: no Service desired image during another lane.
::thermia_clean::core_helpers::native_clock_terminal(TH_OWNER_REF(svcclk_state)) &&
TH_OWNER_REF(exp452_state)==0u && !TH_OWNER_REF(native_app_flags)[0] &&
!TH_OWNER_REF(native_app_times)[1] && !TH_OWNER_REF(main01_m6_refresh_active) &&
TH_OWNER_REF(native_transaction_state)[0]==0u &&
TH_OWNER_REF(native_physical_ledger_idle)(TH_OWNER_REF(native_transaction_state)[1],TH_OWNER_REF(oemw_alert_pending),TH_OWNER_REF(oemw_read_pending)) &&
!TH_OWNER_REF(write_pending_valid) && TH_OWNER_REF(write_write_state)==0u && !TH_OWNER_REF(write_dirty_mask) &&
!TH_OWNER_REF(w1_curve_armed) && !TH_OWNER_REF(w2_curve_desired_pending) &&
#endif
 svc13_wire_state<=3u) &&
((TH_OWNER_REF(svc36_offset)==13u && (TH_OWNER_REF(svc36_stop_trial_enable).state && TH_OWNER_REF(svc40_permission_ms) && TH_OWNER_REF(svc40_permission_epoch)==TH_OWNER_REF(write_arm_ms))) || (TH_OWNER_REF(svc38_is_trial)(TH_OWNER_REF(svc36_offset)) && (TH_OWNER_REF(svc36_stop_trial_enable).state && TH_OWNER_REF(svc40_permission_ms) && TH_OWNER_REF(svc40_permission_epoch)==TH_OWNER_REF(write_arm_ms)) && TH_OWNER_REF(main01_cm930_shadow_epoch)==TH_OWNER_REF(write_arm_ms) && TH_OWNER_REF(main01_cm930_shadow_version)==242u && TH_OWNER_REF(main01_cm930_info_product_epoch)==TH_OWNER_REF(write_arm_ms) && TH_OWNER_REF(main01_cm930_info_product_code)==23u && !TH_OWNER_REF(w2r79f_write_user_manual_lockout) && ((TH_OWNER_REF(svc36_offset)<15u || TH_OWNER_REF(svc36_offset)>17u) || ((TH_OWNER_REF(svc1_words).size()>0x6Eu && TH_OWNER_REF(native_register_metadata)[0].size()>0x6Eu && TH_OWNER_REF(native_register_metadata)[1].size()>0x6Eu && TH_OWNER_REF(native_register_metadata)[1][0x6Eu]==TH_OWNER_REF(write_arm_ms) && TH_OWNER_REF(native_register_metadata)[0][0x6Eu] && uint32_t(millis()-TH_OWNER_REF(native_register_metadata)[0][0x6Eu])<=210000u && TH_OWNER_REF(svc1_words)[0x6Eu]>=1u && TH_OWNER_REF(svc1_words)[0x6Eu]<=6u) && (TH_OWNER_REF(native_current_page_epoch)[3]==TH_OWNER_REF(write_arm_ms) && TH_OWNER_REF(native_current_page_rx_ms)[3] && uint32_t(millis()-TH_OWNER_REF(native_current_page_rx_ms)[3])<=300000u && TH_OWNER_REF(native_current_register_bank)[0][3].size()==20u && (TH_OWNER_REF(native_current_register_bank)[0][3][13u]==1u || TH_OWNER_REF(native_current_register_bank)[0][3][13u]==3u)))))) && TH_OWNER_REF(svc13_used) && (([&]()->bool { const unsigned d=unsigned(TH_OWNER_REF(svc36_offset)); const uint16_t target=uint16_t(TH_OWNER_REF(svc15_target)); const uint32_t e=TH_OWNER_REF(write_arm_ms), now=millis(); return ::thermia_clean::service_adapter::applicable(d,target,e,now,TH_OWNER_REF(svc58_topology_permission).state,TH_OWNER_REF(svc58_topology_epoch),TH_OWNER_REF(svc1_words),TH_OWNER_REF(native_register_metadata),TH_OWNER_REF(c5dn_hydraulic_rx_ms),TH_OWNER_REF(w2r65_0820_ms),TH_OWNER_REF(native_session_order_floor),TH_OWNER_REF(c5dn_hydraulic_words),TH_OWNER_REF(w2r65_0820_words),[](){return millis();}); }()) && (TH_OWNER_REF(svc38_valid)(TH_OWNER_REF(svc36_offset),TH_OWNER_REF(svc15_target),TH_OWNER_REF(svc15_original),TH_OWNER_REF(svc13_snapshot)[13u],TH_OWNER_REF(svc13_snapshot)[20u]) && (!TH_OWNER_REF(svc52_is_optimum)(TH_OWNER_REF(svc36_offset)) || TH_OWNER_REF(svc52_pair_valid)(TH_OWNER_REF(svc36_offset),TH_OWNER_REF(svc15_target),TH_OWNER_REF(svc13_snapshot).data())))) && TH_OWNER_REF(svc13_epoch)!=0u &&
TH_OWNER_REF(svc13_epoch)==TH_OWNER_REF(write_arm_ms) && TH_OWNER_REF(write_active) &&
TH_OWNER_REF(write_stage)==40u && TH_OWNER_REF(main01_m6_session_state)==5u &&
TH_OWNER_REF(main01_m6_session_epoch)==TH_OWNER_REF(write_arm_ms) &&
TH_OWNER_REF(main01_native_accepted_epoch)==TH_OWNER_REF(write_arm_ms) &&
TH_OWNER_REF(write_config_synced) && TH_OWNER_REF(thermia_bus_healthy).state &&
!TH_OWNER_REF(write_recovery_in_progress) && !TH_OWNER_REF(write_hot_rejoin_in_progress) &&
TH_OWNER_REF(native_bus_counters_clean)(TH_OWNER_REF(thermia_parser_resync_count),TH_OWNER_REF(write_resync_baseline),TH_OWNER_REF(thermia_rx_buffer_drop_count),TH_OWNER_REF(write_drop_baseline),TH_OWNER_REF(s92_v5_crc_shadow_disagreements),TH_OWNER_REF(s92_v5_ambiguous_count)) &&
TH_OWNER_REF(write_runtime_unknown_fc16_count)==0u &&
TH_OWNER_REF(write_runtime_unknown_fc03_count)==0u &&
TH_OWNER_REF(write_peer_fc17_count)==0u && TH_OWNER_REF(write_peer_fc16_ack_count)==0u &&
TH_OWNER_REF(svc13_arm_ms)!=0u &&
uint32_t(svc13_wire_now-TH_OWNER_REF(svc13_arm_ms))<=120000u &&
TH_OWNER_REF(svc13_tx_pages)<=1u && !TH_OWNER_REF(w2r36_abort_latched);
const bool svc13_wire_selector=svc13_wire_lease &&
svc13_wire_state==1u &&
slave==0x0Fu && fc==0x03u && bytes.size()==8u &&
bytes[2]==0x07u && bytes[3]==0x08u && bytes[4]==0u && bytes[5]==6u &&
length==17u && payload[0]==0x0Fu && payload[1]==0x03u &&
payload[2]==12u &&
((uint16_t(payload[3])<<8u)|payload[4])==(TH_OWNER_REF(svc36_offset)==140u?TH_OWNER_REF(svc43_mask)(TH_OWNER_REF(svc36_offset)):0u) &&
((uint16_t(payload[5])<<8u)|payload[6])==(TH_OWNER_REF(svc36_offset)==140u?0u : TH_OWNER_REF(svc43_mask)(TH_OWNER_REF(svc36_offset))) &&
((uint16_t(payload[7])<<8u)|payload[8])==(TH_OWNER_REF(svc36_offset)==140u?TH_OWNER_REF(svc43_mask)(TH_OWNER_REF(svc36_offset)):0u) &&
((uint16_t(payload[9])<<8u)|payload[10])==(TH_OWNER_REF(svc36_offset)==140u?0u : TH_OWNER_REF(svc43_mask)(TH_OWNER_REF(svc36_offset))) &&
payload[11]==0u && payload[12]==0u &&
payload[13]==0u && payload[14]==6u &&
TH_OWNER_REF(native_physical_ledger_idle)(TH_OWNER_REF(native_transaction_state)[1],TH_OWNER_REF(oemw_alert_pending),TH_OWNER_REF(oemw_read_pending)) &&
!TH_OWNER_REF(native_app_flags)[0] &&
!TH_OWNER_REF(main01_m6_refresh_active) &&
!TH_OWNER_REF(write_pending_valid) && TH_OWNER_REF(write_write_state)==0u &&
TH_OWNER_REF(write_dirty_mask)==0u;
bool svc13_wire_page=svc13_wire_lease &&
svc13_wire_state==2u &&
TH_OWNER_REF(svc13_selector_ms)!=0u &&
uint32_t(svc13_wire_now-TH_OWNER_REF(svc13_selector_ms))<=15000u &&
slave==0x0Fu && fc==0x03u && bytes.size()==8u &&
bytes[2]==uint8_t(TH_OWNER_REF(svc43_page)(TH_OWNER_REF(svc36_offset))>>8u) && bytes[3]==uint8_t(TH_OWNER_REF(svc43_page)(TH_OWNER_REF(svc36_offset))) &&
bytes[4]==0u && bytes[5]==TH_OWNER_REF(svc43_count)(TH_OWNER_REF(svc36_offset)) &&
length==5u+2u*TH_OWNER_REF(svc43_count)(TH_OWNER_REF(svc36_offset)) && payload[0]==0x0Fu && payload[1]==0x03u &&
payload[2]==2u*TH_OWNER_REF(svc43_count)(TH_OWNER_REF(svc36_offset)) &&
TH_OWNER_REF(svc13_tx_pages)==0u;
if(svc13_wire_page) {
const uint16_t desired=TH_OWNER_REF(svc15_target);
for(unsigned i=0;i<TH_OWNER_REF(svc43_count)(TH_OWNER_REF(svc36_offset));i++) {
const uint16_t wire=(uint16_t(payload[3u+2u*i])<<8u)|payload[4u+2u*i];
if(wire!=(i==TH_OWNER_REF(svc43_word)(TH_OWNER_REF(svc36_offset))?desired:TH_OWNER_REF(svc13_snapshot)[i])) {
svc13_wire_page=false;break;
}
}
if(!(([&]()->bool { const unsigned d=unsigned(TH_OWNER_REF(svc36_offset)); const uint16_t target=uint16_t(TH_OWNER_REF(svc15_target)); const uint32_t e=TH_OWNER_REF(write_arm_ms), now=millis(); return ::thermia_clean::service_adapter::applicable(d,target,e,now,TH_OWNER_REF(svc58_topology_permission).state,TH_OWNER_REF(svc58_topology_epoch),TH_OWNER_REF(svc1_words),TH_OWNER_REF(native_register_metadata),TH_OWNER_REF(c5dn_hydraulic_rx_ms),TH_OWNER_REF(w2r65_0820_ms),TH_OWNER_REF(native_session_order_floor),TH_OWNER_REF(c5dn_hydraulic_words),TH_OWNER_REF(w2r65_0820_words),[](){return millis();}); }()) && (TH_OWNER_REF(svc38_valid)(TH_OWNER_REF(svc36_offset),TH_OWNER_REF(svc15_target),TH_OWNER_REF(svc15_original),TH_OWNER_REF(svc13_snapshot)[13u],TH_OWNER_REF(svc13_snapshot)[20u]) && (!TH_OWNER_REF(svc52_is_optimum)(TH_OWNER_REF(svc36_offset)) || TH_OWNER_REF(svc52_pair_valid)(TH_OWNER_REF(svc36_offset),TH_OWNER_REF(svc15_target),TH_OWNER_REF(svc13_snapshot).data())))) || TH_OWNER_REF(svc13_snapshot)[TH_OWNER_REF(svc43_word)(TH_OWNER_REF(svc36_offset))]!=TH_OWNER_REF(svc15_original))
svc13_wire_page=false;
}
#endif
const bool w1_scoped_desired_page=w1_whole_page_matches || w1_hw_whole_page_matches || w1_cool_whole_page_matches || w1_mode_whole_page_matches || w1_cal_whole_page_matches || w1_editor_whole_page_matches;
// MAIN01-M4 SAFETY FIX: all *other* HA setting/parameter writes remain ON HOLD.
// Final fail-closed wire boundary, reached by every existing native
// responder. Never authorize a desired settings page or W0/W1 alert.
// Keep proven FC16 ACKs, FC23 startup and current-only 0708 W2/W3/W4
// read/refresh scheduling under their pre-existing manual TX guards.
if (payload[0]==0x0F && payload[1]==0x03) {
// FIX17: 0708 is permitted only AFTER an exact, physically
// ACKed native FC16 in this manually authorized session.
// Do NOT require main01_native_accepted_epoch here: that epoch
// is promoted by the subsequent served 0708 (circular guard).
// No passive detection, FC16 request alone or zero-context
// 085F can authorize this response.
const bool exact_0708_request =
slave==0x0F && fc==0x03 && bytes.size()==8 &&
bytes[2]==0x07 && bytes[3]==0x08 &&
bytes[4]==0x00 && bytes[5]==0x06;
// MAIN02/M6/FIX21: the local UART ACK cannot create its
// own native DCM ownership. At least one genuinely completed,
// user-scoped native export route must precede this FC03.
// These are existing producer latches, NOT fabricated
// controller epochs or semantic Online acceptance.
const bool s92_full_export_path =
(TH_OWNER_REF(write_tx_used) && TH_OWNER_REF(native_startup_ack_used)[31] &&
TH_OWNER_REF(write_runtime_enter_ms)!=0) ||
(TH_OWNER_REF(write_hot_rejoin_export_complete) &&
TH_OWNER_REF(write_hot_rejoin_complete_ms)!=0 &&
TH_OWNER_REF(write_hot_rejoin_complete_ms)>=TH_OWNER_REF(write_arm_ms)) ||
(TH_OWNER_REF(write_resume_started) && TH_OWNER_REF(write_resume_done) &&
TH_OWNER_REF(write_resume_pages_acked)>=22) ||
// EXP315: epoch exists only after a physically sent, qualified 07E4 ACK.
(TH_OWNER_REF(c5v_07e4_handoff_epoch)!=0 &&
TH_OWNER_REF(c5v_07e4_handoff_epoch)==TH_OWNER_REF(write_arm_ms)) ||
(TH_OWNER_REF(c5al_handoff_epoch)!=0 &&
TH_OWNER_REF(c5al_handoff_epoch)==TH_OWNER_REF(write_arm_ms) &&
TH_OWNER_REF(c5al_followup_0870_ms)!=0 &&
((millis()-TH_OWNER_REF(c5al_followup_0870_ms))<=15000UL ||
TH_OWNER_REF(main01_native_accepted_epoch)==TH_OWNER_REF(write_arm_ms))) ||
// C5CE: the SAME M6-qualified retained 0870/0708/INFO/0884
// physical responder epoch, never a passive RX assertion.
(TH_OWNER_REF(c5bo_auto_rejoin_attempted) &&
TH_OWNER_REF(c5ce_retained_0884_ack_epoch)!=0 &&
TH_OWNER_REF(c5ce_retained_0884_ack_epoch)==TH_OWNER_REF(write_arm_ms) &&
TH_OWNER_REF(main01_native_accepted_epoch)==TH_OWNER_REF(write_arm_ms) &&
(TH_OWNER_REF(main01_m6_session_state)==4 || TH_OWNER_REF(main01_m6_session_state)==5) &&
c5di_setup_or_qualified_runtime() && !TH_OWNER_REF(write_tx_used));
// C5AV: the user-initiated first-attach probe has its own
// transient token. It is NOT native owner acceptance or a
// substitute for the full exporter path. Only an actual
// qualifying source-FC16 ACK can set its RX prerequisite.
// C5BI: PHYSICALLY ACKed 04A6 then known 04BA in this manual epoch.
// No semantic ownership; a genuine later controller 0708 remains mandatory.
const bool c5bi_04a6_partial_resume = c5bj_proven_partial_04a6_resume();
// C5CF: OEM RTU serves controller FC03 from its register
// bank before CM/application acceptance. The 042E/15 first
// physical ACK is a valid first-read anchor, although it is
// not a prefix bitmap page. All S92 bus guards still apply.
const bool c5av_scoped_first_read =
TH_OWNER_REF(c5av_first_join_read_pending) &&
!TH_OWNER_REF(c5av_first_join_read_used) &&
( (TH_OWNER_REF(c5ac_cold_join_sparse) && TH_OWNER_REF(c5ad_first_join_used) && TH_OWNER_REF(c5ag_origin)==3u) || TH_OWNER_REF(c5aw_runtime_first_ack_used) || c5bi_04a6_partial_resume ||
(TH_OWNER_REF(c5az_first_normal_ack_ms)!=0 && TH_OWNER_REF(c5ay_prefix_epoch)==TH_OWNER_REF(write_arm_ms) && (TH_OWNER_REF(c5ay_prefix_tx_count)>0 || (TH_OWNER_REF(c5cf_042e_ack_epoch)!=0 && TH_OWNER_REF(c5cf_042e_ack_epoch)==TH_OWNER_REF(write_arm_ms)))) ) &&
((TH_OWNER_REF(write_resume_started) && !TH_OWNER_REF(write_resume_done) && TH_OWNER_REF(write_resume_pages_acked)>=1) || TH_OWNER_REF(c5aw_runtime_first_ack_used) ||
(TH_OWNER_REF(c5az_first_normal_ack_ms)!=0 && TH_OWNER_REF(c5ay_prefix_epoch)==TH_OWNER_REF(write_arm_ms) && (TH_OWNER_REF(c5ay_prefix_tx_count)>0 || (TH_OWNER_REF(c5cf_042e_ack_epoch)!=0 && TH_OWNER_REF(c5cf_042e_ack_epoch)==TH_OWNER_REF(write_arm_ms))))) &&
TH_OWNER_REF(write_runtime_fc16_ack_count)>=1 &&
((TH_OWNER_REF(write_resume_start_ms)!=0 && (millis()-TH_OWNER_REF(write_resume_start_ms))<=120000UL) ||
(TH_OWNER_REF(c5aw_runtime_first_ack_used) && TH_OWNER_REF(write_arm_ms)!=0 && (millis()-TH_OWNER_REF(write_arm_ms))<=55000UL) ||
(TH_OWNER_REF(c5az_first_normal_ack_ms)!=0 && TH_OWNER_REF(c5ay_prefix_epoch)==TH_OWNER_REF(write_arm_ms) &&
(millis()-TH_OWNER_REF(c5az_first_normal_ack_ms))<=55000UL &&
(millis()-TH_OWNER_REF(write_arm_ms))<=55000UL)) &&
!TH_OWNER_REF(write_config_synced) && !TH_OWNER_REF(write_tx_used) &&
TH_OWNER_REF(write_write_state)==0 && !TH_OWNER_REF(write_pending_valid) &&
TH_OWNER_REF(write_dirty_mask)==0 &&
0u==0 && TH_OWNER_REF(exp379_dirty_mask)==0 &&
!false && !false;
// C5BL: OEM keeps pending INFO reads asserted until the relevant
// controller FC16 page is received, even if an intervening real
// 0708 poll returns no new page. Prior C5BK suppressed replies
// without new mask progress, contrary to the OEM slave model.
// Respond only to genuine controller polls in the same manually
// armed epoch; maximum 12 followups and <=55s, no owner promotion.
// Duplicate request flags may be returned; no unsolicited TX.
const uint32_t c5bk_info_now=millis();
const uint8_t c5bk_info_mask=TH_OWNER_REF(c5ax_info_acked_mask);
const bool c5ba_scoped_info_followup =
TH_OWNER_REF(c5av_first_join_read_used) && !TH_OWNER_REF(c5av_first_join_read_pending) &&
TH_OWNER_REF(c5ax_info_request_ms)!=0 &&
(c5bk_info_mask!=0x1Fu || info_completion_offer()) &&
TH_OWNER_REF(c5ba_followup_count)<12u &&
((TH_OWNER_REF(c5aw_runtime_first_ack_used) &&
TH_OWNER_REF(write_runtime_fc16_ack_count)>0) ||
(TH_OWNER_REF(c5cg_first_0884_ack_epoch)!=0 &&
TH_OWNER_REF(c5cg_first_0884_ack_epoch)==TH_OWNER_REF(write_arm_ms) &&
TH_OWNER_REF(c5bo_auto_rejoin_attempted)) ||
(TH_OWNER_REF(c5az_first_normal_ack_ms)!=0 &&
TH_OWNER_REF(c5ay_prefix_epoch)==TH_OWNER_REF(write_arm_ms) &&
(TH_OWNER_REF(c5ay_prefix_tx_count)>0 || (TH_OWNER_REF(c5cf_042e_ack_epoch)!=0 && TH_OWNER_REF(c5cf_042e_ack_epoch)==TH_OWNER_REF(write_arm_ms)))) ||
(TH_OWNER_REF(c5ce_retained_0884_ack_epoch)!=0 &&
TH_OWNER_REF(c5ce_retained_0884_ack_epoch)==TH_OWNER_REF(write_arm_ms) &&
TH_OWNER_REF(c5aw_runtime_first_ack_used) &&
TH_OWNER_REF(c5bo_auto_rejoin_attempted))) &&
TH_OWNER_REF(write_arm_ms)!=0 &&
c5bk_info_now>=TH_OWNER_REF(c5ax_info_request_ms) &&
(c5bk_info_now-TH_OWNER_REF(c5ax_info_request_ms))<=55000UL &&
(c5bk_info_now-TH_OWNER_REF(write_arm_ms))<=55000UL;
const bool c5bb_alarm_only_read =
TH_OWNER_REF(c5bb_alarm_read_pending) && !TH_OWNER_REF(c5bb_alarm_read_used) &&
TH_OWNER_REF(c5an_oem_085f_first_ack_used) &&
TH_OWNER_REF(write_runtime_fc16_ack_count)==1u &&
TH_OWNER_REF(write_runtime_last_ack_start)==0x085Fu &&
TH_OWNER_REF(c5az_first_normal_ack_ms)==0u &&
TH_OWNER_REF(c5ay_prefix_tx_count)==0u &&
TH_OWNER_REF(c5ax_info_request_ms)==0u &&
!TH_OWNER_REF(c5av_first_join_read_used) &&
TH_OWNER_REF(write_arm_ms)!=0u &&
(millis()-TH_OWNER_REF(write_arm_ms))<=55000UL;
// C5BC: OEM zero-pending slave register reply repeats on each
// actual controller poll. Bounded follow-on of C5BB's real
// 085F anchored first response; still NOT native owner.
const bool c5bc_alarm_idle_repeat =
TH_OWNER_REF(c5bc_idle_repeat_pending) && TH_OWNER_REF(c5bb_alarm_read_used) &&
TH_OWNER_REF(c5an_oem_085f_first_ack_used) &&
TH_OWNER_REF(c5bc_idle_repeat_count)<12u &&
TH_OWNER_REF(write_runtime_fc16_ack_count)==1u &&
TH_OWNER_REF(write_runtime_last_ack_start)==0x085Fu &&
TH_OWNER_REF(c5az_first_normal_ack_ms)==0u &&
TH_OWNER_REF(c5ay_prefix_tx_count)==0u &&
TH_OWNER_REF(c5ax_info_request_ms)==0u &&
!TH_OWNER_REF(c5av_first_join_read_used) &&
TH_OWNER_REF(write_arm_ms)!=0u &&
(millis()-TH_OWNER_REF(write_arm_ms))<=55000UL &&
!TH_OWNER_REF(write_config_synced) && !TH_OWNER_REF(write_tx_used);
const bool c5cg_scoped_first_read =
TH_OWNER_REF(c5av_first_join_read_pending) && !TH_OWNER_REF(c5av_first_join_read_used) &&
TH_OWNER_REF(c5cg_first_0884_ack_epoch)!=0 &&
TH_OWNER_REF(c5cg_first_0884_ack_epoch)==TH_OWNER_REF(write_arm_ms) &&
TH_OWNER_REF(c5bo_auto_rejoin_attempted) &&
TH_OWNER_REF(main01_m6_session_state)==2 &&
c5di_setup_or_qualified_runtime() &&
!TH_OWNER_REF(write_tx_used) && !TH_OWNER_REF(write_resume_started) &&
(millis()-TH_OWNER_REF(write_arm_ms))<=55000UL;
const bool owned_fc16_precedes_0708 =
(s92_full_export_path || c5cg_scoped_first_read || c5av_scoped_first_read || c5ba_scoped_info_followup || c5bb_alarm_only_read || c5bc_alarm_idle_repeat) &&
TH_OWNER_REF(write_active) && TH_OWNER_REF(write_stage)==40 &&
(TH_OWNER_REF(s92_rejoin_approved) ||
(TH_OWNER_REF(c5v_07e4_handoff_epoch)!=0 &&
TH_OWNER_REF(c5v_07e4_handoff_epoch)==TH_OWNER_REF(write_arm_ms)) ||
(TH_OWNER_REF(write_recovery_in_progress) && TH_OWNER_REF(write_recovery_attempted) &&
TH_OWNER_REF(write_silence_seen)) ||
(TH_OWNER_REF(s92_recovery_runtime_epoch)!=0 &&
TH_OWNER_REF(s92_recovery_runtime_epoch)==TH_OWNER_REF(write_arm_ms) &&
TH_OWNER_REF(main01_native_accepted_epoch)==TH_OWNER_REF(write_arm_ms))) && TH_OWNER_REF(write_arm_ms)!=0 &&
TH_OWNER_REF(main01_m6_session_epoch)==TH_OWNER_REF(write_arm_ms) &&
TH_OWNER_REF(write_runtime_fc16_ack_count)>0 &&
TH_OWNER_REF(write_runtime_unknown_fc16_count)==0 &&
TH_OWNER_REF(write_runtime_unknown_fc03_count)==0 &&
TH_OWNER_REF(write_peer_fc17_count)==0 &&
TH_OWNER_REF(write_peer_fc16_ack_count)==0 &&
TH_OWNER_REF(thermia_parser_resync_count)==TH_OWNER_REF(write_resync_baseline) &&
TH_OWNER_REF(thermia_rx_buffer_drop_count)==TH_OWNER_REF(write_drop_baseline);
const bool w1_cal_scoped_selector=w1_cal_guard &&
TH_OWNER_REF(native_transaction_state)[1]==1u && exact_0708_request &&
length==17u && payload[2]==12u &&
payload[3]==0u && payload[4]==4u && // W0 desired P4 page
payload[5]==0u && payload[6]==0u && // W1 none
payload[7]==0u && payload[8]==4u && // W2 current P4 page
payload[9]==0u && payload[10]==0u &&
payload[11]==0u && payload[12]==0u &&
payload[13]==0u && payload[14]==6u;
const bool w1_editor_scoped_selector=w1_editor_guard &&
TH_OWNER_REF(native_transaction_state)[1]==1u && exact_0708_request &&
length==17u && payload[2]==12u &&
payload[3]==uint8_t(cal42bit>>8) &&
payload[4]==uint8_t(cal42bit) &&
payload[5]==0u && payload[6]==0u &&
payload[7]==uint8_t(cal42bit>>8) &&
payload[8]==uint8_t(cal42bit) &&
payload[9]==0u && payload[10]==0u &&
payload[11]==0u && payload[12]==0u &&
payload[13]==0u && payload[14]==6u;
#if TH_OWNER_UNIVERSAL && !defined(THERMIA_SERVICE_MIGRATION)
if (!w1_scoped_desired_page && !svcclk_wire_page && !svcclk_wire_selector &&
#else
if (!w1_scoped_desired_page && !svc13_wire_page && !svcclk_wire_page && !svcclk_wire_selector &&
#endif
!w1_cal_scoped_selector && !w1_editor_scoped_selector &&
(!exact_0708_request || !owned_fc16_precedes_0708)) {
s92_rx_revoke_authority();
TH_OWNER_REF(thermia_write_status).publish_state(
"ABORTED / FIX17 current mailbox owner guard denied TX");
ESP_LOGE("thermia_write",
"\033[31m[FIX18] OWNER_DENIED_0708 exact=%u priorOwnedFC16=%u session=%u DE=LOW\033[0m",
unsigned(exact_0708_request),unsigned(TH_OWNER_REF(write_runtime_fc16_ack_count)),
unsigned(TH_OWNER_REF(main01_m6_session_epoch)==TH_OWNER_REF(write_arm_ms)));
return false;
}
const bool mailbox_0708_six_words = (length==17 && payload[2]==12);
const bool no_desired_alert_bits = mailbox_0708_six_words &&
payload[3]==0 && payload[4]==0 &&
payload[5]==0 && payload[6]==0;
const bool w1_scoped_selector=w1_guard && !TH_OWNER_REF(w1_curve_selector_sent) &&
TH_OWNER_REF(native_transaction_state)[1]==1u &&
TH_OWNER_REF(oemw_descriptor)==TH_OWNER_REF(exp441_target_id) &&
(TH_OWNER_REF(oemw_descriptor)==1u ||
(TH_OWNER_REF(oemw_descriptor)>=4u && TH_OWNER_REF(oemw_descriptor)<=12u)) &&
TH_OWNER_REF(oemw_page)==0x03E8u && TH_OWNER_REF(oemw_count)==14u &&
TH_OWNER_REF(oemw_word)==TH_OWNER_REF(exp430_word) &&
TH_OWNER_REF(oemw_original)==TH_OWNER_REF(exp430_original) &&
TH_OWNER_REF(oemw_desired)==TH_OWNER_REF(exp430_target) &&
TH_OWNER_REF(oemw_alert_pending) &&
TH_OWNER_REF(oemw_read_pending) && TH_OWNER_REF(oemw_epoch)==TH_OWNER_REF(write_arm_ms) &&
exact_0708_request &&
length==17 && payload[2]==12 &&
payload[3]==0 && payload[4]==0 &&
payload[5]==0 && payload[6]==1 &&
payload[7]==0 && payload[8]==0 &&
payload[9]==0 && payload[10]==1 &&
payload[11]==0 && payload[12]==0 &&
payload[13]==0 && payload[14]==6;
const bool w1_hw_scoped_selector=w1_hw_guard && !TH_OWNER_REF(w1_curve_selector_sent) &&
TH_OWNER_REF(native_transaction_state)[1]==1u && TH_OWNER_REF(oemw_descriptor)==TH_OWNER_REF(exp441_target_id) &&
TH_OWNER_REF(oemw_page)==0x042Eu && TH_OWNER_REF(oemw_count)==15u &&
TH_OWNER_REF(oemw_word)==TH_OWNER_REF(exp430_word) &&
TH_OWNER_REF(oemw_original)==TH_OWNER_REF(exp430_original) &&
TH_OWNER_REF(oemw_desired)==TH_OWNER_REF(exp430_target) &&
TH_OWNER_REF(oemw_alert_pending) && TH_OWNER_REF(oemw_read_pending) &&
TH_OWNER_REF(oemw_epoch)==TH_OWNER_REF(write_arm_ms) && exact_0708_request &&
length==17u && payload[2]==12u &&
payload[3]==0u && payload[4]==0u &&
payload[5]==0u && payload[6]==8u &&
payload[7]==0u && payload[8]==0u &&
payload[9]==0u && payload[10]==8u &&
payload[11]==0u && payload[12]==0u &&
payload[13]==0u && payload[14]==6u;
const bool w1_cool_scoped_selector=w1_cool_guard &&
!TH_OWNER_REF(w1_curve_selector_sent) && TH_OWNER_REF(native_transaction_state)[1]==1u &&
TH_OWNER_REF(oemw_descriptor)==TH_OWNER_REF(exp441_target_id) &&
TH_OWNER_REF(oemw_page)==0x0442u && TH_OWNER_REF(oemw_count)==13u &&
TH_OWNER_REF(oemw_word)==TH_OWNER_REF(exp430_word) &&
TH_OWNER_REF(oemw_original)==TH_OWNER_REF(exp430_original) &&
TH_OWNER_REF(oemw_desired)==TH_OWNER_REF(exp430_target) &&
TH_OWNER_REF(oemw_alert_pending) && TH_OWNER_REF(oemw_read_pending) &&
TH_OWNER_REF(oemw_epoch)==TH_OWNER_REF(write_arm_ms) && exact_0708_request &&
length==17u && payload[2]==12u &&
payload[3]==0u && payload[4]==0u &&
payload[5]==0u && payload[6]==16u &&
payload[7]==0u && payload[8]==0u &&
payload[9]==0u && payload[10]==16u &&
payload[11]==0u && payload[12]==0u &&
payload[13]==0u && payload[14]==6u;
// W2R29: OEM descriptor 3 uses W0 desired / W2 current, bit0.
// Exact 0708 six-word response; outer CRC already checked.
const bool w1_mode_scoped_selector=w1_mode_guard &&
!TH_OWNER_REF(w1_curve_selector_sent) && TH_OWNER_REF(native_transaction_state)[1]==1u &&
TH_OWNER_REF(oemw_descriptor)==3u && TH_OWNER_REF(exp441_target_id)==3u &&
TH_OWNER_REF(oemw_page)==0x0546u && TH_OWNER_REF(oemw_count)==20u &&
TH_OWNER_REF(oemw_word)==13u && TH_OWNER_REF(exp430_word)==13u &&
TH_OWNER_REF(oemw_original)==TH_OWNER_REF(exp430_original) &&
TH_OWNER_REF(oemw_desired)==TH_OWNER_REF(exp430_target) &&
TH_OWNER_REF(oemw_alert_pending) && TH_OWNER_REF(oemw_read_pending) &&
TH_OWNER_REF(oemw_epoch)==TH_OWNER_REF(write_arm_ms) && exact_0708_request &&
length==17u && payload[2]==12u &&
payload[3]==0u && payload[4]==1u && // W0 desired
payload[5]==0u && payload[6]==0u && // W1 zero
payload[7]==0u && payload[8]==1u && // W2 current
payload[9]==0u && payload[10]==0u && // W3 zero
payload[11]==0u && payload[12]==0u &&
payload[13]==0u && payload[14]==6u;
#if TH_OWNER_UNIVERSAL && !defined(THERMIA_SERVICE_MIGRATION)
if (!w1_scoped_desired_page && !svcclk_wire_page && !svcclk_wire_selector &&
!no_desired_alert_bits && !w1_scoped_selector && !w1_hw_scoped_selector &&
#else
if (!w1_scoped_desired_page && !svc13_wire_page && !svcclk_wire_page && !svcclk_wire_selector &&
!svc13_wire_selector && !no_desired_alert_bits && !w1_scoped_selector && !w1_hw_scoped_selector &&
#endif
!w1_cool_scoped_selector && !w1_mode_scoped_selector &&
!w1_cal_scoped_selector && !w1_editor_scoped_selector) {
// Do not transmit or commit any other semantic desired-page response.
// Latch the existing fail-closed stop state; DE is LOW.
s92_rx_revoke_authority();
TH_OWNER_REF(thermia_write_status).publish_state(
"ABORTED / MAIN01 parameter writes ON HOLD / semantic FC03 denied");
ESP_LOGE("thermia_write",
"\033[31m[MAIN01] PARAMETER_WRITE_HOLD deny FC03 mailbox=%u W0W1zero=%u DE=LOW\033[0m",
unsigned(mailbox_0708_six_words),unsigned(no_desired_alert_bits));
return false;
}
w1_sent_selector=w1_scoped_selector || w1_hw_scoped_selector || w1_cool_scoped_selector || w1_mode_scoped_selector || w1_cal_scoped_selector || w1_editor_scoped_selector;
w1_sent_page=w1_scoped_desired_page;
}
#if TH_OWNER_UNIVERSAL
} // legacy owner authorization unchanged
#endif
// U07 RC2 build-time restriction, after all existing admission checks, before DE/TX.
if constexpr (!::thermia_clean::native_build_policy::native_transport) return false;
if constexpr (::thermia_clean::native_build_policy::read_only) {
  bool foreign_config_read=false;
#if TH_OWNER_UNIVERSAL
  foreign_config_read=modern && modern->kind==::thermia_clean::universal_rc3::cm930_modern::config_read;
#endif
  if(!::thermia_clean::native_build_policy::read_only_wire_allowed(bytes.data(),bytes.size(),payload,length,foreign_config_read)) {
#if TH_OWNER_UNIVERSAL
    if(modern) {engine.policy().stop("read-only build / semantic TX denied");return false;}
#endif
    s92_rx_revoke_authority();return false;
  }
}
::thermia_clean::owner_io::send_admitted(owner_busy,TH_OWNER_REF(waveshare_rs485_direction),TH_OWNER_REF(thermia_uart),payload,length);
#if TH_OWNER_UNIVERSAL
if(modern) {
++TH_OWNER_REF(main01_m6_physical_tx_total);
return true; // never touch legacy write/session grants
}
#endif
if (w1_sent_selector) {
TH_OWNER_REF(w1_curve_selector_sent)=true;
ESP_LOGE("main04_e","[W1] DESIRED_SELECTOR_PHYSICALLY_SENT target=%u wait=03E8_14",unsigned(TH_OWNER_REF(exp430_target)));
}
if (w1_sent_page) {
// Physical authority ends immediately; logical OEM alert remains pending
// until a later authoritative 03E8 controller FC16 or bounded expiry.
TH_OWNER_REF(w1_curve_armed)=false;
TH_OWNER_REF(w1_curve_selector_sent)=false;
TH_OWNER_REF(w1_curve_page_sent_count)++;
TH_OWNER_REF(w2_curve_page_tx_ms)=millis();
TH_OWNER_REF(w2_curve_controller_readbacks)=0u;
TH_OWNER_REF(thermia_write_last_event).publish_state("W2 PENDING / desired page sent once; waiting controller value");
ESP_LOGW("main04_e","[W2] DESIRED_PAGE_TX attempts=%u budget=%u target=%u controllerConfirmPending=1",
unsigned(TH_OWNER_REF(w1_curve_page_sent_count)),unsigned(TH_OWNER_REF(w2_curve_tx_budget)),unsigned(TH_OWNER_REF(exp430_target)));
}
// FIX17: exactly one physical TX accounting commit per owner
// write_array()+flush(), including FC23, FC16 and FC03.
// Never interpret write_tx_used (startup R1 only) as all-bus TX.
TH_OWNER_REF(main01_m6_physical_tx_total)++;
// FIX14: the sole UART owner is the ONLY commit point for an
// accepted-to-transport FC03 0708 reply. Never credit a mere
// controller poll or a refused response as a served mailbox.
// This does NOT establish controller semantic acceptance.
const bool s92_served_0708 =
slave==0x0F && fc==0x03 && bytes.size()==8 &&
bytes[2]==0x07 && bytes[3]==0x08 &&
bytes[4]==0x00 && bytes[5]==0x06 &&
payload[0]==0x0F && payload[1]==0x03 &&
length==17 && payload[2]==12 &&
TH_OWNER_REF(write_active) && TH_OWNER_REF(write_stage)==40;
if (s92_served_0708) {
// C5BB: OEM 0708 slave response with zero pending requests
// is transport-only when alarm 085F was the sole accepted page.
const bool c5bb_alarm_transport_only=(TH_OWNER_REF(c5bb_alarm_read_pending) || TH_OWNER_REF(c5bc_idle_repeat_pending));
TH_OWNER_REF(write_runtime_0708_reply_count)++;
TH_OWNER_REF(write_runtime_last_service_ms)=millis();
TH_OWNER_REF(thermia_write_runtime_0708_reply_sensor).publish_state(float(TH_OWNER_REF(write_runtime_0708_reply_count)));
if (!c5bb_alarm_transport_only && TH_OWNER_REF(write_runtime_fc16_ack_count)>=1 && TH_OWNER_REF(write_runtime_0708_reply_count)>=1) {
// MAIN01-FIX2: original Connect separation of session acceptance
// and subsequent data synchronization. Do not infer acceptance
// from an FC16 merely seen: only existing owned ACK + 0708 qualify.
// No new TX, requests, timers or electrical ownership here.
if (TH_OWNER_REF(main01_native_accepted_epoch)!=TH_OWNER_REF(write_arm_ms)) {
TH_OWNER_REF(main01_m6_transition).execute(4);
}
if (TH_OWNER_REF(c5al_handoff_epoch)!=0 &&
TH_OWNER_REF(c5al_handoff_epoch)==TH_OWNER_REF(write_arm_ms) &&
!TH_OWNER_REF(c5al_auto_current_armed)) {
// The controller offered real 0864, 0870 and now 0708.
// Schedule *one existing*, already live-proven CURRENT
// four-page READ for the next naturally offered 0708.
// No unsolicited UART frame and no parameter writes.
TH_OWNER_REF(c5al_auto_current_armed)=true;
TH_OWNER_REF(main01_m3_refresh_armed_ms)=millis();
TH_OWNER_REF(main01_m3_refresh_session_epoch)=TH_OWNER_REF(write_arm_ms);
ESP_LOGE("thermia_write","\033[31m[C5AL] HOT_REJOIN_TRANSPORT_QUALIFIED 0864_0870_0708=1 CURRENT_READ_AUTO_ARMED_ONCE noDirectTX=1 noHAWrites=1\033[0m");
}
// C5CP-R1: 0708 TX != M6 acceptance. Existing
// accepted cold/recovery paths remain unchanged.
if (!TH_OWNER_REF(c5bo_auto_rejoin_attempted) ||
TH_OWNER_REF(main01_native_accepted_epoch)==TH_OWNER_REF(write_arm_ms))
TH_OWNER_REF(thermia_write_runtime_active_sensor).publish_state(true);
else
TH_OWNER_REF(thermia_write_runtime_active_sensor).publish_state(false);
if (TH_OWNER_REF(write_hot_rejoin_wait_runtime) &&
TH_OWNER_REF(write_runtime_unknown_fc16_count)==0 &&
TH_OWNER_REF(write_runtime_unknown_fc03_count)==0 &&
TH_OWNER_REF(write_peer_fc17_count)==0 &&
TH_OWNER_REF(write_peer_fc16_ack_count)==0 &&
(TH_OWNER_REF(thermia_parser_resync_count)-TH_OWNER_REF(write_resync_baseline))==0 &&
(TH_OWNER_REF(thermia_rx_buffer_drop_count)-TH_OWNER_REF(write_drop_baseline))==0) {
TH_OWNER_REF(write_hot_rejoin_wait_runtime)=false;
TH_OWNER_REF(write_hot_rejoin_export_complete)=true;
TH_OWNER_REF(write_hot_rejoin_complete_ms)=millis();
TH_OWNER_REF(thermia_write_status).publish_state("COMPLETE / POSITIVE / hot-rejoin runtime requalified; full configuration export unverified");
TH_OWNER_REF(thermia_write_stage_text).publish_state("stage 40 / Thermia Write hot-rejoin qualified");
TH_OWNER_REF(thermia_write_last_event).publish_state("HOT_REJOIN_RUNTIME_POSITIVE: FC16 + 0708; configuration completeness separately gated");
ESP_LOGE("thermia_write","\033[31m[WRITE] ===== HOT_REJOIN_POSITIVE broadTX=1 noR1=%u exportThrough=06F1 runtimeFC16ACK=%u idle0708=%u DE=LOW =====\033[0m",
unsigned(!TH_OWNER_REF(write_tx_used)),unsigned(TH_OWNER_REF(write_runtime_fc16_ack_count)),unsigned(TH_OWNER_REF(write_runtime_0708_reply_count)));
}
if (TH_OWNER_REF(write_recovery_in_progress)) {
// FIX28: persist ONLY the proven recovery session's
// controller-driven FC03 service authorization. This
// does NOT re-arm retained hot-rejoin or app writes.
TH_OWNER_REF(s92_recovery_runtime_epoch)=TH_OWNER_REF(write_arm_ms);
TH_OWNER_REF(write_recovery_in_progress)=false;
TH_OWNER_REF(write_recovery_success_count)++;
// EXP388 controlled change:
// The previous recovery guard was unintentionally one-shot.
// After a FULLY QUALIFIED successful recovery (fresh runtime
// FC16 ACK + 0708, with all existing integrity checks still
// satisfied), re-arm the recovery latch so a future genuine
// controller power-cycle may use the same proven stage1 path.
//
// No TX occurs here. R1 is still impossible until a future
// >=5 s bus-loss, boot return, exact 071C/0730 challenge and
// the existing A80E=0000 / A80F=0005 guard all occur again.
TH_OWNER_REF(write_recovery_attempted)=false;
// C5BN: next genuine controller restart gets a NEW
// guarded recovery episode only after physical
// FC16+0708 qualification of this one. No TX now.
TH_OWNER_REF(c5ai_rearm_used)=false;
// SVC17: FC16 + served 0708 prove transport,
// NOT full M6/CURRENT semantic acceptance. Stay
// unarmed until the existing W2R36 native owner
// proof and CURRENT 4/4 arrive in this epoch.
if(!TH_OWNER_REF(svc16_auto_cold_armed)) {
TH_OWNER_REF(svc16_auto_cold_status).publish_state(
"TRANSPORT OK / waiting M6=5 + CURRENT 4/4; auto recovery NOT rearmed");
ESP_LOGW("thermia_write","[SVC17] AUTO_COLD_TRANSPORT_ONLY awaiting CURRENT4/4 noRearm=1 NO_TX");
}
TH_OWNER_REF(thermia_write_status).publish_state("COMPLETE / POSITIVE / fresh controller session recovered / recovery re-armed");
TH_OWNER_REF(thermia_write_stage_text).publish_state("stage 40 / fresh session qualified / future recovery armed");
TH_OWNER_REF(thermia_write_last_event).publish_state("fresh bootstrap + full initial sync + fresh runtime FC16 ACK + 0708 confirmed; future controller restart recovery re-armed");
ESP_LOGE("thermia_write","\033[31m[WRITE] ===== RECOVERY_POSITIVE success=%u runtimeFC16ACK=%u idle0708=%u r1Used=%u cacheValid=%u writeState=%u recoveryRearmed=1 TX=0 DE=LOW =====\033[0m",
unsigned(TH_OWNER_REF(write_recovery_success_count)),
unsigned(TH_OWNER_REF(write_runtime_fc16_ack_count)),unsigned(TH_OWNER_REF(write_runtime_0708_reply_count)),
unsigned(TH_OWNER_REF(write_tx_used)),unsigned(TH_OWNER_REF(write_page_cache_valid)),unsigned(TH_OWNER_REF(write_write_state)));
} else if (!TH_OWNER_REF(write_recovery_attempted) &&
TH_OWNER_REF(write_semantic_response_count)==0 &&
TH_OWNER_REF(write_write_state)==0) {
TH_OWNER_REF(thermia_write_status).publish_state("RUNNING / fresh-boot session resume QUALIFIED / Thermia Write observation continues");
TH_OWNER_REF(thermia_write_stage_text).publish_state("stage 40 / retained runtime qualified");
TH_OWNER_REF(thermia_write_last_event).publish_state("fresh-boot session resume proven by known FC16 ACK + minimal local 0708 reply; native Connect W4 scheduler bitmap not emulated");
ESP_LOGD("thermia_write","[WRITE] ===== FRESH_BOOT_RUNTIME_QUALIFIED runtimeFC16ACK=%u idle0708=%u NO_R1=1 NO_BROAD_BITMAP=1 THERMIA_STAYED_ON=1 DE=LOW =====\033[0m",
unsigned(TH_OWNER_REF(write_runtime_fc16_ack_count)),unsigned(TH_OWNER_REF(write_runtime_0708_reply_count)));
}
}
// The first qualifying FC16 ACK + physically served 0708
// is a native transport qualification only. The separate
// profile/current-PageStore completeness gates remain.
}
return true;
#endif

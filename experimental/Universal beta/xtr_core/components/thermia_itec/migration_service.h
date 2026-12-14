#pragma once
#include "migration_runtime.h"
#include "migration_registers.h"
#include "native_build_policy.h"
#include "service_adapter.h"
#include "fixed_register_buffers.h"
#include "bindings.h"
#include "controls.h"
#include "service_controls.h"
#include "service_engine.h"
#include "service_scheduler.h"
#include "status.h"

namespace thermia_clean::migration_service {
// XTR Service PUBLIC 1.0 release scope, 2026-11-27; exact identity only.
// This grants no session, permission or physical bus ownership.
inline constexpr bool wire_connected=::thermia_clean::native_build_policy::service_parameter_control;
inline constexpr auto release_trial = [](unsigned d)->bool {
  switch(d) {
    case 14: case 15: case 16: case 17: case 18: case 19: case 20:
    case 33: case 34: case 35: case 36:
    case 45: case 46: case 47: case 50: case 51: case 52:
    case 60: case 61: case 62: case 64: case 65: case 66: case 68: case 69:
    case 70: case 71: case 80: case 81: case 83:
    case 100: case 102: case 104: case 105: case 140: return true;
    default: return false;
  }
};
inline constexpr bool release_allowed(unsigned d) {return d==13u || release_trial(d);}
// Independently revalidate the whole staged image immediately before physical TX.
// Match the original owned source for each page, not just the 0433 heating page.
template<class Words,class Metadata,class Epochs,class Stamps,class Bank,class ServiceMeta,class ServiceWords,class Snapshot>
inline bool release_page_fresh(unsigned d,uint32_t now,uint32_t epoch,
    const Words& words,const Metadata& metadata,const Epochs& current_epoch,const Stamps& current_ms,
    const Bank& bank,const ServiceMeta& service_meta,const ServiceWords& service_words,
    uint32_t dhw_ms,uint32_t dhw_ack_epoch,uint32_t dhw_ack_ms,bool dhw_lockout,const Snapshot& snapshot) {
  if(!wire_connected || !release_allowed(d) || !epoch)return false;
  const auto g=parameter_registry::service_geometry(d);
  const unsigned base=g.page-0x03E8u, count=g.count;
  if(!count || g.word>=count || base+count>words.size() || count>snapshot.size())return false;
  const read_transaction::EpochRegisterView receipts{words,metadata};
  bool fresh=false;
  if(g.page==0x0410u){
    fresh=core_helpers::reference_dhw_ack_fresh(epoch,now,dhw_ack_epoch,dhw_ack_ms,dhw_lockout)&&
      read_transaction::RegisterReceipt::fresh(dhw_ms,now,210000u)&&
      receipts.fresh(base,count,epoch,now,210000u)&&receipts.coherent(base,count);
  }else if(g.page!=0x0532u){
    // Installation 0532 is deliberately not in the existing release scope.
    const auto owned=core_helpers::reference_service_source(g.page,bank,current_epoch,current_ms,service_words,service_meta);
    fresh=owned.owned_fresh(receipts,base,count,epoch,now);
  }
  if(!fresh)return false;
  for(unsigned i=0;i<count;++i)if(words[base+i]!=snapshot[i])return false;
  return true;
}
inline ServiceState& state(){ return migration_runtime::runtime().service; }
// A disabled/unqualified Service lane must not retain an edit lease or block
// the shared native scheduler. Retain the original/target and TX accounting
// for diagnosis; never claim restoration or clear a prior fault here.
inline bool retire_unavailable(ServiceState& s) {
  const bool active=(s.svc13_state>=1u && s.svc13_state<=6u) || s.svc13_state==9u;
  const bool changed=active || s.svc40_permission_ms || s.svc40_permission_epoch ||
    s.svc58_topology_epoch || s.svc40_wait_ms || s.svc40_wait_epoch ||
    s.svc40_replaying || s.svc46_count || s.svc46_epoch || s.svc46_dispatching;
  s.svc40_permission_ms=0; s.svc40_permission_epoch=0; s.svc58_topology_epoch=0;
  s.svc40_wait_ms=0; s.svc40_wait_epoch=0; s.svc40_replaying=false;
  s.svc46_count=0; s.svc46_epoch=0; s.svc46_dispatching=false;
  if(active) {s.svc13_state=8u; s.svc15_fault_latched=true;}
  return changed;
}

struct cache_view {
  uint32_t& c5dn_hydraulic_rx_ms;
  std::array<uint16_t, 19>& c5dn_hydraulic_words;
  std::array<uint32_t, 4>& native_current_page_epoch;
  std::array<uint32_t, 4>& native_current_page_rx_ms;
  ::thermia_clean::CurrentBanks& native_current_register_bank;
  ::thermia_clean::NativeRegisterMetadata& native_register_metadata;
  std::array<std::array<uint32_t,5>,2>& native_service_owned_metadata;
  std::array<uint16_t,78>& native_service_owned_words;
  ::thermia_clean::NativeRegisterWords& svc1_words;
};
struct calendar_view {
  uint8_t& native_calendar_read_state;
};
struct clock_view {
  uint8_t& svcclk_state;
};
struct refresh_view {
  bool& main01_m6_refresh_active;
  std::array<bool,2>& native_app_flags;
  std::array<uint64_t,3>& native_app_masks;
  std::array<uint32_t,4>& native_app_times;
  uint32_t& svc5_0410_22_rx_ms;
  bool& svc5_0410_lockout;
  uint32_t& svc8_0410_owned_ack_epoch;
  uint32_t& svc8_0410_owned_ack_ms;
  bool& svc9_0410_auto_pending;
  uint32_t& svc9_0410_auto_success_epoch;
  uint32_t& svc9_0410_auto_success_ms;
};
struct session_view {
  uint16_t& main01_cm930_info_product_code;
  uint32_t& main01_cm930_info_product_epoch;
  uint32_t& main01_cm930_shadow_epoch;
  uint8_t& main01_cm930_shadow_state;
  uint16_t& main01_cm930_shadow_version;
  uint32_t& main01_m6_session_epoch;
  uint8_t& main01_m6_session_state;
  uint32_t& main01_native_accepted_epoch;
  uint32_t& native_session_order_floor;
  bool& w2r36_abort_latched;
  bool& write_active;
  uint32_t& write_arm_ms;
  bool& write_config_synced;
  uint32_t& write_drop_baseline;
  bool& write_hot_rejoin_in_progress;
  bool& write_recovery_in_progress;
  uint32_t& write_resync_baseline;
  uint8_t& write_stage;
};
struct telemetry_view {
  uint32_t& w2r65_0820_ms;
  std::array<uint16_t, 18>& w2r65_0820_words;
};
struct transactions_view {
  std::array<uint8_t, 2>& native_transaction_state;
  bool& oemw_alert_pending;
  bool& oemw_read_pending;
  bool& w1_curve_armed;
  bool& w2_curve_desired_pending;
  std::array<uint8_t, 4>& w2r78_queue_descriptor;
  bool& w2r79f_write_user_manual_lockout;
  uint16_t& write_dirty_mask;
  bool& write_pending_valid;
  uint8_t& write_write_state;
};
struct transport_view {
  uint32_t& s92_v5_ambiguous_count;
  uint32_t& s92_v5_crc_shadow_disagreements;
  uint32_t& thermia_parser_resync_count;
  uint32_t& thermia_rx_buffer_drop_count;
  uint32_t& write_peer_fc16_ack_count;
  uint32_t& write_peer_fc17_count;
};
struct RuntimeView {
  ServiceState& service;
  cache_view cache;
  calendar_view calendar;
  clock_view clock;
  refresh_view refresh;
  session_view session;
  telemetry_view telemetry;
  transactions_view transactions;
  transport_view transport;
};
inline RuntimeView bind(uint32_t& c5dn_hydraulic_rx_ms,std::array<uint16_t, 19>& c5dn_hydraulic_words,std::array<uint32_t, 4>& native_current_page_epoch,std::array<uint32_t, 4>& native_current_page_rx_ms,::thermia_clean::CurrentBanks& native_current_register_bank,::thermia_clean::NativeRegisterMetadata& native_register_metadata,std::array<std::array<uint32_t,5>,2>& native_service_owned_metadata,std::array<uint16_t,78>& native_service_owned_words,::thermia_clean::NativeRegisterWords& svc1_words,uint8_t& native_calendar_read_state,uint8_t& svcclk_state,bool& main01_m6_refresh_active,std::array<bool,2>& native_app_flags,std::array<uint64_t,3>& native_app_masks,std::array<uint32_t,4>& native_app_times,uint32_t& svc5_0410_22_rx_ms,bool& svc5_0410_lockout,uint32_t& svc8_0410_owned_ack_epoch,uint32_t& svc8_0410_owned_ack_ms,bool& svc9_0410_auto_pending,uint32_t& svc9_0410_auto_success_epoch,uint32_t& svc9_0410_auto_success_ms,uint16_t& main01_cm930_info_product_code,uint32_t& main01_cm930_info_product_epoch,uint32_t& main01_cm930_shadow_epoch,uint8_t& main01_cm930_shadow_state,uint16_t& main01_cm930_shadow_version,uint32_t& main01_m6_session_epoch,uint8_t& main01_m6_session_state,uint32_t& main01_native_accepted_epoch,uint32_t& native_session_order_floor,bool& w2r36_abort_latched,bool& write_active,uint32_t& write_arm_ms,bool& write_config_synced,uint32_t& write_drop_baseline,bool& write_hot_rejoin_in_progress,bool& write_recovery_in_progress,uint32_t& write_resync_baseline,uint8_t& write_stage,uint32_t& w2r65_0820_ms,std::array<uint16_t, 18>& w2r65_0820_words,std::array<uint8_t, 2>& native_transaction_state,bool& oemw_alert_pending,bool& oemw_read_pending,bool& w1_curve_armed,bool& w2_curve_desired_pending,std::array<uint8_t, 4>& w2r78_queue_descriptor,bool& w2r79f_write_user_manual_lockout,uint16_t& write_dirty_mask,bool& write_pending_valid,uint8_t& write_write_state,uint32_t& s92_v5_ambiguous_count,uint32_t& s92_v5_crc_shadow_disagreements,uint32_t& thermia_parser_resync_count,uint32_t& thermia_rx_buffer_drop_count,uint32_t& write_peer_fc16_ack_count,uint32_t& write_peer_fc17_count){
  return {state(),{c5dn_hydraulic_rx_ms,c5dn_hydraulic_words,native_current_page_epoch,native_current_page_rx_ms,native_current_register_bank,native_register_metadata,native_service_owned_metadata,native_service_owned_words,svc1_words},{native_calendar_read_state},{svcclk_state},{main01_m6_refresh_active,native_app_flags,native_app_masks,native_app_times,svc5_0410_22_rx_ms,svc5_0410_lockout,svc8_0410_owned_ack_epoch,svc8_0410_owned_ack_ms,svc9_0410_auto_pending,svc9_0410_auto_success_epoch,svc9_0410_auto_success_ms},{main01_cm930_info_product_code,main01_cm930_info_product_epoch,main01_cm930_shadow_epoch,main01_cm930_shadow_state,main01_cm930_shadow_version,main01_m6_session_epoch,main01_m6_session_state,main01_native_accepted_epoch,native_session_order_floor,w2r36_abort_latched,write_active,write_arm_ms,write_config_synced,write_drop_baseline,write_hot_rejoin_in_progress,write_recovery_in_progress,write_resync_baseline,write_stage},{w2r65_0820_ms,w2r65_0820_words},{native_transaction_state,oemw_alert_pending,oemw_read_pending,w1_curve_armed,w2_curve_desired_pending,w2r78_queue_descriptor,w2r79f_write_user_manual_lockout,write_dirty_mask,write_pending_valid,write_write_state},{s92_v5_ambiguous_count,s92_v5_crc_shadow_disagreements,thermia_parser_resync_count,thermia_rx_buffer_drop_count,write_peer_fc16_ack_count,write_peer_fc17_count}};
}
// The generated Service callbacks now borrow the actual singleton state.
// Every former RuntimeView referent already belongs to this RuntimeState.
// No copied values, additional ownership, lease or receipt authority.
// Keep bind()/RuntimeView as the independent adapter regression oracle.
inline RuntimeState& shared_runtime_view() noexcept {
  return migration_runtime::runtime();
}
inline bool busy(){const auto&s=state();return initializers::native_service_transaction_busy(s.svc13_state)||s.svc46_count||s.svc40_wait_ms;}
// Explicit session permission, release allowlist and original RC14 transaction engine.
// No per-boot limit, arbitrary +/-1 restriction or permission countdown.
template<class Bindings,class Arg0,class Arg1>
inline void release_request(Bindings& b,Arg0& descriptor,Arg1& requested) {
  const auto d=unsigned(descriptor);
  const auto& r=b.runtime;const auto& s=r.service;
  const char* reason=nullptr;
  if(!wire_connected || !release_allowed(d))reason="field not release-qualified / READ ONLY";
  else if(!r.session.write_arm_ms || !b.svc36_stop_trial_enable->state || !s.svc40_permission_ms ||
      s.svc40_permission_epoch!=r.session.write_arm_ms)reason="explicit same-session Service permission required";
  if(reason) {
    b.svc13_trial_status->publish_state(std::string("DENIED / ")+reason+" / NO TX");
    ESP_LOGW("thermia_service","[RELEASE] REQUEST_DENIED descriptor=%u requested=%.3f reason=%s NO_TX",d,double(requested),reason);
    return;
  }
  const auto g=parameter_registry::service_geometry(d);
  ESP_LOGI("thermia_service","[RELEASE] REQUEST reg=%04X requested_wire=%.3f",unsigned(g.page+g.word),double(requested));
  ::thermia_clean::svc36_request_then_0(b,descriptor,requested);
}
inline bool qualified(uint32_t epoch,uint32_t product_epoch,uint16_t product,uint32_t version_epoch,uint16_t version,bool selected,bool conflict,bool foreign){return epoch && product_epoch==epoch && product==23u && version_epoch==epoch && version==242u && selected && !conflict && !foreign;}
}

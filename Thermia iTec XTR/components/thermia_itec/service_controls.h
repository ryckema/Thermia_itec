#pragma once
#include "common.h"
#include "initializers.h"
#include "runtime_state.h"
namespace thermia_clean {
using namespace esphome;
// Service-dev085.6 PRIVATE source line 276: switch / 1 / turn_on_action / 0
template <class Bindings>
inline void svc58_topology_permission_turn_on_action_0(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  const uint32_t e=thermia_ctx.runtime.session.write_arm_ms;
  if(!e || !thermia_ctx.svc36_stop_trial_enable->state || thermia_ctx.runtime.service.svc40_permission_epoch!=e || thermia_ctx.runtime.session.main01_m6_session_state!=5u || thermia_ctx.runtime.session.main01_native_accepted_epoch!=e || thermia_ctx.runtime.session.w2r36_abort_latched) {
    thermia_ctx.svc58_topology_permission->publish_state(false);thermia_ctx.runtime.service.svc58_topology_epoch=0u;return;
  }
  thermia_ctx.runtime.service.svc58_topology_epoch=e;
  ESP_LOGW("thermia_service","[SVC58] INSTALLATION_TOPOLOGY_PERMISSION / explicit installer confirmation / NO TX");
}

// Service-dev085.6 PRIVATE source line 284: switch / 1 / turn_off_action / 0
template <class Bindings>
inline void svc58_topology_permission_turn_off_action_0(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  thermia_ctx.runtime.service.svc58_topology_epoch=0u;
}

// Service-dev085.6 PRIVATE source line 294: switch / 2 / turn_on_action / 0
template <class Bindings>
inline void svc36_stop_trial_enable_turn_on_action_0(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  // Permission only; do not reset the shared fault/transaction state,
  // schedule a read, or invoke a session action. A valid explicit edit
  // is the only path that may arm the trial transaction.
  if(!thermia_ctx.runtime.session.write_arm_ms || thermia_ctx.runtime.session.main01_m6_session_state!=5u ||
     thermia_ctx.runtime.session.main01_native_accepted_epoch!=thermia_ctx.runtime.session.write_arm_ms || thermia_ctx.runtime.session.w2r36_abort_latched) {
    thermia_ctx.svc36_stop_trial_enable->publish_state(false);
    thermia_ctx.svc13_trial_status->publish_state("DENIED / qualify native session before enabling Service writes / NO TX");
    return;
  }
  // Repeated ON leaves the existing same-session permission intact.
  if(!thermia_ctx.runtime.service.svc40_permission_ms) {
    thermia_ctx.runtime.service.svc40_permission_ms=millis()?millis():1u;
    thermia_ctx.runtime.service.svc40_permission_epoch=thermia_ctx.runtime.session.write_arm_ms;
    thermia_ctx.runtime.service.svc40_used_edits=0u;
    thermia_ctx.svc46_queue_status->publish_state("IDLE / 0 pending edits");
  }
  if(!thermia_ctx.runtime.service.svc46_count && !thermia_ctx.runtime.service.svc40_wait_ms && thermia_ctx.runtime.service.svc13_state!=9u && !(thermia_ctx.runtime.service.svc13_state>=1u && thermia_ctx.runtime.service.svc13_state<=3u))
    thermia_ctx.svc13_trial_status->publish_state("READY / session permission / queue capacity 18 / NO TX until explicit edit");
  ESP_LOGW("thermia_service", "[SVC42] SERVICE_WRITE_PERMISSION_ON / session-scoped / NO TX / NO SESSION CHANGE");
}

// Service-dev085.6 PRIVATE source line 315: switch / 2 / turn_off_action / 0
template <class Bindings>
inline void svc36_stop_trial_enable_turn_off_action_0(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  thermia_ctx.runtime.service.svc58_topology_epoch=0u;thermia_ctx.svc58_topology_permission->publish_state(false);
  thermia_ctx.runtime.service.svc40_permission_ms=0u;
  thermia_ctx.runtime.service.svc40_permission_epoch=0u;
  if(thermia_ctx.runtime.service.svc46_count) {
    ESP_LOGW("thermia_service","[SVC46] QUEUE_CANCELLED permission off / %u unsent edits discarded",unsigned(thermia_ctx.runtime.service.svc46_count));
    thermia_ctx.svc46_queue_status->publish_state("CANCELLED / permission off; pending edits discarded / NO TX");
  }
  thermia_ctx.runtime.service.svc46_count=0u;thermia_ctx.runtime.service.svc46_epoch=0u;
  if(thermia_ctx.runtime.service.svc40_wait_ms) {
    thermia_ctx.runtime.service.svc40_wait_ms=0u;
    thermia_ctx.svc13_trial_status->publish_state("CANCELLED / pending fresh read edit discarded / NO SETTING TX");
  }
  if(thermia_ctx.runtime.service.svc13_state==9u || (thermia_ctx.runtime.service.svc13_state>=1u && thermia_ctx.runtime.service.svc13_state<=3u)) {
    thermia_ctx.runtime.service.svc13_state=8u;
    thermia_ctx.svc13_trial_status->publish_state("ABORTED / Service writes disabled; no further TX; inspect controller setting");
  }
}

// Service-dev085.6 PRIVATE source line 1296: switch / 35 / turn_on_action / 0
template <class Bindings>
inline void svc48_cool_room_turn_on_action_0(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  thermia_ctx.svc36_request->execute(50, 1.0f);
}

// Service-dev085.6 PRIVATE source line 1298: switch / 35 / turn_off_action / 0
template <class Bindings>
inline void svc48_cool_room_turn_off_action_0(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  thermia_ctx.svc36_request->execute(50, 0.0f);
}

// Service-dev085.6 PRIVATE source line 1317: switch / 36 / turn_on_action / 0
template <class Bindings>
inline void svc54_compressor_stop_turn_on_action_0(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  thermia_ctx.svc36_request->execute(70, 1.0f);
}

// Service-dev085.6 PRIVATE source line 1319: switch / 36 / turn_off_action / 0
template <class Bindings>
inline void svc54_compressor_stop_turn_off_action_0(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  thermia_ctx.svc36_request->execute(70, 0.0f);
}

// Service-dev085.6 PRIVATE source line 1338: switch / 37 / turn_on_action / 0
template <class Bindings>
inline void svc54_dhw_priority_turn_on_action_0(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  thermia_ctx.svc36_request->execute(71, 1.0f);
}

// Service-dev085.6 PRIVATE source line 1340: switch / 37 / turn_off_action / 0
template <class Bindings>
inline void svc54_dhw_priority_turn_off_action_0(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  thermia_ctx.svc36_request->execute(71, 0.0f);
}

// Service-dev085.6 PRIVATE source line 1359: switch / 38 / turn_on_action / 0
template <class Bindings>
inline void svc55_freeze_turn_on_action_0(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  thermia_ctx.svc36_request->execute(91, 1.0f);
}

// Service-dev085.6 PRIVATE source line 1361: switch / 38 / turn_off_action / 0
template <class Bindings>
inline void svc55_freeze_turn_off_action_0(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  thermia_ctx.svc36_request->execute(91, 0.0f);
}

// Service-dev085.6 PRIVATE source line 30366: number / 7 / set_action / 0
template <class Bindings, class Arg0>
inline void svc58_log_interval_set_action_0(Bindings& bindings, Arg0& x) {
  static Bindings& thermia_ctx = bindings;
  thermia_ctx.svc36_request->execute(140,x);
}

// Service-dev085.6 PRIVATE source line 30389: number / 8 / set_action / 0
template <class Bindings, class Arg0>
inline void svc57_outdoor_set_action_0(Bindings& bindings, Arg0& x) {
  static Bindings& thermia_ctx = bindings;
  thermia_ctx.svc36_request->execute(100, x);
}

// Service-dev085.6 PRIVATE source line 30413: number / 9 / set_action / 0
template <class Bindings, class Arg0>
inline void svc57_system_supply_set_action_0(Bindings& bindings, Arg0& x) {
  static Bindings& thermia_ctx = bindings;
  thermia_ctx.svc36_request->execute(101, x);
}

// Service-dev085.6 PRIVATE source line 30436: number / 10 / set_action / 0
template <class Bindings, class Arg0>
inline void svc57_supply_set_action_0(Bindings& bindings, Arg0& x) {
  static Bindings& thermia_ctx = bindings;
  thermia_ctx.svc36_request->execute(102, x);
}

// Service-dev085.6 PRIVATE source line 30462: number / 11 / set_action / 0
template <class Bindings, class Arg0>
inline void svc57_return_set_action_0(Bindings& bindings, Arg0& x) {
  static Bindings& thermia_ctx = bindings;
  thermia_ctx.svc36_request->execute(103, x);
}

// Service-dev085.6 PRIVATE source line 30485: number / 12 / set_action / 0
template <class Bindings, class Arg0>
inline void svc57_dhw_lower_set_action_0(Bindings& bindings, Arg0& x) {
  static Bindings& thermia_ctx = bindings;
  thermia_ctx.svc36_request->execute(104, x);
}

// Service-dev085.6 PRIVATE source line 30508: number / 13 / set_action / 0
template <class Bindings, class Arg0>
inline void svc57_dhw_upper_set_action_0(Bindings& bindings, Arg0& x) {
  static Bindings& thermia_ctx = bindings;
  thermia_ctx.svc36_request->execute(105, x);
}

// Service-dev085.6 PRIVATE source line 30534: number / 14 / set_action / 0
template <class Bindings, class Arg0>
inline void svc57_eq_tank_set_action_0(Bindings& bindings, Arg0& x) {
  static Bindings& thermia_ctx = bindings;
  thermia_ctx.svc36_request->execute(110, x);
}

// Service-dev085.6 PRIVATE source line 30560: number / 15 / set_action / 0
template <class Bindings, class Arg0>
inline void svc57_buffer_set_action_0(Bindings& bindings, Arg0& x) {
  static Bindings& thermia_ctx = bindings;
  thermia_ctx.svc36_request->execute(111, x);
}

// Service-dev085.6 PRIVATE source line 30583: number / 16 / set_action / 0
template <class Bindings, class Arg0>
inline void svc55_start_set_action_0(Bindings& bindings, Arg0& x) {
  static Bindings& thermia_ctx = bindings;
  thermia_ctx.svc36_request->execute(81, -x/15.0f);
}

// Service-dev085.6 PRIVATE source line 30608: number / 17 / set_action / 0
template <class Bindings, class Arg0>
inline void svc55_max_current_set_action_0(Bindings& bindings, Arg0& x) {
  static Bindings& thermia_ctx = bindings;
  thermia_ctx.svc36_request->execute(82, x);
}

// Service-dev085.6 PRIVATE source line 30631: number / 18 / set_action / 0
template <class Bindings, class Arg0>
inline void svc55_delay_set_action_0(Bindings& bindings, Arg0& x) {
  static Bindings& thermia_ctx = bindings;
  thermia_ctx.svc36_request->execute(83, x);
}

// Service-dev085.6 PRIVATE source line 30681: number / 20 / set_action / 0
template <class Bindings, class Arg0>
inline void svc36_stop_trial_setting_set_action_0(Bindings& bindings, Arg0& x) {
  static Bindings& thermia_ctx = bindings;
  thermia_ctx.svc36_request->execute(20, x);
}

// Service-dev085.6 PRIVATE source line 30944: number / 31 / set_action / 0
template <class Bindings, class Arg0>
inline void svc48_cool_start_set_action_0(Bindings& bindings, Arg0& x) {
  static Bindings& thermia_ctx = bindings;
  thermia_ctx.svc36_request->execute(45, x/5.0f);
}

// Service-dev085.6 PRIVATE source line 30968: number / 32 / set_action / 0
template <class Bindings, class Arg0>
inline void svc48_cool_stop_set_action_0(Bindings& bindings, Arg0& x) {
  static Bindings& thermia_ctx = bindings;
  thermia_ctx.svc36_request->execute(46, x/5.0f);
}

// Service-dev085.6 PRIVATE source line 30992: number / 33 / set_action / 0
template <class Bindings, class Arg0>
inline void svc48_cool_time_set_action_0(Bindings& bindings, Arg0& x) {
  static Bindings& thermia_ctx = bindings;
  thermia_ctx.svc36_request->execute(47, x);
}

// Service-dev085.6 PRIVATE source line 31016: number / 34 / set_action / 0
template <class Bindings, class Arg0>
inline void svc48_cool_low_set_action_0(Bindings& bindings, Arg0& x) {
  static Bindings& thermia_ctx = bindings;
  thermia_ctx.svc36_request->execute(51, x*10.0f);
}

// Service-dev085.6 PRIVATE source line 31040: number / 35 / set_action / 0
template <class Bindings, class Arg0>
inline void svc48_cool_high_set_action_0(Bindings& bindings, Arg0& x) {
  static Bindings& thermia_ctx = bindings;
  thermia_ctx.svc36_request->execute(52, x*10.0f);
}

// Service-dev085.6 PRIVATE source line 31064: number / 36 / set_action / 0
template <class Bindings, class Arg0>
inline void svc52_start_flow_set_action_0(Bindings& bindings, Arg0& x) {
  static Bindings& thermia_ctx = bindings;
  thermia_ctx.svc36_request->execute(60, x);
}

// Service-dev085.6 PRIVATE source line 31087: number / 37 / set_action / 0
template <class Bindings, class Arg0>
inline void svc52_idle_flow_set_action_0(Bindings& bindings, Arg0& x) {
  static Bindings& thermia_ctx = bindings;
  thermia_ctx.svc36_request->execute(61, x);
}

// Service-dev085.6 PRIVATE source line 31110: number / 38 / set_action / 0
template <class Bindings, class Arg0>
inline void svc52_max_heat_flow_set_action_0(Bindings& bindings, Arg0& x) {
  static Bindings& thermia_ctx = bindings;
  thermia_ctx.svc36_request->execute(62, x);
}

// Service-dev085.6 PRIVATE source line 31133: number / 39 / set_action / 0
template <class Bindings, class Arg0>
inline void svc52_min_heat_flow_set_action_0(Bindings& bindings, Arg0& x) {
  static Bindings& thermia_ctx = bindings;
  thermia_ctx.svc36_request->execute(64, x);
}

// Service-dev085.6 PRIVATE source line 31156: number / 40 / set_action / 0
template <class Bindings, class Arg0>
inline void svc52_min_dhw_flow_set_action_0(Bindings& bindings, Arg0& x) {
  static Bindings& thermia_ctx = bindings;
  thermia_ctx.svc36_request->execute(65, x);
}

// Service-dev085.6 PRIVATE source line 31179: number / 41 / set_action / 0
template <class Bindings, class Arg0>
inline void svc52_min_cool_flow_set_action_0(Bindings& bindings, Arg0& x) {
  static Bindings& thermia_ctx = bindings;
  thermia_ctx.svc36_request->execute(66, x);
}

// Service-dev085.6 PRIVATE source line 31203: number / 42 / set_action / 0
template <class Bindings, class Arg0>
inline void svc52_min_pool_flow_set_action_0(Bindings& bindings, Arg0& x) {
  static Bindings& thermia_ctx = bindings;
  thermia_ctx.svc36_request->execute(67, x);
}

// Service-dev085.6 PRIVATE source line 31226: number / 43 / set_action / 0
template <class Bindings, class Arg0>
inline void svc52_max_dhw_charge_set_action_0(Bindings& bindings, Arg0& x) {
  static Bindings& thermia_ctx = bindings;
  thermia_ctx.svc36_request->execute(68, x);
}

// Service-dev085.6 PRIVATE source line 31249: number / 44 / set_action / 0
template <class Bindings, class Arg0>
inline void svc52_min_dhw_charge_set_action_0(Bindings& bindings, Arg0& x) {
  static Bindings& thermia_ctx = bindings;
  thermia_ctx.svc36_request->execute(69, x);
}

// Service-dev085.6 PRIVATE source line 32640: select / 1 / set_action / 0
template <class Bindings, class Arg0>
inline void svc58_pool_set_action_0(Bindings& bindings, Arg0& x) {
  static Bindings& thermia_ctx = bindings;
  const char* o[]={"Off", "On"};for(unsigned i=0;i<2u;i++)if(x==o[i]){thermia_ctx.svc36_request->execute(121,float(i));return;}
}

// Service-dev085.6 PRIVATE source line 32658: select / 2 / set_action / 0
template <class Bindings, class Arg0>
inline void svc58_shunt1_set_action_0(Bindings& bindings, Arg0& x) {
  static Bindings& thermia_ctx = bindings;
  const char* o[]={"Off", "Heating Curve", "Constant Temperature"};for(unsigned i=0;i<3u;i++)if(x==o[i]){thermia_ctx.svc36_request->execute(122,float(i));return;}
}

// Service-dev085.6 PRIVATE source line 32676: select / 3 / set_action / 0
template <class Bindings, class Arg0>
inline void svc58_shunt2_set_action_0(Bindings& bindings, Arg0& x) {
  static Bindings& thermia_ctx = bindings;
  const char* o[]={"Off", "Heating Curve", "Constant Temperature"};for(unsigned i=0;i<3u;i++)if(x==o[i]){thermia_ctx.svc36_request->execute(123,float(i));return;}
}

// Service-dev085.6 PRIVATE source line 32694: select / 4 / set_action / 0
template <class Bindings, class Arg0>
inline void svc58_buffer_set_action_0(Bindings& bindings, Arg0& x) {
  static Bindings& thermia_ctx = bindings;
  const char* o[]={"Off", "On"};for(unsigned i=0;i<2u;i++)if(x==o[i]){thermia_ctx.svc36_request->execute(124,float(i));return;}
}

// Service-dev085.6 PRIVATE source line 32712: select / 5 / set_action / 0
template <class Bindings, class Arg0>
inline void svc58_optimum_set_action_0(Bindings& bindings, Arg0& x) {
  static Bindings& thermia_ctx = bindings;
  const char* o[]={"Off", "On"};for(unsigned i=0;i<2u;i++)if(x==o[i]){thermia_ctx.svc36_request->execute(125,float(i));return;}
}

// Service-dev085.6 PRIVATE source line 32730: select / 6 / set_action / 0
template <class Bindings, class Arg0>
inline void svc58_zoning_set_action_0(Bindings& bindings, Arg0& x) {
  static Bindings& thermia_ctx = bindings;
  const char* o[]={"Off", "1 Zone", "2 Zones"};for(unsigned i=0;i<3u;i++)if(x==o[i]){thermia_ctx.svc36_request->execute(136,float(i));return;}
}

// Service-dev085.6 PRIVATE source line 32752: select / 7 / set_action / 0
template <class Bindings, class Arg0>
inline void svc55_max_step_set_action_0(Bindings& bindings, Arg0& x) {
  static Bindings& thermia_ctx = bindings;
  const char* options[]={"Off","Step 1","Step 2","Step 3","Step 4","Step 5","P (potential-free relay)"};
  for(unsigned i=0;i<7u;i++)if(x==options[i]){thermia_ctx.svc36_request->execute(80,float(i));return;}
}

// Service-dev085.6 PRIVATE source line 33106: button / 4 / on_press / 0
template <class Bindings>
inline void svc13_041d_trial_abort_on_press_0(Bindings& bindings) {
  static Bindings& thermia_ctx = bindings;
  const bool pending=thermia_ctx.runtime.service.svc40_wait_ms!=0u;
  thermia_ctx.runtime.service.svc40_wait_ms=0u;
  if(thermia_ctx.runtime.service.svc13_state==9u || (thermia_ctx.runtime.service.svc13_state>=1u && thermia_ctx.runtime.service.svc13_state<=6u)) {
    thermia_ctx.runtime.service.svc13_state=8u;
    thermia_ctx.svc13_trial_status->publish_state(
      "ABORTED / no further Service TX; inspect actual selected setting before another write");
    ESP_LOGW("thermia_service","[SVC15] USER_ABORT noFurtherTX=1 usedPages=%u inspectOEMValue=1",
      unsigned(thermia_ctx.runtime.service.svc13_tx_pages));
  } else if(pending)thermia_ctx.svc13_trial_status->publish_state("ABORTED / pending edit cancelled / NO SETTING TX");
  thermia_ctx.svc36_stop_trial_enable->turn_off();
  thermia_ctx.svc13_trial_status->publish_state("ABORTED / Service permissions revoked; inspect controller after any sent page / NO FURTHER SETTING TX");
}

} // namespace thermia_clean

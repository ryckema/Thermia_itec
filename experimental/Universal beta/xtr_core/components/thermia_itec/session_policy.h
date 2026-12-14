#pragma once
#include <cstdint>
#include <cstring>
#include "read_lifecycle.h"

namespace thermia_clean {
// Canonical lifecycle event reducer. Route-specific owner evidence is evaluated
// by existing callers; changing a phase is NOT permission to transmit.
// No stored shadow phase: the legacy numeric fields are encoded at the boundary.
struct SessionLifecycle {
 enum class Stage:uint8_t {
  passive=0,cold_wait=1,retained_wait=2,exporting=3,synchronizing=4,
  operational=5,recovering=6,stopped=7,approval_wait=8,approval_sent=9
 };
 enum class Event:uint8_t {
  start_cold,start_retained,arm_approval,approval_transmitted,begin_export,
  qualify,controller_lost,stop,source_retired,configuration_changed,
  bootstrap_variant,export_receipt,reconcile
 };
 // Keep strict and inclusive deadline boundaries distinct. Stamps are
 // checked by callers where zero is a missing receipt, not a time.
 static constexpr bool deadline(uint32_t now,uint32_t since,uint32_t duration,bool inclusive) noexcept {
  const uint32_t age=now-since;
  return inclusive?age>=duration:age>duration;
 }
 struct Evidence {
  bool accepted=false,fresh=false,qualified_once=false;
  bool active=false,recovery=false,cold_wait=false,runtime_stage=false,resuming=false;
  bool terminal_stage=false,prior_lifecycle=false;
 };
 static constexpr Stage reduce(Stage current,Event event,Evidence e) noexcept {
  switch(event){
   case Event::start_cold:return Stage::cold_wait;
   case Event::start_retained:return Stage::retained_wait;
   case Event::arm_approval:return Stage::approval_wait;
   case Event::approval_transmitted:return Stage::approval_sent;
   case Event::begin_export:return Stage::exporting;
   case Event::qualify:
    return e.accepted?(e.fresh?Stage::operational:Stage::synchronizing):current;
   case Event::controller_lost:return Stage::recovering;
   case Event::stop:return Stage::stopped;
   case Event::source_retired:return current==Stage::operational?Stage::exporting:current;
   case Event::configuration_changed:
    return current==Stage::operational&&!e.qualified_once?Stage::exporting:current;
   case Event::bootstrap_variant:return !e.qualified_once?Stage::exporting:current;
   case Event::export_receipt:return current==Stage::approval_sent?Stage::exporting:current;
   case Event::reconcile:
    if(!e.active)return current==Stage::stopped||(e.terminal_stage&&e.prior_lifecycle)?Stage::stopped:Stage::passive;
    if(e.recovery)return Stage::recovering;
    if(e.cold_wait)return Stage::cold_wait;
    if(!e.runtime_stage)return Stage::exporting;
    if(e.accepted)return reduce(current,Event::qualify,e);
    return e.resuming?Stage::exporting:Stage::retained_wait;
  }
  return current;
 }
 static constexpr Stage reduce(Stage current,Event event) noexcept {return reduce(current,event,Evidence{});}
 // Reference ABI: M6 status numbers retained for existing HA consumers.
 static constexpr uint8_t reference(uint8_t current,Event event,Evidence e) noexcept {
  return uint8_t(reduce(Stage(current),event,e));
 }
 static constexpr uint8_t reference(uint8_t current,Event event) noexcept {return reference(current,event,Evidence{});}
 // Universal ABI: six ordered phase values used by existing profile conditions.
 // Synchronizing is represented by exporting; Universal qualification requires config_ready.
 static constexpr Stage universal_stage(uint8_t phase) noexcept {
  switch(phase){
   case 0:return Stage::passive;
   case 1:return Stage::approval_wait;
   case 2:return Stage::approval_sent;
   case 3:return Stage::exporting;
   case 4:return Stage::operational;
   case 5:return Stage::stopped;
   default:return Stage::stopped;
  }
 }
 static constexpr uint8_t universal_code(Stage stage) noexcept {
  switch(stage){
   case Stage::passive:return 0u;
   case Stage::approval_wait:return 1u;
   case Stage::approval_sent:return 2u;
   case Stage::exporting:case Stage::synchronizing:return 3u;
   case Stage::operational:return 4u;
   case Stage::stopped:return 5u;
   default:return 5u;
  }
 }
 template<class Phase> static constexpr void universal(Phase& phase,Event event,Evidence e) noexcept {
  phase=Phase(universal_code(reduce(universal_stage(uint8_t(phase)),event,e)));
 }
 template<class Phase> static constexpr void universal(Phase& phase,Event event) noexcept {universal(phase,event,Evidence{});}
};

// Shared predicates; no hardware effects or authority grants.
struct SessionPolicy {
  // Classify existing loss evidence; not proof of a physical reboot.
  // Refresh-only failure is deliberately not a session-recovery cause.
  enum class RecoveryCause : uint8_t {
    none, bus_silence, controller_gap, runtime_stall, requalification_timeout,
    source_reset, approval_restart, retained_timeout, rx_resync, resync_source_reset
  };
  static constexpr RecoveryCause reference_loss(bool bus_silence,bool controller_gap) noexcept {
    return bus_silence?RecoveryCause::bus_silence:
      controller_gap?RecoveryCause::controller_gap:RecoveryCause::none;
  }
  // Existing externally displayed reason strings remain the compatibility
  // boundary. Classify only the exact previously recoverable reasons.
  static RecoveryCause foreign_loss(const char* reason) noexcept {
    using C=RecoveryCause;
    if(std::strcmp(reason,"RX resync / clean requalification required")==0)return C::rx_resync;
    if(std::strcmp(reason,"native traffic stalled")==0||
       std::strcmp(reason,"ATEC runtime stalled")==0||
       std::strcmp(reason,"ongoing runtime stalled")==0)return C::runtime_stall;
    if(std::strcmp(reason,"ongoing requalification expired")==0)return C::requalification_timeout;
    if(std::strcmp(reason,"controller observation reset")==0)return C::source_reset;
    if(std::strcmp(reason,"new approval challenge during trial")==0)return C::approval_restart;
    if(std::strcmp(reason,"modern retained resync timeout")==0||
       std::strcmp(reason,"ATEC rejoin: no resync mailbox offer")==0||
       std::strcmp(reason,"ATEC resync timeout")==0)return C::retained_timeout;
    if(std::strcmp(reason,"source reset during ATEC resync")==0)return C::resync_source_reset;
    return C::none;
  }
  static constexpr bool foreign_recovery_safe(RecoveryCause cause,bool ongoing,
      bool qualified_once,bool rejoined,bool stopped_challenge,bool peer) noexcept {
    return cause!=RecoveryCause::none&&ongoing&&!peer&&
      (qualified_once||(rejoined&&stopped_challenge)||cause==RecoveryCause::rx_resync);
  }
  // A spent normal recovery may fall back to a genuinely new controller
  // approval only if that attempt was retained and never qualified.
  // This is a separate, bounded candidate transition, not approval authority.
  // Resetting the retained state prevents repeating this fallback.
  static constexpr bool foreign_recovery_budget(RecoveryCause cause,bool used,
      bool qualified_once,bool rejoined,bool stopped_challenge,bool atec,
      bool experimental_cold_fallback) noexcept {
    return !used||(experimental_cold_fallback&&!atec&&!qualified_once&&
      rejoined&&stopped_challenge&&(cause==RecoveryCause::approval_restart||
                                   cause==RecoveryCause::retained_timeout));
  }
  // Common lifecycle evidence, not an owner grant. Retain the caller's exact
  // window and its inclusive upper bound. Zero is the existing missing stamp.
  static constexpr bool receipt_fresh(uint32_t now,uint32_t stamp,uint32_t max_age) noexcept {
    return stamp!=0u && uint32_t(now-stamp)<=max_age;
  }
  static constexpr bool passive_listen_ready(uint32_t now,uint32_t began,uint32_t last_rx) noexcept {
    return began!=0u && uint32_t(now-began)>=15000u && receipt_fresh(now,last_rx,10000u);
  }
  static constexpr bool transport_receipts_fresh(uint32_t now,uint32_t runtime,uint32_t service,
                                                uint32_t runtime_age,uint32_t service_age) noexcept {
    return receipt_fresh(now,runtime,runtime_age) && receipt_fresh(now,service,service_age);
  }
  // Existing per-route counter baselines are never replaced with a common epoch.
  static constexpr bool integrity_unchanged(uint32_t resync,uint32_t resync_base,
                                             uint32_t drops,uint32_t drop_base,
                                             uint32_t ambiguity,uint32_t ambiguity_base,
                                             uint32_t shadow,uint32_t shadow_base) noexcept {
    return resync==resync_base && drops==drop_base && ambiguity==ambiguity_base && shadow==shadow_base;
  }
  // OEM 2.0.18 / 2.1.105 application acceptance classification, not authorization.
  static constexpr bool oem_application_export(uint16_t page) noexcept {
    return page!=0x085Fu && page!=0x04BAu;
  }
  inline static constexpr auto a_clean_bus = [](unsigned drops, unsigned drop_base, unsigned resync, unsigned resync_base, unsigned peer_fc17, unsigned peer_fc16, unsigned unknown_fc16, unsigned unknown_fc03) -> bool {
    return drops==drop_base && resync==resync_base && peer_fc17==0 && peer_fc16==0 && unknown_fc16==0 && unknown_fc03==0;
  };
  inline static constexpr auto a_profile_242 = [](unsigned epoch, unsigned arm, unsigned version, unsigned state) -> bool {
    return epoch==arm && version==242 && (state==1 || state==2);
  };
  inline static constexpr auto c_orphaned_session_reads = [](bool pending_auto, bool pending_retry, bool inflight_retry, bool calendar_auto_waiting) -> bool {
    return pending_auto || pending_retry || inflight_retry || calendar_auto_waiting;
  };
  inline static constexpr auto d_receipt_expired = [](uint8_t state, uint32_t owner_epoch, uint32_t request_epoch, uint32_t sent_at, uint32_t now) -> bool {
    return read_lifecycle::receipt_expired(state,owner_epoch,request_epoch,sent_at,now,240000u);
  };
  inline static constexpr auto d_next_calendar_cycle_allowed = [](uint8_t poll_count, uint8_t receipt_state, bool same_epoch) -> bool {
    return poll_count == 0u || (same_epoch && (receipt_state == 2u || receipt_state == 3u));
  };
  inline static constexpr auto b_retry_matches = [](uint8_t kind, uint32_t retry_epoch, uint32_t live_epoch, uint32_t retry_generation, uint32_t snapshot_generation, bool periodic_enabled) -> bool {
    return (kind==1u || (kind==2u && periodic_enabled)) && live_epoch!=0u && retry_epoch==live_epoch && retry_generation==snapshot_generation;
  };
  inline static constexpr auto c_retained_entry_eligible = [](bool controller_offer, bool passive_lifecycle_ready, bool passive_integrity_ready) -> bool {
    return controller_offer && passive_lifecycle_ready && passive_integrity_ready;
  };
  inline static constexpr auto a_owner_epoch = [](bool active, unsigned stage, unsigned arm, unsigned session_epoch, unsigned accepted_epoch, unsigned state) -> bool {
    return active && stage==40 && arm!=0 && session_epoch==arm && accepted_epoch==arm && (state==4 || state==5);
  };
  // Operational reference projection: same existing M6 owner and profile
  // evidence. Read/transaction callers still supply their own freshness,
  // integrity, model and physical admission requirements.
  static constexpr bool reference_operational_242(bool active,unsigned stage,unsigned arm,
      unsigned session,unsigned accepted,unsigned state,unsigned profile_epoch,
      unsigned version,unsigned profile_state) noexcept {
    return state==5u&&a_owner_epoch(active,stage,arm,session,accepted,state)&&
      a_profile_242(profile_epoch,arm,version,profile_state);
  }
  inline static constexpr auto b_eligible_after_incomplete = [](uint8_t original_auto_kind, bool already_retried, bool still_owned, unsigned attempts, bool periodic_enabled) -> bool {
    return (original_auto_kind==1u || (original_auto_kind==2u && periodic_enabled)) && !already_retried && still_owned && attempts<12u;
  };
  inline static constexpr auto c_controller_recovery_eligible = [](bool episode_unused, bool boot_or_retained, bool stage_idle, bool controller_loss_observed, bool semantic_idle, bool no_rejoin_grant, bool no_accepted_epoch) -> bool {
    return episode_unused && boot_or_retained && stage_idle && controller_loss_observed && semantic_idle && no_rejoin_grant && no_accepted_epoch;
  };
  inline static constexpr auto d_receipt_within_window = [](uint8_t state, uint32_t owner_epoch, uint32_t request_epoch, uint32_t sent_at, uint32_t now) -> bool {
    return read_lifecycle::receipt_window(state,owner_epoch,request_epoch,sent_at,now,240000u);
  };
  inline static constexpr auto a_runtime_receipts = [](unsigned fc16, unsigned fc03) -> bool {
    return fc16>0 && fc03>0;
  };
};
} // namespace thermia_clean

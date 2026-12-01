#pragma once
#include <cstdint>
#include "read_lifecycle.h"

namespace thermia_clean {
// Shared predicates; no hardware effects or authority grants.
struct SessionPolicy {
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

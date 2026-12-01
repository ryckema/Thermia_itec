#pragma once
// The existing RC3 model policy is owned by the shared receive/session engine.
// No new permission, provider, physical sender or authorization is introduced.
#include "native_session_engine.h"
#include "native_lifecycle_coordinator.h"
#include "universal_rc3_native_policy.h"
namespace thermia_clean::native_engine {
using namespace esphome;
struct ForeignTransactionConfig {
  bool modern_enabled, atec_enabled, private_approval_enabled, atec_write_enabled;
};
struct ForeignTransactionRefs {
  const std::array<uint16_t, 3>& cm930u_words;
  const std::array<uint32_t, 3>& cm930u_stamps;
  const bool& cm930u_native_conflict;
  const bool& svc32_peer_latched;
  const bool& write_active;
  const bool& w2r36_abort_latched;
  const uint32_t& thermia_parser_resync_count;
  const uint32_t& thermia_rx_buffer_drop_count;
  const uint32_t& s92_v5_ambiguous_count;
  const uint32_t& s92_v5_crc_shadow_disagreements;
  const uint8_t& cm930u_trial_route;
  const uint32_t& s92_v5_pending_bytes;
};
class UniversalNativeEngine : public NativeSessionEngine {
  using cm930_modern = universal_rc3::cm930_modern;
  using cm930_universal = universal_rc3::cm930_universal;
  using cm930_atec_write = universal_rc3::cm930_atec_write;
  cm930_modern::Policy policy_{};
  universal_rc3::cm930_decode::Cache cache_{};
public:
  auto& policy() { return policy_; }
  auto& cache() { return cache_; }
  // Called in the original alternate route after common observations.
  // The synchronous send callback is the existing central owner, not a second sender.
  template<class ApprovalProvider,class OwnerSend,class PassivePublish>
  void process_foreign(const std::vector<uint8_t>& bytes,uint32_t now_ms,
                       bool cm930u_source_reset,bool cm930u_isolated_offer,
                       ForeignTransactionRefs s,ForeignTransactionConfig cfg,
                       ApprovalProvider&& approval_provider,OwnerSend&& owner_send,
                       PassivePublish&& passive_publish) {
    auto &policy=policy_;
    if(cm930u_source_reset && policy.active()) {
      const auto &w=s.cm930u_words;const auto &t=s.cm930u_stamps;
      const uint32_t receipt=now_ms?now_ms:1u;
      const unsigned pi=policy.product_index();
      // An identity change is not a transient session loss. Do not recover into another model.
      if(t[0]==receipt && !policy.matches_version(w[0])) {
        policy.stop("controller firmware mismatch");policy.invalidate_source(now_ms);
      }else if(t[pi]==receipt && w[pi]!=policy.model) {
        policy.stop("controller product mismatch");policy.invalidate_source(now_ms);
      }else if(policy.ongoing&&(policy.qualified_once||policy.rejoined)){
        const bool challenge_now=cm930_modern::challenge(bytes.data(),bytes.size());
        // Stop first; invalidate only session evidence, without changing the STOPPED phase.
        policy.stop(challenge_now?"new approval challenge during trial":"controller observation reset");
        policy.invalidate_source(now_ms);
      }else policy.invalidate_source(now_ms);
    }
    policy.observe(bytes.data(),bytes.size(),now_ms);
    if(policy.active() && (s.cm930u_native_conflict || s.svc32_peer_latched || s.write_active))
      policy.stop("native owner or XTR identity lock");
    policy.tick(now_ms,s.w2r36_abort_latched,s.thermia_parser_resync_count,
      s.thermia_rx_buffer_drop_count,s.s92_v5_ambiguous_count,s.s92_v5_crc_shadow_disagreements);
    policy.identity(s.cm930u_words,s.cm930u_stamps,now_ms);
    std::array<uint8_t,21> approval{};
    const bool approved=false; // PUBLIC: no private approval provider.
    const auto offer=policy.prepare(bytes.data(),bytes.size(),now_ms,
      cm930u_isolated_offer,approved?approval.data():nullptr);
    if(offer.len) ::thermia_clean::read_transaction::dispatch_owned_response(
      [&](){return owner_send(offer.bytes.data(),offer.len,&offer);},
      [&](){policy.commit(offer,millis());},
      [](){}); // original owner already records refusal; no retry or grant
    // U028: native reply timing remains ahead of observational publication.
    // Run even when policy is stopped, recovering or ABORT is latched.
    passive_publish(true);
  }
  // Admission only. The caller retains the original physical I/O and accounting.
  // Recheck the existing exact response policy at the original final boundary.
  template<class XtrSelected,class UartAvailable,class DirectionActive,class ReadWord,class ApprovalProvider>
  bool admit_foreign_offer(const std::vector<uint8_t>& bytes,uint8_t fc,
                           const uint8_t* payload,size_t length,const cm930_modern::Offer* modern,
                           bool owner_busy,bool cm930u_isolated_offer,
                           ForeignTransactionRefs s,ForeignTransactionConfig cfg,
                           XtrSelected&& xtr_selected,UartAvailable&& uart_available,
                           DirectionActive&& direction_active,ReadWord&& read_word,
                           ApprovalProvider&& approval_provider) {
    auto &policy=policy_;
    policy.tick(millis(),s.w2r36_abort_latched,s.thermia_parser_resync_count,
      s.thermia_rx_buffer_drop_count,s.s92_v5_ambiguous_count,s.s92_v5_crc_shadow_disagreements,false);
    if(!::thermia_clean::native_engine::LifecycleCoordinator::alternate_selected(cfg.modern_enabled,cfg.atec_enabled,s.cm930u_trial_route) || xtr_selected() ||
       ((cfg.modern_enabled || s.cm930u_trial_route==1u) && (cfg.atec_enabled || s.cm930u_trial_route==2u)) || policy.is_atec!=(cfg.atec_enabled || s.cm930u_trial_route==2u) ||
       !policy.active() || s.cm930u_native_conflict || owner_busy || s.write_active || s.svc32_peer_latched ||
       !cm930u_isolated_offer || s.s92_v5_pending_bytes || uart_available() ||
       direction_active() || payload!=modern->bytes.data() ||
       length!=modern->len || !length || length>cm930_modern::max_reply || !cm930_modern::crc_ok(payload,length)) {
      policy.stop("sole owner refused modern offer"); return false;
    }
    // No second TX path. Recheck exact response class at the common physical boundary.
    const bool ack=modern->kind==cm930_modern::ack && length==8u &&
      fc==0x10u && bytes.size()>=9u && std::equal(payload,payload+6,bytes.begin());
    const bool mbx=modern->kind==cm930_modern::mailbox && length==17u &&
      fc==0x03u && bytes.size()==8u && read_word(bytes,2)==0x0708u && read_word(bytes,4)==6u &&
      payload[0]==0x0fu && payload[1]==0x03u && payload[2]==12u &&
      ((payload[3]==0u && payload[4]==0u) || (policy.edit_signal()!=0u && s.cm930u_trial_route==(policy.is_atec?2u:1u) && !s.cm930u_native_conflict) || (policy.user_signal()!=0u && policy.user_signal_word()==0u && s.cm930u_trial_route!=0u && !s.cm930u_native_conflict)) &&
      ((payload[5]==0u && payload[6]==0u) || (cfg.atec_write_enabled && policy.write_mode) || (policy.user_signal()!=0u && policy.user_signal_word()==1u && s.cm930u_trial_route!=0u && !s.cm930u_native_conflict)) &&
      policy.mailbox_allowed(*modern,millis());
    const bool setting=cfg.atec_write_enabled && (cfg.atec_enabled || s.cm930u_trial_route==2u) &&
      modern->kind==cm930_modern::setting && fc==0x03u && bytes.size()==8u &&
      read_word(bytes,2)==cm930_atec_write::start && read_word(bytes,4)==cm930_atec_write::qty &&
      policy.setting_allowed(*modern);
    const bool config_read=modern->kind==cm930_modern::config_read &&
      fc==0x03u && bytes.size()==8u && policy.config_read_allowed(*modern,read_word(bytes,2),read_word(bytes,4),millis());
    std::array<uint8_t,21> check{};
    const bool auth=false; // PUBLIC: no foreign approval response.
    const bool calendar_edit=modern->kind==cm930_modern::calendar_edit_page && fc==0x03u && bytes.size()==8u &&
      !s.cm930u_native_conflict && !s.w2r36_abort_latched && s.cm930u_trial_route==(policy.is_atec?2u:1u) &&
      policy.edit_page_allowed(*modern,read_word(bytes,2),read_word(bytes,4),millis());
    const bool user_edit=modern->kind==cm930_modern::user_edit_page && fc==0x03u && bytes.size()==8u &&
      !s.cm930u_native_conflict && !s.w2r36_abort_latched && s.cm930u_trial_route==(policy.is_atec?2u:1u) &&
      policy.user_page_allowed(*modern,read_word(bytes,2),read_word(bytes,4),millis());
    if(policy.legacy_profile() && !policy.legacy_write_offer_allowed(*modern,bytes.size()>=6u?read_word(bytes,2):0u,bytes.size()>=6u?read_word(bytes,4):0u,millis())) {policy.stop("legacy offer outside authorized user/calendar scope");return false;}
    if(!(ack||mbx||auth||setting||config_read||calendar_edit||user_edit)) {policy.stop("modern response class denied");return false;}
    delay_microseconds_safe(1000);
    if(uart_available() || s.w2r36_abort_latched) {
      policy.stop("bus not idle at final offer");return false;
    }
    return true;
  }
};
} // namespace thermia_clean::native_engine

#pragma once
#include "native_build_policy.h"
#include "model_build.h"
#include "session_policy.h"
#include "read_transaction.h"
#include "shared_core_helpers.h"
#include <cstring>
#include <type_traits>
#include <esphome/core/log.h>
#include <esphome/core/hal.h>
#include <cstdint>
namespace thermia_clean::native_engine {
// Model selection is not authorization. Preserve each existing admission/owner check.
struct LifecycleCoordinator {
 using Machine=::thermia_clean::SessionLifecycle;
 using Event=Machine::Event;
 using Policy=::thermia_clean::SessionPolicy;
 using RecoveryCause=Policy::RecoveryCause;
 // One entry decision for initial admission, retained admission and recovery.
 // Routes supply existing evidence; READY only requests the original start/reset
 // action. It is never a session grant, TX offer or controller acceptance.
 enum class EntryDecision : uint8_t { denied, exhausted, waiting, ready };
 enum class JoinProgress : uint8_t { waiting, complete, expired };
 // A route supplies its existing receipt proof and deadline. Reference
 // completion wins at its boundary; Universal expiry is evaluated in tick,
 // independently of the receipt-driven commit callback.
 static constexpr JoinProgress join_progress(bool qualified,bool expired) noexcept {
   return qualified?JoinProgress::complete:expired?JoinProgress::expired:JoinProgress::waiting;
 }
 template<class Complete,class Expire>
 static void advance_join(JoinProgress progress,Complete&& complete,Expire&& expire){
   if(progress==JoinProgress::complete)complete();
   else if(progress==JoinProgress::expired)expire();
 }
 // The same catalog and exact count policy underpin ordered reference
 // continuation and Universal export receipts. Geometry is not admission.
 enum class ExportGeometry : uint8_t { primary, modern, atec };
 using ExportPages=::thermia_clean::universal::ObservedGeometry;
 static constexpr int export_page_index(uint16_t address,uint16_t count,ExportGeometry mode) noexcept {
   const int i=ExportPages::index(address);
   if(i<0)return -1;
   const auto& page=ExportPages::data[i];
   const bool exact=mode==ExportGeometry::primary?count==page.count:
     ExportPages::count_matches(page,count,mode==ExportGeometry::atec);
   return exact?i:-1;
 }
 inline static constexpr unsigned reference_tail_begin=10u, reference_tail_size=22u;
 static constexpr const ExportPages::Page* reference_tail_page(unsigned index) noexcept {
   return index<reference_tail_size?&ExportPages::data[reference_tail_begin+index]:nullptr;
 }
 static constexpr int reference_tail_index(uint16_t address,uint16_t count) noexcept {
   const int i=export_page_index(address,count,ExportGeometry::primary);
   return i>=int(reference_tail_begin)&&i<int(reference_tail_begin+reference_tail_size)?
     i-int(reference_tail_begin):-1;
 }
 // Only after the existing owner ACK succeeded. Sparse receipts count
 // unique pages; ordered continuation advances its existing cursor.
 // Neither a complete export nor an individual ACK is session acceptance.
 template<class S> static bool reference_resume_receipt(S& s,uint16_t address,uint16_t count){
   const int i=reference_tail_index(address,count);
   if(s.c5ac_cold_join_sparse){
     if(i>=0)read_transaction::ReceiptLedger::credit(s.c5ac_join_page_mask,uint32_t(1)<<unsigned(i));
     uint8_t unique=0;
     for(unsigned j=0;j<reference_tail_size;++j)unique+=uint8_t((s.c5ac_join_page_mask>>j)&1u);
     s.write_resume_pages_acked=unique;
     return s.c5ac_join_page_mask==((uint32_t(1)<<reference_tail_size)-1u);
   }
   ++s.write_resume_pages_acked;++s.write_resume_expected_index;
   return i==int(reference_tail_size-1u)&&s.write_resume_expected_index==reference_tail_size;
 }
 // Cold and retained ordered export completion share the lifecycle owner.
 // Preserve the distinct timestamp order and retained counter reset, and
 // leave runtime qualification, epoch checks and HA effects with the caller.
 template<class S,class Clock> static void reference_finish_ordered_export(S& s,bool retained,Clock&& clock){
   if(retained){
     s.write_hot_rejoin_in_progress=false;
     s.write_hot_rejoin_export_complete=true;
     s.write_hot_rejoin_wait_runtime=true;
     s.write_hot_rejoin_complete_ms=clock();
     s.write_stage=40;
     s.write_runtime_enter_ms=clock();
     s.write_runtime_last_service_ms=0;
     s.write_runtime_fc16_ack_count=0;s.write_runtime_0708_reply_count=0;
     s.write_runtime_unknown_fc16_count=0;s.write_runtime_unknown_fc03_count=0;
     s.write_runtime_self_echo_ack_count=0;s.write_runtime_last_ack_ms=0;
     s.write_resync_baseline=s.thermia_parser_resync_count;
     s.write_drop_baseline=s.thermia_rx_buffer_drop_count;
   }else{
     ::thermia_clean::ordered_startup::consume(31u,s.native_startup_ack_used,s.native_startup_ack_ms,clock);
     s.write_runtime_enter_ms=s.native_startup_ack_ms[31];
     s.write_runtime_last_service_ms=s.native_startup_ack_ms[31];
     s.write_stage=40;
   }
 }
 // Universal uses the same coordinator for an already committed export.
 // The image/shape check and semantic readback still bracket this callback.
 template<class P> static void foreign_export_receipt(P& p,unsigned page){
   p.phase_event(Event::export_receipt);
   read_transaction::ReceiptLedger::credit_maintenance(p.page_mask,p.failed_refresh_pages,p.retry_refresh_pages,uint64_t(1)<<page);
   if(page<31u)p.page_refresh_failed_ms[page]=0;
 }
 // Called only for a valid frame released by the existing RX owner.
 // A controller-only gap requires controller return, not room-sensor traffic.
 // Preserve the queued transition before rebasing integrity counters.
 template<class S,class T,class Transition>
 static bool reference_boot_return(S& s,const T& t,uint8_t slave,uint32_t now,Transition&& transition){
   if(s.write_stage!=1u||!s.write_silence_seen||(s.c5bu_controller_gap_seen&&slave!=0x02u))return false;
   s.c5bu_controller_gap_seen=false;
   s.write_stage=2;
   s.write_boot_ms=now;
   transition();
   s.write_resync_baseline=t.thermia_parser_resync_count;
   s.write_drop_baseline=t.thermia_rx_buffer_drop_count;
   return true;
 }
 // Consume the original one-shot BEFORE requesting S92 START. The
 // observed role is frozen before START; it is not acceptance or TX authority.
 template<class S,class Start>
 static bool reference_retained_begin(S& s,bool runtime,bool normal,bool config,bool alarm,Start&& start){
   s.c5cl_setup_entry_baseline=s.c5bx_setup_fc16_seen;
   s.c5bo_auto_rejoin_attempted=true;
   start();
   if(!s.write_active||s.write_stage!=40u||!s.s92_rejoin_approved)return false;
   s.c5cd_auto_entry_epoch=s.write_arm_ms;
   s.svc6f5_entry_epoch=s.write_arm_ms;
   s.svc6f5_entry_role=runtime?1u:(alarm&&!normal&&!config)?2u:normal?3u:config?4u:0u;
   return true;
 }
 // Shared reference alarm-first observation threshold; not a TX grant.
 static constexpr bool retained_alarm_context(unsigned offers,uint32_t last_alarm,
       uint32_t controller,uint32_t now) noexcept {
   return offers>=3u&&last_alarm&&uint32_t(now-last_alarm)<=5000u&&
          controller&&uint32_t(now-controller)<=5000u;
 }
 static constexpr EntryDecision entry(bool attempt_available,bool safe,bool evidence_ready) noexcept {
   if(!attempt_available)return EntryDecision::exhausted;
   if(!safe)return EntryDecision::denied;
   return evidence_ready?EntryDecision::ready:EntryDecision::waiting;
 }
 // One bounded recovery admission; the cause is evidence, never authority.
 static constexpr EntryDecision recovery_entry(RecoveryCause cause,bool attempt_available,bool safe) noexcept {
   return entry(attempt_available,safe,cause!=RecoveryCause::none);
 }
 static constexpr bool route_conflict(bool conflict,bool abort,bool peer_latched,
                                      bool peer_observed,bool other_owner) noexcept {
   return conflict||abort||peer_latched||peer_observed||other_owner;
 }
 static constexpr bool alternate_selected(bool modern, bool atec, unsigned route) {
   return (modern || route==1u) || (atec || route==2u);
 }
 // One exact XTR-family model contract. Model eligibility is not
 // controller acceptance, session qualification or permission to transmit.
 static bool xtr_native_contract(uint16_t version,uint16_t model) {
   return ::thermia_clean::model_build::xtr_family(version,model);
 }
 // A saved automatic installation is a preference, not a session grant.
 // Use the existing exact compiled iTec registry (ATEC remains deferred).
 // A cold candidate can only wait for fresh controller approval.
 static bool cold_model_supported(uint32_t key) {
   if(!key||(key&0x80000000u))return false;
   const uint16_t version=uint16_t(key>>16),model=uint16_t(key);
   const auto* profile=::thermia_clean::universal::Registry::profile_for(version);
   return profile&&profile->product_register==1337u&&
     ::thermia_clean::model_build::foreign_allowed(version,model);
 }
 // One existing provider scope shared by discovery and the approval boundary.
 // All-model recognition never makes a non-XTR controller eligible for the
 // previously XTR-only provider.
 static bool private_provider_model_supported(uint16_t version,uint16_t model,
     bool xtr_scope=::thermia_clean::native_build_policy::auto_xtr_provider_scope) {
   return !xtr_scope||::thermia_clean::model_build::xtr_family(version,model);
 }
 static constexpr bool pristine_automatic_installation(uint8_t install,uint32_t saved) {
   return install==0u&&!saved;
 }
 static bool cold_provider_model_supported(uint32_t key) {
   return cold_model_supported(key)&&private_provider_model_supported(uint16_t(key>>16),uint16_t(key));
 }
 static bool saved_cold_candidate(uint8_t install,uint32_t saved,bool provider_enabled) {
   return provider_enabled&&install==2u&&cold_provider_model_supported(saved);
 }
 // The same pristine-entry predicate is consumed by onboarding,
 // periodic admission, direct admission and the existing Start/Recover UI.
 // It describes state only; it supplies no owner or controller authorization.
 template<class P>
 static bool initial_foreign_entry(const P& p,uint8_t route) {
   return route==0u&&p.phase==decltype(p.phase){}&&!p.used&&!p.recovery_used&&!p.qualified_once;
 }
 template<class P>
 static bool first_cold_waiting(uint8_t install,uint32_t saved,bool provider_enabled,
                                uint8_t route,const P& p) {
   return saved_cold_candidate(install,saved,provider_enabled)&&initial_foreign_entry(p,route);
 }
 // First activation records only the unqualified installation preference.
 // The existing periodic cold admission owns all later session transitions.
 template<class Install,class Saved>
 static bool save_cold_installation(Install& install,Saved& saved,uint32_t key,bool provider_enabled) {
   if(saved||!saved_cold_candidate(2u,key,provider_enabled))return false;
   install=2u;saved=key;return true;
 }
 // First or repeated unqualified cold preference: admission belongs to
 // the periodic scheduler, not to an implicit retained trial.
 // Caller already checks route=0, ABORT, competing owner and UI mode.
 // Preserve explicit recovery, qualified selection and provider-disabled paths.
 template<class Install,class Saved>
 static bool select_first_cold_installation(Install& install,Saved& saved,uint32_t key,
                                           bool provider_enabled,bool explicit_pending) {
   if(explicit_pending)return false;
   if(saved_cold_candidate(install,saved,provider_enabled)&&cold_provider_model_supported(key)){
     saved=key;return true;
   }
   return save_cold_installation(install,saved,key,provider_enabled);
 }
 // Revoked automatic selections cannot re-enter cold admission after STOP.
 // Non-provider profiles retain the existing explicit manual-resume path.
 static uint32_t revoke_foreign_selection(uint32_t saved,bool provider_enabled) {
   const uint32_t key=saved&0x7fffffffu;
   return provider_enabled&&cold_provider_model_supported(key)?0u:key;
 }
 static constexpr bool foreign_context(bool modern, bool atec, unsigned route, uint32_t saved, bool pending) {
   return modern || atec || route!=0u || saved!=0u || pending;
 }
 static constexpr bool legacy_selected(uint8_t profile,bool opt_in) {return profile==1u || (profile==0u && opt_in);}
 static constexpr bool legacy_admitted(bool selected,bool conflict,bool modern,bool atec,unsigned route,bool abort) {
   return selected && !conflict && !alternate_selected(modern,atec,route) && !abort;
 }
 // Universal and reference transitions share this coordinator, while retaining
 // their own existing proof and phase fields. These methods are effects of
 // already admitted events; they do not authorize any physical response.
 // Both alternate STOP and source retirement retire the same transaction
 // authority; write.cancel vs write.invalidate stays distinct.
 // Cancel unsent/unfinished alarm requests as on the reference read fence,
 // without fabricating a timeout, retry or new controller generation.
 template<class P> static void foreign_revoke_edits(P& p,const char* why){
   p.edit_fail(why,true);p.user_fail(why,true);
   p.cancel_alarm_request();
   p.edit_alarm_stamp=0;p.edit_alarm_clear=false;
 }
 // Fresh cold candidate only: no retained or established session changes.
 template<class P> static bool foreign_incomplete_cold(const P& p){
   const auto stage=Machine::universal_stage(uint8_t(p.phase));
   return ::thermia_clean::native_build_policy::experimental_oem_cold_completion&&
     p.used&&p.challenge_seen&&!p.is_atec&&!p.rejoined&&!p.qualified_once&&
     (stage==Machine::Stage::approval_sent||stage==Machine::Stage::exporting);
 }
 template<class P,class Phase>
 static void foreign_stop(P& p,const char* why,Phase stopped){
   if(p.phase==stopped)return;
   p.write.cancel(why);foreign_revoke_edits(p,why);
   read_transaction::MaintenanceCoordinator::cancel(p);
   // As in the original S92 STOP, retire incomplete session-owned
   // receipts and request authority immediately. STOP itself is not a
   // source boundary: keep its floor and physical counters for diagnosis.
   if(foreign_incomplete_cold(p)){
     p.retire(p.source_floor,p.config_images);
     p.flags.fill(0);p.served.fill(0);p.mailboxes=0;
     p.fw_seen=false;p.product_seen=false;p.witness=0;
     p.rejoin_poll=0;p.rejoin_polls=0;p.xt_observed_config=0;
     p.resync_active=false;p.resync_pending=false;p.resync_started=0;
     p.full_refresh=false;p.alarm_request_ms=0;
     p.last_runtime=0;p.last_service=0;
   }
   Machine::universal(p.phase,Event::stop);
   p.reason=why;p.stopped_since=0;p.first_rx=0;
   p.stopped_challenge=p.stopped_challenge||std::strcmp(why,"new approval challenge during trial")==0;
 }
 template<class P> static bool foreign_reset_for_recovery(P& p,uint32_t now){
  if(recovery_entry(Policy::foreign_loss(p.reason),p.recovery_budget_available(),p.recoverable())
      !=EntryDecision::ready||!Policy::passive_listen_ready(now,p.first_rx,p.rx_seen))return false;
  // No old session, configuration, echo, write or identity survives. Preserve only fresh passive listen evidence.
  // Cold fallback retains the requirement for a new approval, not any
  // approval payload. Reset rejoined=false and keep the recovery budget spent:
  // a failed cold attempt cannot enter a second fallback.
  const uint32_t seen=p.rx_seen, first=p.first_rx;const bool cold=p.stopped_challenge;
  // Preserve the entry mode for a recovery of an unqualified cold-only
  // attempt. A parser resync must not turn it into a retained/rejoin trial.
  const bool rejoin_allowed=!cold&&(p.qualified_once||p.allow_rejoin);
  const bool integrity_used=p.integrity_recovery_used||p.integrity_retry_reason();
  // Topology only; no page receipt, value, identity witness or approval survives.
  const uint64_t shape=p.xt_profile()&&!cold?p.xt_observed_config:0;
  const uint16_t shape_v=p.version,shape_m=p.model;
  // A genuinely qualified XTR owner may re-enter through the same
  // retained candidate regardless of whether its previous session was
  // cold or retained. The saved-selection check at admission still applies.
  // This is an entry preference, not the previous retained transport anchor;
  // arm() clears it and the new episode must independently prove its receipts.
  const bool retained_qualified=p.qualified_once&&!cold&&!p.is_atec&&
    xtr_native_contract(shape_v,shape_m);
  p=P{};p.xtr_retained_join=retained_qualified;p.xt_observed_config=shape;p.version=shape_v;p.model=shape_m;p.rx_seen=seen;p.first_rx=first;p.challenge_seen=cold;p.allow_rejoin=rejoin_allowed;p.recovery_used=true;p.integrity_recovery_used=integrity_used;return true;
 }
 template<class Transport,class P,class Phase> static void foreign_invalidate_source(P& p,uint32_t now,Phase /*transport*/,Phase exporting){
  // A fresh approval and its initial export belong to the old source.
  // In the explicitly enabled cold candidate, end that incomplete trial
  // before retiring its receipts. Waiting has not transmitted approval;
  // retained and established owners keep their existing loss handling.
  if(foreign_incomplete_cold(p))p.stop("cold source retired before qualification");
  p.retire(now,p.config_images);p.fw_seen=false;p.product_seen=false;p.mailboxes=0;p.served.fill(0);
  // Admission observations are source-bound just like page receipts.
  // Keep the challenge requirement latched; only a new observation can
  // supply a new witness or retained-offer sequence after retirement.
  p.witness=0;p.rejoin_poll=0;p.rejoin_polls=0;
  if(!p.qualified_once)p.xt_observed_config=0;
  p.maintenance_refresh=false;p.refresh_failed_ms=0;p.page_refresh_failed_ms.fill(0);p.alarm_failed_ms=0;
  p.last_runtime=0;p.last_service=0;p.boost_status_stamp=0;p.boost_status_active=false;
  p.write.invalidate("controller observation reset / inspect panel");
  foreign_revoke_edits(p,"controller observation reset / inspect panel");
  Machine::universal(p.phase,Event::source_retired);
  // STOP already retired admission; never recreate boot requests on that path.
  if(p.active()&&p.phase>=exporting){
   if(p.resync_active||p.resync_pending){p.stop("source reset during ATEC resync");return;}
   p.flags=p.is_atec?Transport::atec_idle():Transport::modern_boot();
  }
 }
 template<class P,class Phase>
 static void foreign_arm(P& p,uint32_t now,uint16_t v,uint16_t m,uint32_t rs,uint32_t dr,
    uint32_t am,uint32_t sh,bool target_atec,uint16_t panel_hint,bool rejoin,Phase /*waiting*/){
   if(target_atec||v!=p.version||m!=p.model)p.xt_observed_config=0;
   p.is_atec=target_atec;p.hint=panel_hint;p.allow_rejoin=rejoin;p.used=true;Machine::universal(p.phase,Event::arm_approval);
   p.reason="waiting for fresh controller approval offer";p.version=v;p.model=m;
   p.armed=now;p.source_floor=now;p.resync=rs;p.drops=dr;p.ambiguous=am;p.shadow=sh;p.witness=0;
 }
 template<class P,class Transport,class Phase>
 static void foreign_approval_sent(P& p,uint32_t now,Phase /*approval_sent*/){
   p.xt_observed_config=0;Machine::universal(p.phase,Event::approval_transmitted);p.started=now;
   p.flags=p.is_atec?Transport::atec_idle():Transport::modern_boot();
 }
 template<class P,class Transport,class Phase>
 static void foreign_retained_sent(P& p,uint32_t now,unsigned page,Phase /*exporting*/){
   Machine::universal(p.phase,Event::begin_export);p.started=now;p.rejoined=true;
   read_transaction::ReceiptLedger::credit(p.page_mask,uint64_t(1)<<page);p.last_runtime=now;
   if(p.is_atec){p.resync_pending=true;p.resync_started=now;p.flags=Transport::atec_resync();}
   else {p.resync_active=true;p.resync_started=now;p.flags=Transport::modern_boot();p.flags[3]=0;p.modern_next_group();}
 }
 // True means the original tick must return immediately after STOP.
 template<class Transport,class P>
 static bool foreign_join_timeout(P& p,uint32_t now){
   if(join_progress(false,p.resync_pending&&uint32_t(now-p.resync_started)>10000u)==JoinProgress::expired){
     if(p.maintenance_refresh)p.finish_refresh(now,true);
     else {p.stop("ATEC rejoin: no resync mailbox offer");return true;}
   }
   if(join_progress(false,p.resync_active&&uint32_t(now-p.resync_started)>=(p.is_atec?35000u:90000u))==JoinProgress::expired){
     if(p.maintenance_refresh)p.finish_refresh(now,true);
     else {
       if(!p.is_atec){p.stop(p.cold_completion_active()?"modern cold completion timeout":"modern retained resync timeout");return true;}
       if(p.ongoing){p.stop("ATEC resync timeout");return true;}
       p.resync_active=false;p.flags=Transport::atec_idle();
     }
   }
   return false;
 }
 template<class P,class Phase>
 static void foreign_transport_qualified(P& p,uint32_t now,Phase exporting,Phase transport){
   const bool qualified=(!p.qualified_once||p.phase==exporting)&&p.fw_seen&&p.product_seen&&p.mailboxes&&
      p.runtime_ready()&&p.config_ready()&&!p.resync_active&&!p.resync_pending;
   advance_join(join_progress(qualified,false),[&]{
     if(p.xt_profile()&&!p.rejoined&&!p.xt_observed_config)p.xt_observed_config=p.page_mask&P::all_config;
     if(p.phase!=transport&&(!p.qualified_once||p.full_refresh))p.last_config_refresh=now?now:1u;
     p.full_refresh=false;Machine::Evidence evidence{};evidence.accepted=true;evidence.fresh=true;Machine::universal(p.phase,Event::qualify,evidence);if(!p.qualified_once){p.recovery_used=false;p.integrity_recovery_used=false;}p.qualified_once=true;
   },[]{});

 }
 template<class P,class Phase,class Allowed> static bool foreign_reset_empty(P& p,uint32_t key,Phase stopped,Allowed&& allowed){
  if(p.phase!=stopped || std::strcmp(p.reason,"approval wait expired")!=0 ||
     !p.ongoing || !p.used || p.qualified_once || p.recovery_used || p.peer || p.tx!=0u ||
     p.rejoined || p.write_mode || p.stopped_challenge || p.version!=uint16_t(key>>16) ||
     p.model!=uint16_t(key) || !allowed(p.version,p.model))
    return false;
  const bool needs_approval=p.challenge_seen;
  p=P{};
  p.challenge_seen=needs_approval;
  return true;
 }
 // Both reference recovery entry points latch the same existing one-shot.
 // Caller has already applied the original loss, ownership and write guards.
 template<class S> static void reference_begin_recovery(S& s){
  s.write_recovery_attempted=true;s.write_recovery_in_progress=true;
 }
 template<class S> static void reference_reset_startup_receipts(S& s){
  s.native_startup_ack_used.fill(false);s.native_startup_ack_ms.fill(0u);
 }
 // The actual Universal watchdog effects run in the same lifecycle owner
 // as reference loss/rejoin. Maintain original order, including maintenance
 // scheduling before the final first-export/service timeout checks.
 template<class Transport,class P,class Phase>
 static void foreign_tick(P& p,uint32_t now,bool abort,uint32_t rs,uint32_t dr,uint32_t am,uint32_t sh,bool schedule,
    Phase waiting,Phase approval_sent,Phase exporting,Phase transport){
  if(!p.active())return;
  p.write.tick(now);
  if(abort||p.peer){p.stop("ABORT or foreign gateway");return;}
  // U031: never transmit on an uncertain RX event. Drops, ambiguity, CRC disagreement and
  // any interrupted semantic transaction remain nonrecoverable. A lone resync-counter event
  // may re-arm the explicitly selected ongoing route once, after 15s stable counters and fresh RX.
  if(dr!=p.drops||am!=p.ambiguous||sh!=p.shadow){p.stop("RX integrity changed");return;}
  if(rs!=p.resync){
   if(p.ongoing&&(p.qualified_once||(p.phase==waiting&&!p.challenge_seen&&!p.tx))&&!p.recovery_used&&!p.integrity_recovery_used&&!p.write_mode&&!p.write.pending()&&!p.edit_pending()&&!p.user_pending()){
    p.resync=rs;p.stop("RX resync / clean requalification required");
   }else p.stop("RX integrity changed");
   return;
  }
  if(p.edit_pending()&&(Machine::deadline(now,p.edit.began,p.edit_timeout_ms(),true)||!p.edit_alarm_ok(now)||!p.calendar_session(now)||
    ((p.edit.state==P::edit_queued||p.edit.state==P::edit_signalled||p.edit.state==P::edit_gap)&&!p.edit_live(now))))p.edit_fail("timeout or stale/changed baseline; inspect panel; no retry");
  if(p.user_pending()&&(Machine::deadline(now,p.user.began,35000u,true)||!p.edit_alarm_ok(now)||!p.calendar_session(now)||
    (p.user.state!=P::user_delivered&&!p.user_live(now))))p.user_fail("timeout or stale/changed baseline; inspect panel; no retry");
  if(p.alarm_request_ms&&Machine::deadline(now,p.alarm_request_ms,P::alarm_wait,true))p.finish_alarm(now,true);
  if(foreign_join_timeout<Transport>(p,now))return;
  if(p.is_atec&&p.phase==transport&&!p.resync_active&&p.last_runtime&&Machine::deadline(now,p.last_runtime,60000u,false)){p.stop("ATEC runtime stalled");return;}
  // A selected cold-only owner may listen while the controller is still
  // running its previous boot. Waiting without any approval or TX is not
  // an attempt. Start the existing bounded deadline on a real challenge.
  // Never extend a transmitted, retained, peer, or failed approval attempt.
  if(p.phase==waiting&&p.ongoing&&!p.allow_rejoin&&!p.challenge_seen&&
     !p.tx&&!p.is_atec&&cold_model_supported((uint32_t(p.version)<<16)|p.model))
    p.armed=now?now:1u;
  if(p.phase==waiting&&Machine::deadline(now,p.armed,300000u,true)){p.stop("approval wait expired");return;}
  if(p.phase>=approval_sent&&!(p.ongoing&&p.qualified_once)&&(Machine::deadline(now,p.started,180000u,true)||p.tx>=200u)){p.stop("bounded transport trial ended");return;}
  if(p.ongoing&&p.qualified_once){
   if(p.phase==transport){p.requal_since=0;if(!p.last_runtime||Machine::deadline(now,p.last_runtime,60000u,false)){p.stop("ongoing runtime stalled");return;}}
   else {if(!p.requal_since)p.requal_since=now?now:1u;if(Machine::deadline(now,p.requal_since,(p.resync_active||p.resync_pending)?100000u:30000u,true)){p.stop("ongoing requalification expired");return;}}
  }
  // Complete missing cold prerequisites before the existing OEM group planner.
  // Both share the existing owner, trial budget, and enabled completion policy.
  if(schedule&&::thermia_clean::native_build_policy::experimental_oem_cold_completion){
    p.reconcile_cold_prerequisites(now,true);
    p.begin_oem_cold_completion(now,true);
  }
  ::thermia_clean::read_transaction::MaintenanceCoordinator::schedule(p,now,schedule&&!p.calendar_deferred.active&&(!p.service_queue_count||!p.service_queue[0].routine),exporting,P::alarm_refresh_age,P::full_refresh_age,
    ::thermia_clean::native_build_policy::experimental_oem_periodic_refresh);
  if(p.phase==approval_sent&&Machine::deadline(now,p.started,10000u,false)){p.stop("no first controller export");return;}
  if(p.phase>=exporting&&Machine::deadline(now,p.last_service?p.last_service:p.source_floor,30000u,false))p.stop("native traffic stalled");
  }
 template<class S,class A> static void reference_join_tick(S& s,A& a) {
  if (!s.svc6_hj_monitoring) return;
  const uint32_t now=::esphome::millis();
  const uint32_t epoch=s.svc6_hj_epoch;
  const uint32_t started=s.svc6_hj_start_ms;
  if (!epoch || !started || s.write_arm_ms!=epoch ||
      !s.write_active || s.main01_m6_session_state==7u) {
    s.svc6_hj_monitoring=false;
    a.svc6_hj_status_publish_state(
      "COMPLETE / NEGATIVE / retained session ended or epoch revoked; RX ONLY");
    return;
  }
  // A genuine controller restart transitions to original guarded
  // cold stages. Never abort the cold-start engine as retained failure.
  if (s.write_stage>=1u && s.write_stage<40u) {
    s.svc6_hj_monitoring=false;
    a.svc6_hj_status_publish_state(
      "RUNNING / PARTIAL / real cold-start fallback active; original R1 guards apply");
    ESP_LOGW("thermia_write", "[SVC6] HOT_REJOIN_SUPERSEDED_BY_COLD_STAGE noRetainedTX=1");
    return;
  }
  // Positive is controller-origin CURRENT4/4 in the same qualified
  // owner epoch, not transport ACK, page receipts or FC03 alone.
  const bool current4=s.main01_m6_session_state==5u &&
    s.main01_native_accepted_epoch==epoch &&
    s.m6s_epoch==epoch && s.m6s_generation!=0u &&
    s.m6s_oldest_ms!=0u &&
    (now-s.m6s_oldest_ms)<300000UL &&
    s.write_runtime_fc16_ack_count>=1u &&
    s.write_runtime_0708_reply_count>=1u;
  if (LifecycleCoordinator::join_progress(current4,false)==LifecycleCoordinator::JoinProgress::complete) {
    s.svc6_hj_monitoring=false;
    a.svc6_hj_status_publish_state(
      "COMPLETE / POSITIVE / native owner M6=5 CURRENT4/4 same epoch; calendar can refresh");
    ESP_LOGE("thermia_write", "[SVC6] HOT_REJOIN_CURRENT4_CONFIRMED epoch=%u 0708=%u FC16ACK=%u",
      unsigned(epoch),unsigned(s.write_runtime_0708_reply_count),
      unsigned(s.write_runtime_fc16_ack_count));
    return;
  }
  const uint32_t age=now-started;
  // No W2R34 first controller-authored 0884 phase by 75s,
  // except FIX11's physically proven late 085F continuation up to 110s,
  // or no complete current qualification by 240s.
  // ABORT consumes the episode and leaves RX/DE LOW; NO retries.
  const bool svc6f11_late_085f_wait =
    s.svc6f5_entry_role==2u &&
    s.svc6f5_entry_epoch==epoch &&
    s.c5an_oem_085f_first_ack_used &&
    s.write_runtime_085f_acked>=1u &&
    s.write_runtime_085f_acked<=2u &&
    s.write_runtime_last_ack_start==0x085Fu &&
    a.stamp_since_floor(s.write_runtime_last_ack_ms,s.native_session_order_floor,::esphome::millis()) &&
    (s.write_runtime_fc16_ack_count==s.write_runtime_085f_acked ||
                   (s.svc6f13_pre085f_07d0_epoch==s.write_arm_ms &&
                    s.svc6f13_pre085f_07d0_count>=1u &&
                    s.svc6f13_pre085f_07d0_count<=8u &&
                    s.write_runtime_fc16_ack_count==s.write_runtime_085f_acked+
                    s.svc6f13_pre085f_07d0_count)) &&
    s.c5bo_peer_native_reply_seen==0u &&
    s.thermia_parser_resync_count==s.write_resync_baseline &&
    s.thermia_rx_buffer_drop_count==s.write_drop_baseline;
  const bool first_timeout=age>=75000UL &&
    !s.w2r33_trial_0884_sent &&
    !(svc6f11_late_085f_wait &&
      uint32_t(now-epoch)<110000UL);
  const bool final_timeout=age>=240000UL;
  if (LifecycleCoordinator::join_progress(false,first_timeout||final_timeout)==LifecycleCoordinator::JoinProgress::expired) {
    s.svc6_hj_monitoring=false;
    a.svc6_hj_status_publish_state(
      "COMPLETE / INCONCLUSIVE / no qualified S92 owner by bounded deadline; ABORT RX ONLY");
    ESP_LOGE("thermia_write",
      "[SVC6] HOT_REJOIN_BOUNDED_ABORT age=%u first0884=%u M6=%u ownerAccepted=%u / DE_LOW",
      unsigned(age),unsigned(s.w2r33_trial_0884_sent),
      unsigned(s.main01_m6_session_state),
      unsigned(s.main01_native_accepted_epoch==epoch));
    a.s92_manual_dcm_abort_press();
  }
}
 // These are the existing reference tokens, not a second owner or epoch.
 // Callers preserve the distinct STOP/cold-wait ordering and event effects.
 template<bool ClearTiming=false,class S> static void revoke_reference_resume(S& s){
   s.s92_rejoin_approved=false;
   s.write_resume_armed=false;s.write_resume_started=false;s.write_resume_done=false;
   if constexpr(ClearTiming){s.write_resume_start_ms=0;s.write_pre_resume_04a6_seen=0;}
   s.write_hot_rejoin_in_progress=false;s.write_hot_rejoin_wait_runtime=false;
   s.write_hot_rejoin_export_complete=false;s.write_hot_rejoin_complete_ms=0;
 }
 // The synchronous reference read fence precedes the queued M6 event.
 // STOP and controller loss have different historical action ordering.
 // Neither sequence transmits, grants authority or clears a live generation
 // outside the already admitted session-loss/STOP transition.
 enum class ReferenceFence : uint8_t { stop, controller_loss };
 template<class App,class Paged,class Epoch,class Reset,class Intents>
 static void reference_read_fence(ReferenceFence kind,App&& app,Paged&& paged,
     Epoch&& retire_epoch,Reset&& reset_current,Intents&& revoke_intents){
   using E=read_transaction::AppEvent;
   if(kind==ReferenceFence::stop){
     app(E::InvalidateGeneration);
     app(E::ClearPageStamps);
     app(E::ClearSentTimestamp);
     app(E::ResetPolls);
   }
   app(E::StopTx);
   app(E::RevokeSyncEpoch);
   paged();
   if(kind==ReferenceFence::controller_loss){
     app(E::InvalidateGeneration);
     retire_epoch();
   }
   reset_current();
   app(E::ResetReceiptPhase);
   revoke_intents();
   if(kind==ReferenceFence::controller_loss)app(E::ClearPageStamps);
 }
 template<class S,class Status> static void revoke_reference_paged(S& s,Status&& status){
   if(s.w104_paged_active)status("ABORTED / native session reset / NO RETRY");
   s.w104_paged_active=false;s.w104_paged_batch_mask=0u;s.w104_paged_batch_started_ms=0u;
 }
 template<class S> static void revoke_reference_join_witness(S& s){
   s.c5ce_retained_0884_ack_epoch=0;
   s.c5cf_042e_ack_epoch=0;
   s.c5cg_first_0884_ack_epoch=0;
   s.svc6f4_first_0884_ms=0u;
   s.svc6f4_identity_ack_ms=0u;
   s.svc6f4_second_0884_epoch=0u;
   s.c5ch_first_07d0_ack_epoch=0;
 }
 template<class S> static void revoke_reference_followup(S& s){
   s.c5aw_runtime_first_ack_used=false;
   s.c5ax_info_request_ms=0;
   s.c5ax_info_acked_mask=0;
   s.c5ba_followup_last_mask=0;
   s.c5ba_followup_count=0;
   s.c5bb_alarm_read_pending=false;
   s.c5bb_alarm_read_used=false;
   s.c5bc_idle_repeat_pending=false;
   s.c5bc_idle_repeat_count=0;
   s.c5av_first_join_read_pending=false;
   s.c5av_first_join_read_used=false;
 }
 template<class S> static void revoke_reference_retained(S& s){
   s.s92_recovery_runtime_epoch=0;
   revoke_reference_resume(s);
 }
 template<class Cache,class Refresh,class Revoke>
 static void revoke_reference_current(Cache& cache,Refresh& refresh,Revoke&& revoke){
   read_transaction::ReceiptLedger::invalidate_epoch_pages(cache.native_current_page_rx_ms,cache.native_current_page_epoch);
   revoke(refresh.m6s_stage_mask,refresh.m6s_stage_epoch,refresh.m6s_epoch,refresh.m6s_oldest_ms);
 }
 template<class S,class Revoke> static void revoke_reference_current(S& s,Revoke&& revoke){
   revoke_reference_current(s,s,revoke);
 }
 template<class S> static void revoke_reference_identity(S& s){
   s.main01_cm930_shadow_epoch=0;s.main01_cm930_shadow_version=0;
   s.main01_cm930_shadow_state=0;s.main01_cm930_shadow_received=0;
 }
 template<class S> static void revoke_reference_config(S& s){
   s.write_config_synced=false;s.write_page_cache_valid=false;s.write_page_cache_ms=0;
 }
};
// The existing queued M6 transition action, shared by all three native
// profiles. Invoke only from the original action; the queue and HA effects
// stay with ESPHome. Every reference uses the same actual runtime.
// Snapshot the original evidence before handling the event, as before.
template<class Runtime,class AppTransition,class PagedStatus,class RuntimeActive>
inline void reference_transition(Runtime& rt,int event_code,uint32_t now,
    AppTransition&& app_transition,PagedStatus&& paged_status,RuntimeActive&& runtime_active){
  const uint8_t old=rt.session.main01_m6_session_state;
  uint8_t next=old;
  using Machine=SessionLifecycle;
  using Event=Machine::Event;
  const bool active=rt.session.write_active && rt.session.write_stage!=99;
  const bool owned=rt.session.write_arm_ms!=0 &&
    rt.session.main01_m6_session_epoch==rt.session.write_arm_ms;
  const bool integrity=::thermia_clean::SessionPolicy::a_clean_bus(
    rt.transport.thermia_rx_buffer_drop_count,rt.session.write_drop_baseline,
    rt.transport.thermia_parser_resync_count,rt.session.write_resync_baseline,
    rt.transport.write_peer_fc17_count,rt.transport.write_peer_fc16_ack_count,
    rt.transport.write_runtime_unknown_fc16_count,rt.transport.write_runtime_unknown_fc03_count);
  const bool runtime=rt.session.write_stage==40 &&
    ::thermia_clean::SessionPolicy::a_runtime_receipts(rt.session.write_runtime_fc16_ack_count,rt.session.write_runtime_0708_reply_count);
  const bool accepted=active && owned && integrity && runtime &&
    rt.session.main01_native_accepted_epoch==rt.session.write_arm_ms;
  const bool profile=::thermia_clean::SessionPolicy::a_profile_242(
    rt.session.main01_cm930_shadow_epoch,rt.session.write_arm_ms,
    rt.session.main01_cm930_shadow_version,rt.session.main01_cm930_shadow_state);
  // FIX48: only one full, owner-ACKed H/D/C/M CM930 snapshot can
  // qualify application freshness. The 0x0F mask separately tracks
  // one explicitly requested manual refresh cycle.
  const bool page4=rt.session.write_arm_ms!=0 &&
    rt.refresh.m6s_generation!=0 && rt.refresh.m6s_epoch==rt.session.write_arm_ms &&
    rt.refresh.m6s_oldest_ms!=0 && (now-rt.refresh.m6s_oldest_ms)<300000UL;
  // MAIN04-C: central session/epoch revocation of UNSENT automatic
  // read intents. S92/M6 remains the only session/TX owner.
  // This helper is used by START, STOP/ABORT, controller restart and
  // the existing orphaned-session reconciliation. No TX is emitted.
  const auto m04c_revoke_read_intents=[&]() {
    ::thermia_clean::core_helpers::native_read_intents_revoke(rt.refresh.c5dk_auto_current_pending_kind, rt.refresh.c5dk_auto_current_pending_epoch, rt.refresh.c5dk_auto_current_pending_generation, rt.refresh.main04b_retry_pending_kind, rt.refresh.main04b_retry_pending_epoch, rt.refresh.main04b_retry_pending_generation, rt.refresh.main04b_auto_inflight_kind, rt.refresh.main04b_retry_consumed, rt.calendar.c5ds_cal_auto_waiting, rt.calendar.c5ds_cal_auto_arm_ms);
  };
  // The old legacy 03E8 single-page cache must not veto a
  // coherent accepted four-page snapshot; diagnostics remain separate.
  // C5CT: cold configuration-export synchronization is independent
  // from a retained native read-only CURRENT snapshot. This changes
  // ONLY M6 status, not any HA setting-write gate.
  const bool fresh=accepted && profile && page4;
  // W2R17: one M6 lifecycle owner revokes the *freshness* of passive
  // OEM FC16 mirrors on a NEW session/controller generation. Retain raw
  // words for diagnostics but prevent old calendars/optional registers
  // from claiming fresh controller evidence or suppressing auto CAL.
  // No UART or additional RX owner. Fresh genuine FC16 repopulates them.
  const auto m04f_revoke_passive_freshness=[&]() {
    rt.calendar.native_cal_f1_rx_ms[0u]=0u;
    rt.calendar.native_cal_f1_rx_ms[1u]=0u;
    rt.calendar.native_cal_f1_rx_ms[2u]=0u;
    rt.alarms_and_optional.c5do_evu1_rx_ms=0u;
    rt.alarms_and_optional.c5do_evu2_rx_ms=0u;
    rt.alarms_and_optional.c5do_evu3_rx_ms=0u;
    rt.alarms_and_optional.c5do_silent1_rx_ms=0u;
    rt.alarms_and_optional.c5do_silent2_rx_ms=0u;
    rt.alarms_and_optional.c5do_silent3_rx_ms=0u;
    rt.alarms_and_optional.c5do_reduct1_rx_ms=0u;
    rt.alarms_and_optional.c5do_reduct2_rx_ms=0u;
    rt.alarms_and_optional.c5do_reduct3_rx_ms=0u;
    rt.alarms_and_optional.c5do_alarms_rx_ms=0u;
    rt.alarms_and_optional.c5do_history_rx_ms=0u;
    rt.cache.c5dn_shunt1_rx_ms=0u;
    rt.cache.c5dn_shunt2_dhw_pool_rx_ms=0u;
    rt.cache.c5dn_sg_rx_ms=0u;
    rt.cache.c5dn_capabilities_rx_ms=0u;
    rt.cache.c5dn_hydraulic_rx_ms=0u;
    rt.cache.c5dn_optional_actual_rx_ms=0u;
    rt.cache.c5dn_targets_rx_ms=0u;
  };
  // One APP session-reset effect for START, STOP, controller-loss,
  // controller return and orphaned authority. Preserve the status callback
  // between scope retirement and receipt-phase reset.
  const auto reset_reference_app=[&]() {
    app_transition(static_cast<uint8_t>(read_transaction::AppEvent::ResetScope),0u,0u,0u,rt.refresh.native_app_masks,rt.refresh.native_app_times,rt.refresh.native_app_phase,rt.refresh.native_app_flags,rt.refresh.main01_m6_app_page_ms);
    LifecycleCoordinator::revoke_reference_paged(rt.transactions,paged_status);
    app_transition(static_cast<uint8_t>(read_transaction::AppEvent::ResetReceipt),0u,0u,0u,rt.refresh.native_app_masks,rt.refresh.native_app_times,rt.refresh.native_app_phase,rt.refresh.native_app_flags,rt.refresh.main01_m6_app_page_ms);
  };
  if (event_code==1) {
    m04f_revoke_passive_freshness();
    LifecycleCoordinator::revoke_reference_join_witness(rt.session);
    rt.session.main01_m6_last_cause=0;
    rt.session.s92_recovery_runtime_epoch=0;
    rt.session.main01_native_accepted_epoch=0;
    reset_reference_app();
    rt.session.main01_native_sync_needed=false;
    // Repeated manual START is a NEW authorization epoch. Never
    // borrow a prior four-page CURRENT request or partial ACK mask.
    ::thermia_clean::core_helpers::native_current_refresh_reset(true, rt.refresh.main01_m6_refresh_active, rt.refresh.main01_m6_refresh_epoch, rt.refresh.main01_m6_refresh_ack_mask, rt.refresh.main01_m6_refresh_base_generation, rt.refresh.main01_m6_refresh_attempts, rt.refresh.main01_m6_refresh_last_tx_ms);
    m04c_revoke_read_intents();
    rt.session.main01_cm930_cold_preversion_received=0;
    rt.refresh.main01_m3_refresh_armed_ms=0;
    rt.refresh.main01_m3_refresh_session_epoch=0;
    rt.session.c5bg_04ba_to_085f_epoch=0;
    rt.session.main01_m6_session_epoch=rt.session.write_arm_ms;
    LifecycleCoordinator::revoke_reference_followup(rt.session);
    // An ESP manual START on a busy controller is RETAINED, not
    // evidence of a controller restart or accepted DCM cold join.
    rt.session.c5ag_origin=(rt.session.write_stage==40)?1u:0u;
    rt.session.c5ag_controller_init_start=0u;
    next=Machine::reference(old,rt.session.write_stage==40?Event::start_retained:Event::start_cold);
  } else if (event_code==2 || event_code==6 || event_code==3) {
    // One queued native authority-retirement path. Controller loss retains
    // the existing cold-return origin and distinct refresh reset ordering.
    // The synchronous physical STOP/controller-loss fence still runs first.
    const bool lost=event_code==3;
    m04f_revoke_passive_freshness();
    LifecycleCoordinator::revoke_reference_join_witness(rt.session);
    if(lost){
      rt.session.c5ag_origin=2u;
      rt.session.c5ag_controller_init_start=0u;
    }
    rt.session.main01_m6_last_cause=lost?3:(event_code==2?1:2);
    rt.session.s92_recovery_runtime_epoch=0;
    reset_reference_app();
    rt.session.c5al_arm_epoch=0;
    rt.session.c5al_entry_ack_ms=0; rt.session.c5al_followup_0870_ms=0;
    rt.session.c5al_handoff_epoch=0; rt.session.c5al_used=true;
    rt.session.main01_native_accepted_epoch=0;
    rt.session.main01_native_sync_needed=false;
    if(!lost)rt.session.c5bg_04ba_to_085f_epoch=0;
    rt.session.main01_m6_session_epoch=0;
    LifecycleCoordinator::revoke_reference_followup(rt.session);
    LifecycleCoordinator::revoke_reference_resume<true>(rt.session);
    const auto reset_refresh=[&](){
      ::thermia_clean::core_helpers::native_current_refresh_reset(true, rt.refresh.main01_m6_refresh_active, rt.refresh.main01_m6_refresh_epoch, rt.refresh.main01_m6_refresh_ack_mask, rt.refresh.main01_m6_refresh_base_generation, rt.refresh.main01_m6_refresh_attempts, rt.refresh.main01_m6_refresh_last_tx_ms);
      m04c_revoke_read_intents();
    };
    const auto revoke_current=[&](){
      LifecycleCoordinator::revoke_reference_current(rt.cache,rt.refresh,[](auto& mask,auto& stage,auto& epoch,auto& oldest){
        ::thermia_clean::core_helpers::native_current_receipt_revoke(mask,stage,epoch,oldest);
      });
    };
    if(lost){
      reset_refresh();
      rt.refresh.main01_m3_refresh_armed_ms=0;
      rt.refresh.main01_m3_refresh_session_epoch=0;
    }
    rt.session.write_config_synced=false;
    rt.cache.write_page_cache_valid=false;
    rt.cache.write_page_cache_ms=0;
    rt.cache.native_rx_page_valid[0]=false;
    rt.cache.native_rx_page_ms[0]=0;
    if(!lost)revoke_current();
    LifecycleCoordinator::revoke_reference_identity(rt.session);
    rt.session.main01_cm930_cold_preversion_received=0;
    if(lost){
      rt.refresh.write_refresh_request_ms=0;
      revoke_current();
    }else{
      rt.refresh.main01_m3_refresh_armed_ms=0;
      rt.refresh.main01_m3_refresh_session_epoch=0;
      rt.session.main01_m7_0662_arm_ms=0;
      rt.session.main01_m7_0662_arm_epoch=0;
      reset_refresh();
    }
    next=Machine::reference(old,lost?Event::controller_lost:Event::stop);
  } else if (event_code==7) {
    if (active && rt.session.write_stage==2 && rt.session.write_silence_seen && rt.session.write_boot_ms) {
      m04f_revoke_passive_freshness();
      rt.session.main01_m6_last_cause=0;
      // The first controller-return ADU starts a new owned epoch;
      // old resume proof remains invalid until fresh native export.
      rt.session.main01_m6_session_epoch=rt.session.write_arm_ms;
      LifecycleCoordinator::revoke_reference_join_witness(rt.session);
      rt.session.write_resume_armed=false;
    reset_reference_app();
      rt.session.write_resume_started=false;
      rt.session.write_resume_done=false;
      rt.session.write_hot_rejoin_export_complete=false;
      rt.session.write_hot_rejoin_complete_ms=0;
      next=Machine::reference(old,Event::start_cold);
    }
  } else if (event_code==4) {
    // A native export path must precede any transport qualification.
    // 0848/count23 ACK plus self-served 0708 was insufficient in
    // FIX19 LIVE warm-retained; no firmware RX, read or FC16 is proof
    // of controller Online *application* acceptance.
    const bool full_export =
      (rt.session.write_tx_used && rt.session.native_startup_ack_used[31] &&
       rt.session.write_runtime_enter_ms!=0) ||
      (rt.session.write_hot_rejoin_export_complete &&
       rt.session.write_hot_rejoin_complete_ms!=0 &&
       rt.session.write_hot_rejoin_complete_ms>=rt.session.write_arm_ms) ||
      (rt.session.write_resume_started && rt.session.write_resume_done &&
       rt.session.write_resume_pages_acked>=22) ||
      (rt.session.c5al_handoff_epoch!=0 &&
       rt.session.c5al_handoff_epoch==rt.session.write_arm_ms &&
       rt.session.c5al_followup_0870_ms!=0 &&
       ((now-rt.session.c5al_followup_0870_ms)<=15000UL ||
        rt.session.main01_native_accepted_epoch==rt.session.write_arm_ms));
    // C5CE: controller-request/real-reply transport proof; NO claim
    // about Thermia Online/cloud, version, CM930 profile or H/D/C/M.
    const bool retained_transport =
      rt.session.c5bo_auto_rejoin_attempted && rt.session.s92_rejoin_approved &&
      (rt.session.c5bx_setup_fc16_seen==rt.session.c5cl_setup_entry_baseline ||
       (rt.session.c5cr_mixed_retained_epoch!=0u && rt.session.c5cr_mixed_retained_epoch==rt.session.write_arm_ms && rt.session.c5bo_auto_rejoin_attempted) ||
       (rt.session.w2r33_trial_used && rt.session.w2r33_trial_0884_sent &&
        rt.session.w2r33_trial_epoch==rt.session.write_arm_ms &&
        rt.session.c5cg_first_0884_ack_epoch==rt.session.write_arm_ms &&
        // W2R34: same physical one-or-two 085F witness as S92;
        // event4 still requires actual INFO receipts and a SECOND
        // controller-offered, physically ACKed 0884.
        rt.session.c5an_oem_085f_first_ack_used &&
        rt.session.write_runtime_085f_acked>=1u &&
        rt.session.write_runtime_085f_acked<=2u &&
        rt.session.c5bx_setup_fc16_seen>=rt.session.w2r33_trial_setup_base &&
        (rt.session.c5bx_setup_fc16_seen-rt.session.w2r33_trial_setup_base)<=2u)) && !rt.session.write_tx_used &&
      !rt.session.write_resume_started &&
      // C5CX: M6 and the physical followup responder must agree
      // on both ALREADY GUARDED controller-authored first-ACK roles.
      (rt.session.c5aw_runtime_first_ack_used ||
       (rt.session.c5cg_first_0884_ack_epoch!=0u &&
        rt.session.c5cg_first_0884_ack_epoch==rt.session.write_arm_ms)) &&
      rt.session.c5av_first_join_read_used &&
      (rt.session.c5ax_info_acked_mask&0x03u)==0x03u &&
      rt.session.c5ce_retained_0884_ack_epoch==rt.session.write_arm_ms &&
      rt.session.write_runtime_fc16_ack_count>=4 &&
      rt.session.write_runtime_0708_reply_count>=1 &&
      rt.session.main01_m6_session_state==2;
    if (active && owned && integrity && runtime && (full_export || retained_transport)) {
      rt.session.main01_native_accepted_epoch=rt.session.write_arm_ms;
      runtime_active(true);
      if (retained_transport) ESP_LOGE("main01_m6",
        "[C5CE] RETAINED_TRANSPORT_QUALIFIED firstFC16_0708_info_0884=1 CACHE_NOT_ASSUMED DE_LOW");
      rt.session.main01_native_sync_needed=!fresh;
      Machine::Evidence evidence{};evidence.accepted=true;evidence.fresh=fresh;
      next=Machine::reference(old,Event::qualify,evidence);
    }
  } else if (event_code==5 || event_code==8) {
    // FIX27: bounded manual native CM930 source read requests.
    // CAL10: there is deliberately NO timer expiry of an UNSENT
    // OEM read request. Its request bits remain pending until actual
    // owner-ACKed receipt, explicit cancellation or session loss.
    // Physical reads remain bounded to 60s / 48 polls after first TX.
    if (rt.refresh.native_app_times[1] &&
        (!active || rt.session.write_arm_ms==0 ||
         rt.refresh.native_app_times[3]!=rt.session.write_arm_ms ||
         rt.refresh.native_app_times[0]!=rt.session.write_arm_ms ||
         rt.session.main01_m6_session_epoch!=rt.session.write_arm_ms ||
         rt.session.main01_native_accepted_epoch!=rt.session.write_arm_ms)) {
      app_transition(20u /* CONSUME_ARM */,0u,0u,0u,rt.refresh.native_app_masks,rt.refresh.native_app_times,rt.refresh.native_app_phase,rt.refresh.native_app_flags,rt.refresh.main01_m6_app_page_ms);
      ESP_LOGW("main01_m6","[CAL10] APP_PENDING_CANCELLED_EPOCH_CHANGE / NO TX");
    }
    if (rt.refresh.native_app_flags[0] &&
        (!active || !owned || !integrity ||
         rt.refresh.native_app_times[3]!=rt.session.write_arm_ms ||
         !rt.refresh.native_app_times[2] ||
         (now-rt.refresh.native_app_times[2])>60000UL ||
         rt.refresh.native_app_phase[1]>=48 ||
         rt.refresh.native_app_masks[2]==0)) {
      app_transition(3u /* STOP_TX */,0u,0u,0u,rt.refresh.native_app_masks,rt.refresh.native_app_times,rt.refresh.native_app_phase,rt.refresh.native_app_flags,rt.refresh.main01_m6_app_page_ms);
      // MAIN04-D: request TX is now OFF, but genuine FC16 receipts
      // can still arrive during the separate finite 240s window.
      ESP_LOGW("main01_m6","[MAIN04-D] APP_READ_TX_LEASE_CLOSED max60sOr48Polls=1 passiveReceiptWindow240s=1 noNewTX=1");
    }
    // DEV023: paged-only state must not leak into a later Service read.
    if (rt.transactions.w104_paged_active && (!active || !owned || !integrity ||
        rt.session.w2r36_abort_latched || rt.refresh.native_app_times[3]!=rt.session.write_arm_ms ||
        (!rt.refresh.native_app_flags[0] && !rt.refresh.native_app_times[1]) ||
        (rt.refresh.native_app_times[1] && uint32_t(now-rt.refresh.native_app_times[1])>60000u))) {
      const bool complete=rt.refresh.native_app_masks[2]==0u && rt.refresh.native_app_phase[0]==2u;
      rt.transactions.w104_paged_active=false;
      rt.transactions.w104_paged_batch_mask=0u; rt.transactions.w104_paged_batch_started_ms=0u;
      app_transition(3u /* STOP_TX */,0u,0u,0u,rt.refresh.native_app_masks,rt.refresh.native_app_times,rt.refresh.native_app_phase,rt.refresh.native_app_flags,rt.refresh.main01_m6_app_page_ms);
      if(!complete && active && owned) {
        app_transition(19u /* PAGED_INCOMPLETE (same transition) */,0u,0u,0u,rt.refresh.native_app_masks,rt.refresh.native_app_times,rt.refresh.native_app_phase,rt.refresh.native_app_flags,rt.refresh.main01_m6_app_page_ms);
        rt.refresh.main01_refresh_last_result="PAGED INCOMPLETE / no retry";
        paged_status("INCOMPLETE / lease closed or integrity changed / NO RETRY");
      }
    }
    // MAIN04-D: once the original 60s/48-poll TX lease has ended,
    // any still outstanding *physically requested* page may be
    // confirmed passively up to 240s after the first sent request.
    // Expiry is a terminal result for this generation, never a
    // request to retransmit or a reason to discard existing HA cache.
    if (::thermia_clean::SessionPolicy::d_receipt_expired(
          rt.refresh.native_app_phase[0],
          rt.refresh.native_app_times[3],rt.session.write_arm_ms,
          rt.refresh.native_app_times[2],now)) {
      app_transition(25u /* RECEIPT_EXPIRED */,0u,0u,0u,rt.refresh.native_app_masks,rt.refresh.native_app_times,rt.refresh.native_app_phase,rt.refresh.native_app_flags,rt.refresh.main01_m6_app_page_ms);
      app_transition(3u /* STOP_TX */,0u,0u,0u,rt.refresh.native_app_masks,rt.refresh.native_app_times,rt.refresh.native_app_phase,rt.refresh.native_app_flags,rt.refresh.main01_m6_app_page_ms);
      ESP_LOGW("main01_m6",
        "[MAIN04-D] APP_READ_PASSIVE_RECEIPT_EXPIRED pending=%u requested=%u actualOwnedOnly=1 noRetry=1",
        unsigned(__builtin_popcountll(rt.refresh.native_app_masks[2])),
        unsigned(__builtin_popcountll(rt.refresh.native_app_masks[0])));
    }
    // MAIN03-C2: display cache age is not a fresh CM930 request.
    // Maintain the original receipt-cleared request bitmap here;
    // data quality is assessed by m6s_oldest_ms and the HA sensors.
    if (active && owned &&
        rt.refresh.native_app_times[0]==rt.session.write_arm_ms &&
        rt.refresh.main01_m6_app_page_ms.size()==39) {
      app_transition(16u /* RECONCILE_PENDING */,0u,0u,0u,rt.refresh.native_app_masks,rt.refresh.native_app_times,rt.refresh.native_app_phase,rt.refresh.native_app_flags,rt.refresh.main01_m6_app_page_ms);
    }
    // Single reconciliation path: page freshness may expire, STOP
    // always wins, recovery stays distinct from ESP reboot.
    if (!active) {
      // FIX14: some legacy watchdog/guard exits stop directly without
      // calling event 6. Revoke only once (or on a stale credential)
      // so a later manual START cannot inherit an old session/cache.
      const bool stale_authority=rt.session.main01_native_accepted_epoch!=0 ||
        rt.session.main01_m6_session_epoch!=0 ||
        rt.cache.write_page_cache_valid || rt.session.write_config_synced ||
        rt.session.main01_cm930_shadow_epoch!=0 ||
        rt.cache.native_current_page_rx_ms[0]!=0 || rt.cache.native_current_page_rx_ms[1]!=0 ||
        rt.cache.native_current_page_rx_ms[2]!=0 || rt.cache.native_current_page_rx_ms[3]!=0 ||
        rt.refresh.m6s_epoch!=0 || rt.refresh.m6s_oldest_ms!=0 || rt.refresh.m6s_stage_mask!=0 ||
        rt.refresh.m6s_stage_epoch!=0 ||
        rt.refresh.main01_m3_refresh_armed_ms!=0 ||
        // FIX34: an orphaned CM930 package ledger or explicit FC03
        // cycle is still live authority even after another legacy
        // stop path has already cleared the native session token.
        rt.refresh.native_app_times[0]!=0 ||
        rt.refresh.native_app_masks[0]!=0 ||
        rt.refresh.native_app_masks[1]!=0 ||
        rt.refresh.native_app_masks[2]!=0 ||
        rt.refresh.native_app_times[1]!=0 ||
        rt.refresh.native_app_flags[0] ||
        rt.refresh.native_app_times[3]!=0 ||
        rt.refresh.main01_m6_refresh_active ||
        rt.refresh.main01_m6_refresh_epoch!=0 ||
        rt.refresh.main01_m6_refresh_ack_mask!=0 ||
        ::thermia_clean::SessionPolicy::c_orphaned_session_reads(
          rt.refresh.c5dk_auto_current_pending_kind!=0u,
          rt.refresh.main04b_retry_pending_kind!=0u,
          rt.refresh.main04b_auto_inflight_kind!=0u,
          rt.calendar.c5ds_cal_auto_waiting) ||
        rt.refresh.main01_m3_refresh_session_epoch!=0 ||
        rt.session.s92_rejoin_approved ||
        rt.session.s92_recovery_runtime_epoch!=0;
      if (stale_authority) {
        m04f_revoke_passive_freshness();
        rt.session.main01_native_accepted_epoch=0;
    reset_reference_app();
        // FIX34: expire the orphaned ownership timestamp and all
        // per-page receipts in the same fail-closed stop pass.
        // Passive traffic must not resurrect them.
        app_transition(36u /* CLEAR_PAGE_STAMPS */,0u,0u,0u,rt.refresh.native_app_masks,rt.refresh.native_app_times,rt.refresh.native_app_phase,rt.refresh.native_app_flags,rt.refresh.main01_m6_app_page_ms);
        rt.session.main01_native_sync_needed=false;
        rt.session.main01_m6_session_epoch=0;
        rt.session.s92_recovery_runtime_epoch=0;
        // Revoke retained/export proof in the same STOP or controller-loss epoch.
        LifecycleCoordinator::revoke_reference_resume<true>(rt.session);
        rt.session.write_config_synced=false;
        rt.cache.write_page_cache_valid=false;
        rt.cache.write_page_cache_ms=0;
        rt.cache.native_rx_page_valid[0]=false;
        rt.cache.native_rx_page_ms[0]=0;
        LifecycleCoordinator::revoke_reference_current(rt.cache,rt.refresh,[](auto& mask,auto& stage,auto& epoch,auto& oldest){
      ::thermia_clean::core_helpers::native_current_receipt_revoke(mask,stage,epoch,oldest);
    });
        LifecycleCoordinator::revoke_reference_identity(rt.session);
        rt.refresh.main01_m3_refresh_armed_ms=0;
        rt.refresh.main01_m3_refresh_session_epoch=0;
        rt.session.main01_m7_0662_arm_ms=0;
        rt.session.main01_m7_0662_arm_epoch=0;
        ::thermia_clean::core_helpers::native_current_refresh_reset(true, rt.refresh.main01_m6_refresh_active, rt.refresh.main01_m6_refresh_epoch, rt.refresh.main01_m6_refresh_ack_mask, rt.refresh.main01_m6_refresh_base_generation, rt.refresh.main01_m6_refresh_attempts, rt.refresh.main01_m6_refresh_last_tx_ms);
        // MAIN04-C: legacy/nonmanual stops revoke the same
        // unsent auto CURRENT, incomplete retry and calendar tokens.
        m04c_revoke_read_intents();
        // FIX34: no dormant manual FC03 cycle can survive a
        // nonmanual session termination.
        app_transition(26u /* REVOKE_ARM */,0u,0u,0u,rt.refresh.native_app_masks,rt.refresh.native_app_times,rt.refresh.native_app_phase,rt.refresh.native_app_flags,rt.refresh.main01_m6_app_page_ms);
        rt.refresh.main01_m3_refresh_session_epoch=0;
        rt.session.main01_cm930_cold_preversion_received=0;
        rt.refresh.write_refresh_request_ms=0;
        rt.refresh.write_delayed_refresh_pending=false;
        ESP_LOGE("thermia_write","\033[38;5;130m[FIX14] STOP_REVOKE session/cache/FC03 after nonmanual loss NO_TX DE_LOW\033[0m");
      }
      // FIX39 R1: ESP boot deliberately starts with stage99,
      // but is NOT an ABORT. Only a prior native lifecycle or an
      // explicit stop may project ABORTED. Preserve fail-closed RX.
    }
    Machine::Evidence evidence{};
    evidence.active=active;
    evidence.recovery=rt.session.write_recovery_in_progress;
    evidence.cold_wait=rt.session.write_stage==1 || rt.session.write_stage==2;
    evidence.runtime_stage=rt.session.write_stage==40;
    evidence.accepted=accepted;evidence.fresh=fresh;
    evidence.resuming=rt.session.write_resume_started ||
      rt.session.write_hot_rejoin_in_progress || rt.session.write_hot_rejoin_wait_runtime;
    evidence.terminal_stage=rt.session.write_stage==99;
    evidence.prior_lifecycle=rt.session.main01_m6_transition_count>0;
    next=Machine::reference(old,Event::reconcile,evidence);
    // Keep ownership retirement separate from the phase decision.
    if(active && !evidence.recovery && !evidence.cold_wait && evidence.runtime_stage){
      if(accepted)rt.session.main01_native_sync_needed=!fresh;
      else if(rt.session.main01_native_accepted_epoch!=0){
        rt.session.main01_native_accepted_epoch=0;
        rt.session.main01_native_sync_needed=true;
      }
    }
  }
  if (next!=old) {
    rt.session.main01_m6_session_state=next;
    rt.session.main01_m6_transition_count++;
    ESP_LOGE("thermia_write","\033[38;5;130m[FIX18] SESSION event=%d old=%u next=%u manualEpoch=%u acceptedOwner=%u integrity=%u profile=%u fresh=%u totalPhysicalTX=%u\033[0m",
      event_code,unsigned(old),unsigned(next),unsigned(owned),
      unsigned(accepted),unsigned(integrity),unsigned(profile),
      unsigned(fresh),unsigned(rt.session.main01_m6_physical_tx_total));
  }
}
// The existing idle XTR recovery transition (C5BN/C5BU) now lives next to
// retained admission and Universal recovery. Caller supplies the original HA
// actions; no new state, timers, owner grant or physical transmission here.
// Return true whenever the reference watchdog's idle branch consumed this tick.
template<class Runtime,class Route,class GapArmed,class GapOff,class Start,
         class Transition,class ColdStatus,class Status,class StageText,
         class LastEvent,class DirectionOff,class ActivePublish>
inline bool reference_idle_recovery(Runtime& rt,Route&& route_admitted,
    GapArmed&& gap_armed,GapOff&& gap_off,Start&& start,Transition&& transition,
    ColdStatus&& cold_status,Status&& status,StageText&& stage_text,
    LastEvent&& last_event,DirectionOff&& direction_off,ActivePublish&& active_publish) {
  auto& s=rt.session;auto& t=rt.transport;auto& tr=rt.transactions;
  auto& r=rt.refresh;
  if(s.write_active)return false;
  const uint32_t idle_now=::esphome::millis(),idle_last=t.thermia_last_valid_frame_ms;
  const uint32_t last_controller=t.thermia_last_s02_ms;
  const bool passive_boot=s.c5ag_origin==0u&&s.main01_m6_session_state==0u;
  const bool retained_idle=s.main01_m6_session_state==7u&&
    (s.c5ag_origin==5u||s.c5ag_origin==1u||s.c5ag_origin==0u);
  const bool controller_before_loss=idle_last!=0u&&last_controller!=0u&&
    uint32_t(idle_last-last_controller)<=5000u;
  const bool controller_gap=last_controller!=0u&&
    uint32_t(idle_now-last_controller)>=5000u&&t.thermia_valid_frame_count>0;
  if(controller_gap)s.c5bu_controller_gap_seen=true;
  const bool complete_bus_loss=controller_before_loss&&SessionLifecycle::deadline(idle_now,idle_last,5000u,true);
  const bool controller_only_loss=s.c5bu_controller_gap_seen&&controller_gap&&!complete_bus_loss&&
    ((s.svc16_auto_cold_armed&&!s.w2r36_abort_latched&&!s.svc32_peer_latched)||
     (gap_armed()&&s.w2r52_controller_gap_arm_ms!=0u));
  const bool semantic_idle=tr.write_write_state==0&&!tr.write_pending_valid&&
    tr.write_dirty_mask==0&&!r.write_delayed_refresh_pending&&
    tr.native_transaction_state[0]==0&&rt.calendar.native_calendar_read_state==0&&
    tr.native_cfg_cooling_dirty_mask==0&&!r.main01_m6_refresh_active&&!r.native_app_flags[0];
  const bool route_ready=route_admitted()&&!s.w2r36_abort_latched&&!s.svc32_peer_latched;
  const auto cause=SessionPolicy::reference_loss(complete_bus_loss,controller_only_loss);
  const auto decision=LifecycleCoordinator::recovery_entry(cause,!s.c5ai_rearm_used,
    route_ready&&(passive_boot||retained_idle)&&(s.write_stage==0||s.write_stage==99)&&
      semantic_idle&&!s.s92_rejoin_approved&&s.main01_native_accepted_epoch==0);
  if(decision!=LifecycleCoordinator::EntryDecision::ready)return true;
  // Consume the opportunity before the existing S92 start, never after it.
  s.c5ai_rearm_used=true;
  if(controller_only_loss)gap_off();
  start();
  if(controller_only_loss&&s.write_active&&s.write_stage==40&&s.main01_native_accepted_epoch==0){
    s.write_stage=1;s.write_silence_seen=true;s.s92_rejoin_approved=false;
    ESP_LOGE("thermia_write","[C5BU] CONTROLLER_02_GAP_COLD_WAIT / ROOM_SENSOR_TRAFFIC_ALLOWED / NO TX DE_LOW");
  }
  if(s.write_active&&s.write_stage==1&&s.write_silence_seen){
    s.s92_rejoin_approved=false;
    LifecycleCoordinator::reference_begin_recovery(s);
    s.c5bu_controller_gap_seen=controller_only_loss;
    transition(3);
    s.svc32_auto_episode=true;
    cold_status("DEV032 / observed outage / waiting qualified controller offer / no TX");
    status("C5BN / AUTO WP RESTART OBSERVED / C5AR COLD WAIT / NO TX");
    stage_text("stage 1 / automatic controller boot return / DE LOW");
    last_event("C5BN valid controller 0x02 preceded >=5s complete bus loss; wait boot return and exact guarded cold R1");
    ESP_LOGE("thermia_write","\033[31m[C5BN] AUTO_CONTROLLER_COLD_WAIT silence=%ums s02BeforeLoss=1 stage1=1 NO_TX DE_LOW\033[0m",
             unsigned(idle_now-idle_last));
  }else{
    direction_off();
    s.write_active=false;s.write_stage=99;s.s92_rejoin_approved=false;
    active_publish(false);
    status("C5BN / AUTO COLD START REFUSED / RX ONLY");
    ESP_LOGE("thermia_write","\033[38;5;130m[C5BN] AUTO_COLD_START_REFUSED noRearmThisEpisode=1 DE_LOW\033[0m");
  }
  return true;
}
// Existing W2R36 retained continuation and loss token transitions. The
// asynchronous start action is a request, never proof of ownership.
template<class Runtime,class Route,class Start,class ColdStatus>
inline void reference_retained_tick(Runtime& rt,Route&& route_admitted,
                                   Start&& start,ColdStatus&& cold_status){
  auto& s=rt.session;auto& r=rt.refresh;
  const uint32_t now=::esphome::millis(),candidate=s.w2r36_auto_candidate_epoch;
  if(!s.w2r36_abort_latched&&candidate!=0u&&s.w2r36_auto_attempt_epoch!=candidate){
    const bool same=s.write_active&&s.write_stage==40&&s.write_arm_ms==candidate&&
      s.c5cd_auto_entry_epoch==candidate&&s.main01_m6_session_epoch==candidate&&
      s.c5bo_auto_rejoin_attempted&&s.s92_rejoin_approved&&
      s.main01_native_accepted_epoch==0u&&s.main01_m6_session_state==2u;
    const bool window=now>=candidate&&(now-candidate)<45000UL;
    if(same&&window&&!s.w2r33_trial_used){
      s.w2r36_auto_attempt_epoch=candidate;
      start();
      ESP_LOGE("thermia_write","[W2R36] AUTO_NATIVE_ARM_REQUEST epoch=%u / S92_SCOPE_ONLY / NO_PARAM_WRITES",unsigned(candidate));
    }else if(!window||!s.write_active||s.write_stage==99||
             s.main01_m6_session_state==7u||s.w2r33_trial_used){
      s.w2r36_auto_attempt_epoch=candidate;
      ESP_LOGE("thermia_write","[W2R36] AUTO_NATIVE_CANDIDATE_EXPIRED epoch=%u / NO_TX",unsigned(candidate));
    }
  }
  // An accepted CURRENT snapshot in the same epoch is required. Do not
  // substitute the Universal transport-qualified bit or a single ACK.
  if(!s.w2r36_abort_latched&&s.write_active&&s.write_stage==40&&
     s.main01_m6_session_state==5u&&s.write_arm_ms!=0u&&
     s.main01_native_accepted_epoch==s.write_arm_ms&&r.m6s_epoch==s.write_arm_ms&&
     r.m6s_generation!=0u&&s.w2r36_confirmed_epoch!=s.write_arm_ms){
    s.w2r36_confirmed_epoch=s.write_arm_ms;
    if(route_admitted()&&!s.svc16_auto_cold_armed&&
       (s.write_recovery_success_count>0u||s.svc32_offer_epoch==s.write_arm_ms)&&
       !s.w2r36_abort_latched&&!s.svc32_peer_latched){
      s.svc16_auto_cold_armed=true;s.svc32_auto_episode=false;
      cold_status("COMPLETE / POSITIVE / M6=5 CURRENT 4/4 accepted / AUTO READY next controller restart");
      ESP_LOGW("thermia_write","[SVC17] AUTO_COLD_REARM_QUALIFIED M6=5 CURRENT4=1 acceptedEpoch=1 noTX=1");
    }
    ESP_LOGI("thermia_write","[W2R36] NATIVE_OWNER_CONFIRMED epoch=%u CURRENT4=1",unsigned(s.write_arm_ms));
  }
  if(!s.w2r36_abort_latched&&!s.write_active&&s.main01_m6_session_state==7u&&
     s.w2r36_confirmed_epoch!=0u&&s.write_stage==99&&!s.s92_rejoin_approved){
    s.w2r36_confirmed_epoch=0u;s.w2r33_trial_used=false;
    s.w2r33_trial_epoch=0u;s.w2r33_trial_0884_sent=false;
    s.w2r36_auto_candidate_epoch=0u;s.w2r36_auto_attempt_epoch=0u;
    s.w2r36_rearm_once=true;s.c5bo_auto_rejoin_attempted=false;
    ESP_LOGW("thermia_write","[W2R36] NATIVE_LOST_REARMED / ONLY_NEW_PASSIVE_C5DE / NO_TX");
  }
}
// The same active reference controller-loss transition that was previously
// included in the macro watchdog. No new epoch rule, TX or authorization.
// The boolean reports that the original tick returned early.
template<class T> decltype(auto) legacy_recovery_object(T& v){
  if constexpr(std::is_pointer_v<T>)return *v;else return (v);
}
template<class B,class Stop>
inline bool reference_active_loss(B& refs,uint32_t now,uint32_t last,Stop&& m6_revoke_stop){
// ===============================================================
// Thermia Write CONTROLLED CHANGE:
// Qualified retained stage40 -> existing fresh-session stage1 after
// >=5 s COMPLETE valid-bus silence. This block itself NEVER transmits.
// ===============================================================
// W2R52: true controller-only gap can occur while 0x0A continues.
// The ORIGINAL complete-bus-loss >=5s branch remains unchanged.
// Revoke stale owner even without an experiment arm; execute the
// original cold-return path only after explicit one-shot enable.
const bool w52_controller_only_gap=
  refs.write_stage==40 && refs.write_active &&
  refs.main01_m6_session_state==5u &&
  refs.write_arm_ms!=0u &&
  refs.main01_native_accepted_epoch==refs.write_arm_ms &&
  refs.native_stamp_since_floor(refs.thermia_last_s02_ms,refs.native_session_order_floor,now) &&
  (uint32_t)(now-refs.thermia_last_s02_ms)>=5000UL &&
  refs.thermia_last_s0a_ms!=0u &&
  (uint32_t)(now-refs.thermia_last_s0a_ms)<5000UL &&
  last!=0u && (uint32_t)(now-last)<5000UL &&
  refs.write_runtime_last_service_ms!=0u &&
  (uint32_t)(now-refs.write_runtime_last_service_ms)>=5000UL;
if (w52_controller_only_gap &&
    !((refs.svc16_auto_cold_armed && !refs.w2r36_abort_latched && !refs.svc32_peer_latched) ||
      (legacy_recovery_object(refs.w2r52_controller_gap_one_shot).state && refs.w2r52_controller_gap_arm_ms!=0u))) {
  // No new physical recovery path is authorized: stale owner and
  // cache must fail CLOSED immediately, leaving ordinary passive
  // RX and existing user manual rejoin available.
  m6_revoke_stop();
  legacy_recovery_object(refs.thermia_write_active).publish_state(false);
  legacy_recovery_object(refs.thermia_write_runtime_active_sensor).publish_state(false);
  legacy_recovery_object(refs.thermia_write_status).publish_state("W2R52 / CONTROLLER 0x02 LOST / RX ONLY / ONE-SHOT NOT ARMED");
  legacy_recovery_object(refs.thermia_write_stage_text).publish_state("stage 99 / controller-only gap / DE LOW");
  legacy_recovery_object(refs.thermia_write_last_event).publish_state("0x02 and native DCM absent >=5s with room sensor active; owner revoked; no new TX");
  ESP_LOGE("thermia_write","\033[31m[W2R52] CONTROLLER_ONLY_GAP_OWNER_REVOKED no0x02=1 nativeIdle5s=1 room0AAlive=1 NO_TX DE_LOW\033[0m");
  return true;
}
const auto cause=SessionPolicy::reference_loss(
    last&&SessionLifecycle::deadline(now,last,5000u,true),w52_controller_only_gap);
if (refs.write_stage==40 && last && cause!=SessionPolicy::RecoveryCause::none) {
  const uint8_t ws=refs.write_write_state;
  const bool runtime_qualified=
    ::thermia_clean::SessionPolicy::a_runtime_receipts(
      refs.write_runtime_fc16_ack_count,refs.write_runtime_0708_reply_count);
  // FIX31: ws=8 is *only* recoverable when it is the existing
  // manually armed four-CURRENT read; real setting transactions
  // still fail closed. Revoke that obsolete request before cold
  // controller return, with no physical TX or automatic retry.
  const bool read_only_refresh=ws==8 &&
    refs.main01_m6_refresh_active &&
    refs.main01_m6_refresh_epoch==refs.write_arm_ms &&
    refs.write_arm_ms!=0 && !refs.write_pending_valid &&
    refs.write_dirty_mask==0 && !refs.write_delayed_refresh_pending &&
    0u==0 && refs.native_cfg_cooling_dirty_mask==0 &&
    !false && !false &&
    refs.native_transaction_state[0]==0 && 0u==0 &&
    0u==0 && refs.native_calendar_read_state==0;
  const bool semantic_idle=(ws==0 || ws==4 || read_only_refresh);

  const auto decision=LifecycleCoordinator::recovery_entry(cause,!refs.write_recovery_attempted,semantic_idle);
  if (decision==LifecycleCoordinator::EntryDecision::exhausted) {
    m6_revoke_stop();
    legacy_recovery_object(refs.thermia_write_active).publish_state(false);
    legacy_recovery_object(refs.thermia_write_runtime_active_sensor).publish_state(false);
    legacy_recovery_object(refs.thermia_write_status).publish_state("COMPLETE / INCONCLUSIVE / second bus-loss event outside Thermia Write scope");
    legacy_recovery_object(refs.thermia_write_stage_text).publish_state("stage 99 / stopped / DE LOW");
    legacy_recovery_object(refs.thermia_write_last_event).publish_state("second >=5 s silence; no second recovery attempt permitted");
    ESP_LOGE("thermia_write","\033[31m[WRITE] ===== SECOND_BUS_LOSS_STOP recoverySuccess=%u TX=0 DE=LOW =====\033[0m",
      unsigned(refs.write_recovery_success_count));
    return true;
  }

  // DCM bus-loss fix:
  // A semantic transaction in progress is still a hard stop.
  // However, an UNQUALIFIED stage-40 runtime is no longer refused
  // after >=5 s complete bus silence. That is exactly the case when
  // the ESP is already running and the Thermia controller is then
  // power-cycled before a native DCM runtime has qualified.
  //
  // In both qualified-idle and unqualified-idle cases, re-enter the
  // same existing stage-1 cold-start path. This block itself sends
  // nothing; DE remains LOW. The later exact 071C/0730 challenge is
  // still protected by the existing A80E=0000 / A80F=0005 guard.
  if (decision!=LifecycleCoordinator::EntryDecision::ready) {
    m6_revoke_stop();
    legacy_recovery_object(refs.thermia_write_active).publish_state(false);
    legacy_recovery_object(refs.thermia_write_runtime_active_sensor).publish_state(false);
    legacy_recovery_object(refs.thermia_write_status).publish_state("COMPLETE / INCONCLUSIVE / bus loss during semantic transaction");
    legacy_recovery_object(refs.thermia_write_stage_text).publish_state("stage 99 / stopped / DE LOW");
    legacy_recovery_object(refs.thermia_write_last_event).publish_state(">=5 s silence while semantic transaction active; recovery refused");
    ESP_LOGE("thermia_write","\033[31m[WRITE] ===== RECOVERY_REFUSED_SEMANTIC runtimeQualified=%u writeState=%u TX=0 DE=LOW =====\033[0m",
      unsigned(runtime_qualified),unsigned(ws));
    return true;
  }

  // FIX31: only cancel the EXPLICIT CURRENT read transaction.
  // The existing cold R1/FC16 fallback remains the sole engine.
  if (read_only_refresh) {
    refs.native_current_refresh_reset(false, refs.main01_m6_refresh_active, refs.main01_m6_refresh_epoch, refs.main01_m6_refresh_ack_mask, refs.main01_m6_refresh_base_generation, refs.main01_m6_refresh_attempts, refs.main01_m6_refresh_last_tx_ms);
    refs.main01_m3_refresh_armed_ms=0;
    refs.main01_m3_refresh_session_epoch=0;
    refs.write_refresh_request_ms=0;
    refs.write_write_state=0;
    refs.main01_refresh_last_result="CANCELLED / BUS LOSS / CONTROLLER RESTART UNCONFIRMED / RX ONLY";
    ESP_LOGE("main01_m6","\033[38;5;130m[FIX31] CURRENT_READ_CANCELLED_ON_CONTROLLER_LOSS noRetry=1 NO_TX DE=LOW\033[0m");
  }
  // W2R52: consume the explicit controller-only experiment arm
  // BEFORE revoking the previous owner; ONE episode, no retries.
  if (w52_controller_only_gap) {
    legacy_recovery_object(refs.w2r52_controller_gap_one_shot).turn_off();
    refs.c5bu_controller_gap_seen=true;
    refs.c5ai_rearm_used=true;
    ESP_LOGE("thermia_write","\033[31m[W2R52] CONTROLLER_ONLY_GAP_TO_EXISTING_COLD_WAIT source=0x02+noNative5s room0AAlive=1 oneShotConsumed=1 NO_TX DE_LOW\033[0m");
  } else refs.c5bu_controller_gap_seen=false;
  // Latch the one-shot recovery before changing state. No TX here.
  legacy_recovery_object(refs.waveshare_rs485_direction).turn_off();
  LifecycleCoordinator::reference_begin_recovery(refs);
  // FIX26: revoke same-tick permissions before queued M6 event3.
  LifecycleCoordinator::revoke_reference_retained(refs);
  refs.main01_native_accepted_epoch=0;
  refs.main01_native_sync_needed=false;
  // Revoke pending APP/CURRENT authority synchronously before event3.
  // Loss has its own existing event order; never replace it with STOP.
  LifecycleCoordinator::reference_read_fence(LifecycleCoordinator::ReferenceFence::controller_loss,
    [&](read_transaction::AppEvent event){
      refs.native_app_transition(static_cast<uint8_t>(event),0u,0u,0u,refs.native_app_masks,refs.native_app_times,refs.native_app_phase,refs.native_app_flags,refs.main01_m6_app_page_ms);
    },
    [&](){LifecycleCoordinator::revoke_reference_paged(refs,[&](const char* status){
      legacy_recovery_object(refs.w104_paged_resync_status).publish_state(status);
    });},
    [&](){refs.main01_m6_session_epoch=0;},
    [&](){refs.native_current_refresh_reset(false, refs.main01_m6_refresh_active, refs.main01_m6_refresh_epoch, refs.main01_m6_refresh_ack_mask, refs.main01_m6_refresh_base_generation, refs.main01_m6_refresh_attempts, refs.main01_m6_refresh_last_tx_ms);},
    [&](){refs.native_read_intents_revoke(refs.c5dk_auto_current_pending_kind, refs.c5dk_auto_current_pending_epoch, refs.c5dk_auto_current_pending_generation, refs.main04b_retry_pending_kind, refs.main04b_retry_pending_epoch, refs.main04b_retry_pending_generation, refs.main04b_auto_inflight_kind, refs.main04b_retry_consumed, refs.c5ds_cal_auto_waiting, refs.c5ds_cal_auto_arm_ms);});
  LifecycleCoordinator::revoke_reference_current(refs,refs.native_current_receipt_revoke);
  legacy_recovery_object(refs.main01_m6_transition).execute(3);
  refs.main01_m3_refresh_armed_ms=0;
  refs.main01_m3_refresh_session_epoch=0;
  refs.main01_m7_0662_arm_ms=0; refs.main01_m7_0662_arm_epoch=0;
  refs.main01_m7_0662_retry_count=0; refs.main01_m7_0662_tail_active=false;
  refs.main01_m7_0662_used=false;
  // MAIN01-M1/M2: a new controller startup is a new receipt epoch.
  // Old version/group evidence must never survive this transition.
  // This is passive bookkeeping; no UART, mailbox or TX operation.
  LifecycleCoordinator::revoke_reference_identity(refs);
  // MAIN01-M4: recovery invalidates both CURRENT-page caches and
  // the previous session's refresh accounting before cold bootstrap.
  LifecycleCoordinator::revoke_reference_config(refs);
  refs.native_rx_page_valid[0]=false;
  refs.native_rx_page_ms[0]=0;
  refs.write_refresh_request_ms=0;
  refs.write_refresh_request_count=0;
  refs.write_refresh_confirmed_count=0;


  refs.native_runtime_0870_token=false;
  refs.native_runtime_0870_token_source=0;

  ESP_LOGE("thermia_write","\033[31m[WRITE] ===== BUS_LOSS_TO_COLD_START runtimeQualified=%u writeState=%u completeBusSilenceAge=%ums controllerOnly=%u TX=0 DE=LOW =====\033[0m",
    unsigned(runtime_qualified),unsigned(ws),unsigned(now-last),unsigned(w52_controller_only_gap));

  // Re-enter the EXISTING fresh-session state machine. For a full
  // bus outage any valid first frame qualifies; for 0x02-only
  // outage W2R52 requires the next VALID CONTROLLER 0x02 frame.
  refs.write_stage=1;
  // Cold controller return invalidates previous write intent before
  // a new native session is even considered.
  refs.w1_curve_armed=false;
  refs.w1_curve_selector_sent=false;
  refs.w1_curve_session_epoch=0u;
  refs.w2_curve_desired_pending=false;
  (void)0;
  refs.w2_curve_page_tx_ms=0u;
  // FIX3: do not dispatch BOOT_RETURN while still in stage 1.
  // Event 7 executes only on the first valid frame at stage 2.
  refs.write_arm_ms=now;
  refs.native_session_order_floor=now;
  refs.svc32_offer_epoch=0u;
  refs.svc32_auto_episode=refs.svc16_auto_cold_armed && !refs.w2r36_abort_latched;
  refs.rc02_cold_geometry=0u;
  LifecycleCoordinator::revoke_reference_identity(refs);
  refs.write_boot_ms=0;
  refs.write_tx_ms=0;
  refs.write_silence_seen=true;
  refs.write_tx_used=false;
  refs.write_first_challenge_crc=0;
  refs.write_challenge_count=0;
  refs.write_post_tx_challenge_count=0;
  refs.write_a80e_known=false;
  refs.write_a80f_known=false;
  refs.write_a80e=0;
  refs.write_a80f=0;

  // Reset ordered fresh-session ACK latches/timestamps. Frame contents,
  // ordering and time guards below remain byte-for-byte unchanged.
  LifecycleCoordinator::reference_reset_startup_receipts(refs);

  // The old controller-session page can NEVER seed a post-reboot write.
  // Configuration controls are also no longer authoritative until a
  // new controller-originated 03E8/count14 page is received.
  LifecycleCoordinator::revoke_reference_config(refs);
  // S92 consolidated fix: this diagnostic cache belongs to the previous
  // session as well. Never report it fresh after a new manual START.
  refs.native_rx_page_valid[0]=false;
  refs.native_rx_page_ms[0]=0;
  refs.native_heating_cache_words[0]=0; refs.native_heating_cache_words[1]=0; refs.native_heating_cache_words[2]=0; refs.native_heating_cache_words[3]=0;
  refs.native_heating_cache_words[4]=0; refs.native_heating_cache_words[5]=0; refs.native_heating_cache_words[6]=0; refs.native_heating_cache_words[7]=0;
  refs.native_heating_cache_words[8]=0; refs.native_heating_cache_words[9]=0; refs.native_heating_cache_words[10]=0; refs.native_heating_cache_words[11]=0;
  refs.native_heating_cache_words[12]=0; refs.native_heating_cache_words[13]=0;
  refs.write_write_state=0;
  refs.write_delayed_refresh_pending=false;
  refs.write_original_value=0;
  refs.write_target_value=0;
  refs.write_requested_target=0; refs.write_write_word_index=0; refs.write_write_register=0x03E8;
  refs.write_write_arm_ms=0;
  refs.write_selector_ms=0;
  refs.write_desired_ms=0;
  refs.write_refresh_request_ms=0;
  // Refresh attempts are session-scoped, not firmware-uptime-scoped.
  // This resets bookkeeping only; physical TX remains behind the
  // existing user-initiated session and S92 TX-owner guards.
  refs.write_refresh_request_count=0;

  refs.write_refresh_confirmed_count=0;


  // Session-scoped diagnostics / qualification must be earned again.
  refs.write_runtime_enter_ms=0;
  refs.write_runtime_last_service_ms=0;
  refs.write_runtime_fc16_ack_count=0;
  refs.write_runtime_0708_reply_count=0;
  refs.write_runtime_unknown_fc16_count=0;
  refs.write_runtime_unknown_fc03_count=0;
  refs.write_runtime_last_ack_ms=0;
  refs.write_runtime_last_ack_start=0;
  refs.write_runtime_last_ack_count=0;
  refs.write_runtime_self_echo_ack_count=0;
  refs.write_runtime_085f_acked=0;
  refs.write_runtime_04a6_acked=0;
  refs.native_alarm_085f_context_ack_count=0;
  refs.native_alarm_085f_no_context_count=0;
  refs.native_alarm_085f_zero_seen_count=0;
  refs.native_alarm_085f_0800_seen_count=0;
  refs.c5af_085f_first_ack_used=false;
  refs.c5af_085f_repeat_count=0;
  refs.c5af_085f_repeat_ms=0;
  refs.c5ae_085f_join_ack_used=false;
  refs.native_config_owned_ack_count=0;
  refs.native_config_no_owner_count=0;
  refs.native_config_autonomous_03e8_count=0;
  refs.native_generic_page_tx_count=0;
  refs.native_generic_build_fail_count=0;
  refs.native_generic_last_page=0;
  refs.native_startup_0662_repeat_count=0;
  refs.native_startup_0662_last_crc=0;
  refs.native_startup_0662_last_ms=0;
  refs.native_startup_0662_release_ack_count=0;
  refs.native_startup_0662_released=false;
  refs.write_soak_15m_passed=false;

  refs.write_fc16_seen=0;
  refs.write_03e8_seen=0;
  refs.write_03fc_seen=0;
  refs.write_0410_seen=0;
  refs.write_042e_seen=0;
  refs.write_same_03e8_after_ack=0;
  refs.write_same_03fc_after_ack=0;
  refs.write_same_0410_after_ack=0;
  refs.write_peer_fc17_count=0;
  refs.write_peer_fc16_ack_count=0;
  refs.write_self_echo_count=0;
  refs.write_self_echo_ack_count=0;
  refs.write_self_echo_03fc_ack_count=0;
  refs.write_self_echo_0410_ack_count=0;

  legacy_recovery_object(refs.thermia_write_runtime_active_sensor).publish_state(false);
  legacy_recovery_object(refs.thermia_write_runtime_fc16_ack_sensor).publish_state(0);
  legacy_recovery_object(refs.thermia_write_runtime_0708_reply_sensor).publish_state(0);




  legacy_recovery_object(refs.thermia_write_write_confirmed_sensor).publish_state(false);

  legacy_recovery_object(refs.thermia_write_status).publish_state("RUNNING / Thermia Write controller power-loss detected / wait boot return");
  legacy_recovery_object(refs.thermia_write_stage_text).publish_state("stage 1 / recovery armed / DE LOW");
  legacy_recovery_object(refs.thermia_write_last_event).publish_state(">=5 s qualified idle bus silence; semantic cache invalidated; NO TX; wait first valid frame");
  ESP_LOGE("thermia_write","\033[31m[WRITE] ===== RECOVERY_ARMED busLastAge=%ums controllerOnly=%u runtimeQualified=1 writeState=%u cacheInvalidated=1 TX=0 DE=LOW =====\033[0m",
    unsigned(now-last),unsigned(w52_controller_only_gap),unsigned(ws));
  return true;
}
  return false;
}
// Retained and page-mask routes retain distinct session state and qualification.
template<class T0,class T1,class T2,class T3,class T4,class T5,class T6,class T7,class T8,class T9,class T10,class T11,class T12,class T13,class T14,class T15,class T16,class T17,class T18,class T19,class T20,class T21,class T22,class T23,class T24,class T25,class T26,class T27>
struct hot_rejoinState {
  T0& c5an_oem_085f_first_ack_used;
  T1& c5bo_peer_native_reply_seen;
  T2& m6s_epoch;
  T3& m6s_generation;
  T4& m6s_oldest_ms;
  T5& main01_m6_session_state;
  T6& main01_native_accepted_epoch;
  T7& native_session_order_floor;
  T8& svc6_hj_epoch;
  T9& svc6_hj_monitoring;
  T10& svc6_hj_start_ms;
  T11& svc6f13_pre085f_07d0_count;
  T12& svc6f13_pre085f_07d0_epoch;
  T13& svc6f5_entry_epoch;
  T14& svc6f5_entry_role;
  T15& thermia_parser_resync_count;
  T16& thermia_rx_buffer_drop_count;
  T17& w2r33_trial_0884_sent;
  T18& write_active;
  T19& write_arm_ms;
  T20& write_drop_baseline;
  T21& write_resync_baseline;
  T22& write_runtime_0708_reply_count;
  T23& write_runtime_085f_acked;
  T24& write_runtime_fc16_ack_count;
  T25& write_runtime_last_ack_ms;
  T26& write_runtime_last_ack_start;
  T27& write_stage;
};
template<class T0,class T1,class T2,class T3,class T4,class T5,class T6,class T7,class T8,class T9,class T10,class T11,class T12,class T13,class T14,class T15,class T16,class T17,class T18,class T19,class T20,class T21,class T22,class T23,class T24,class T25,class T26,class T27>
hot_rejoinState(T0&,T1&,T2&,T3&,T4&,T5&,T6&,T7&,T8&,T9&,T10&,T11&,T12&,T13&,T14&,T15&,T16&,T17&,T18&,T19&,T20&,T21&,T22&,T23&,T24&,T25&,T26&,T27&)->hot_rejoinState<T0,T1,T2,T3,T4,T5,T6,T7,T8,T9,T10,T11,T12,T13,T14,T15,T16,T17,T18,T19,T20,T21,T22,T23,T24,T25,T26,T27>;
template<class T0,class T1,class T2>
struct hot_rejoinActions {
  T0 s92_manual_dcm_abort_press;
  T1 stamp_since_floor;
  T2 svc6_hj_status_publish_state;
};
template<class T0,class T1,class T2>
hot_rejoinActions(T0,T1,T2)->hot_rejoinActions<T0,T1,T2>;
template<class S,class A> inline void hot_rejoin(S s,A a) {
  LifecycleCoordinator::reference_join_tick(s,a);
}
template<class T0,class T1,class T2,class T3,class T4,class T5,class T6,class T7,class T8,class T9,class T10,class T11,class T12,class T13,class T14,class T15,class T16,class T17,class T18,class T19,class T20,class T21,class T22,class T23,class T24,class T25,class T26,class T27,class T28,class T29,class T30,class T31,class T32,class T33,class T34,class T35,class T36,class T37,class T38,class T39,class T40,class T41,class T42,class T43,class T44,class T45,class T46,class T47,class T48,class T49,class T50,class T51,class T52,class T53>
struct retained_admissionState {
  T0& c5ag_origin;
  T1& c5ai_rearm_used;
  T2& c5bo_auto_rejoin_attempted;
  T3& c5bo_peer_native_reply_seen;
  T4& c5bo_peer_reply_baseline;
  T5& c5bx_0708_poll_seen;
  T6& c5bx_runtime_fc16_seen;
  T7& c5bx_setup_fc16_seen;
  T8& c5cd_auto_entry_epoch;
  T9& c5cd_normal_fc16_baseline;
  T10& c5cd_normal_fc16_seen;
  T11& c5cl_setup_entry_baseline;
  T12& c5cl_setup_window_baseline;
  T13& c5cr_mixed_retained_epoch;
  T14& c5cv_export_auto_epoch;
  T15& c5cv_export_last_start;
  T16& c5cv_export_offer_count;
  T17& c5cv_export_repeat_count;
  T18& c5de_alarm_offer_count;
  T19& c5de_last_alarm_offer_ms;
  T20& native_cfg_cooling_dirty_mask;
  T21& main01_m6_refresh_active;
  T22& main01_native_accepted_epoch;
  T23& native_app_flags;
  T24& s92_rejoin_approved;
  T25& s92_rejoin_candidate;
  T26& s92_rejoin_drops_baseline;
  T27& s92_rejoin_fc16_baseline;
  T28& s92_rejoin_frames_baseline;
  T29& s92_rejoin_observed_start_ms;
  T30& s92_rejoin_other_baseline;
  T31& s92_rejoin_rejected;
  T32& s92_rejoin_resync_baseline;
  T33& s92_v5_ambiguous_count;
  T34& s92_v5_crc_shadow_disagreements;
  T35& s92_v5_known_fc16_shape_checked;
  T36& s92_v5_known_fc16_shape_other;
  T37& svc6f5_entry_epoch;
  T38& svc6f5_entry_role;
  T39& thermia_last_s02_ms;
  T40& thermia_last_valid_frame_ms;
  T41& thermia_parser_resync_count;
  T42& thermia_rx_buffer_drop_count;
  T43& thermia_valid_frame_count;
  T44& w2r36_abort_latched;
  T45& w2r36_auto_candidate_epoch;
  T46& w2r36_rearm_once;
  T47& write_active;
  T48& write_arm_ms;
  T49& write_delayed_refresh_pending;
  T50& write_dirty_mask;
  T51& write_pending_valid;
  T52& write_stage;
  T53& write_write_state;
};
template<class T0,class T1,class T2,class T3,class T4,class T5,class T6,class T7,class T8,class T9,class T10,class T11,class T12,class T13,class T14,class T15,class T16,class T17,class T18,class T19,class T20,class T21,class T22,class T23,class T24,class T25,class T26,class T27,class T28,class T29,class T30,class T31,class T32,class T33,class T34,class T35,class T36,class T37,class T38,class T39,class T40,class T41,class T42,class T43,class T44,class T45,class T46,class T47,class T48,class T49,class T50,class T51,class T52,class T53>
retained_admissionState(T0&,T1&,T2&,T3&,T4&,T5&,T6&,T7&,T8&,T9&,T10&,T11&,T12&,T13&,T14&,T15&,T16&,T17&,T18&,T19&,T20&,T21&,T22&,T23&,T24&,T25&,T26&,T27&,T28&,T29&,T30&,T31&,T32&,T33&,T34&,T35&,T36&,T37&,T38&,T39&,T40&,T41&,T42&,T43&,T44&,T45&,T46&,T47&,T48&,T49&,T50&,T51&,T52&,T53&)->retained_admissionState<T0,T1,T2,T3,T4,T5,T6,T7,T8,T9,T10,T11,T12,T13,T14,T15,T16,T17,T18,T19,T20,T21,T22,T23,T24,T25,T26,T27,T28,T29,T30,T31,T32,T33,T34,T35,T36,T37,T38,T39,T40,T41,T42,T43,T44,T45,T46,T47,T48,T49,T50,T51,T52,T53>;
template<class T0,class T1,class T2,class T3>
struct retained_admissionActions {
  T0 route_admitted;
  T1 s92_manual_dcm_start_press;
  T2 thermia_write_stage_text_publish_state;
  T3 thermia_write_status_publish_state;
};
template<class T0,class T1,class T2,class T3>
retained_admissionActions(T0,T1,T2,T3)->retained_admissionActions<T0,T1,T2,T3>;
template<class S,class A> inline void retained_admission(S s,A a) {
  // Retained admission uses the common session evidence predicates.
  const uint32_t now = ::esphome::millis();
  if (s.write_active || s.s92_rejoin_approved) return;
  if (now < 5000UL) return;
  const uint32_t last=s.thermia_last_valid_frame_ms;
  const bool fresh=last && (now-last)<2000UL;
  const bool changed_integrity =
    s.thermia_rx_buffer_drop_count!=s.s92_rejoin_drops_baseline ||
    s.thermia_parser_resync_count!=s.s92_rejoin_resync_baseline;
  const bool competing_reply =
    s.c5bo_peer_native_reply_seen!=s.c5bo_peer_reply_baseline;
  // C5CC: one window-reset branch for invalid geometry, stale RX,
  // parser/CRC drift, competing replies and the 30s window rollover.
  // Previously both the revoke and reset branches wrote candidate and
  // rejected flags; every revocation already entered the reset branch.
  // This remains PASSIVE evidence, never a TX/session grant.
  const bool other_in_window=
    s.s92_v5_known_fc16_shape_other!=s.s92_rejoin_other_baseline;
  const bool window_broken=
    !fresh || changed_integrity || other_in_window || competing_reply;
  const uint32_t began=s.s92_rejoin_observed_start_ms;
  if (!began || window_broken || (now-began)>=30000UL) {
    s.s92_rejoin_observed_start_ms=now;
    s.s92_rejoin_frames_baseline=s.thermia_valid_frame_count;
    s.s92_rejoin_fc16_baseline=s.s92_v5_known_fc16_shape_checked;
    s.c5cd_normal_fc16_baseline=s.c5cd_normal_fc16_seen;
    s.c5cl_setup_window_baseline=s.c5bx_setup_fc16_seen;
    // Preserve the chronological export ledger across windows, but
    // repeat authorization must be NEW in this existing RX window;
    // a page seen in an earlier controller phase cannot vote again.
    s.c5cv_export_repeat_count=0;
    s.c5de_alarm_offer_count=0;
    s.c5de_last_alarm_offer_ms=0;
    s.s92_rejoin_other_baseline=s.s92_v5_known_fc16_shape_other;
    s.s92_rejoin_resync_baseline=s.thermia_parser_resync_count;
    s.s92_rejoin_drops_baseline=s.thermia_rx_buffer_drop_count;
    s.c5bo_peer_reply_baseline=s.c5bo_peer_native_reply_seen;
    s.s92_rejoin_candidate=false;
    s.s92_rejoin_rejected=window_broken;
    return;
  }
  // C5BZ: the passive 15/3 candidate is a LATCH, not a one-shot
  // return. Runtime phase may qualify LATER when a genuine 0708 arrives.
  if (!s.s92_rejoin_candidate &&
      s.thermia_valid_frame_count-s.s92_rejoin_frames_baseline>=15 &&
      s.s92_v5_known_fc16_shape_checked-s.s92_rejoin_fc16_baseline>=3 &&
      s.s92_v5_known_fc16_shape_other==s.s92_rejoin_other_baseline &&
      now-began>=3000UL) {
    s.s92_rejoin_candidate=true;
    s.s92_rejoin_rejected=false;
    ESP_LOGI("s92_rejoin","FIX38 PASSIVE_NATIVE_FC16_CONFIRMED / OWNER_UNKNOWN / NO_TX / NOT_AUTHORIZED");
  }
  if (s.s92_rejoin_candidate) {
    // C5BX: one guarded auto-entry ONLY after verified runtime phase while XTR already
    // offers legitimate 0x0F FC16 requests. This does NOT claim owner,
    // freshness or permission to transmit unsolicited frames.
    // The EXISTING physical responder still checks each real request.
    const bool no_peer_reply =
      s.c5bo_peer_native_reply_seen==0u;
    const bool tx_idle = s.write_write_state==0 &&
      !s.write_pending_valid && !s.write_dirty_mask &&
      !s.write_delayed_refresh_pending &&
      0u==0 && s.native_cfg_cooling_dirty_mask==0 &&
      !false && !false &&
      !s.main01_m6_refresh_active && !s.native_app_flags[0];
    // Two evidenced native-entry paths, neither a semantic owner grant:
    // (1) Genuine retained runtime FC16+0708 as before.
    // (2) The existing C5AZ normal XTR sync pages 042E/15 or 0442/13.
    //     A controller may offer these before its first 0708; waiting
    //     for a 0708 first deadlocked the responder. Only the existing
    //     controller-requested, CRC/shape-guarded C5AA first ACK may TX.
    // No generalized ACK of unknown FC16, no setup/export page grant.
    const bool retained_runtime_phase =
      s.c5bx_0708_poll_seen>=1u &&
      s.c5bx_runtime_fc16_seen>=3u;
    // C5CS: C5AZ normal pages qualify on their OWN exact controller
    // request geometry, even when setup/export FC16 is interleaved.
    // The existing passive 15/3, integrity, no-peer, idle-TX and
    // one-epoch fences still apply. Setup pages never confer TX rights.
    const bool normal_entry_phase =
      s.c5cd_normal_fc16_seen-s.c5cd_normal_fc16_baseline>=3u;
    // C5CV: separate one-pass OEM CONFIG_EXPORT from existing
    // retained-runtime and normal-page routes; source-verified reply
    // geometry, controller repetition and live 0x02 heartbeat only.
    // Production policy preserves the existing enabled build route.
    // The existing runtime admission and transport guards remain mandatory.
    const bool export_entry_phase =
      ::thermia_clean::native_build_policy::retained_export_transport &&
      s.c5cv_export_repeat_count>=3u &&
      s.c5cv_export_last_start>=0x042Eu &&
      s.c5cv_export_last_start!=0x085Fu &&
      s.thermia_last_s02_ms!=0 &&
      (now-s.thermia_last_s02_ms)<=5000UL &&
      s.c5bo_peer_native_reply_seen==0u;
    // OEM FC16 handles the alarm transport separately from acceptance.
    // This arms the already implemented one-shot C5AN 085F ACK path;
    // the physical handler still checks the real payload and all
    // original UART/DE, freshness, collision and ABORT guards.
    const bool alarm_transport_entry_phase =
      ::thermia_clean::native_build_policy::retained_export_transport &&
      LifecycleCoordinator::retained_alarm_context(s.c5de_alarm_offer_count,
        s.c5de_last_alarm_offer_ms,s.thermia_last_s02_ms,now);
    if (!retained_runtime_phase &&
        s.c5bx_setup_fc16_seen>s.c5cl_setup_window_baseline &&
        !s.c5bo_auto_rejoin_attempted) {
      ESP_LOGD("thermia_write","[C5BX] REFERENCE ROUTE ONLY / CONFIG_EXPORT_OBSERVED / HOT_REJOIN_NOT_AUTHORIZED / RX_ONLY");
    }
    // C5CC: name the pre-existing auto-entry fences. The following
    // state transition still delegates exclusively to S92 START.
    const bool passive_lifecycle_ready =
      a.route_admitted() && !s.c5bo_auto_rejoin_attempted && !s.c5ai_rearm_used &&
      (s.write_stage==0 || s.write_stage==99) &&
      (s.c5ag_origin==0u ||
       (s.w2r36_rearm_once && s.c5ag_origin==1u)) &&
      !s.w2r36_abort_latched &&
      s.main01_native_accepted_epoch==0;
    const bool passive_integrity_ready =
      no_peer_reply && tx_idle &&
      s.s92_v5_crc_shadow_disagreements==0 &&
      s.s92_v5_ambiguous_count==0;
    if (LifecycleCoordinator::entry(true,passive_lifecycle_ready&&passive_integrity_ready,
          retained_runtime_phase||normal_entry_phase||export_entry_phase||alarm_transport_entry_phase)
        ==LifecycleCoordinator::EntryDecision::ready) {
      // One mixed-phase token shared by retained and normal native
      // entry; only after the existing single S92 session arms.
      const bool c5cr_mixed_retained =
        s.c5bx_setup_fc16_seen!=s.c5cl_setup_window_baseline &&
        (retained_runtime_phase || normal_entry_phase || export_entry_phase);
      if(LifecycleCoordinator::reference_retained_begin(s,retained_runtime_phase,
           normal_entry_phase,export_entry_phase,alarm_transport_entry_phase,
           [&](){a.s92_manual_dcm_start_press();})) {
        ESP_LOGW("thermia_write",
          "[SVC6F5] ENTRY_CLASSIFIED role=%u epoch=%u passiveRuntime=%u passive0708=%u alarmOffers=%u OWNER_UNPROVEN NO_TX",
          unsigned(s.svc6f5_entry_role),unsigned(s.svc6f5_entry_epoch),
          unsigned(s.c5bx_runtime_fc16_seen),unsigned(s.c5bx_0708_poll_seen),
          unsigned(s.c5de_alarm_offer_count));
        // W2R36: only the genuinely controller-evidenced alarm-first
        // entry can nominate the SAME S92 session for automatic
        // continuation. The nomination alone enables NO physical TX.
        // A rearm token, if any, is consumed on this one entry.
        s.w2r36_rearm_once=false;
        if (alarm_transport_entry_phase && !retained_runtime_phase &&
            !normal_entry_phase && !export_entry_phase) {
          s.w2r36_auto_candidate_epoch=s.write_arm_ms;
          ESP_LOGW("thermia_write","[W2R36] AUTO_NATIVE_CANDIDATE epoch=%u owner=UNPROVEN / NO_TX_YET",unsigned(s.write_arm_ms));
        }
        if (alarm_transport_entry_phase && !retained_runtime_phase &&
            !normal_entry_phase && !export_entry_phase)
          ESP_LOGE("thermia_write", "[C5DE] OEM_ALARM_TRANSPORT_ARMED offers=%u epoch=%u ONE_SHOT_085F_ONLY OWNER_UNPROVEN",
                   unsigned(s.c5de_alarm_offer_count),unsigned(s.write_arm_ms));
        if (export_entry_phase && !retained_runtime_phase) {
          s.c5cv_export_auto_epoch=s.write_arm_ms;
          ESP_LOGE("thermia_write", "[C5DD] EXPORT_REJOIN_EXPERIMENT_ARMED epoch=%u offered=%u repeated=%u last=%04X oneEpoch=1 bounded55s=1",unsigned(s.write_arm_ms),unsigned(s.c5cv_export_offer_count),unsigned(s.c5cv_export_repeat_count),unsigned(s.c5cv_export_last_start));
        }
        // C5CR: controller setup pages do not veto a later independently
        // evidenced 0708 + native runtime phase. This token is scoped
        // to this single AUTO rejoin epoch only, never manual/cold.
        s.c5cr_mixed_retained_epoch=c5cr_mixed_retained ? s.write_arm_ms : 0u;
        if (c5cr_mixed_retained) ESP_LOGE("thermia_write",
          "[C5CS] MIXED_NATIVE_ENTRY runtime0708=%u normalFC16=%u setupObserved=%u NO_SETUP_ACK_DE_LOW",
          unsigned(retained_runtime_phase),
          unsigned(s.c5cd_normal_fc16_seen-s.c5cd_normal_fc16_baseline),
          unsigned(s.c5bx_setup_fc16_seen-s.c5cl_setup_window_baseline));
        a.thermia_write_status_publish_state(
          export_entry_phase && !retained_runtime_phase && !normal_entry_phase
            ? "C5DE / BOUNDED OEM CONFIG EXPORT RESPONSE / OWNER UNPROVEN"
            : alarm_transport_entry_phase && !retained_runtime_phase && !normal_entry_phase
            ? "C5DE / OEM 085F ONE SHOT WAIT / OWNER UNPROVEN"
            : normal_entry_phase && !retained_runtime_phase
            ? "C5CD / CONTROLLER NORMAL FC16 ENTRY / WAIT EXACT RESPONSE"
            : "C5CD / RUNTIME-QUALIFIED OTA REJOIN / WAIT REAL REQUEST");
        a.thermia_write_stage_text_publish_state(
          "stage 40 / auto native responder armed / NO UNSOLICITED TX");
        ESP_LOGE("thermia_write",
          "[C5CF] AUTO_NATIVE_ENTRY_ARMED route=%s normalFC16=%u FC03_0708=%u runtimeFC16=%u setupFC16=%u DE_LOW",
          (alarm_transport_entry_phase && !retained_runtime_phase && !normal_entry_phase && !export_entry_phase)?"C5DE_085F":
          (export_entry_phase && !retained_runtime_phase && !normal_entry_phase)?"C5DE_EXPORT":
          ((normal_entry_phase && !retained_runtime_phase)?"C5AZ_NORMAL":"RETAINED_RUNTIME"),
          unsigned(s.c5cd_normal_fc16_seen-s.c5cd_normal_fc16_baseline),
          unsigned(s.c5bx_0708_poll_seen),unsigned(s.c5bx_runtime_fc16_seen),
          unsigned(s.c5bx_setup_fc16_seen));
      } else {
        ESP_LOGE("thermia_write",
          "[C5BP] AUTO_OTA_REJOIN_NOT_ARMED / RX_ONLY / NO RETRY");
      }
    }
  }
}
template<class T0,class T1,class T2,class T3,class T4,class T5,class T6,class T7,class T8,class T9,class T10,class T11,class T12,class T13>
struct foreign_recoveryState {
  T0& c5bo_peer_native_reply_seen;
  T1& cm930u_install_profile;
  T2& cm930u_native_conflict;
  T3& cm930u_pending_start;
  T4& cm930u_saved_profile;
  T5& cm930u_trial_route;
  T6& cm930u_trial_target;
  T7& s92_v5_ambiguous_count;
  T8& s92_v5_crc_shadow_disagreements;
  T9& svc32_peer_latched;
  T10& thermia_parser_resync_count;
  T11& thermia_rx_buffer_drop_count;
  T12& w2r36_abort_latched;
  T13& write_active;
};
template<class T0,class T1,class T2,class T3,class T4,class T5,class T6,class T7,class T8,class T9,class T10,class T11,class T12,class T13>
foreign_recoveryState(T0&,T1&,T2&,T3&,T4&,T5&,T6&,T7&,T8&,T9&,T10&,T11&,T12&,T13&)->foreign_recoveryState<T0,T1,T2,T3,T4,T5,T6,T7,T8,T9,T10,T11,T12,T13>;
template<class T0,class T1>
struct foreign_recoveryActions {
  T0 profile_label;
  T1 start;
};
template<class T0,class T1>
foreign_recoveryActions(T0,T1)->foreign_recoveryActions<T0,T1>;
template<class Policy,class S,class A,class Phase>
inline void foreign_recovery(Policy& p,S s,A a,uint32_t tick,bool yaml_modern,bool yaml_atec,Phase transport_phase,Phase stopped_phase,bool automatic_cold=false) {

  p.tick(tick,s.w2r36_abort_latched,s.thermia_parser_resync_count,
    s.thermia_rx_buffer_drop_count,s.s92_v5_ambiguous_count,s.s92_v5_crc_shadow_disagreements);
  if (yaml_modern || yaml_atec || s.cm930u_install_profile!=2u) return;
  auto &saved=s.cm930u_saved_profile;
  auto &pending=s.cm930u_pending_start;
  if (LifecycleCoordinator::route_conflict(s.cm930u_native_conflict,s.w2r36_abort_latched,
      s.svc32_peer_latched,s.c5bo_peer_native_reply_seen!=0u,s.write_active)||
      p.peer||s.s92_v5_crc_shadow_disagreements) {
    saved=LifecycleCoordinator::revoke_foreign_selection(saved,automatic_cold);pending=false;return;
  }
  // A stopped, revoked XTR route must not permanently block explicit HA
  // re-selection. Retire only a known recoverable loss, with no remaining
  // owner, transaction or hard integrity fault. No saved selection means
  // no automatic admission after this cleanup. Keep ABORT/peer fences above.
  const auto loss=SessionPolicy::foreign_loss(p.reason);
  const bool clean_non_resync=s.thermia_rx_buffer_drop_count==p.drops&&
    s.s92_v5_ambiguous_count==p.ambiguous&&s.s92_v5_crc_shadow_disagreements==p.shadow;
  const bool soft_loss=loss==SessionPolicy::RecoveryCause::source_reset||
    loss==SessionPolicy::RecoveryCause::rx_resync||
    loss==SessionPolicy::RecoveryCause::runtime_stall||
    loss==SessionPolicy::RecoveryCause::requalification_timeout;
  if(automatic_cold&&!saved&&!pending&&s.cm930u_trial_route==1u&&
     p.phase==stopped_phase&&p.used&&p.ongoing&&soft_loss&&clean_non_resync&&
     LifecycleCoordinator::xtr_native_contract(p.version,p.model)&&
     !p.write_mode&&!p.write.pending()&&!p.edit_pending()&&!p.user_pending()){
    p=Policy{};
    s.cm930u_trial_route=0u;s.cm930u_trial_target=0u;
    ESP_LOGW("cm930u","Stopped route retired / explicit selection available / NO TX");
    return;
  }
  // Source retirement can precede the regular RX-integrity tick. A lone
  // parser resync after an established session is recoverable only after
  // a NEW full clean listen; keep absolute transport counters unchanged.
  // Never rebase drops, ambiguity or CRC disagreement, or revive a spent
  // recovery attempt. No old receipt or approval is reused.
  if(automatic_cold&&(saved&0x80000000u)&&s.cm930u_trial_route==1u&&
     s.cm930u_trial_target==(saved&0x7fffffffu)&&
     (saved&0x7fffffffu)==((uint32_t(p.version)<<16)|p.model)&&
     p.phase==stopped_phase&&p.ongoing&&p.qualified_once&&
     p.recovery_budget_available()&&clean_non_resync&&
     LifecycleCoordinator::xtr_native_contract(p.version,p.model)&&
     (loss==SessionPolicy::RecoveryCause::source_reset||loss==SessionPolicy::RecoveryCause::rx_resync)&&
     !p.write_mode&&!p.write.pending()&&!p.edit_pending()&&!p.user_pending()&&
     s.thermia_parser_resync_count!=p.resync){
    p.resync=s.thermia_parser_resync_count;p.first_rx=0u;
    ESP_LOGW("cm930u","Selected session lost / parser resync / restart clean RX window / NO TX");
    return;
  }
  // Installation preference survives ordinary unqualified timeouts.
  // Only exact selected, provider-enabled iTec models can fall back here.
  // Retire the entire failed session and its retained qualification bit.
  // Re-entry uses the same scheduler, a new clean listen and genuine cold
  // request; no retained retransmission or semantic write is scheduled.
  const uint32_t selected_key=saved&0x7fffffffu;
  if(LifecycleCoordinator::saved_cold_candidate(s.cm930u_install_profile,selected_key,automatic_cold)&&
     s.cm930u_trial_route==1u&&s.cm930u_trial_target==selected_key&&
     p.phase==stopped_phase&&
     ::thermia_clean::SessionPolicy::integrity_unchanged(
       s.thermia_parser_resync_count,p.resync,s.thermia_rx_buffer_drop_count,p.drops,
       s.s92_v5_ambiguous_count,p.ambiguous,s.s92_v5_crc_shadow_disagreements,p.shadow)&&
     p.reset_to_passive_cold_after_timeout(selected_key)){
    saved=selected_key;pending=false;s.cm930u_trial_route=0u;
    s.cm930u_trial_target=0u;
    ESP_LOGW("cm930u","Session timeout / saved installation retained / fresh cold listen / NO TX");
    return;
  }
  // A press on an already selected alternate route is a one-shot request,
  // not automatic permission. Consume it before the ordinary recovery path.
  // Active qualification or an already qualified session is never interrupted.
  if(pending && s.cm930u_trial_route!=0u && !(saved&0x80000000u)){
    pending=false;
    const uint32_t key=saved&0x7fffffffu;
    if(p.phase==stopped_phase && !a.profile_label(key).empty() &&
       key==s.cm930u_trial_target && ::thermia_clean::SessionPolicy::integrity_unchanged(
         s.thermia_parser_resync_count,p.resync,s.thermia_rx_buffer_drop_count,p.drops,
         s.s92_v5_ambiguous_count,p.ambiguous,s.s92_v5_crc_shadow_disagreements,p.shadow) &&
       (p.reset_after_empty_timeout(key)||p.reset_after_explicit_retained_timeout(key))){
      s.cm930u_trial_route=0u;
      pending=true;
      ESP_LOGW("cm930u","Explicit new session attempt / fresh passive listen required / NO TX");
      return;
    }
  }
  if(p.active()){
    // Full fresh transport qualification is the live native-session evidence, not merely an ACK.
    // The initial selection explicitly opted into ongoing read-only operation; no second button.
    if(p.ongoing&&p.qualified_once&&p.phase==transport_phase&&p.fw_seen&&p.product_seen&&
       ::thermia_clean::SessionPolicy::transport_receipts_fresh(tick,p.last_runtime,p.last_service,30000u,10000u)&&
       saved==s.cm930u_trial_target){
      saved|=0x80000000u;ESP_LOGI("cm930u","\033[1;38;5;130mU019 session qualified / automatic read-only operation enabled\033[0m");
    }
    return;
  }
  const bool cold_boot=!pending&&LifecycleCoordinator::first_cold_waiting(
    s.cm930u_install_profile,saved,automatic_cold,s.cm930u_trial_route,p);
  if(!pending&&!(saved&0x80000000u)&&!cold_boot&&!(p.ongoing&&p.rejoined&&p.stopped_challenge)&&!(p.ongoing&&p.integrity_retry_reason())){
    // An actual failed attempt is not a new unqualified installation.
    // Keep passive waiting intact, but do not silently retry a STOP.
    if(LifecycleCoordinator::saved_cold_candidate(s.cm930u_install_profile,saved,automatic_cold)&&
       p.phase==stopped_phase&&p.used)
      saved=LifecycleCoordinator::revoke_foreign_selection(saved,automatic_cold);
    return;
  }
  const uint32_t key=saved&0x7fffffffu;
  if(a.profile_label(key).empty()){saved=0u;pending=false;return;}
  if(p.phase==stopped_phase){
    const auto decision=LifecycleCoordinator::recovery_entry(
      SessionPolicy::foreign_loss(p.reason),p.recovery_budget_available(),
      p.recoverable()&&SessionPolicy::integrity_unchanged(
        s.thermia_parser_resync_count,p.resync,s.thermia_rx_buffer_drop_count,p.drops,
        s.s92_v5_ambiguous_count,p.ambiguous,s.s92_v5_crc_shadow_disagreements,p.shadow));
    if(decision!=LifecycleCoordinator::EntryDecision::ready){
      saved=LifecycleCoordinator::revoke_foreign_selection(saved,automatic_cold);pending=false;return;
    }
    // A genuinely qualified, still selected owner may wait in RX-only
    // indefinitely for the controller to return. A quiet bus restarts the
    // clean-listen window; never discard validated selection just for downtime.
    const bool qualified_selection=(saved&0x80000000u)&&p.qualified_once;
    // Keep the bounded unqualified recovery lifetime independent from the
    // clean RX window. A gap restarts listening for every selected model.
    if(!p.stopped_since)p.stopped_since=tick?tick:1u;
    if(!qualified_selection&&SessionLifecycle::deadline(tick,p.stopped_since,300000u,true)){
      saved=LifecycleCoordinator::revoke_foreign_selection(saved,automatic_cold);pending=false;return;
    }
    if(!SessionPolicy::receipt_fresh(tick,p.rx_seen,10000u)){
      p.first_rx=0u;return;
    }
    if(!p.first_rx){p.first_rx=tick?tick:1u;return;}
    if(!p.reset_for_recovery(tick))return;
    s.cm930u_trial_route=0u;pending=true;
  }else if(p.used||s.cm930u_trial_route!=0u){saved=LifecycleCoordinator::revoke_foreign_selection(saved,automatic_cold);pending=false;return;}
  if(!::thermia_clean::SessionPolicy::passive_listen_ready(tick,p.first_rx,p.rx_seen))return;
  s.cm930u_trial_target=key;
  a.start(tick);
  if(s.cm930u_trial_route==0u){saved=LifecycleCoordinator::revoke_foreign_selection(saved,automatic_cold);pending=false;s.cm930u_trial_target=0u;}
  return;

}
template<class T0,class T1,class T2,class T3,class T4,class T5,class T6,class T7,class T8,class T9,class T10,class T11,class T12,class T13,class T14,class T15,class T16,class T17,class T18,class T19>
struct foreign_admissionState {
  T0& c5bo_peer_native_reply_seen;
  T1& cm930u_install_profile;
  T2& cm930u_native_conflict;
  T3& cm930u_pending_start;
  T4& cm930u_profile_label;
  T5& cm930u_saved_profile;
  T6& cm930u_stamps;
  T7& cm930u_trial_label;
  T8& cm930u_trial_route;
  T9& cm930u_trial_target;
  T10& cm930u_words;
  T11& cm930u_xtr_selected;
  T12& s92_v5_ambiguous_count;
  T13& s92_v5_crc_shadow_disagreements;
  T14& svc16_auto_cold_armed;
  T15& svc32_peer_latched;
  T16& thermia_parser_resync_count;
  T17& thermia_rx_buffer_drop_count;
  T18& w2r36_abort_latched;
  T19& write_active;
};
template<class T0,class T1,class T2,class T3,class T4,class T5,class T6,class T7,class T8,class T9,class T10,class T11,class T12,class T13,class T14,class T15,class T16,class T17,class T18,class T19>
foreign_admissionState(T0&,T1&,T2&,T3&,T4&,T5&,T6&,T7&,T8&,T9&,T10&,T11&,T12&,T13&,T14&,T15&,T16&,T17&,T18&,T19&)->foreign_admissionState<T0,T1,T2,T3,T4,T5,T6,T7,T8,T9,T10,T11,T12,T13,T14,T15,T16,T17,T18,T19>;
struct ForeignAdmissionConfig {
  bool cm930_modern_trial_enabled;
  bool cm930_atec_trial_enabled;
  bool cm930_xtr_native_enabled;
  uint16_t cm930_modern_expected_version;
  uint16_t cm930_modern_expected_product;
  uint16_t cm930_panel_version_hint;
  bool cm930_atec_rejoin_enabled;
  bool cm930_atec_write_trial_enabled;
};
template<class Transport,class Registry,class Policy,class Cache,class S,class A>
inline void foreign_admission(Policy& p,Cache& cache,S s,A a,ForeignAdmissionConfig cfg,
                              uint32_t now=::esphome::millis()) {

  const bool yaml_modern=cfg.cm930_modern_trial_enabled, yaml_atec=cfg.cm930_atec_trial_enabled;
  const bool ui_trial=!yaml_modern && !yaml_atec && s.cm930u_trial_target!=0u &&
    !s.cm930u_profile_label(s.cm930u_trial_target).empty();
  if ((!ui_trial && !(yaml_modern || yaml_atec)) || (yaml_modern && yaml_atec) ||
      s.cm930u_xtr_selected(s.cm930u_install_profile,cfg.cm930_xtr_native_enabled) ||
      LifecycleCoordinator::entry(s.cm930u_trial_route==0u,
        !LifecycleCoordinator::route_conflict(s.cm930u_native_conflict,s.w2r36_abort_latched,
          s.svc32_peer_latched,s.c5bo_peer_native_reply_seen!=0u,s.write_active),true)
        !=LifecycleCoordinator::EntryDecision::ready || a()) {
    ESP_LOGW("cm930u","START denied / mode, ABORT, or native owner conflict"); return;
  }
  const uint16_t ver=ui_trial?uint16_t(s.cm930u_trial_target>>16):uint16_t(cfg.cm930_modern_expected_version);
  const uint16_t product=ui_trial?uint16_t(s.cm930u_trial_target):uint16_t(cfg.cm930_modern_expected_product);
  const auto &w=s.cm930u_words; const auto &stamps=s.cm930u_stamps;
  const bool atec=ui_trial?Transport::atec(ver):yaml_atec;
  const uint16_t hint=ui_trial?ver:(s.cm930u_trial_route?uint16_t(s.cm930u_trial_target>>16):uint16_t(cfg.cm930_panel_version_hint));
  const unsigned pi=Transport::product_index(atec);
  if ((Registry::recent(stamps[0],now,300000u)&&!(atec?Transport::version_matches(w[0],ver,hint):w[0]==ver)) ||
      (Registry::recent(stamps[pi],now,3600000u)&&w[pi]!=product)) {
    ESP_LOGW("cm930u","START denied / observed identity mismatch");return;
  }
  // An unqualified automatic installation enters only fresh cold approval.
  // The periodic caller has checked existing provider availability; pending
  // stays false so it cannot impersonate the explicit retained trial.
  const bool saved_cold_boot=ui_trial&&s.cm930u_install_profile==2u&&
    LifecycleCoordinator::cold_model_supported(s.cm930u_trial_target)&&!atec&&!s.cm930u_pending_start&&
    LifecycleCoordinator::initial_foreign_entry(p,s.cm930u_trial_route)&&
    s.cm930u_saved_profile==s.cm930u_trial_target;
  // A qualified saved selection permits one fresh read-only boot attempt,
  // not inherited ownership. The same existing retained entry must establish
  // new controller evidence and identity in the new boot. A selection that
  // never qualified, an ABORT, or a genuine approval challenge does not
  // authorize retained entry. No old receipt or TX permission is restored.
  const bool explicit_trial=s.cm930u_pending_start&&
    s.cm930u_saved_profile==s.cm930u_trial_target&&!p.recovery_used;
  const bool qualified_recovery=s.cm930u_pending_start&&p.recovery_used&&
    p.xtr_retained_join&&p.version==ver&&p.model==product&&
    s.cm930u_saved_profile==(s.cm930u_trial_target|0x80000000u);
  const bool saved_boot_rejoin=s.cm930u_install_profile==2u&&
    !s.cm930u_pending_start&&LifecycleCoordinator::initial_foreign_entry(p,s.cm930u_trial_route)&&
    s.cm930u_saved_profile==(s.cm930u_trial_target|0x80000000u);
  const bool retained_trial=ui_trial&&LifecycleCoordinator::xtr_native_contract(ver,product)&&!atec&&
    (explicit_trial||qualified_recovery||saved_boot_rejoin)&&!p.challenge_seen;
  if((retained_trial||saved_cold_boot)&&(s.s92_v5_ambiguous_count||s.s92_v5_crc_shadow_disagreements)){
    ESP_LOGW("cm930u","Native START denied / RX integrity");return;
  }
  if (!p.arm(now,ver,product,s.thermia_parser_resync_count,s.thermia_rx_buffer_drop_count,
       s.s92_v5_ambiguous_count,s.s92_v5_crc_shadow_disagreements,atec,hint,
       ui_trial?(!saved_cold_boot&&(!p.recovery_used||p.allow_rejoin)):(atec&&cfg.cm930_atec_rejoin_enabled),
       retained_trial)) {
    ESP_LOGW("cm930u","START denied / target, listen, peer or one-shot guard; allow 15s valid RX before selecting");return;
  }
  p.write_mode=!ui_trial && atec && cfg.cm930_atec_write_trial_enabled;
  if(ui_trial) {
    s.cm930u_trial_route=atec?2u:1u;
    s.cm930u_install_profile=2u; // no XTR permission can coexist with a non-XTR selection
    const uint32_t key=s.cm930u_trial_target;
    p.ongoing=true; // selected automatic beta; fresh qualification still required
    if((s.cm930u_saved_profile&0x7fffffffu)!=key)s.cm930u_saved_profile=key;
    s.cm930u_pending_start=false;
    s.cm930u_trial_label=s.cm930u_profile_label(key);
    s.svc16_auto_cold_armed=false;
  }
  cache.clear();
  Registry::clear(s.cm930u_words,s.cm930u_stamps);
  ESP_LOGW("cm930u","CM930 READ-ONLY trial armed / wait for qualified controller traffic / no setting TX");
  if(ui_trial&&LifecycleCoordinator::xtr_native_contract(ver,product)){
    ESP_LOGW("cm930u","\033[1;38;5;130mXTR retained entry=%s / challenge=%u / recovery=%u / origin=%s / no owner granted\033[0m",
      p.alarm_entry.enabled?"ARMED":"NOT ARMED",unsigned(p.challenge_seen),unsigned(p.recovery_used),
      saved_cold_boot?"saved-cold-boot":saved_boot_rejoin?"saved-boot":qualified_recovery?"same-boot-recovery":explicit_trial?"explicit-selection":"cold");
  }
  return;

}
}

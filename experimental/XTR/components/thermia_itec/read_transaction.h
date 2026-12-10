#pragma once
#include "read_lifecycle.h"
#include "ordered_startup.h"
#include <array>
#include <cstdint>
#include <cstddef>
namespace thermia_clean::read_transaction {
// No wire admission, UART, DE, authentication or write authority. Pure reply encoding only.
// This layer receives events from the existing transport owner; passive observations
// must never be treated as owner ACK completions.
constexpr bool exact_export_shape(uint16_t count,uint16_t byte_count,size_t size){return uint32_t(byte_count)==2u*uint32_t(count)&&size==9u+byte_count;}
constexpr uint16_t be16(const uint8_t* p){return uint16_t(uint16_t(p[0])<<8|p[1]);}
constexpr bool same_words(const uint16_t* a,const uint16_t* b,unsigned n){for(unsigned i=0;i<n;++i)if(a[i]!=b[i])return false;return true;}
// Shared queued-intent snapshot update after an independently accepted controller receipt.
inline bool service_queue_rebase(uint16_t* snapshot,const uint16_t* baseline,
                                 const uint16_t* receipt,unsigned count) noexcept {
 if(!count||!same_words(snapshot,baseline,count))return false;
 for(unsigned i=0;i<count;++i)snapshot[i]=receipt[i];
 return true;
}
// Commit callers run only after the already-admitted owner physically sent the ACK.
// A receipt is not a new authorization, a peer ACK or a semantic write confirmation.
// Source-specific admission, epoch/freshness rules and cache storage are external.
struct ReceiptKey {
 uint16_t address, count;
 constexpr bool matches(ReceiptKey other) const {return address==other.address && count==other.count;}
};
// Shared wire correlation, evaluated by the existing owner. The parser
// and per-route CRC, session, isolation and semantic-image checks remain
// mandatory. Never use a matching frame as a grant or semantic receipt.
struct WireMatch {
 // Pure FC16 reply encoding using the existing route's CRC implementation.
 // The caller must already have admitted the exact export; this helper does
 // not send, accept a session, acknowledge a peer, or grant write authority.
 template<class CRC> static constexpr uint16_t encode_export_ack(
     uint8_t* out,ReceiptKey key,CRC&& crc){
   out[0]=0x0fu;out[1]=0x10u;
   out[2]=uint8_t(key.address>>8);out[3]=uint8_t(key.address);
   out[4]=uint8_t(key.count>>8);out[5]=uint8_t(key.count);
   const uint16_t c=crc(out,6u);
   out[6]=uint8_t(c);out[7]=uint8_t(c>>8);
   return c;
 }
 // FC03 encoding only. Callers retain the exact page geometry, capacity,
 // source image, admission and semantic write/readback rules.
 template<class CRC> static constexpr uint16_t seal_read_reply(
     uint8_t* out,size_t len,CRC&& crc){
   const uint16_t c=crc(out,len-2u);
   out[len-2u]=uint8_t(c);out[len-1u]=uint8_t(c>>8);
   return c;
 }
 template<class Words,class CRC> static constexpr uint16_t encode_read_reply(
     uint8_t* out,unsigned count,const Words& words,CRC&& crc){
   out[0]=0x0fu;out[1]=0x03u;out[2]=uint8_t(2u*count);
   for(unsigned i=0;i<count;++i){
     const uint16_t v=words[i];
     out[3u+2u*i]=uint8_t(v>>8);out[4u+2u*i]=uint8_t(v);
   }
   return seal_read_reply(out,5u+2u*count,crc);
 }
 static constexpr bool export_frame(const uint8_t* b,size_t n){
   return b&&n>=9u&&b[0]==0x0fu&&b[1]==0x10u&&
          be16(b+4)>0u&&be16(b+4)<=123u&&exact_export_shape(be16(b+4),b[6],n);
 }
 // Observational primary export family; not native ACK admission.
 static constexpr bool primary_config_page(uint16_t address,uint16_t count){
   const int i=::thermia_clean::universal::ObservedGeometry::index(address);
   return i>=0&&i<32&&::thermia_clean::universal::ObservedGeometry::data[i].count==count;
 }
 static constexpr bool read_request(const uint8_t* b,size_t n,ReceiptKey key){
   return b&&n==8u&&b[0]==0x0fu&&b[1]==0x03u&&
          ReceiptKey{be16(b+2),be16(b+4)}.matches(key);
 }
 static constexpr bool read_reply(const uint8_t* b,size_t n,uint16_t count){
   return b&&count>0u&&count<=125u&&n==5u+2u*count&&
          b[0]==0x0fu&&b[1]==0x03u&&b[2]==2u*count;
 }
 static constexpr bool export_ack(const uint8_t* request,size_t request_len,
                                  const uint8_t* reply,size_t len){
   return export_frame(request,request_len)&&reply&&len==8u&&
          reply[0]==request[0]&&reply[1]==request[1]&&
          ReceiptKey{be16(request+2),be16(request+4)}.matches({be16(reply+2),be16(reply+4)});
 }
 static constexpr bool correlated(const uint8_t* request,size_t request_len,
                                  const uint8_t* reply,size_t len){
   if(!reply||len<5u)return false;
   if(reply[1]==0x10u)return export_ack(request,request_len,reply,len);
   if(reply[1]==0x03u)return request&&request_len==8u&&request[0]==0x0fu&&
       request[1]==0x03u&&read_reply(reply,len,be16(request+4));
   return false;
 }
 static constexpr bool recent_ack_echo(const uint8_t* b,size_t n,ReceiptKey key,
                                       uint32_t sent,uint32_t now){
   // Caller already entered the native FC16 ACK observer. Keep its original
   // strict 100ms boundary, including the unsigned elapsed calculation.
   return b&&n==8u&&sent&&uint32_t(now-sent)<100u&&
          ReceiptKey{be16(b+2),be16(b+4)}.matches(key);
 }
};
// Shared exact matching + commit boundary. Keep receipt side effects together;
// no callback is invoked for a mismatched receipt. No new state or TX path.
template<class Commit> inline bool commit_owned_receipt(ReceiptKey source,ReceiptKey expected,Commit&& commit){
 if(!source.matches(expected))return false;
 commit();return true;
}
// Synchronous owner transaction dispatch: the original policy constructs the
// offer and performs ALL admission and physical send checks. Commit only when
// that very call returns true. No retry, queue, new authorization or IO here.
// A true result denotes a locally transmitted reply, not controller acceptance.
template<class OwnerSend,class Commit,class Refused>
inline bool dispatch_owned_response(OwnerSend&& send,Commit&& commit,Refused&& refused){
 if(!send()){refused();return false;}
 commit();return true;
}
// The two existing FC03 cleanup policies differ on owner refusal. Preserve
// that distinction; the transport owner still performs every send guard.
enum class CleanupRule : uint8_t { success_only, always };
template<class Before,class OwnerSend,class After>
inline bool send_owned_response_with_cleanup(CleanupRule rule,Before&& before,
    OwnerSend&& send,After&& after){
 before();
 const bool sent=send();
 if(sent||rule==CleanupRule::always)after();
 return sent;
}
// Explicit cleanup policy for replies whose receipt effects follow physical
// cleanup. The callbacks retain their original route-specific timing.
template<class Before,class OwnerSend,class After,class Commit,class Refused>
inline bool dispatch_owned_response_with_cleanup(CleanupRule rule,Before&& before,
    OwnerSend&& send,After&& after,Commit&& commit,Refused&& refused){
 return dispatch_owned_response([&](){
   return send_owned_response_with_cleanup(rule,before,send,after);
 },commit,refused);
}
// Preserve the ordinary success-only FC16 caller interface.
template<class Before,class OwnerSend,class After,class Commit,class Refused>
inline bool dispatch_owned_response_with_cleanup(Before&& before,OwnerSend&& send,
    After&& after,Commit&& commit,Refused&& refused){
 return dispatch_owned_response_with_cleanup(CleanupRule::success_only,before,send,
   after,commit,refused);
}
// Ordered export and resume receipts historically precede the extra cleanup.
// This is still only local owner-send credit, never semantic acceptance.
template<class Before,class OwnerSend,class After,class Commit,class Refused>
inline bool dispatch_owned_response_then_cleanup(Before&& before,OwnerSend&& send,
    After&& after,Commit&& commit,Refused&& refused){
 return send_owned_response_with_cleanup(CleanupRule::success_only,before,[&](){
   return dispatch_owned_response(send,commit,refused);
 },after);
}
// Wire payload already CRC/shape validated by the native RX owner. Caller owns
// destination geometry; retain each model's timestamp convention (zero vs 1).
inline constexpr void copy_controller_words(const uint8_t* frame,unsigned count,uint16_t* out){
 for(unsigned i=0;i<count;++i)out[i]=be16(frame+7u+2u*i);
}
// Raw passive mirrors have no session authority. The caller retains exact
// address/count/CRC admission, including the 0410/22 shared 21-word prefix.
// Segmented calendar stores retain their independent per-page timestamps.
// No owned receipt, epoch or valid flag is promoted by this copy.
template<size_t Count,size_t Offset=0,size_t N>
inline constexpr void observe_passive_image(const uint8_t* frame,std::array<uint16_t,N>& image,
 uint32_t& stamp,uint32_t now){
 static_assert(Count>0u && Offset<=N && Count<=N-Offset,"passive image geometry");
 copy_controller_words(frame,unsigned(Count),image.data()+Offset);
 stamp=now?now:1u;
}
// Shared storage commit. The input is an existing controller-origin image, never
// our own reply. RC3 preserves the whole fixed array (including its unused tail);
// XTR stores exactly the logical words. No allocation, no extra cache.
template<class WordAt> constexpr bool commit_owned_image(ReceiptKey source,ReceiptKey expected,
 unsigned stored_words, unsigned capacity,uint16_t* out,uint32_t& stamp,uint32_t now,WordAt&& word_at){
 if(!source.matches(expected)||!source.count||source.count>stored_words||stored_words>capacity)return false;
 for(unsigned i=0;i<stored_words;++i)out[i]=word_at(i);
 stamp=now;
 return true;
}
constexpr uint16_t controller_word(const uint8_t* frame,unsigned i){return be16(frame+7u+2u*i);}
// Raw controller observation, NOT an owned receipt. The enclosing exact FC16
// route already checked address/count/length/CRC. Decode directly into the
// existing observation image; semantic readback borrows that same image until
// the synchronous frame handler returns. Keep independent owner snapshots.
template<size_t N> inline const uint16_t* observe_current_image(
    const uint8_t* frame,std::array<uint16_t,N>& image,uint32_t& stamp,bool& valid,uint32_t now){
  copy_controller_words(frame,unsigned(N),image.data());
  stamp=now;valid=true;
  return image.data();
}
// Already qualified wire receipts use the same storage commit for both native models.
constexpr bool commit_wire_image(ReceiptKey source,ReceiptKey expected,const uint8_t* frame,
 unsigned capacity,uint16_t* out,uint32_t& stamp,uint32_t now){
 return commit_owned_image(source,expected,source.count,capacity,out,stamp,now,
   [&](unsigned i){return controller_word(frame,i);});
}
// Shared per-page semantic transaction transitions. The three stored phase
// codes remain ABI-compatible with existing HA diagnostics and owner gates.
// This reducer runs only after the existing caller's admission/readback checks;
// it does not grant TX, manufacture receipts, or share frozen page snapshots.
struct ConfigTransactionLifecycle {
 enum class Phase:uint8_t { idle=0,refresh_requested=1,selector_pending=2,
   selector_delivered=3,desired_delivered=4,disabled=5,current_requested=6,initial=7 };
 enum class Completion:uint8_t { current_cached=0,noop=1,confirmed=2,abort=3 };
 static constexpr uint8_t code(Phase p) noexcept {return uint8_t(p);}
 static constexpr bool prior_owner_terminal(uint8_t p) noexcept {
   return p==code(Phase::idle)||p==code(Phase::disabled);
 }
 static constexpr void disable(uint8_t owner,std::array<uint8_t,3>& state,
     std::array<uint32_t,3>& queued,uint16_t& cooling_dirty) noexcept {
   if(owner>=state.size())return;
   state[owner]=code(Phase::disabled);queued[owner]=0u;
   if(owner==1u)cooling_dirty=0u;
 }
 static constexpr bool begin_current(uint8_t& phase,bool& for_write,uint32_t& selector,uint32_t now) noexcept {
   for_write=phase==code(Phase::refresh_requested);
   selector=now;phase=code(Phase::current_requested);return for_write;
 }
 static constexpr void begin_selector(uint8_t& phase,uint32_t& selector,uint32_t now) noexcept {
   selector=now;phase=code(Phase::selector_delivered);
 }
 static constexpr void begin_desired(uint8_t& phase,uint8_t& responses,uint32_t& desired,uint32_t now) noexcept {
   ++responses;desired=now;phase=code(Phase::desired_delivered);
 }
 static constexpr void complete(uint8_t owner,Completion event,std::array<uint8_t,3>& state,
     std::array<uint32_t,3>& queued,std::array<uint32_t,3>& selector,
     std::array<uint32_t,3>& desired,uint16_t& cooling_dirty,
     bool& for_write,uint32_t& arm,uint32_t& cache) noexcept {
   if(owner>=state.size())return;
   switch(event){
    case Completion::current_cached:state[owner]=code(Phase::selector_pending);break;
    case Completion::noop:case Completion::confirmed:
     state[owner]=code(Phase::idle);for_write=false;
     // 0546 NOOP deliberately retains the original arm and cache timestamps.
     if(owner!=2u||event==Completion::confirmed){arm=0u;cache=0u;}
     if(event==Completion::confirmed){selector[owner]=0u;desired[owner]=0u;}
     break;
    case Completion::abort:disable(owner,state,queued,cooling_dirty);break;
    default:break;
   }
 }
};
// Common receipt ledger operations over the existing storage. The XTR ledger
// uses requested/received/pending masks; RC3 uses received/failed/retry masks.
// The two policies retain their different request and completion rules.
struct ReceiptLedger {
 // One source retirement primitive. The stamp-clearing operation is supplied
 // by the route because XTR stores epoch receipts and Universal page images.
 // Never clear a controller image, grant authority or emit a reply here.
 template<class Clear> static constexpr void reset_received(uint64_t& received,Clear&& clear){
   received=0u;clear();
 }
 template<class Images> static constexpr void reset_masked_source(
    uint64_t& received,uint64_t& scope,uint64_t& failed,uint64_t& retry,Images& images){
   reset_received(received,[&]{invalidate_image_stamps(images);});
   scope=0u;failed=0u;retry=0u;
 }
 static constexpr void credit(uint64_t& received,uint64_t scope){received|=scope;}
 static constexpr void credit(uint32_t& received,uint32_t scope){received|=scope;}
 static constexpr void revoke(uint64_t& received,uint64_t scope){received&=~scope;}
 // Revoke evidence, never rewrite the raw controller image or the desired image.
 static constexpr void invalidate_owned_page(uint64_t& received,uint64_t scope,uint32_t& stamp){
   stamp=0u;revoke(received,scope);
 }
 template<class Images> static constexpr void invalidate_image_stamps(Images& images){
   for(size_t i=0;i<images.size();++i)images[i].stamp=0u;
 }
 template<class Stamps,class Epochs> static constexpr void invalidate_epoch_pages(Stamps& stamps,Epochs& epochs){
   stamps.fill(0u);epochs.fill(0u);
 }
 // A complete epoch group is distinct from transport qualification. Preserve
 // the reference's exact mask, nonzero stamps, unsigned age and strict TTL.
 template<class Stamps,class Epochs,class Promote>
 static constexpr bool complete_current_group(uint8_t& mask,const Stamps& stamps,
     const Epochs& epochs,uint32_t epoch,uint32_t now,Promote&& promote){
   if(mask!=0x0fu)return false;
   uint32_t oldest_age=0;
   for(unsigned i=0;i<4u;++i){
     if(!stamps[i]||epochs[i]!=epoch)return false;
     const uint32_t age=now-stamps[i];
     if(age>oldest_age)oldest_age=age;
   }
   const bool fresh=oldest_age<300000u;
   if(fresh)promote(now-oldest_age);
   mask=0u; // complete but stale groups also require four new receipts
   return fresh;
 }
 // Reference CURRENT staging belongs to the same owned-receipt layer as
 // Universal configuration commits. The caller has already completed its
 // admitted physical ACK and verified the FC16 frame and reference session.
 // Keep the four-page generation, exact slot policy and strict TTL intact.
 template<class Banks,class Stamps,class Epochs,class ResolveSlot>
 static constexpr bool reference_current_wire_receipt(ReceiptKey key,const uint8_t* frame,
     uint32_t now,uint32_t epoch,uint32_t& stage_epoch,uint8_t& stage_mask,
     Banks& banks,Stamps& stamps,Epochs& epochs,ResolveSlot&& resolve_slot,
     uint32_t& confirmed_epoch,uint32_t& oldest_ms,uint32_t& generation){
   if(stage_epoch!=epoch){stage_epoch=epoch;stage_mask=0u;}
   const int slot=resolve_slot();
   if(slot<0||slot>=4)return false;
   const unsigned p=unsigned(slot);
   auto page=banks[0][p];
   if(!commit_wire_image(key,{key.address,uint16_t(page.size())},frame,
       unsigned(page.size()),page.data(),stamps[p],now))return false;
   epochs[p]=epoch;
   stage_mask|=uint8_t(1u<<p);
   return complete_current_group(stage_mask,stamps,epochs,epoch,now,[&](uint32_t oldest){
     banks[1]=banks[0];confirmed_epoch=epoch;oldest_ms=oldest;++generation;
   });
 }
 // Exact reference application-page receipt selection, stamping and credit.
 // Preserve the established ordered 39-entry ledger, Service-owned tail
 // condition and existing transition callback. Stamping an observed owner
 // ACK does not itself qualify the model or grant semantic write acceptance.
 // Return true only if the existing verified-profile credit was performed;
 // completion/lease and HA effects remain the caller's existing policy.
 template<class Starts,class Counts,class Transition,class Clock,class Verified,
          class Masks,class Times,class Phase,class Flags,class PageMs>
 static constexpr bool reference_app_owned_receipt(ReceiptKey key,
     const Starts& starts,const Counts& counts,bool service_owner,unsigned service_index,
     Transition&& transition,Clock&& clock,Verified&& verified,
     Masks& masks,Times& times,Phase& phase,Flags& flags,PageMs& page_ms){
   for(unsigned i=0;i<39u;++i){
     if(!key.matches({uint16_t(starts[i]),uint16_t(counts[i])}))continue;
     if(i>=33u&&(!service_owner||service_index!=i))continue;
     transition(34u,i,0u,clock(),masks,times,phase,flags,page_ms);
     if(!verified())return false;
     transition(14u,uint64_t(1)<<i,0u,0u,masks,times,phase,flags,page_ms);
     return true;
   }
   return false;
 }
 // Physical reference transport progress only, not a configuration receipt.
 // Call strictly after the original owner returned success and at the
 // original branch's clock point; source and semantic proof remain separate.
 template<class Clock> static constexpr void reference_runtime_ack(ReceiptKey key,Clock&& clock,
     uint16_t& address,uint16_t& count,uint32_t& ack_ms,
     uint32_t& service_ms,uint32_t& ack_count){
   address=key.address;count=key.count;ack_ms=clock();service_ms=ack_ms;++ack_count;
 }
 // Accepted CURRENT and staged receipt proof must be retired together.
 static constexpr void invalidate_current_snapshot(uint8_t& stage_mask,uint32_t& stage_epoch,
                                                   uint32_t& confirmed_epoch,uint32_t& oldest_ms){
   stage_mask=0u;stage_epoch=0u;confirmed_epoch=0u;oldest_ms=0u;
 }
 static constexpr uint64_t outstanding(uint64_t requested,uint64_t received){return requested&~received;}
 static constexpr void credit_requested(uint64_t& received,uint64_t requested,uint64_t& pending,uint64_t scope){
   credit(received,scope);pending=outstanding(requested,received);
 }
 static constexpr void credit_maintenance(uint64_t& received,uint64_t& failed,uint64_t& retry,uint64_t scope){
   credit(received,scope);revoke(failed,scope);revoke(retry,scope);
 }
 // The actual XTR APP transition table, migrated without a second ledger.
 // Keep Service-only deferral and historical event values for existing bindings.
 template<bool ServiceDeferral>
 static constexpr void reference_app_transition(uint8_t event,uint64_t scope,uint32_t epoch,uint32_t stamp,std::array<uint64_t,3>& mask,std::array<uint32_t,4>& t,std::array<uint8_t,2>& phase,std::array<bool,2>& flags,std::array<uint32_t,39>& page_ms) {
   auto& requested=mask[0]; auto& received=mask[1]; auto& pending=mask[2];
   auto& app_epoch=t[0]; auto& arm=t[1]; auto& started=t[2]; auto& sync_epoch=t[3];
   auto& receipt=phase[0]; auto& polls=phase[1]; auto& active=flags[0]; auto& defer_logged=flags[1];
   switch(event) {
     case 0: // PREPARE: only selected receipt credits are cleared.
       receipt=0u; started=0u; revoke(received,scope); requested=scope; pending=scope;
       if(page_ms.size()!=39u)page_ms.fill(0u);
       else for(unsigned i=0;i<39u;++i)if(scope&(uint64_t(1)<<i))page_ms[i]=0u;
       polls=0u; defer_logged=false; break;
     case 1: sync_epoch=epoch; arm=stamp; break; // ARM (no TX)
     case 2: active=true; started=stamp; receipt=1u; break; // SENT only after owner send succeeds
     case 3: active=false; arm=0u; break; // STOP_TX, not a read result
     case 4: requested=0u; pending=0u; active=false; arm=0u; started=0u; polls=0u; receipt=0u; break; // RX_HANDOFF
     case 5: app_epoch=0u; requested=0u; pending=0u; reset_received(received,[&]{page_ms.fill(0u);}); active=false; arm=0u; started=0u; sync_epoch=0u; break; // RESET_SCOPE
     case 6: polls=0u; receipt=0u; defer_logged=false; break; // RESET_RECEIPT after paged status notification
     case 7: sync_epoch=epoch; polls=0u; started=0u; receipt=0u; defer_logged=false; arm=stamp; break; // REARM_ACCEPTED
     case 8: if constexpr (ServiceDeferral) { arm=0u; requested=0u; pending=0u; receipt=3u; defer_logged=false; } break; // Service-only deferral; User unchanged
     case 9: arm=0u; requested=0u; pending=0u; receipt=3u; break; // CANCEL_UNSENT_SERVICE
     case 10: arm=0u; pending=0u; requested=0u; break; // CANCEL_UNSENT_INSTALLATION
     case 11: arm=0u; sync_epoch=0u; break; // REVOKE_ARM_EPOCH
     case 12: requested&=~scope; pending&=~scope; revoke(received,scope); defer_logged=false; break; // REVOKE_CALENDAR_SCOPE
     case 13: app_epoch=epoch; requested=scope; pending=scope; reset_received(received,[&]{page_ms.fill(0);}); break; // BEGIN_GENERATION
     case 14: credit_requested(received,requested,pending,scope); break; // CREDIT_OWNED_PAGE
     case 15: credit(received,scope); break; // MERGE_COLD_RECEIPT
     case 16: pending=outstanding(requested,received); break; // RECONCILE_PENDING
     case 17: receipt=2u; break; // RECEIPT_COMPLETE
     case 18: active=false; break; // TX_INACTIVE
     case 19: receipt=3u; requested=received&((uint64_t(1)<<24)-1u); pending=0u; break; // PAGED_INCOMPLETE
     case 20: arm=0u; defer_logged=false; break; // CONSUME_ARM
     case 21: defer_logged=true; break; // REQUEST_DEFERRED
     case 22: defer_logged=false; break; // CLEAR_DEFER_NOTICE
     case 23: ++polls; break; // POLL_CREDIT
     case 24: requested|=scope; revoke(received,scope); break; // EXTEND_SCOPE
     case 25: receipt=3u; break; // RECEIPT_EXPIRED
     case 26: arm=0u; break; // REVOKE_ARM
     case 27: receipt=0u; break; // RESET_RECEIPT_PHASE
     case 28: polls=0u; break; // RESET_POLLS
     case 29: requested&=received; pending=0u; break; // RETAIN_COMPLETED_SCOPE
     case 30: requested=0u; pending=0u; break; // CLEAR_REQUESTED_SCOPE
     case 31: app_epoch=0u; requested=0u; received=0u; pending=0u; break; // INVALIDATE_GENERATION
     case 32: started=0u; break; // CLEAR_SENT_TIMESTAMP
     case 33: sync_epoch=0u; break; // REVOKE_SYNC_EPOCH
     case 34: page_ms[size_t(scope)]=stamp; break; // STAMP_OWNED_PAGE
     case 35: page_ms[size_t(scope)]=0u; break; // CLEAR_PAGE_STAMP
     case 36: page_ms.fill(0); break; // CLEAR_PAGE_STAMPS
     default: break;
   }
 }
};
// Storage-only receipt state, reused by the actual policies. Historical member
// names are retained for existing generated bindings. No duplicate RAM/state.
struct ReferenceAppReceipts {
 std::array<uint64_t,3> native_app_masks{};
 std::array<uint32_t,4> native_app_times{};
 std::array<uint8_t,2> native_app_phase{};
 std::array<bool,2> native_app_flags{};
 std::array<uint32_t,39> main01_m6_app_page_ms{};
};
struct RegisterReceipt {
 static constexpr bool fresh(uint32_t stamp,uint32_t now,uint32_t ttl){
   return stamp!=0u&&uint32_t(now-stamp)<=ttl;
 }
 static constexpr bool source_current(uint32_t stamp,uint32_t floor,uint32_t now){
   return stamp!=0u&&floor!=0u&&uint32_t(now-stamp)<=uint32_t(now-floor);
 }
};
struct MaskedSessionReceipts {
 uint64_t page_mask=0,refresh_scope=0,failed_refresh_pages=0,retry_refresh_pages=0;
 uint32_t source_floor=0;
 // Only previously owned, nonfailed pages may regain a receipt if a
 // refresh ends before their group was requested. No raw image authority.
 uint32_t refresh_restore_mask=0;
 template<class Images> constexpr void retire(uint32_t now,Images& images){
   source_floor=now;
   refresh_restore_mask=0;
   ReceiptLedger::reset_masked_source(page_mask,refresh_scope,failed_refresh_pages,retry_refresh_pages,images);
 }
};
// Configuration receipt commit uses the existing stored image and exact
// ACK geometry. The caller has already checked the model page index.
// No receipt bit is credited here: the original owner commit orders
// image observation, phase transition and ledger credit afterwards.
template<class Incoming,class Stored>
constexpr bool commit_config_image(ReceiptKey ack,ReceiptKey expected,
    const Incoming& incoming,Stored& stored,uint32_t now){
  const auto capacity=stored.words.size();
  // Compact persistent images omit only the old zero-filled unused tail.
  // Never truncate nonzero words, or credit a geometry that cannot fit.
  if(incoming.qty!=expected.count||capacity>incoming.words.size())return false;
  for(size_t j=capacity;j<incoming.words.size();++j)if(incoming.words[j])return false;
  if(!commit_owned_image(ack,expected,capacity,capacity,
       stored.words.data(),stored.stamp,now?now:1u,
       [&](unsigned j){return incoming.words[j];}))return false;
  stored.qty=incoming.qty;
  return true;
}
// Native read transaction maintenance: operate on the existing model
// policy, not a second transaction or copied register image. The caller
// still owns wire admission and exact FC16 response commit.
// One admission projection for the existing native transaction lanes.
// An active scalar/calendar may continue its own operation, but cannot
// acquire the other lane. Maintenance owns neither edit lane. These are
// existing state predicates, not a new token, mailbox or authorization.
enum class ConfigurationLane : uint8_t { maintenance, scalar, calendar };
struct ConfigurationTransactionGate {
 template<class P> static bool idle(const P& p,ConfigurationLane lane){
   return !p.write_mode&&!p.write.pending()&&
     (lane==ConfigurationLane::scalar||!p.user_pending())&&
     (lane==ConfigurationLane::calendar||!p.edit_pending())&&
     !p.resync_active&&!p.resync_pending&&!p.alarm_request_ms&&
     !p.flags[0]&&!p.flags[1]&&!p.flags[2]&&!p.flags[3];
 }
 // Shared scalar/calendar provenance comparison. Model-specific record
 // rules and actual wire authority stay with their existing consumers.
 template<class P> static constexpr bool source_matches(const P& p,uint32_t session,
     uint32_t floor,uint16_t version,uint16_t model){
   return session&&floor&&session==p.started&&floor==p.source_floor&&
     version==p.version&&model==p.model;
 }
};
struct MaintenanceCoordinator {
 // A failed reference CURRENT group is a maintenance result, not a
 // session retirement. Admission remains with the original caller.
 // Retain genuine receipts, last complete snapshot and retry budget.
 template<class S,class Armed,class Close>
 static void reference_current_timeout(S& s,bool eligible,Armed&& armed,Close&& close){
   if(eligible){
     s.main04b_retry_pending_kind=s.main04b_auto_inflight_kind;
     s.main04b_retry_pending_epoch=s.write_arm_ms;
     s.main04b_retry_pending_generation=s.main01_m6_refresh_base_generation;
     s.main01_refresh_last_result="AUTO CURRENT INCOMPLETE / ONE RETRY PENDING 0708";
     armed();
   }
   s.main04b_auto_inflight_kind=0u;
   s.m6s_stage_mask=0;
   s.m6s_stage_epoch=0;
   s.main01_m6_refresh_active=false;
   close();
   s.main01_refresh_last_result=s.main04b_retry_pending_kind!=0u ?
     "TIMEOUT / AUTO CURRENT RETRY PENDING REAL 0708" :
     (s.main04b_retry_consumed ?
      "TIMEOUT / AUTO CURRENT RETRY EXHAUSTED" :
      "TIMEOUT / FOUR CURRENT PAGES INCOMPLETE");
 }
 // Operate on the current intent fields; never create a new request here.
 // A still-valid pending retry owns the scheduling lane until consumed.
 template<class Kind,class Epoch,class Generation,class Inflight>
 static bool reference_retry_wait(bool matches,Kind& kind,Epoch& epoch,Generation& generation,Inflight& inflight){
   if(!kind)return false;
   if(matches)return true;
   kind=0u;epoch=0u;generation=0u;inflight=0u;
   return false;
 }
 template<class Kind,class Epoch,class Generation,class SyncEpoch>
 static bool reference_pending_wait(uint32_t owner,uint32_t current_generation,
    bool periodic_enabled,bool snapshot_fresh,Kind& kind,Epoch& epoch,Generation& generation,SyncEpoch& synced){
   if(!kind)return false;
   if(epoch!=owner||(kind==2u&&(!periodic_enabled||generation!=current_generation))){
     kind=0u;epoch=0u;generation=0u;return false;
   }
   if(kind==1u&&snapshot_fresh){
     synced=owner;kind=0u;epoch=0u;generation=0u;return false;
   }
   return true;
 }
 template<class Held,class End,class Index,class LedgerIndex>
 static void reference_failed(read_lifecycle::ServiceRefreshPolicy& policy,unsigned k,uint32_t now,
    bool qualified,bool ours,bool expired,bool enabled,uint32_t sent,uint32_t armed,
    Held& held,End& last_end,Index& index,LedgerIndex& ledger_index){
   if(qualified&&ours&&expired&&enabled)policy.fail(k,now,sent!=0u,held);
   else if(qualified&&enabled&&sent&&int32_t(sent-armed)>=0)held|=uint16_t(1u<<k);
   reference_closed(now,last_end,index,ledger_index);
 }
 // Existing Universal periodic planner; begin_refresh retains its own admission.
 // Alarm is scheduled first exactly as on the original tick.
 template<class P,class Phase>
 static void schedule(P& p,uint32_t now,bool enabled,Phase exporting,uint32_t alarm_age,uint32_t full_age,bool dynamic_oem=false){
   if(!enabled||!p.ongoing||!p.qualified_once||p.phase<exporting||p.write_mode||
      p.write.pending()||p.edit_pending()||p.user_pending()||p.resync_active||p.resync_pending||
      !p.last_service||uint32_t(now-p.last_service)>=10000u)return;
   if(!p.edit_alarm_stamp||uint32_t(now-p.edit_alarm_stamp)>=alarm_age)p.request_alarm(now);
   const bool full_due=p.last_config_refresh&&uint32_t(now-p.last_config_refresh)>=full_age;
   // Only the explicitly enabled, exact iTec candidate replaces the broad
   // periodic sweep. Preserve the existing urgent lanes and all admission.
   if(dynamic_oem&&!p.is_atec&&p.source_floor&&p.oem_config_profile()&&
      p.calendar_session(now)&&read_lifecycle::UniversalReadPolicy::oem_startup_packages(p.version).all){
     if(p.alarm_request_ms)return;
     const auto due=p.due_config_mask(now);
     if(due){p.begin_refresh(now,due,false);return;}
     const auto scope=p.oem_periodic_refresh_scope(now,true,full_due);
     if(scope)p.begin_refresh(now,scope,false);
     return;
   }
   const bool all=full_due&&
      (p.is_atec||((p.refresh_allowed_mask(now)&p.full_config_mask())==p.full_config_mask()));
   const uint64_t due=all?p.full_config_mask():p.due_config_mask(now);
   if(due){p.begin_refresh(now,due,all);return;}
 }
 // Reference Service completion consumes the same already-qualified receipt
 // and source evidence as before. No credit on a passive frame alone.
 template<class Confirmed,class Held,class End,class Index,class LedgerIndex>
 static void reference_confirmed(read_lifecycle::ServiceRefreshPolicy& policy,unsigned k,uint32_t now,
      Confirmed& confirmed,Held& held,End& last_end,Index& index,LedgerIndex& ledger_index){
   confirmed|=uint16_t(1u<<k);
   policy.success(k);held&=~uint16_t(1u<<k);
   reference_closed(now,last_end,index,ledger_index);
 }
 template<class End,class Index,class LedgerIndex>
 static void reference_closed(uint32_t now,End& last_end,Index& index,LedgerIndex& ledger_index){
   last_end=now;index=255u;ledger_index=255u;
 }
 template<class P,class Transport,class Phase>
 static bool begin(P& p,uint32_t now,uint64_t mask,bool all,Phase transport){
   if(!p.ongoing||!p.qualified_once||p.phase!=transport||
      !ConfigurationTransactionGate::idle(p,ConfigurationLane::maintenance)||
      !p.fw_seen||!p.product_seen||!mask)return false;
   if(p.is_atec||all){mask=p.full_config_mask();all=true;}
   p.refresh_scope=mask&p.refresh_allowed_mask(now)&read_lifecycle::UniversalReadPolicy::requestable;
   if(!p.refresh_scope)return false;
   if(!p.is_atec&&all&&p.refresh_scope!=p.full_config_mask())all=false;
   p.maintenance_refresh=true;p.refresh_result="pending";
   p.refresh_restore_mask=p.is_atec?0u:uint32_t(p.page_mask&p.refresh_scope&~p.failed_refresh_pages);
   ReceiptLedger::revoke(p.page_mask,p.refresh_scope);p.resync_started=now;p.full_refresh=all;
   p.served[2]=p.served[3]=0;
   if(p.is_atec){p.resync_pending=true;p.flags=Transport::atec_resync();p.served.fill(0);}
   else {p.resync_active=true;p.modern_next_group();}
   return true;
 }
 // A stopped owner cannot finish a refresh or restore suspended receipts.
 // Cancellation is not a timeout: keep only genuinely committed receipts,
 // do not manufacture a failed-page backoff/retry, and do not update sweep age.
 template<class P>
 static void cancel(P& p){
   if(!p.maintenance_refresh)return;
   p.refresh_result="cancelled / native session ended";
   p.maintenance_refresh=false;p.full_refresh=false;
   p.refresh_scope=0;p.refresh_restore_mask=0;
   p.resync_active=false;p.resync_pending=false;p.resync_started=0;
   if(p.is_atec){p.flags.fill(0);p.served.fill(0);}
   else {p.flags[2]=p.flags[3]=0;p.served[2]=p.served[3]=0;}
 }
 template<class P,class Transport>
 static void finish(P& p,uint32_t now,bool timeout,unsigned image_capacity){
   if(!p.maintenance_refresh)return;
   uint64_t invalid=0;
   for(unsigned k=0;k<31u;++k)if((p.refresh_scope&p.page_mask)&(uint64_t(1)<<k)){
     const auto& im=p.config_images[k];const auto& q=Transport::pages()[k];
     if(!im.stamp||!im.qty||im.qty>image_capacity||Transport::page_index(q.address,im.qty,p.is_atec)!=int(k))invalid|=uint64_t(1)<<k;
   }
   const auto result=read_lifecycle::UniversalReadPolicy::finish(p.refresh_scope,p.page_mask,invalid,
       uint64_t(p.flags[3])|(uint64_t(p.flags[2])<<16),p.is_atec);
   const auto missing=result.missing,requested_missing=result.requested_missing;
   p.failed_refresh_pages|=requested_missing;p.retry_refresh_pages|=missing;
   ReceiptLedger::revoke(p.page_mask,requested_missing);
   // A timeout may leave later groups unrequested. Restore only receipts
   // actually owned before this transaction, still current for this source
   // and of admitted geometry. A raw stamp alone cannot create a receipt.
   const uint64_t restore=missing&~requested_missing&p.refresh_restore_mask&~p.failed_refresh_pages;
   for(unsigned k=0;k<31u;++k)if(restore&(uint64_t(1)<<k)){
     const auto& im=p.config_images[k];const auto& q=Transport::pages()[k];
     if(im.qty&&im.qty<=image_capacity&&Transport::page_index(q.address,im.qty,p.is_atec)==int(k)&&
        RegisterReceipt::source_current(im.stamp,p.source_floor,now))
       ReceiptLedger::credit(p.page_mask,uint64_t(1)<<k);
   }
   for(unsigned k=0;k<31u;++k)if(requested_missing&(uint64_t(1)<<k)){
     p.config_images[k].stamp=0;p.page_refresh_failed_ms[k]=now?now:1u;
   }
   if(timeout||missing){p.refresh_failed_ms=now?now:1u;p.refresh_result="partial / stale pages / cooldown";}
   else {p.refresh_failed_ms=0;p.refresh_result="controller pages received";}
   if(p.full_refresh&&(!p.is_atec||(!timeout&&!missing)))p.last_config_refresh=now?now:1u;
   p.maintenance_refresh=false;p.full_refresh=false;p.refresh_scope=0;p.refresh_restore_mask=0;p.resync_active=false;p.resync_pending=false;
   p.flags[2]=p.flags[3]=0;p.served[2]=p.served[3]=0;
   if(p.is_atec){p.flags=Transport::atec_idle();p.served.fill(0);}
 }
};
// Non-owning native register access. A receipt view carries no session grant,
 // never modifies words, and never reads from a desired/write image.
 // XTR preserves per-word epoch evidence and optional equality to its owned
 // snapshot; Universal preserves per-page mask, failure mask and source floor.
template<class Words,class Metadata> struct EpochRegisterView {
 const Words& words;
 const Metadata& metadata;
 constexpr bool covers(unsigned base,unsigned count) const {
   return base<=words.size()&&count<=words.size()-base&&
     base<=metadata[0].size()&&count<=metadata[0].size()-base&&
     base<=metadata[1].size()&&count<=metadata[1].size()-base;
 }
 constexpr bool fresh(unsigned base,unsigned count,uint32_t epoch,uint32_t now,uint32_t ttl) const {
   if(!covers(base,count))return false;
   for(unsigned j=0;j<count;++j)
     if(metadata[1][base+j]!=epoch||!RegisterReceipt::fresh(metadata[0][base+j],now,ttl))return false;
   return true;
 }
 // Reference single-word freshness uses its existing epoch and floor
 // convention: floor==0 is allowed by historical callers. The alternate
 // mask/floor policy is deliberately not substituted here.
 constexpr bool word_fresh(unsigned base,uint32_t epoch,uint32_t now,uint32_t ttl,uint32_t floor) const {
   if(!fresh(base,1u,epoch,now,ttl))return false;
   return uint32_t(now-metadata[0][base])<=uint32_t(now-floor);
 }
 constexpr bool coherent(unsigned base,unsigned count) const {
   if(!count||!covers(base,count))return false;
   const uint32_t stamp=metadata[0][base];
   return read_lifecycle::coherent_receipt_span(count,stamp,
     [&](unsigned j){return metadata[0][base+j];},[](unsigned){return true;});
 }
 constexpr bool matches_owned(unsigned base,unsigned count,const uint16_t* owned) const {
   if(!owned||!covers(base,count))return false;
   for(unsigned j=0;j<count;++j)if(words[base+j]!=owned[j])return false;
   return true;
 }
 constexpr bool owned_page(unsigned base,unsigned count,uint32_t epoch,uint32_t now,
                          uint32_t owned_epoch,uint32_t owned_ms,const uint16_t* owned) const {
   return count&&owned_epoch==epoch&&RegisterReceipt::fresh(owned_ms,now,300000u)&&
     fresh(base,count,epoch,now,300000u)&&coherent(base,count)&&matches_owned(base,count,owned);
 }
};
template<class W,class M> EpochRegisterView(const W&,const M&)->EpochRegisterView<W,M>;
template<class Image> struct MaskedRegisterView {
 const Image& image;
 uint64_t received,failed,scope;
 uint32_t floor;
 constexpr bool fresh(uint16_t count,uint32_t now,uint32_t ttl) const {
   return image.qty==count&&RegisterReceipt::fresh(image.stamp,now,ttl);
 }
 // A usable owned image requires evidence from this session, not only a
 // recent raw image. Keep fresh() separate for continuous exact wire replies
 // during an already admitted read-only maintenance cycle.
 constexpr bool owned_fresh(uint16_t count,uint32_t now,uint32_t ttl) const {
   return count!=0u&&count<=image.words.size()&&(received&scope)&&!(failed&scope)&&
      RegisterReceipt::source_current(image.stamp,floor,now)&&fresh(count,now,ttl);
 }
 // Caller supplies the already selected actual page geometry. Never infer
 // page authority from a passive word, address alone, or a stale receipt.
 constexpr bool read(uint16_t address,uint16_t reg,uint32_t now,uint32_t ttl,
                     uint32_t age,bool geometry_valid,uint16_t& out) const {
   if(!owned_fresh(image.qty,now,ttl)||(age&&!RegisterReceipt::fresh(image.stamp,now,age))||
      !geometry_valid||reg<address||uint32_t(reg)>=uint32_t(address)+image.qty||
      uint32_t(reg-address)>=image.words.size())return false;
   out=image.words[reg-address];return true;
 }
};
template<class I> MaskedRegisterView(const I&,uint64_t,uint64_t,uint64_t,uint32_t)->MaskedRegisterView<I>;
// Names retain existing XTR APP event numbers (persistent layout unchanged).
enum class AppEvent : uint8_t {
 Prepare=0, Arm=1, Sent=2, StopTx=3, RxHandoff=4, ResetScope=5, ResetReceipt=6,
 RearmAccepted=7, DeferUnsentService=8, CancelUnsentService=9, CancelUnsentInstallation=10,
 RevokeArmEpoch=11, RevokeCalendarScope=12, BeginGeneration=13, CreditOwnedPage=14,
 MergeColdReceipt=15, ReconcilePending=16, ReceiptComplete=17, TxInactive=18,
 PagedIncomplete=19, ConsumeArm=20, RequestDeferred=21, ClearDeferNotice=22,
 PollCredit=23, ExtendScope=24, ReceiptExpired=25, RevokeArm=26, ResetReceiptPhase=27,
 ResetPolls=28, RetainCompletedScope=29, ClearRequestedScope=30, InvalidateGeneration=31,
 ClearSentTimestamp=32, RevokeSyncEpoch=33, StampOwnedPage=34, ClearPageStamp=35, ClearPageStamps=36
};
// U03.4 uses the actual migrated RC3 receipt state. The unused U03.3
// UniversalLedger prototype now lives solely in tests.
} // namespace

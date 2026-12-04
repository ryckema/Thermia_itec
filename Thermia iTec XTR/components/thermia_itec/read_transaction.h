#pragma once
#include "read_lifecycle.h"
#include "ordered_startup.h"
#include <array>
#include <cstdint>
#include <cstddef>
namespace thermia_clean::read_transaction {
// No wire generation, admission, UART, DE, authentication or write authority.
// This layer receives events from the existing transport owner; passive observations
// must never be treated as owner ACK completions.
constexpr bool exact_export_shape(uint16_t count,uint16_t byte_count,size_t size){return byte_count==uint16_t(2u*count)&&size==9u+byte_count;}
constexpr uint16_t be16(const uint8_t* p){return uint16_t(uint16_t(p[0])<<8|p[1]);}
constexpr bool same_words(const uint16_t* a,const uint16_t* b,unsigned n){for(unsigned i=0;i<n;++i)if(a[i]!=b[i])return false;return true;}
// Commit callers run only after the already-admitted owner physically sent the ACK.
// A receipt is not a new authorization, a peer ACK or a semantic write confirmation.
// Source-specific admission, epoch/freshness rules and cache storage are external.
struct ReceiptKey {
 uint16_t address, count;
 constexpr bool matches(ReceiptKey other) const {return address==other.address && count==other.count;}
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
// Wire payload already CRC/shape validated by the native RX owner. Caller owns
// destination geometry; retain each model's timestamp convention (zero vs 1).
inline constexpr void copy_controller_words(const uint8_t* frame,unsigned count,uint16_t* out){
 for(unsigned i=0;i<count;++i)out[i]=be16(frame+7u+2u*i);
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
// Already qualified wire receipts use the same storage commit for both native models.
constexpr bool commit_wire_image(ReceiptKey source,ReceiptKey expected,const uint8_t* frame,
 unsigned capacity,uint16_t* out,uint32_t& stamp,uint32_t now){
 return commit_owned_image(source,expected,source.count,capacity,out,stamp,now,
   [&](unsigned i){return controller_word(frame,i);});
}
// Common receipt ledger operations over the existing storage. The XTR ledger
// uses requested/received/pending masks; RC3 uses received/failed/retry masks.
// The two policies retain their different request and completion rules.
struct ReceiptLedger {
 static constexpr void credit(uint64_t& received,uint64_t scope){received|=scope;}
 static constexpr void revoke(uint64_t& received,uint64_t scope){received&=~scope;}
 static constexpr uint64_t outstanding(uint64_t requested,uint64_t received){return requested&~received;}
 static constexpr void credit_requested(uint64_t& received,uint64_t requested,uint64_t& pending,uint64_t scope){
   credit(received,scope);pending=outstanding(requested,received);
 }
 static constexpr void credit_maintenance(uint64_t& received,uint64_t& failed,uint64_t& retry,uint64_t scope){
   credit(received,scope);revoke(failed,scope);revoke(retry,scope);
 }
};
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

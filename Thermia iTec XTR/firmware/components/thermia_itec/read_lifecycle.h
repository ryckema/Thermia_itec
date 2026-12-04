#pragma once
#include "model_geometry.h"
#include <array>
#include <cstdint>
#include <cstddef>
namespace thermia_clean::read_lifecycle {
// No UART, credentials, mailbox generation, or authority. The native owner is
// responsible for actual admission, transmission, ACK and epoch invalidation.
// Time comparisons deliberately retain each source policy's boundary convention.
constexpr bool receipt_window(uint8_t state,uint32_t owner,uint32_t request,uint32_t sent,uint32_t now,uint32_t limit){
 return state==1u && owner!=0u && owner==request && sent!=0u && uint32_t(now-sent)<=limit;
}
constexpr bool receipt_expired(uint8_t state,uint32_t owner,uint32_t request,uint32_t sent,uint32_t now,uint32_t limit){return state==1u&&!receipt_window(state,owner,request,sent,now,limit);}
template<class Stamps,class Epochs> bool coherent_page(const Stamps& stamps,const Epochs& epochs,unsigned base,unsigned count,uint32_t now,uint32_t age,uint32_t since,uint32_t epoch){
 const uint32_t t=stamps[base];
 if(!t||uint32_t(now-t)>age||int32_t(t-since)<0)return false;
 for(unsigned j=0;j<count;++j)if(stamps[base+j]!=t||epochs[base+j]!=epoch)return false;
 return true;
}
// Retain XTR's round-robin ordering and caller-owned failure mask.
template<class Due> int next_due(unsigned cursor,unsigned n,uint64_t excluded,Due&& due){
 for(unsigned offset=0;offset<n;++offset){const unsigned k=(cursor+offset)%n;if(!(excluded&(uint64_t(1)<<k))&&due(k))return int(k);}return -1;
}
// Core 0.1: planning only; no bus access or receipt credit. One retry of a
// failed independent read per failure streak. A sent request cools down for
// the existing generic passive receipt horizon before a new generation.
struct ServiceRefreshPolicy {
 static constexpr unsigned pages=12u;
 static constexpr uint32_t due_ms=150000u, sent_cooldown_ms=240000u, unsent_cooldown_ms=60000u;
 std::array<uint32_t,pages> failed_at{};
 uint16_t retry_used=0, sent_failed=0, cooling=0;
 void reset(){*this=ServiceRefreshPolicy{};}
 void success(unsigned k){const uint16_t b=uint16_t(1u<<k);retry_used&=~b;sent_failed&=~b;cooling&=~b;failed_at[k]=0;}
 void fail(unsigned k,uint32_t now,bool sent,uint16_t& held){
  const uint16_t b=uint16_t(1u<<k);held|=b;failed_at[k]=now;
  if(sent)sent_failed|=b;else sent_failed&=~b;
  if(!(retry_used&b))cooling|=b;else cooling&=~b;
 }
 void advance(uint32_t now,uint16_t& held){
  for(unsigned k=0;k<pages;++k){const uint16_t b=uint16_t(1u<<k);
   if(!(held&b))continue;
   if((cooling&b) && uint32_t(now-failed_at[k])>=((sent_failed&b)?sent_cooldown_ms:unsent_cooldown_ms)){
    cooling&=~b;retry_used|=b;held&=~b;
   }
  }
 }
 bool cooldown(unsigned k)const{return (cooling&(1u<<k))!=0;}
 template<class Age> static int oldest_due(unsigned cursor,uint16_t held,Age&& age){
  int result=-1;uint32_t oldest=0;
  for(unsigned n=0;n<pages;++n){const unsigned k=(cursor+n)%pages;if(held&(1u<<k))continue;
   const uint32_t a=age(k);if(a>=due_ms && (result<0 || a>oldest)){result=int(k);oldest=a;}
  }return result;
 }
};
inline ServiceRefreshPolicy& service_refresh_policy(){static ServiceRefreshPolicy p;return p;}
// Cancellation is valid only for the exact unsent generation. No ACK/source
// evidence is manufactured and another owner's scope is never cleared.
template<class Masks,class Times,class Phase,class Flags>
constexpr bool exact_unsent(uint64_t scope,uint32_t epoch,uint32_t arm,const Masks& mask,const Times& t,const Phase& phase,const Flags& flags){
 return scope && epoch && arm && t[0]==epoch && t[1]==arm && !t[2] && t[3]==epoch &&
        mask[0]==scope && mask[2]==scope && !flags[0] && phase[0]==0u && phase[1]==0u;
}
// Source: Universal 0.1.0-beta.1 RC3, cm930_modern::Policy read maintenance.
// These are planning rules only. They are NOT an owned receipt ledger or a TX offer.
struct UniversalReadPolicy {
 static constexpr uint64_t requestable=(uint64_t(1)<<31)-1u,all_config=(uint64_t(1)<<32)-1u;
 static constexpr uint64_t xt_core=(uint64_t(1)<<0)|(uint64_t(1)<<15)|(uint64_t(1)<<31);
 static constexpr uint32_t backoff=120000u,config_ttl=90000u,atec_age=45000u,modern_age=60000u,calendar_age=240000u,full_age=1200000u;
 static constexpr uint64_t bit(unsigned i){return uint64_t(1)<<i;}
 static constexpr unsigned count(uint64_t mask,unsigned n){unsigned c=0;for(unsigned i=0;i<n;++i)c+=bool(mask&bit(i));return c;}
 static constexpr bool config_ready(uint64_t received,bool xt,bool rejoined,uint64_t topology){
  if(xt&&topology){const auto required=topology&(rejoined?requestable:all_config);return (received&required)==required;}
  if(xt&&!rejoined)return (received&xt_core)==xt_core&&count(received,32)>=31u;
  const auto required=rejoined?requestable:all_config;return (received&required)==required;
 }
 static constexpr uint64_t full_scope(bool xt,uint64_t topology){return xt&&topology?(topology&requestable):requestable;}
 static constexpr bool periodic(unsigned i,bool atec){return i==0u||i==3u||(!atec&&(i==4u||i==16u||i==29u))||(atec&&(i==2u||i==16u));}
 static constexpr uint16_t preferred_count(unsigned i,bool atec){const auto&q=universal::ObservedGeometry::data[i];return atec&&q.alt?q.alt:q.count;}
 struct Image {uint32_t stamp=0;uint16_t qty=0;};
 using Images=std::array<Image,31>;
 using Failures=std::array<uint32_t,31>;
 static constexpr uint64_t allowed(uint32_t now,bool atec,uint64_t full,uint32_t failed,const Failures& failures){
  if(atec)return failed&&uint32_t(now-failed)<backoff?0u:full;
  uint64_t mask=requestable;for(unsigned i=0;i<31;++i)if(failures[i]&&uint32_t(now-failures[i])<backoff)mask&=~bit(i);return mask;
 }
 template<class ImageArray>
 static constexpr uint64_t due(uint32_t now,bool atec,const ImageArray& images,uint64_t full,uint64_t calendar,uint64_t failed,uint64_t retry,uint64_t permitted){
  uint64_t mask=0;const uint32_t age=atec?atec_age:modern_age;
  for(unsigned i=0;i<31;++i){if(!periodic(i,atec))continue;const auto c=preferred_count(i,atec);const auto&p=images[i];
   if(!atec&&p.qty&&p.qty!=c)continue;
   if(!p.stamp||p.qty!=c||uint32_t(now-p.stamp)>=age)mask|=bit(i);
  }
  return (atec?mask:((mask|calendar|failed|retry)&full))&permitted;
 }
 // Page-index mask only. No wire-format fields or message construction.
 static constexpr uint64_t next_group(uint64_t scope,uint64_t received){uint64_t result=0;unsigned n=0;for(unsigned i=0;i<31&&n<4;++i)if((scope&bit(i))&&!(received&bit(i))){result|=bit(i);++n;}return result;}
 struct Completion {uint64_t missing,requested_missing;};
 static constexpr Completion finish(uint64_t scope,uint64_t received,uint64_t invalid,uint64_t outstanding,bool atec){
  const auto missing=(scope&~received)|invalid;
  return {missing,atec?missing:((missing&outstanding)|invalid)};
 }
};
} // namespace

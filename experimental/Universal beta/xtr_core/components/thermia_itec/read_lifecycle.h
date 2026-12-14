#pragma once
#include "model_geometry.h"
#include "model_registry.h"
#include "parameter_registry.h"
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
using ::thermia_clean::universal::coherent_receipt_span;
template<class Stamps,class Epochs> bool coherent_page(const Stamps& stamps,const Epochs& epochs,unsigned base,unsigned count,uint32_t now,uint32_t age,uint32_t since,uint32_t epoch){
 if(!count||base>=stamps.size()||count>stamps.size()-base||base>=epochs.size()||count>epochs.size()-base)return false;
 const uint32_t t=stamps[base];
 if(!t||uint32_t(now-t)>age||int32_t(t-since)<0)return false;
 return coherent_receipt_span(count,t,[&](unsigned j){return stamps[base+j];},
   [&](unsigned j){return epochs[base+j]==epoch;});
}
// The existing reference timer lanes live in the same Runtime as the
// native session. No new interval or task. Preserve zero/wrap conventions.
struct ReferenceCadence {
 enum Lane:unsigned {provenance,current,alarm,clock,dhw,calendar,lanes};
 std::array<uint32_t,lanes> last{};
 bool due(Lane lane,uint32_t now,uint32_t interval){
   auto& stamp=last[lane];
   if(stamp&&uint32_t(now-stamp)<interval)return false;
   stamp=now?now:1u;return true;
 }
};
// Shared ordered candidate traversal. Route-specific filters, age priority,
// group size and retry ownership remain in their original policies.
// The callback returns true to stop; it receives only eligible indices.
template<class Visit>
constexpr void visit_eligible_pages(unsigned cursor,unsigned n,uint64_t excluded,Visit&& visit){
 for(unsigned offset=0;offset<n;++offset){
  const unsigned k=(cursor+offset)%n;
  if(!(excluded&(uint64_t(1)<<k))&&visit(k))return;
 }
}
// Retain XTR's round-robin ordering and caller-owned failure mask.
template<class Due> int next_due(unsigned cursor,unsigned n,uint64_t excluded,Due&& due){
 int result=-1;
 visit_eligible_pages(cursor,n,excluded,[&](unsigned k){if(!due(k))return false;result=int(k);return true;});
 return result;
}
// Core 0.1: planning only; no bus access or receipt credit. One retry of a
// failed independent read per failure streak. A sent request cools down for
// the existing generic passive receipt horizon before a new generation.
// Project universal configuration-page demand onto the existing reference
// Service lane order by address. No new reference page or request scope.
struct ReferenceServiceDemand {uint16_t conditions=0,values=0;};
constexpr uint64_t reference_service_config_mask(){
 using namespace ::thermia_clean::parameter_registry;
 uint64_t mask=0;
 for(auto i:native_service_page_indices)mask|=config_page_bit(native_app_page_starts[i]);
 return mask;
}
constexpr uint16_t reference_service_lanes(uint64_t scope){
 using namespace ::thermia_clean::parameter_registry;
 uint16_t lanes=0;
 for(unsigned k=0;k<native_service_page_indices.size();++k)
   if(scope&config_page_bit(native_app_page_starts[native_service_page_indices[k]]))
     lanes|=uint16_t(1u<<k);
 return lanes;
}
static_assert(reference_service_lanes(reference_service_config_mask())==0x0fffu);
constexpr ReferenceServiceDemand project_reference_service_demand(
    const ::thermia_clean::parameter_registry::OemConfigDemand& plan){
 if(!plan.identity)return {};
 const auto eligible=plan.scope&~plan.excluded;
 return {reference_service_lanes(eligible&plan.missing_conditions),
         reference_service_lanes(eligible&plan.missing_values)};
}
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
  visit_eligible_pages(cursor,pages,held,[&](unsigned k){
   const uint32_t a=age(k);if(a>=due_ms && (result<0 || a>oldest)){result=int(k);oldest=a;}
   return false;
  });return result;
 }
 // Only reorder pages already due under the original policy.
 // Oldest-first wins at the existing 300s freshness limit, including
 // missing receipts. Fresh and held lanes can never become eligible.
 template<class Age> static int demand_due(unsigned cursor,uint16_t held,
       ReferenceServiceDemand demand,Age&& age){
  const int baseline=oldest_due(cursor,held,age);
  if(baseline<0||age(unsigned(baseline))>=300000u)return baseline;
  if(demand.conditions){
   const int k=oldest_due(cursor,uint16_t(held|uint16_t(~demand.conditions)),age);
   if(k>=0)return k;
  }
  if(demand.values){
   const int k=oldest_due(cursor,uint16_t(held|uint16_t(~demand.values)),age);
   if(k>=0)return k;
  }
  return baseline;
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
 // Exact model identity classification shared by passive evidence and native
 // synchronization. A recognized family is not session or write authority.
 static bool xt_model(uint16_t version,uint16_t product){
  using R=universal::Registry;
  return R::xt_model(version,product);
 }
 static constexpr unsigned runtime_required(bool atec,bool xt){return atec||xt?9u:8u;}
 // Keep the validated XTR runtime contract in the common geometry policy.
 // Both selectors exist in the OEM ABI; the XTR candidate requires a real
 // receipt for 0870 instead of 0834, never history/alarm as a substitute.
 static constexpr uint64_t xtr_runtime_mask() {
  using G=universal::ObservedGeometry;
  static_assert(!G::xtr_phase(0x0834u).runtime_phase&&G::xtr_phase(0x0870u).runtime_phase);
  return ((((uint64_t(1)<<runtime_required(false,false))-1u)<<32)&
          ~bit(unsigned(G::index(0x0834u))))|bit(unsigned(G::index(0x0870u)));
 }
 static constexpr uint64_t runtime_mask(bool atec,bool xt,bool xtr_contract=false){
  if(xtr_contract&&!atec&&!xt)return xtr_runtime_mask();
  return ((uint64_t(1)<<runtime_required(atec,xt))-1u)<<32;
 }
 static constexpr bool runtime_ready(uint64_t received,bool atec,bool xt){
  const auto required=runtime_mask(atec,xt);return (received&required)==required;
 }
 // Common exact-model geometry. The caller retains its existing route and
 // XTR rollout decision; a family match cannot enable a native session.
 static constexpr uint64_t runtime_mask_for(uint16_t version,uint16_t product,bool atec,bool xtr_contract){
  using R=universal::Registry;
  return runtime_mask(atec,!atec&&R::xt_model(version,product),
                      xtr_contract&&R::xtr_model(version,product));
 }
 static constexpr unsigned runtime_count_for(uint64_t mask){return count(mask>>32u,10u);}
 // Only the previously qualified XT topology may narrow a retained scope.
 // Other families retain the full known requirements until model evidence
 // supports a different contract. The cold bootstrap page is not requested
 // during retained synchronization.
 static constexpr uint64_t config_required(bool xt,bool rejoined,uint64_t topology){
  const auto scope=rejoined?requestable:all_config;
  return xt&&topology?(topology&scope):scope;
 }
 static constexpr unsigned config_minimum(bool xt,bool rejoined,uint64_t topology){
  return xt&&!rejoined&&!topology?31u:count(config_required(xt,rejoined,topology),32);
 }
 static constexpr bool config_ready(uint64_t received,bool xt,bool rejoined,uint64_t topology){
  if(xt&&!rejoined&&!topology)return (received&xt_core)==xt_core&&count(received,32)>=31u;
  const auto required=config_required(xt,rejoined,topology);return (received&required)==required;
 }
 static constexpr uint64_t full_scope(bool xt,uint64_t topology){return config_required(xt,true,topology);}
 static constexpr bool periodic(unsigned i,bool atec){
  return i<31u&&(atec?(i==0u||i==2u||i==3u||i==16u):
    bool(::thermia_clean::parameter_registry::itec_user_periodic_scope()&bit(i)));
 }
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
  for(unsigned i=0;i<31;++i){if(!periodic(i,atec))continue;auto c=preferred_count(i,atec);const auto&p=images[i];
   // Refresh requests address a page, not a word count. A controller-origin
   // alternate image already admitted by FC16 uses the same page index.
   // Preserve the existing ATEC rule and refuse unrecognized iTec geometry.
   // This does not authorize an FC03 reply with a different word count.
   if(!atec&&p.qty){
    if(!universal::ObservedGeometry::count_matches(universal::ObservedGeometry::data[i],p.qty,false))continue;
    c=p.qty;
   }
   if(!p.stamp||p.qty!=c||uint32_t(now-p.stamp)>=age)mask|=bit(i);
  }
  return (atec?mask:((mask|calendar|failed|retry)&full))&permitted;
 }
 // Page-index mask only. No wire-format fields or message construction.
 static constexpr uint64_t next_group(uint64_t scope,uint64_t received){
  uint64_t result=0;unsigned n=0;
  visit_eligible_pages(0u,31u,~scope|received,[&](unsigned i){result|=bit(i);return ++n==4u;});
  return result;
 }
 // OEM Connect 2.1.105 CM930 significant-register union, projected to the
 // existing config page indices using the OEM request-range definitions.
 // Sources: all sensor/configuration/operation/alarm formulas, conditions,
 // dynamic min/max/default, exact info-version definitions and firmware field.
 // The OEM union includes conditionally applicable parameters; it is a
 // scheduling priority, NOT proof of word coverage or a reduced join contract.
 // OEM parameter-map readiness uses only sensor/configuration dependencies.
 // Last significant word per package (one-based); zero = not requested.
 // A coherent contiguous image containing the last word contains all earlier
 // required words. This is coverage, not semantic validity of every value.
 inline static constexpr std::array<uint8_t,32> oem_legacy_map_words={13,9,21,2,11,8,12,0,0,0,20,0,0,0,0,16,3,33,33,33,33,33,33,33,33,33,33,33,29,7,0,0};
 // Derived from Connect 2.1.105 sensors/configurations formulas, conditions,
 // min/max/default and modbus-flags ranges, with only exact firmware
 // conditions evaluated. Installation-dependent fields remain in the union.
 // 230: no smart_price_state (1190) or verification_code (1798).
 // 232..241: those fields exist; 1014/1084/1348 require >=242.
 // 1347 is also referenced independently of the >=241 enable descriptor.
 inline static constexpr std::array<uint8_t,32> oem_modern_230_map_words={13,9,21,2,11,8,12,0,0,0,20,0,0,0,0,18,4,33,33,33,33,33,33,33,33,33,33,33,29,7,0,0};
 inline static constexpr std::array<uint8_t,32> oem_modern_232_241_map_words={13,9,21,2,11,8,12,0,0,1,20,0,0,0,0,18,4,33,33,33,33,33,33,33,33,33,33,33,29,7,0,19};
 inline static constexpr std::array<uint8_t,32> oem_modern_map_words={15,9,21,15,11,8,12,0,0,1,20,0,0,0,0,19,4,33,33,33,33,33,33,33,33,33,33,33,29,7,0,19};
 static constexpr uint64_t map_scope(const std::array<uint8_t,32>& words){
  uint64_t result=0;
  for(unsigned i=0;i<32u;++i)if(words[i])result|=bit(i);
  return result;
 }
 struct OemStartupPackages {uint64_t all,prerequisites,parameter_map;const std::array<uint8_t,32>* map_words;};
 static constexpr OemStartupPackages oem_startup_packages(uint16_t version){
  switch(version){
   case 111u:case 120u:case 122u:case 200u:case 210u:
    return {0x7fff847full,0x00018420ull,0x3fff847full,&oem_legacy_map_words}; // 24 config packages, legacy
   // Preserve the full startup/operation/alarm request union and priority.
   // Only the parameter-map diagnostic is narrowed by OEM version guards.
   case 230u:
    return {0xffff867full,0x00018420ull,map_scope(oem_modern_230_map_words),&oem_modern_230_map_words};
   case 232u:case 240u:case 241u:
    return {0xffff867full,0x00018420ull,map_scope(oem_modern_232_241_map_words),&oem_modern_232_241_map_words};
   case 242u:case 243u:
    return {0xffff867full,0x00018420ull,map_scope(oem_modern_map_words),&oem_modern_map_words};
   default:return {0u,0u,0u,nullptr}; // no inferred OEM version or ATEC expansion
  }
 }
 // The OEM parameter-map configuration subset is a separate observation,
 // never a transport gate. Geometry limitations are reported separately
 // from missing/stale receipts and cannot cause repeated startup requests.
 struct OemParameterConfigCoverage {
  uint64_t required=0,covered=0,missing=0,geometry=0;
 };
 template<class Read> static constexpr OemParameterConfigCoverage oem_parameter_config_coverage(uint16_t version,Read&& read){
  const auto oem=oem_startup_packages(version);
  OemParameterConfigCoverage result{};
  if(!oem.map_words)return result;
  result.required=oem.parameter_map;
  for(unsigned i=0;i<32u;++i){
   const auto n=(*oem.map_words)[i];
   if(!n)continue;
   const auto& pg=universal::ObservedGeometry::data[i];
   if(n>pg.count){result.geometry|=bit(i);continue;}
   if(read(uint16_t(pg.address+n-1u)))result.covered|=bit(i);
   else result.missing|=bit(i);
  }
  return result;
 }
 // One OEM priority order for incomplete cold export and qualified periodic
 // maintenance. Eligibility, deadlines and physical receipt credit stay with
 // the caller. General fallback is cold-only; no bootstrap-only requests.
 static constexpr uint64_t oem_priority_group(uint64_t eligible,uint64_t anchors,
     const ::thermia_clean::parameter_registry::OemConfigDemand& demand,
     uint16_t version,unsigned budget,bool general_fallback){
  eligible&=requestable;
  if(budget>4u)budget=4u;
  const uint64_t applicable=demand.identity?(demand.scope&~demand.excluded):0u;
  const auto oem=oem_startup_packages(demand.identity?version:0u);
  const uint64_t priority[]={anchors,applicable&demand.missing_conditions,
                             oem.prerequisites,applicable&demand.missing_values,
                             oem.parameter_map,oem.all,general_fallback?eligible:0u};
  uint64_t result=0;
  for(const auto tier:priority){
   if(!budget)break;
   visit_eligible_pages(0u,31u,~(tier&eligible)|result,[&](unsigned i){result|=bit(i);return --budget==0u;});
  }
  return result;
 }
 // New periodic candidate: only admitted, actually overdue pages. A static
 // OEM dependency never makes a healthy short image stale or requests an
 // absent/out-of-geometry word. Existing one-shot and full sweep stay separate.
 static constexpr uint64_t oem_periodic_group(uint64_t permitted,uint64_t overdue,
     const ::thermia_clean::parameter_registry::OemConfigDemand& demand,uint16_t version){
  if(!demand.identity||!oem_startup_packages(version).all)return 0u;
  return oem_priority_group(permitted&overdue&~demand.excluded,0u,demand,version,4u,false);
 }
 // Cold completion only: preserve the existing admission contract and
 // requestable geometry. Mandatory XT anchors precede existing dynamic
 // dependencies and the complete OEM configuration demand. General pages
 // remain the final fallback. Never grant receipt credit or request a received page.
 static constexpr uint64_t cold_completion_group(uint64_t received,bool xt,uint64_t topology,
     const ::thermia_clean::parameter_registry::OemConfigDemand& demand,uint16_t version=0u){
  if(!(received&bit(31))||config_ready(received,xt,false,topology))return 0;
  const uint64_t missing=config_required(xt,false,topology)&requestable&~received;
  const bool xt_partial=xt&&!topology;
  const uint64_t anchors=xt_partial?(missing&xt_core):0u;
  unsigned budget=4u;
  if(xt_partial){
   const unsigned have=count(received,32),need=have<31u?31u-have:0u;
   const unsigned anchor_need=count(anchors,31);
   const unsigned total=need>anchor_need?need:anchor_need;
   if(total<budget)budget=total;
  }
  return oem_priority_group(missing,anchors,demand,version,budget,true);
 }
 struct Completion {uint64_t missing,requested_missing;};
 static constexpr Completion finish(uint64_t scope,uint64_t received,uint64_t invalid,uint64_t outstanding,bool atec){
  const auto missing=(scope&~received)|invalid;
  return {missing,atec?missing:((missing&outstanding)|invalid)};
 }
};
} // namespace

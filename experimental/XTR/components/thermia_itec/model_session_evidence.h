#pragma once
#include "model_geometry.h"
#include "model_registry.h"
#include "read_lifecycle.h"
#include <cstring>
namespace thermia_clean::universal {
// RC3 reference coverage rules, not a native owner or admission predicate.
// A fresh observed page cannot stand in for an ACK from our own transmitter.
struct ModelSessionEvidence {
 static constexpr uint64_t requestable_config=read_lifecycle::UniversalReadPolicy::requestable;
 static constexpr uint64_t all_config=read_lifecycle::UniversalReadPolicy::all_config;
 static constexpr uint64_t xt_cold_core=read_lifecycle::UniversalReadPolicy::xt_core;
 static bool exact_outdoor(uint16_t v,uint16_t m){
  return Registry::itec_outdoor(v,m)||Registry::family_for(v,m)==Registry::Family::atec;
 }
 static bool atec(uint16_t v){const auto*p=Registry::profile_for(v);return p&&p->product_register==1340;}
 static bool xt(uint16_t v,uint16_t m){return read_lifecycle::UniversalReadPolicy::xt_model(v,m);}
 // The observed reference now uses the same proven runtime geometry as the
 // native contract. Other XTR identities retain the historical RC3 coverage
 // definition until representative evidence exists. No build flag is a receipt.
 static uint64_t runtime_mask(uint16_t v,uint16_t m){
  return read_lifecycle::UniversalReadPolicy::runtime_mask_for(v,m,atec(v),Registry::xtr_reference_model(v,m));
 }
 static unsigned runtime_required(uint16_t v,uint16_t m){return read_lifecycle::UniversalReadPolicy::runtime_count_for(runtime_mask(v,m));}
 static constexpr unsigned count(uint64_t mask,unsigned start,unsigned n){unsigned c=0;for(unsigned i=start;i<start+n;++i)c+=unsigned((mask>>i)&1u);return c;}
 static bool cold_coverage(uint64_t mask,uint16_t v,uint16_t m){return exact_outdoor(v,m)&&read_lifecycle::UniversalReadPolicy::config_ready(mask,xt(v,m),false,0);}
 static bool retained_coverage(uint64_t mask,uint16_t v,uint16_t m){return exact_outdoor(v,m)&&read_lifecycle::UniversalReadPolicy::config_ready(mask,xt(v,m),true,0);}
 static bool runtime_coverage(uint64_t mask,uint16_t v,uint16_t m){const auto required=runtime_mask(v,m);return exact_outdoor(v,m)&&(mask&required)==required;}
 // Only the most recently observed shape for each start counts. Contradictory
 // shapes at identical timestamp are ambiguous, not fresh coverage.
 template<class Shapes> static uint64_t observed_mask(const Shapes& shapes,uint32_t now,bool is_atec){
  uint64_t mask=0;
  for(size_t i=0;i<ObservedGeometry::size;++i){
   const auto &p=ObservedGeometry::data[i];uint32_t age=UINT32_MAX;uint16_t qty=0;bool ambiguous=false;
   for(const auto&s:shapes){if(s.start!=p.address||!s.stamp)continue;const uint32_t a=now-s.stamp;
    if(a>=(s.start<1800?3600000u:90000u))continue;
    if(a<age){age=a;qty=s.count;ambiguous=false;}else if(a==age&&qty!=s.count)ambiguous=true;
   }
   if(!ambiguous&&age!=UINT32_MAX&&ObservedGeometry::count_matches(p,qty,is_atec))mask|=uint64_t(1)<<i;
  }
  return mask;
 }
};
}

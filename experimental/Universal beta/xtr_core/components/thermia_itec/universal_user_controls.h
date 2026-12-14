#pragma once
// U04: HA presentation/dispatch metadata only. The existing native Policy is
// still the sole authority for ranges, page geometry, commands and readback.
#include <cstring>
#include <cstdint>
#include <cmath>
#include "parameter_registry.h"
namespace thermia_clean::universal_user_controls {
struct Control { unsigned descriptor, key; const char *label; };
// Compatibility projection; the registry owns descriptor, key and label.
constexpr auto user_controls_from_registry(){
 const auto& definitions=::thermia_clean::parameter_registry::itec_user_parameters;
 std::array<Control,sizeof(definitions)/sizeof(definitions[0])> out{};
 for(unsigned i=0;i<out.size();++i)
  out[i]={definitions[i].descriptor,definitions[i].key,definitions[i].ha_label};
 return out;
}
inline constexpr auto controls=user_controls_from_registry();
// U07 RC4: explicit TEST selector only; these keys are deliberately NOT
// mapped from routine Write User descriptors. ATEC 2.2.0 family external
// evidence (gateway 20 Oct 2026); no local or wider-model validation implied.
// Periodic top heating: only already enabled configurations, no disable test.
struct AtecTestControl { unsigned key, page, offset; int lo,hi; const char *label; bool needs_aux; };
inline constexpr AtecTestControl atec_tests[] = {
 {18,2,13,30,55,"ATEC TEST DHW start (30-55 C)",false},
 {19,2,14,5,40,"ATEC TEST DHW time (5-40 min)",false},
 {20,2,15,1,90,"ATEC TEST top heating interval (1-90 days)",true},
 {21,2,16,1,10,"ATEC TEST top heating time (1-10 h)",true},
 {22,3,2,5,40,"ATEC TEST heating time (5-40 min)",false},
 {23,3,3,1,15,"ATEC TEST heating hysteresis (1-15)",false},
 {24,3,4,30,70,"ATEC TEST heating max return (30-70 C)",false},
 {25,3,5,10,30,"ATEC TEST heating start interval (10-30)",false},
 {26,3,7,-20,-1,"ATEC TEST heating outdoor stop (-20 to -1 C)",false}
};
inline constexpr const AtecTestControl* atec_test(unsigned k) {
 for(const auto& c:atec_tests)if(c.key==k)return &c;return nullptr;
}
inline constexpr unsigned xtr_service_heating_time=::thermia_clean::parameter_registry::service_writable_parameter(36u)->key;
inline constexpr const char* xtr_service_heating_time_label=::thermia_clean::parameter_registry::service_writable_parameter(36u)->label;
using XtrServiceTest=::thermia_clean::parameter_registry::ServiceParameter;
inline constexpr auto& xtr_service_tests=::thermia_clean::parameter_registry::itec_service_writable;
inline constexpr const XtrServiceTest* xtr_service_test(unsigned k){
 return ::thermia_clean::parameter_registry::service_write_key(k);
}
// Tagged descriptors are reserved for the existing one-shot individual HA dispatcher.
inline constexpr unsigned service_direct_base=2000u;
inline constexpr const XtrServiceTest* service_direct_test(unsigned k){
 if(k<service_direct_base||k>service_direct_base+140u)return nullptr;
 return ::thermia_clean::parameter_registry::service_writable_parameter(k-service_direct_base);
}
inline constexpr unsigned canonical_service_key(unsigned k){
 if(const auto* t=service_direct_test(k))return t->key;
 return k;
}
inline constexpr unsigned invalid_key=99u;
inline unsigned descriptor_key(unsigned d) { if(const auto* c=::thermia_clean::parameter_registry::itec_user_descriptor(d))return c->key;return invalid_key; }
inline unsigned label_key(const char* label) { if(label)for(const auto& t:xtr_service_tests)if(std::strcmp(label,t.label)==0)return t.key; if(label)for(const auto& c:controls)if(std::strcmp(c.label,label)==0)return c.key;if(label)for(const auto& c:atec_tests)if(std::strcmp(c.label,label)==0)return c.key;return invalid_key; }
inline const char* key_label(unsigned k) { k=canonical_service_key(k); if(const auto* t=xtr_service_test(k))return t->label; for(const auto& c:controls)if(c.key==k)return c.label;if(const auto* a=atec_test(k))return a->label;return nullptr; }
inline const char* mode_label(float v) {
 static constexpr const char* labels[]={"Off","Auto","Compressor","Auxiliary Heater","Hot Water"};
 return std::isfinite(v)&&v>=0&&v<=4&&v==std::round(v)?labels[unsigned(v)]:"Unavailable";
}
// Grant is a UI one-shot only, not a native authorization or receipt.
inline bool grant_matches(uint32_t selected,uint32_t granted,uint32_t session,uint32_t granted_session) {
 return selected&&selected==granted&&session&&session==granted_session;
}
// The ordinary Service switch uses the existing grant fields for one-shot
// TEST or explicitly enabled source-bound routine mode. No second grant.
inline bool service_ha_grant(bool enabled_mode,bool service_build,bool xtr,bool service_switch,
                             bool individual_switch,uint32_t selected,uint32_t granted,
                             uint32_t session,uint32_t granted_session) {
 return enabled_mode&&service_build&&xtr&&service_switch&&!individual_switch&&
   grant_matches(selected,granted,session,granted_session);
}
// Do not release the foreign-display quarantine on a second scheduler tick.
// A different controller receipt is required after leaving the foreign route.
struct SettingsHandoff {
 bool awaiting_legacy=false;
 uint32_t last_foreign_receipt=0;
 bool suppress_legacy(bool foreign,bool conflict,uint32_t receipt) {
  if(foreign||conflict){awaiting_legacy=true;last_foreign_receipt=receipt;return true;}
  if(awaiting_legacy&&receipt&&receipt!=last_foreign_receipt)awaiting_legacy=false;
  return awaiting_legacy;
 }
};
}

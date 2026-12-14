#pragma once
// Optional read-only export of existing, qualified observation state.
// No UART, cache writes, session changes, HA control or wall-clock inference.
#include <cstdint>
#include <cstdio>
#include <cmath>
#include <string>
#include <initializer_list>
#ifdef USE_ESP32
#include <esp_random.h>
#endif
namespace thermia_clean::ai_telemetry {
enum Quality : unsigned { ok=0, missing=1, stale=2, bus_stale=3, unqualified_model=4, unqualified_session=5, invalid_value=6 };
struct Sample { float value; uint32_t age; Quality q; };
inline Sample sample(bool bus,bool model,bool valid,float value,uint32_t stamp,uint32_t now,uint32_t ttl,float lo,float hi,bool session=true) {
  if(!bus) return {NAN,0,bus_stale};
  if(!model) return {NAN,0,unqualified_model};
  if(!session) return {NAN,0,unqualified_session};
  if(!valid) return {NAN,0,missing};
  const uint32_t age=now-stamp;
  if(age>ttl) return {NAN,age,stale};
  if(!std::isfinite(value)||value<lo||value>hi) return {NAN,0,invalid_value};
  return {value,age,ok};
}
// Caller-owned bounded buffer; publish_state copies the bytes synchronously.
// On failure return the same immutable error string as the legacy wrapper.
inline const char* render_into(char (&out)[256],const char* group,uint64_t boot,uint64_t sequence,uint32_t now,uint32_t session,std::initializer_list<Sample> samples) {
  // HA state limit: 255 bytes. Fail closed, never truncate JSON.
  char sid[16];
  if(session) std::snprintf(sid,sizeof(sid),"%lu",static_cast<unsigned long>(session));
  else std::snprintf(sid,sizeof(sid),"null");
  int n=std::snprintf(out,sizeof(out),"{\"g\":\"%s\",\"b\":\"%016llx\",\"s\":%llu,\"t\":%lu,\"sid\":%s,\"v\":[",group,
      static_cast<unsigned long long>(boot),static_cast<unsigned long long>(sequence),static_cast<unsigned long>(now),sid);
  if(n<0||size_t(n)>=sizeof(out))return "{\"error\":\"overflow\"}";
  size_t used=size_t(n); bool first=true;
  for(const auto& x:samples) {
    char value[32],age[16];
    if(x.q==ok && std::isfinite(x.value))std::snprintf(value,sizeof(value),"%.3f",double(x.value));
    else std::snprintf(value,sizeof(value),"null");
    if(x.q==ok||x.q==stale)std::snprintf(age,sizeof(age),"%lu",static_cast<unsigned long>(x.age));
    else std::snprintf(age,sizeof(age),"null");
    n=std::snprintf(out+used,sizeof(out)-used,"%s[%s,%s,%u]",first?"":",",value,age,unsigned(x.q));
    if(n<0||size_t(n)>=sizeof(out)-used)return "{\"error\":\"overflow\"}";
    used+=size_t(n);first=false;
  }
  n=std::snprintf(out+used,sizeof(out)-used,"]}");
  if(n<0||size_t(n)>=sizeof(out)-used)return "{\"error\":\"overflow\"}";
  return out;
}
inline std::string render(const char* group,uint64_t boot,uint64_t sequence,uint32_t now,uint32_t session,std::initializer_list<Sample> samples) {
  char out[256];
  return render_into(out,group,boot,sequence,now,session,samples);
}
#ifdef USE_ESP32
inline uint64_t boot_id() {
  // Volatile random boot token; not a clock, credential or controller session.
  static const uint64_t id=(uint64_t(esp_random())<<32)|uint64_t(esp_random());
  return id;
}
inline uint64_t next_sequence(){static uint64_t seq=0;return ++seq;}
#endif
} // namespace thermia_clean::ai_telemetry

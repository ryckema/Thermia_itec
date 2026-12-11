#pragma once
// Candidate additive implementation for an explicitly selected new wire pair.
// v1.0 renderer and existing eight entity IDs stay unchanged.
#include "ai_telemetry.h"
namespace thermia_clean::ai_telemetry {
inline const char* render_v11_into(char (&out)[256],const char* group,uint64_t boot,uint64_t sequence,uint64_t now,uint32_t session,bool qualified_xtr,std::initializer_list<Sample> samples) {
  char sid[16];
  if(!qualified_xtr && session)return "{\"error\":\"identity\"}";
  if(session) std::snprintf(sid,sizeof(sid),"%lu",static_cast<unsigned long>(session));
  else std::snprintf(sid,sizeof(sid),"null");
  int n=std::snprintf(out,sizeof(out),"{\"g\":\"%s\",\"b\":\"%016llx\",\"s\":%llu,\"t\":%llu,\"sid\":%s,\"i\":%s,\"v\":[",group,
    static_cast<unsigned long long>(boot),static_cast<unsigned long long>(sequence),static_cast<unsigned long long>(now),sid,qualified_xtr?"[242,23]":"null");
  if(n<0||size_t(n)>=sizeof(out))return "{\"error\":\"overflow\"}";
  size_t used=size_t(n); bool first=true;
  for(const auto& x:samples){
    // Format each tuple once, directly into the bounded final buffer.
    // Preserve the previous 31-character value limit and all error results.
    if(x.q==ok){
      if(!qualified_xtr||!std::isfinite(x.value)||uint64_t(x.age)>now)return "{\"error\":\"identity_or_sample\"}";
      n=std::snprintf(out+used,sizeof(out)-used,"%s[%.3f,%lu,0]",first?"":",",double(x.value),static_cast<unsigned long>(x.age));
      if(n<0||size_t(n)>=sizeof(out)-used)return "{\"error\":\"overflow\"}";
      unsigned age_digits=1;
      for(uint32_t age=x.age;age>=10u;age/=10u)++age_digits;
      // Tuple punctuation contributes five bytes, plus a leading comma if needed.
      if(size_t(n)>=32u+age_digits+(first?5u:6u))return "{\"error\":\"overflow\"}";
    }else if(x.q==stale){
      n=std::snprintf(out+used,sizeof(out)-used,"%s[null,%lu,%u]",first?"":",",static_cast<unsigned long>(x.age),unsigned(x.q));
    }else{
      n=std::snprintf(out+used,sizeof(out)-used,"%s[null,null,%u]",first?"":",",unsigned(x.q));
    }
    if(n<0||size_t(n)>=sizeof(out)-used)return "{\"error\":\"overflow\"}";
    used+=size_t(n);first=false;
  }
  n=std::snprintf(out+used,sizeof(out)-used,"]}");
  if(n<0||size_t(n)>=sizeof(out)-used)return "{\"error\":\"overflow\"}";
  return out;
}
inline std::string render_v11(const char* group,uint64_t boot,uint64_t sequence,uint64_t now,uint32_t session,bool qualified_xtr,std::initializer_list<Sample> samples) {
  char out[256];
  return render_v11_into(out,group,boot,sequence,now,session,qualified_xtr,samples);
}
} // namespace

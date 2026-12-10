#pragma once
#include "model_registry.h"
#include <array>
#include <cstdio>
#include <string>
#include <cstring>
namespace thermia_clean::universal {
// Descriptive observation only. No native permission or model-dependent TX.
struct Identity {
  struct Word { uint16_t value=0; uint32_t stamp=0; bool seen=false; };
  std::array<Word,3> words{};
  uint32_t epoch=0, last_bus=0, last_controller=0;
  bool bus_seen=false, controller_seen=false;
  static bool recent(const Word &w,uint32_t now,uint32_t ttl) {
    return w.seen && uint32_t(now-w.stamp)<ttl;
  }
  static uint16_t be(const uint8_t *p) {return uint16_t(uint16_t(p[0])<<8|p[1]);}
  // Same passive observation boundary as the supplied Universal RC3.
  // Recognition never participates in approval or changes the existing native policy.
  static bool observation_boundary(const uint8_t *b,size_t n) {
    return n==29u && b[0]==15u && b[1]==23u && be(b+2)==0x0730u && be(b+4)==8u &&
           be(b+6)==0x071cu && be(b+8)==8u && b[10]==16u;
  }
  // Both active and passive paths use the same controller observation
  // boundary and field extraction. Callers retain their own expiry and
  // epoch/receipt semantics; neither function grants session ownership.
  static bool source_boundary(const uint8_t* b,size_t n,uint32_t now,
                              bool bus_seen,uint32_t last_bus,bool controller_seen,uint32_t last_controller) {
    return observation_boundary(b,n) || (bus_seen && uint32_t(now-last_bus)>=5000u) ||
           (n && b[0]==2u && controller_seen && uint32_t(now-last_controller)>=5000u);
  }
  static uint8_t export_fields(const uint8_t* b,size_t n,std::array<uint16_t,3>& fields) {
    if(n<9u || b[0]!=15u || b[1]!=16u)return 0;
    const uint16_t start=be(b+2),count=be(b+4);
    if(!count || count>123u || uint32_t(start)+count>65536u || b[6]!=2u*count || n!=9u+2u*count)return 0;
    constexpr uint16_t targets[]={2151,1337,1340};
    uint8_t mask=0;
    for(unsigned i=0;i<3u;++i)if(targets[i]>=start&&uint32_t(targets[i])<uint32_t(start)+count){
      fields[i]=be(b+7u+2u*(targets[i]-start));mask|=uint8_t(1u<<i);
    }
    return mask;
  }
  // Called on the existing V5 parser's released CRC-valid frames, once per frame.
  void observe(const uint8_t *b,size_t n,uint32_t now,uint32_t current_epoch) {
    if(epoch!=current_epoch || source_boundary(b,n,now,bus_seen,last_bus,controller_seen,last_controller)) {
      words={}; controller_seen=false;
    }
    // Expire old samples while the bus is active, preventing resurrection at millis wrap.
    if(words[0].seen && !recent(words[0],now,300000u)) words={};
    for(size_t i=1;i<words.size();++i)
      if(words[i].seen && !recent(words[i],now,3600000u)) words[i].seen=false;
    epoch=current_epoch; last_bus=now; bus_seen=true;
    if(n && b[0]==2u) {last_controller=now; controller_seen=true;}
    std::array<uint16_t,3> fields{};
    const uint8_t mask=export_fields(b,n,fields);
    if((mask&1u)&&words[0].seen&&words[0].value!=fields[0])words={};
    for(unsigned i=0;i<3u;++i)if(mask&(1u<<i))words[i]={fields[i],now,true};
  }
  std::string describe(uint32_t now,uint32_t current_epoch) const {
    if(epoch!=current_epoch || !bus_seen || uint32_t(now-last_bus)>=10001u) return "UNAVAILABLE / bus or session stale";
    if(!recent(words[0],now,300000u)) return "UNAVAILABLE / firmware not observed or stale";
    const uint16_t v=words[0].value; const auto *p=Registry::profile_for(v);
    char text[200];
    if(!p) {std::snprintf(text,sizeof(text),"UNKNOWN / raw firmware %u / no exact encoding",unsigned(v));return text;}
    const auto *m=Registry::map_for(v);const auto &w=words[p->product_register==1337u?1u:2u];
    const bool fresh=recent(w,now,3600000u);const char *name=fresh?Registry::model_for(m,w.value):nullptr;
    const char *basis=Registry::exact(v)?"OBSERVED":"OEM FALLBACK / provisional";
    if(name) std::snprintf(text,sizeof(text),"%s / %u.%u.%u / %s / %s",p->name,unsigned(v/100u),unsigned(v/10u%10u),unsigned(v%10u),name,basis);
    else if(fresh) std::snprintf(text,sizeof(text),"%s / %u.%u.%u / unknown model %u / %s",p->name,unsigned(v/100u),unsigned(v/10u%10u),unsigned(v%10u),unsigned(w.value),basis);
    else std::snprintf(text,sizeof(text),"%s / %u.%u.%u / model awaiting page / %s",p->name,unsigned(v/100u),unsigned(v/10u%10u),unsigned(v%10u),basis);
    return text;
  }
  std::string qualification(uint32_t now,uint32_t current_epoch) const {
    if(epoch!=current_epoch || !bus_seen || uint32_t(now-last_bus)>=10001u || !recent(words[0],now,300000u)) return "UNKNOWN / observation incomplete / no authorization";
    const auto v=words[0].value;const auto *p=Registry::profile_for(v);
    if(!p) return "UNKNOWN FIRMWARE / no authorization";
    const auto &w=words[p->product_register==1337u?1u:2u];
    if(!recent(w,now,3600000u)) return "AWAITING PRODUCT / no authorization";
    const char *name=Registry::model_for(Registry::map_for(v),w.value);
    if(!name) return "UNKNOWN PRODUCT / no authorization";
    if(std::strstr(name,"NO_OUTDOOR_UNIT")) return "NO OUTDOOR UNIT / no authorization";
    if(!Registry::exact(v)) return "FALLBACK TABLE / no authorization";
    if(v==242u && w.value==23u) return "XTR REFERENCE MATCH / existing policy unchanged";
    return "OTHER MODEL IDENTIFIED / XTR firmware only / no authorization";
  }
};
}

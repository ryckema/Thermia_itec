#pragma once
#include "ai_receipt_clock.h"
#include "ai_telemetry_v11.h"
namespace thermia_clean::ai_telemetry {
// Export-only guard. Legacy instantiation is stateless and uses original wire.
// Slots are assigned to sources, not entity publications or cache values.
template<bool V11,size_t N> struct ExportClock;
template<size_t N> struct ExportClock<false,N> {
  void begin(uint64_t) {}
  void observe(size_t,uint32_t) {}
  bool fresh(size_t,uint32_t,uint32_t) {return true;}
  Sample qualify(size_t,uint32_t,uint32_t,Sample x,bool=false) {return x;}
  const char* snapshot_into(char (&out)[256],const char* g,uint64_t b,uint64_t s,uint64_t t,uint32_t sid,bool,std::initializer_list<Sample> v) {
    return render_into(out,g,b,s,uint32_t(t),sid,v);
  }
  std::string snapshot(const char* g,uint64_t b,uint64_t s,uint64_t t,uint32_t sid,bool model,std::initializer_list<Sample> v) {
    char out[256];return snapshot_into(out,g,b,s,t,sid,model,v);
  }
};
template<size_t N> struct ExportClock<true,N> {
  ReceiptClock<N> clock;
  void begin(uint64_t t) {clock.begin(t);}
  void observe(size_t i,uint32_t stamp) {clock.observe(i,stamp);}
  bool fresh(size_t i,uint32_t stamp,uint32_t ttl) {
    const bool known=clock.fresh(i,stamp,ttl);
    return stamp!=0u && known;
  }
  Sample qualify(size_t i,uint32_t stamp,uint32_t ttl,Sample x,bool discrete=false) {
    // All raw slots were observed before gates. A rejected page can return
    // stamp zero; never overwrite the retained receipt with that zero.
    if(x.q!=ok && x.q!=stale)return x;
    const uint64_t r=clock.observe(i,stamp);
    if(!stamp || r==ReceiptSlot::unknown || r>clock.now || clock.now-r>UINT32_MAX)return {NAN,0,missing};
    const uint32_t age=uint32_t(clock.now-r);
    if(age>ttl)return {NAN,age,stale};
    if(x.q!=ok)return {NAN,0,missing};
    if(discrete && std::trunc(x.value)!=x.value)return {NAN,0,invalid_value};
    return {x.value,age,ok};
  }
  const char* snapshot_into(char (&out)[256],const char* g,uint64_t b,uint64_t s,uint64_t t,uint32_t sid,bool model,std::initializer_list<Sample> v) {
    return render_v11_into(out,g,b,s,t,sid,model,v);
  }
  std::string snapshot(const char* g,uint64_t b,uint64_t s,uint64_t t,uint32_t sid,bool model,std::initializer_list<Sample> v) {
    char out[256];return snapshot_into(out,g,b,s,t,sid,model,v);
  }
};
} // namespace

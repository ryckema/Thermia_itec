#pragma once
// Universal RC3 page order and XTR native RX taxonomy. MIT notice retained.
// A page shape is not a controller receipt, session admission or write permission.
#include <array>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <string>
namespace thermia_clean::universal {
// Common span coherence: compare every word's observation stamp and retain
// the caller's independent provenance predicate. No age or authority inferred.
template<class StampAt,class ValidAt> constexpr bool coherent_receipt_span(
 unsigned count,uint32_t stamp,StampAt&& stamp_at,ValidAt&& valid_at){
 if(!count)return false;
 for(unsigned j=0;j<count;++j)if(stamp_at(j)!=stamp||!valid_at(j))return false;
 return true;
}
struct ObservedGeometry {
 enum : uint8_t { XtrCache=1, XtrExport=2, XtrRuntime=4, XtrEntry=8, XtrAudit=16 };
 struct Page {uint16_t address,count,alt; uint8_t xtr_flags;};
 inline static constexpr Page data[] = {
  {0x03E8u,14u,13u,1u},
  {0x03FCu,11u,0u,1u},
  {0x0410u,22u,21u,1u},
  {0x042Eu,15u,0u,25u},
  {0x0442u,13u,0u,25u},
  {0x0456u,12u,0u,19u},
  {0x046Au,18u,0u,19u},
  {0x047Eu,19u,0u,19u},
  {0x0492u,11u,9u,19u},
  {0x04A6u,13u,0u,19u},
  {0x04BAu,22u,0u,3u},
  {0x04D8u,27u,0u,19u},
  {0x04F6u,14u,0u,19u},
  {0x050Au,19u,0u,19u},
  {0x051Eu,10u,9u,19u},
  {0x0532u,18u,0u,19u},
  {0x0546u,20u,0u,3u},
  {0x055Au,33u,0u,18u},
  {0x057Bu,33u,0u,18u},
  {0x059Cu,33u,0u,2u},
  {0x05BDu,33u,0u,18u},
  {0x05DEu,33u,0u,18u},
  {0x05FFu,33u,0u,2u},
  {0x0620u,33u,0u,18u},
  {0x0641u,33u,0u,18u},
  {0x0662u,33u,0u,2u},
  {0x0683u,33u,0u,18u},
  {0x06A4u,33u,0u,18u},
  {0x06C5u,33u,0u,18u},
  {0x06EAu,7u,0u,19u},
  {0x06F1u,3u,0u,18u},
  {0x06F4u,19u,0u,16u},
  {0x07D0u,19u,0u,20u},
  {0x07E4u,17u,0u,20u},
  {0x07F8u,17u,0u,20u},
  {0x080Cu,18u,0u,20u},
  {0x0820u,18u,0u,21u},
  {0x0834u,18u,0u,0u},
  {0x0848u,23u,0u,20u},
  {0x0864u,4u,0u,20u},
  {0x0870u,17u,0u,20u},
  {0x0884u,60u,0u,20u},
  {0x085Fu,5u,0u,18u},
 };
 static constexpr const auto& pages(){return data;}
 static constexpr size_t size=sizeof(data)/sizeof(data[0]);
 // The final alarm page retains its historical sequence index. Search the
 // ordered prefix without moving any page or adding an auxiliary lookup table.
 static constexpr bool ordered_lookup_valid(){
   if(size<2u)return false;
   for(size_t i=0;i<size-1u;++i){
     if(data[i].address==data[size-1u].address)return false;
     if(i && data[i-1u].address>=data[i].address)return false;
   }
   return true;
 }
 static constexpr int index(uint16_t a){
   if(a==data[size-1u].address)return int(size-1u);
   size_t lo=0,hi=size-1u;
   while(lo<hi){
     const size_t mid=lo+(hi-lo)/2u;
     const uint16_t address=data[mid].address;
     if(a==address)return int(mid);
     if(a<address)hi=mid;else lo=mid+1u;
   }
   return -1;
 }
 static constexpr const Page* find(uint16_t a){const int i=index(a);return i>=0?&data[i]:nullptr;}
 static constexpr uint16_t primary_count(uint16_t a){const int i=index(a);return i>=0?data[i].count:0;}
 static constexpr bool count_matches(const Page&p,uint16_t n,bool atec){return atec?n==(p.alt?p.alt:p.count):n==p.count||(p.alt&&n==p.alt);}
 static constexpr int matches(uint16_t a,uint16_t n,bool atec){const int i=index(a);return i>=0&&count_matches(data[i],n,atec)?i:-1;}
 static constexpr bool xtr_cache(uint16_t a,uint16_t n){const int i=index(a);return i>=0&&(data[i].xtr_flags&XtrCache)&&count_matches(data[i],n,false);}
 struct XtrPhase {uint16_t expected=0,alt=0; bool export_phase=false,runtime_phase=false,normal_entry_phase=false,shape_audit=false;};
 static constexpr XtrPhase xtr_phase(uint16_t a){const int i=index(a);if(i<0)return {};const auto&p=data[i];if(!(p.xtr_flags&uint8_t(XtrExport|XtrRuntime|XtrEntry|XtrAudit)))return {};return {p.count,p.alt,bool(p.xtr_flags&XtrExport),bool(p.xtr_flags&XtrRuntime),bool(p.xtr_flags&XtrEntry),bool(p.xtr_flags&XtrAudit)};}
};
static_assert(ObservedGeometry::size==43);
static_assert(ObservedGeometry::ordered_lookup_valid(), "Page lookup requires a sorted prefix and unique final page");
static_assert(ObservedGeometry::primary_count(0x03E8)==14);
static_assert(!ObservedGeometry::xtr_cache(0x0834,18));
static_assert(!ObservedGeometry::xtr_phase(0x0834).runtime_phase);
// Connect 2.0.18/2.1.105 modbus-flags logical configuration ranges.
 // These ranges are NOT admitted FC16 counts. The observed 1000/13, /14
 // and 1330/18 exports do not contain the two >=2.4.2 OEM words.
 struct OemPowerLimitGeometry {
  static constexpr uint16_t limit_start=1000u,install_start=1330u,logical_count=20u;
  static constexpr uint16_t limit_word=1014u,enabled_word=1348u;
 };
 static_assert(OemPowerLimitGeometry::limit_word-OemPowerLimitGeometry::limit_start< OemPowerLimitGeometry::logical_count);
 static_assert(OemPowerLimitGeometry::enabled_word-OemPowerLimitGeometry::install_start< OemPowerLimitGeometry::logical_count);
struct ObservedCacheShape {uint16_t start=0,count=0;uint32_t stamp=0;};
class ObservedRegisterCache {
 public:
 using Shape=ObservedCacheShape;
 static constexpr size_t logical_words=1240, stored_words=1040;
 private:
 // The admission rule has always rejected 1800..1999. No receipt can
 // populate those 200 logical slots; retain all admitted words and stamps.
 static constexpr size_t packed(uint16_t reg) noexcept {
   return reg>=1000u && reg<1800u ? reg-1000u :
          reg>=2000u && reg<2240u ? reg-1200u : stored_words;
 }
 static constexpr uint16_t address(size_t i) noexcept {
   return uint16_t(i<800u?i+1000u:i+1200u);
 }
 static bool recent(uint32_t s,uint32_t now,uint32_t ttl){return s&&uint32_t(now-s)<ttl;}
 static uint16_t be(const uint8_t* p){return uint16_t((uint16_t(p[0])<<8)|p[1]);}
 std::array<uint16_t,stored_words> words{};
 std::array<uint32_t,stored_words> stamps{};
 public:
 std::array<Shape,64> shapes{};
 uint32_t rejected=0,overflow=0;
 void clear(){stamps.fill(0);shapes.fill(Shape{});}
 static bool allowed(uint16_t start,uint16_t count){
   const uint32_t end=uint32_t(start)+count;
   return count && count<=123 && ((start>=1000&&end<=1800)||(start>=2000&&end<=2240));
 }
 void observe(const uint8_t* b,size_t n,uint32_t now,bool reset){
   if(reset) clear();
   if(n<9||b[0]!=15||b[1]!=16) return;
   const uint16_t start=be(b+2),count=be(b+4);
   if(!allowed(start,count)||b[6]!=2u*count||n!=9u+2u*count){++rejected;return;}
   const uint32_t t=now?now:1u;
   // A shorter revision of the same page must not leave the old trailing words current.
   // Keep an overlapping word only if it was received separately after the old page.
   for(auto &old:shapes)if(old.stamp&&old.start==start&&old.count>count){
     for(unsigned i=count;i<old.count;++i)if(stamps[packed(start)+i]==old.stamp)stamps[packed(start)+i]=0;
   }
   for(unsigned i=0;i<count;++i){words[packed(start)+i]=be(b+7+2*i);stamps[packed(start)+i]=t;}
   for(auto &s:shapes)if(s.start==start&&s.count==count){s.stamp=t;return;}
   for(auto &s:shapes)if(!s.stamp){s={start,count,t};return;}
   ++overflow; // diagnostic only; data remains available
 }
 bool get(uint16_t reg,uint32_t now,uint16_t &out)const{
   const auto i=packed(reg);
   if(i>=stored_words||!recent(stamps[i],now,reg<1800?3600000u:90000u))return false;
   out=words[i];return true;
 }
 // Presentation callers must still qualify shape and common receipt.
 uint32_t stamp_at(uint16_t reg) const noexcept {
   const auto i=packed(reg);return i<stored_words?stamps[i]:0u;
 }
 const uint16_t* page_words(uint16_t start,uint16_t count) const noexcept {
   return allowed(start,count)?words.data()+packed(start):nullptr;
 }
 template<class TTL> void expire_words(uint32_t now,TTL ttl) {
   for(size_t i=0;i<stored_words;++i)if(stamps[i]&&uint32_t(now-stamps[i])>=ttl(address(i)))stamps[i]=0;
 }
 unsigned fresh_words(uint32_t now,bool config)const{
   unsigned n=0;uint16_t v;
   for(uint16_t r=config?1000:2000;r<(config?1800:2240);++r)if(get(r,now,v))++n;
   return n;
 }
 std::string geometry(uint32_t now) const {
   unsigned c=0,r=0;char buf[200];
   for(const auto&s:shapes)if(recent(s.stamp,now,s.start<1800?3600000u:90000u)){if(s.start<1800)++c;else ++r;}
   std::snprintf(buf,sizeof(buf),"FC16 shapes cfg=%u runtime=%u | 03E8=%u/%u 0410=%u/%u 0492=%u/%u 051E=%u/%u | observed, not sync proof",c,r,
    has(1000,13,now),has(1000,14,now),has(1040,21,now),has(1040,22,now),has(1170,9,now),has(1170,11,now),has(1310,9,now),has(1310,10,now));
   return buf;
 }
 unsigned has(uint16_t a,uint16_t n,uint32_t now)const{
   for(const auto&s:shapes)if(s.start==a&&s.count==n&&recent(s.stamp,now,a<1800?3600000u:90000u))return 1;
   return 0;
 }
};


// OEM distribution circuit installation and constant-mode conditions.
// Buffered selectors are documented 0=off, 1=curve, 2=constant in all four OEM profiles.
// The unbuffered fallback selectors have different semantics; keep their existing predicate.
template<class Read>
inline bool oem_distribution_configured(Read read,bool atec,bool second,bool constant_only) {
 uint16_t buffer=0,selection=0;
 if(!read(1334u,buffer))return false;
 const auto positive=[](uint16_t v){return v>0u&&v<32768u;};
 if(buffer==1u)return read(second?1333u:1332u,selection)&&
   (constant_only?selection==2u:(selection==1u||selection==2u));
 if(buffer!=0u)return false;
 const uint16_t fallback=uint16_t((atec?1342u:1339u)+(second?1u:0u));
 if(read(fallback,selection)&&(constant_only?selection==3u:positive(selection)))return true;
 return read(second?1229u:1228u,selection)&&selection==1u;
}
// OEM heat_curve2/heat_curve3 conditions, distinct from the constant
// temperature and general distribution-presence predicates above.
template<class Read>
inline bool oem_itec_distribution_curve_configured(Read read,bool second) {
 uint16_t buffer=0,selection=0;
 if(!read(1334u,buffer))return false;
 if(buffer==1u)return read(second?1333u:1332u,selection)&&selection==1u;
 if(buffer!=0u)return false;
 if(read(second?1340u:1339u,selection)&&selection==2u)return true;
 return read(second?1229u:1228u,selection)&&selection==1u;
}
template<class Read>
inline bool oem_itec_distribution_present(Read read,bool second) {
 return oem_distribution_configured(read,false,second,false);
}

} // namespace

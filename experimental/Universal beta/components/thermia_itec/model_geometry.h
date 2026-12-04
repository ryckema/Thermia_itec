#pragma once
// Universal RC3 page order and XTR native RX taxonomy. MIT notice retained.
// A page shape is not a controller receipt, session admission or write permission.
#include <array>
#include <cstddef>
#include <cstdint>
namespace thermia_clean::universal {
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
 // Keep the historical final alarm-page sequence index; search the sorted prefix.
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
} // namespace

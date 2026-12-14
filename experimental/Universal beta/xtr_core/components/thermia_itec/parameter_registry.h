#pragma once
#include <string>
// PRIVATE dev085.6 geometry registry. Geometry is not write permission.
// Legacy index order and sentinel entries are intentional; read descriptors are separate from writes.
#include "model_geometry.h"
#include "model_registry.h"
#include <array>
#include <cstdint>
#include <functional>
#include <cstddef>
#include <limits>
namespace thermia_clean::parameter_registry {
inline constexpr std::array<uint16_t,39> native_app_page_starts = {0x03E8,0x03FC,0x0410,0x042E,0x0442,0x0456,0x046A,0x04A6,0x04BA,0x0532,0x0546,0x055A,0x057B,0x059C,0x05BD,0x05DE,0x05FF,0x0620,0x0641,0x0662,0x0683,0x06A4,0x06C5,0x06EA,0x06F4,0x07D0,0x07E4,0x07F8,0x080C,0x0820,0x0848,0x0864,0x0870,0x047E,0x0492,0x04D8,0x04F6,0x050A,0x051E};
constexpr auto app_counts_from_geometry() {
  std::array<uint8_t,39> counts{};
  for(size_t i=0;i<counts.size();++i) counts[i]=uint8_t(universal::ObservedGeometry::primary_count(native_app_page_starts[i]));
  return counts;
}
inline constexpr auto native_app_page_counts = app_counts_from_geometry();
constexpr bool app_geometry_complete(){for(auto n:native_app_page_counts)if(!n)return false;return true;}
static_assert(app_geometry_complete());
inline constexpr std::array<uint8_t,12> native_service_page_indices = {9,5,1,6,8,7,33,34,35,36,37,38};
inline constexpr std::array<uint16_t,175> w2r6_descriptor_geometry = {0x03E8,14,0,3,0x0001,1,0x0001,0x0442,13,11,3,0x0010,1,0x0010,0x0546,20,13,2,0x0001,0,0x0001,0x03E8,14,1,3,0x0001,1,0x0001,0x03E8,14,2,3,0x0001,1,0x0001,0x03E8,14,3,3,0x0001,1,0x0001,0x03E8,14,4,3,0x0001,1,0x0001,0x03E8,14,5,3,0x0001,1,0x0001,0x03E8,14,6,3,0x0001,1,0x0001,0x03E8,14,7,3,0x0001,1,0x0001,0x03E8,14,8,3,0x0001,1,0x0001,0x03E8,14,12,3,0x0001,1,0x0001,0x042E,15,1,3,0x0008,1,0x0008,0x042E,15,5,3,0x0008,1,0x0008,0x0442,13,0,3,0x0010,1,0x0010,0x0442,13,1,3,0x0010,1,0x0010,0x0442,13,3,3,0x0010,1,0x0010,0x0442,13,7,3,0x0010,1,0x0010,0x0442,13,10,3,0x0010,1,0x0010,0x0442,13,12,3,0x0010,1,0x0010,0x057B,33,0,2,0x0004,0,0x0004,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0x042E,15,0,3,0x0008,1,0x0008,0x042E,15,2,3,0x0008,1,0x0008};

static_assert(w2r6_descriptor_geometry.size() == 25u * 7u);
static_assert(native_app_page_starts.size() == native_app_page_counts.size());
constexpr bool service_page_indices_valid() {
  for (auto index : native_service_page_indices)
    if (index >= native_app_page_starts.size()) return false;
  return true;
}
static_assert(service_page_indices_valid());
// A single geometry decision supplies all four legacy Service accessors.
struct ServiceGeometry { unsigned page, count, word, mask; };
constexpr ServiceGeometry service_geometry(unsigned d) noexcept {
  if (d == 140u) return {0x0546u,20u,0u,1u};
  if ((d>=121u && d<=125u) || d==136u) return {0x0532u,18u,d-120u,0x8000u};
  if ((d>=100u && d<=105u) || d==110u || d==111u) return {0x046Au,18u,d-100u,64u};
  if (d==80u || d==81u || d==82u || d==83u || d==91u) return {0x0456u,12u,d-80u,32u};
  if (d==70u || d==71u) return {0x047Eu,19u,d-70u,128u};
  if (d>=60u && d<=69u && d!=63u) return {0x0492u,11u,d-60u,256u};
  if (d>=45u && d<=52u) return {0x0442u,13u,d-40u,16u};
  if (d>=33u && d<=36u) return {0x042Eu,15u,d-30u,8u};
  // Preserve the original fallback even for non-admitted descriptor IDs.
  return {0x0410u,22u,d,4u};
}
// Compact scalar subset of the CM930 legacy and modern OEM definitions.
// Thermia Connect 2.1.105-s1: identical read/write formulas and ranges in
// 1.1.1-2.1.0 and 2.3.0-2.4.3. Keys/labels are our existing HA ABI.
// Dependencies are required current controller words, not permission to TX.
// Boost/RTC and Service transforms retain their dedicated transactions.
enum class ScalarEncoding : uint8_t { Unsigned, Signed };
struct ScalarParameter {
  unsigned key;
  uint16_t address, dependency;
  int16_t minimum, maximum;
  ScalarEncoding encoding;
  const char* label; // diagnostic/semantic name, not the HA selector label
  unsigned descriptor; // existing one-based Write User descriptor
  const char* ha_label; // stable existing selector string
  int16_t xt_xtr_minimum=std::numeric_limits<int16_t>::min();
};
inline constexpr ScalarParameter itec_user_parameters[] = {
  {0,1012,0,10,30,ScalarEncoding::Unsigned,"Room setpoint",12u,"Room setpoint (10-30 C)"},
  {1,1000,0,22,56,ScalarEncoding::Unsigned,"Heating curve",1u,"Heating curve (22-56 C)"},
  {2,1006,0,0,30,ScalarEncoding::Unsigned,"Heat stop",9u,"Heat stop (0-30 C)"},
  {3,1070,0,0,1,ScalarEncoding::Unsigned,"Hot water enabled",24u,"Hot water (0 Off, 1 On)"},
  {4,1363,0,0,4,ScalarEncoding::Unsigned,"Operating mode",3u,"Operating mode (0 Off, 1 Auto, 2 Compressor, 3 Aux, 4 Hot Water)"},
  {7,1001,0,10,50,ScalarEncoding::Unsigned,"Heating minimum",4u,"Heating minimum (10-50 C)",20},
  {8,1002,0,40,85,ScalarEncoding::Unsigned,"Heating maximum",5u,"Heating maximum (40-85 C)"},
  {9,1003,0,-5,5,ScalarEncoding::Signed,"Curve +5",6u,"Curve +5 (-5 to 5 C)"},
  {10,1004,0,-5,5,ScalarEncoding::Signed,"Curve 0",7u,"Curve 0 (-5 to 5 C)"},
  {11,1005,0,-5,5,ScalarEncoding::Signed,"Curve -5",8u,"Curve -5 (-5 to 5 C)"},
  {12,1007,0,10,30,ScalarEncoding::Unsigned,"Setback temperature",10u,"Setback temperature (10-30 C)"},
  {13,1008,0,0,4,ScalarEncoding::Unsigned,"Room factor",11u,"Room factor (0-4)"},
  {14,1071,0,0,2,ScalarEncoding::Unsigned,"Hot water mode",13u,"Hot water mode (0 Comfort, 1 Eco, 2 model-specific)"},
  {15,1090,1352,0,1,ScalarEncoding::Unsigned,"Cooling on",15u,"Cooling on (0 Off, 1 On)"},
  {16,1091,1352,5,40,ScalarEncoding::Unsigned,"Cooling desired temperature",16u,"Cooling desired temperature (5-40 C)",7},
  {17,1093,1352,0,50,ScalarEncoding::Unsigned,"Cooling outdoor activation",17u,"Cooling outdoor activation (0-50 C)",10},
};
struct ConfigWord {unsigned page,offset;};
constexpr ConfigWord config_word(uint16_t address) noexcept {
  for(unsigned i=0;i<32u;++i){
    const auto& g=universal::ObservedGeometry::data[i];
    if(address>=g.address&&unsigned(address-g.address)<g.count)
      return {i,unsigned(address-g.address)};
  }
  return {99u,99u};
}
// OEM modern >=2.4.2 defines these two configuration words, but neither
// is carried by admitted native configuration geometry (1000/14, 1330/18).
// Passive observation mappings do not confer native receipts or request scope.
static_assert(config_word(1014u).page==99u&&config_word(1348u).page==99u,
              "Reconcile OEM power-limit read authority if geometry changes");
constexpr const ScalarParameter* itec_user_parameter(unsigned key) noexcept {
  for(const auto& d:itec_user_parameters)if(d.key==key)return &d;
  return nullptr;
}
constexpr const ScalarParameter* itec_user_descriptor(unsigned descriptor) noexcept {
  for(const auto& d:itec_user_parameters)if(d.descriptor==descriptor)return &d;
  return nullptr;
}
constexpr int scalar_target_minimum(const ScalarParameter& d,bool xt_xtr) noexcept {
  return xt_xtr&&d.xt_xtr_minimum>d.minimum?d.xt_xtr_minimum:d.minimum;
}
inline constexpr int itec_heat_cool_separation=3; // existing XT/XTR panel rule
constexpr bool valid_itec_user_parameters() noexcept {
  for(unsigned i=0;i<sizeof(itec_user_parameters)/sizeof(itec_user_parameters[0]);++i){
    const auto& d=itec_user_parameters[i];
    if(config_word(d.address).page>=32u||d.minimum>d.maximum||
       !d.descriptor||d.descriptor>25u||!d.ha_label||
       itec_user_descriptor(d.descriptor)!=&d||d.xt_xtr_minimum>d.maximum||
       (d.minimum<0)!=(d.encoding==ScalarEncoding::Signed)||
       (d.dependency&&config_word(d.dependency).page>=32u))return false;
    // The historical 25-descriptor wire table includes commands and
    // unsupported/sentinel rows. Verify its scalar projection without
    // treating all legacy descriptors as ordinary User controls.
    const unsigned row=(d.descriptor-1u)*7u;
    if(w2r6_descriptor_geometry[row]+w2r6_descriptor_geometry[row+2u]!=d.address||
       w2r6_descriptor_geometry[row+2u]>=w2r6_descriptor_geometry[row+1u])return false;
    for(unsigned j=0;j<i;++j)
      if(itec_user_parameters[j].key==d.key||itec_user_parameters[j].address==d.address)return false;
  }
  return true;
}
static_assert(valid_itec_user_parameters());
static_assert(config_word(1352).page==16u&&config_word(1352).offset==2u);
constexpr int decode_scalar(const ScalarParameter& d,uint16_t raw) noexcept {
  return d.encoding==ScalarEncoding::Signed&&raw>=0x8000u?int(raw)-65536:int(raw);
}
// OEM {register} > 0 is signed; unsigned formulas explicitly use :u.
// A nonzero negative raw word is not an installed-function witness.
constexpr bool oem_positive_word(uint16_t raw) noexcept {
  return raw>0u&&raw<0x8000u;
}
constexpr bool scalar_in_range(const ScalarParameter& d,int value) noexcept {
  return value>=d.minimum&&value<=d.maximum;
}
// Existing Service read and write policies share one descriptor per
// parameter. OEM 2.1.105 has a matching register formula for 18 of these
// 42 descriptors; this is not evidence that every local range or condition
// is identical. In particular retain the commissioned XTR DHW minimum
// (30 rather than OEM 29), local auxiliary/current predicates, and existing
// model-specific write scope. The other 24 are local mappings, not claimed
// as OEM Connect definitions. No descriptor grants transport authority.
enum class ServiceEvidence : uint8_t { OemFormula, LocalMapping };
enum ServiceDependency : uint8_t { Tank=1u, Buffer=2u, Current=4u, Aux=8u, Mode=16u, Cooling=32u };
struct ServiceParameter {
  unsigned key,descriptor;
  int lo,hi; // existing raw write bounds, not display units
  const char* label;
  int tenths_factor,read_lo,read_hi;
  bool signed_word;
  unsigned read_dependencies,write_dependencies;
  ServiceEvidence evidence;
};
// Preserve the exact existing write selector order and keys. Read-only
// descriptors have no write key or label, and never enter that selector.
inline constexpr ServiceParameter itec_service_writable[] = {
  {213u,13u,30,55,"XTR SERVICE TEST DHW Start Temperature [raw 30..55]",10,300,550,false,0u,0u,ServiceEvidence::OemFormula},
  {214u,14u,5,40,"XTR SERVICE TEST DHW Production Time [raw 5..40]",10,50,400,false,0u,0u,ServiceEvidence::OemFormula},
  {215u,15u,0,90,"XTR SERVICE TEST DHW Legionella Interval [raw 0..90]",10,0,900,false,Aux,Aux|Mode,ServiceEvidence::OemFormula},
  {216u,16u,0,10,"XTR SERVICE TEST DHW Legionella Duration [raw 0..10]",10,0,100,false,Aux|Mode,Aux|Mode,ServiceEvidence::OemFormula},
  {217u,17u,50,65,"XTR SERVICE TEST DHW Legionella Stop Temperature [raw 50..65]",10,500,650,false,Aux|Mode,Aux|Mode,ServiceEvidence::LocalMapping},
  {218u,18u,0,20,"XTR SERVICE TEST DHW Lower Sensor Influence (5 percent per step) [raw 0..20]",50,0,1000,false,0u,0u,ServiceEvidence::OemFormula},
  {219u,19u,0,6,"XTR SERVICE TEST DHW Eco Lower Sensor Influence (5 percent per step) [raw 0..6]",50,0,300,false,0u,0u,ServiceEvidence::OemFormula},
  {220u,20u,30,65,"XTR SERVICE TEST DHW Stop Temperature [raw 30..65]",10,300,650,false,0u,0u,ServiceEvidence::OemFormula},
  {233u,33u,1,20,"XTR SERVICE TEST Heating Start (minus 5 per step) [raw 1..20]",-50,-1000,-50,true,0u,0u,ServiceEvidence::LocalMapping},
  {234u,34u,-20,0,"XTR SERVICE TEST Heating Stop (minus 5 per step) [raw -20..0]",-50,0,1000,true,0u,0u,ServiceEvidence::LocalMapping},
  {235u,35u,1,30,"XTR SERVICE TEST Heating Startup Time [raw 1..30]",10,10,300,false,0u,0u,ServiceEvidence::LocalMapping},
  {27u,36u,5,40,"XTR SERVICE TEST Heating Time (one minute step)",10,50,400,false,0u,0u,ServiceEvidence::LocalMapping},
  {245u,45u,-20,-1,"XTR SERVICE TEST Cooling Start (5 per step) [raw -20..-1]",50,-1000,-50,true,0u,0u,ServiceEvidence::LocalMapping},
  {246u,46u,0,20,"XTR SERVICE TEST Cooling Stop (5 per step) [raw 0..20]",50,0,1000,true,0u,0u,ServiceEvidence::LocalMapping},
  {247u,47u,5,40,"XTR SERVICE TEST Cooling Time [raw 5..40]",10,50,400,false,0u,0u,ServiceEvidence::LocalMapping},
  {250u,50u,0,1,"XTR SERVICE TEST Cooling Room Sensor [raw 0..1]",10,0,10,false,0u,0u,ServiceEvidence::OemFormula},
  {251u,51u,5,50,"XTR SERVICE TEST Cooling Room Hysteresis Low (0.1 K per step) [raw 5..50]",1,5,50,false,0u,0u,ServiceEvidence::LocalMapping},
  {252u,52u,5,50,"XTR SERVICE TEST Cooling Room Hysteresis High (0.1 K per step) [raw 5..50]",1,5,50,false,0u,0u,ServiceEvidence::LocalMapping},
  {260u,60u,30,100,"XTR SERVICE TEST Optimum Heating Start Flow [raw 30..100]",10,300,1000,false,0u,0u,ServiceEvidence::LocalMapping},
  {261u,61u,30,100,"XTR SERVICE TEST Optimum Idle Flow [raw 30..100]",10,300,1000,false,0u,0u,ServiceEvidence::LocalMapping},
  {262u,62u,30,100,"XTR SERVICE TEST Optimum Maximum Heating Flow [raw 30..100]",10,300,1000,false,0u,0u,ServiceEvidence::LocalMapping},
  {264u,64u,30,100,"XTR SERVICE TEST Optimum Minimum Heating Flow [raw 30..100]",10,300,1000,false,0u,0u,ServiceEvidence::LocalMapping},
  {265u,65u,30,100,"XTR SERVICE TEST Optimum Minimum DHW Flow [raw 30..100]",10,300,1000,false,0u,0u,ServiceEvidence::LocalMapping},
  {266u,66u,30,100,"XTR SERVICE TEST Optimum Minimum Cooling Flow [raw 30..100]",10,300,1000,false,0u,0u,ServiceEvidence::LocalMapping},
  {268u,68u,45,65,"XTR SERVICE TEST Optimum Maximum DHW Charge [raw 45..65]",10,450,650,false,0u,0u,ServiceEvidence::LocalMapping},
  {269u,69u,30,65,"XTR SERVICE TEST Optimum Minimum DHW Charge [raw 30..65]",10,300,650,false,0u,0u,ServiceEvidence::LocalMapping},
  {270u,70u,0,1,"XTR SERVICE TEST Defrost Compressor Stop [raw 0..1]",10,0,10,false,0u,0u,ServiceEvidence::LocalMapping},
  {271u,71u,0,1,"XTR SERVICE TEST Defrost DHW Priority [raw 0..1]",10,0,10,false,0u,0u,ServiceEvidence::LocalMapping},
  {280u,80u,0,6,"XTR SERVICE TEST Auxiliary Maximum Step (0 Off, 6 relay) [raw 0..6]",10,0,60,false,0u,0u,ServiceEvidence::OemFormula},
  {281u,81u,2,7,"XTR SERVICE TEST Auxiliary Start (minus 15 per step) [raw 2..7]",-150,-1050,-300,false,0u,0u,ServiceEvidence::LocalMapping},
  {283u,83u,0,120,"XTR SERVICE TEST Auxiliary Start Delay [raw 0..120]",10,0,1200,false,0u,0u,ServiceEvidence::LocalMapping},
  {300u,100u,-5,5,"XTR SERVICE TEST Sensor Calibration Outdoor [raw -5..5]",10,-50,50,true,0u,0u,ServiceEvidence::OemFormula},
  {302u,102u,-5,5,"XTR SERVICE TEST Sensor Calibration Supply [raw -5..5]",10,-50,50,true,0u,0u,ServiceEvidence::OemFormula},
  {304u,104u,-5,5,"XTR SERVICE TEST Sensor Calibration DHW Lower [raw -5..5]",10,-50,50,true,0u,0u,ServiceEvidence::OemFormula},
  {305u,105u,-5,5,"XTR SERVICE TEST Sensor Calibration DHW Upper [raw -5..5]",10,-50,50,true,0u,0u,ServiceEvidence::OemFormula},
  {340u,140u,1,60,"XTR SERVICE TEST Installation Log Interval [raw 1..60]",10,10,600,false,0u,0u,ServiceEvidence::LocalMapping},
};
inline constexpr ServiceParameter itec_service_read_only[] = {
  {0u,101u,0,0,nullptr,10,-50,50,true,0u,0u,ServiceEvidence::OemFormula},
  {0u,103u,0,0,nullptr,10,-50,50,true,Tank,0u,ServiceEvidence::OemFormula},
  {0u,110u,0,0,nullptr,10,-50,50,true,Tank,0u,ServiceEvidence::OemFormula},
  {0u,111u,0,0,nullptr,10,-50,50,true,Buffer,0u,ServiceEvidence::OemFormula},
  {0u,82u,0,0,nullptr,10,160,350,false,Current,0u,ServiceEvidence::OemFormula},
  {0u,67u,0,0,nullptr,10,300,1000,false,0u,0u,ServiceEvidence::LocalMapping},
};
// Exact storage bound for queued ordinary XTR scalar intents. Calendar,
// commands, OEM experiments and reference-only descriptors do not enter
// this FIFO. Derive the bound from the actual admitted parameter registry.
constexpr unsigned scalar_queue_max_words() noexcept {
  unsigned n=0;
  for(const auto& d:itec_user_parameters){
    const auto g=config_word(d.address);
    const auto count=universal::ObservedGeometry::data[g.page].count;
    if(count>n)n=count;
  }
  for(const auto& d:itec_service_writable){
    const auto g=service_geometry(d.descriptor);
    if(g.count>n)n=g.count;
  }
  return n;
}
inline constexpr unsigned scalar_queue_words=scalar_queue_max_words();
static_assert(scalar_queue_words==22u,"Reconcile scalar queue geometry when write scope changes");
constexpr bool scalar_queue_fields_fit() noexcept {
  for(const auto& d:itec_user_parameters)
    if(d.key>65535u||config_word(d.address).page>255u)return false;
  for(const auto& d:itec_service_writable)
    if(d.descriptor>140u||d.lo<-32768||d.hi>32767||
       config_word(uint16_t(service_geometry(d.descriptor).page+service_geometry(d.descriptor).word)).page>255u)return false;
  return true;
}
static_assert(scalar_queue_fields_fit());
constexpr const ServiceParameter* service_writable_parameter(unsigned descriptor) noexcept {
  for(const auto& d:itec_service_writable)if(d.descriptor==descriptor)return &d;
  return nullptr;
}
constexpr const ServiceParameter* service_write_key(unsigned key) noexcept {
  for(const auto& d:itec_service_writable)if(d.key==key)return &d;
  return nullptr;
}
constexpr const ServiceParameter* service_parameter(unsigned descriptor) noexcept {
  // Same lookup order as service_writable_parameter() then read-only; no
  // null test on a constexpr element pointer (rejected by host GCC 13).
  for(const auto& d:itec_service_writable)if(d.descriptor==descriptor)return &d;
  for(const auto& d:itec_service_read_only)if(d.descriptor==descriptor)return &d;
  return nullptr;
}
struct ServiceRawRange {int lo,hi;};
constexpr bool service_raw_in_range(ServiceRawRange r,unsigned raw) noexcept {
  if(raw>65535u)return false;
  const int value=r.lo<0&&raw>=0x8000u?int(raw)-65536:int(raw);
  return value>=r.lo&&value<=r.hi;
}
// Additional legacy-reference validation ranges, deliberately not
// Universal write descriptors. In particular 101/103/110/111/82/67
// remain read-only in the alternate route; no promotion from read data.
constexpr ServiceRawRange reference_only_service_range(unsigned d) noexcept {
  switch(d){
    case 82u:return {16,35};
    case 91u:case 121u:case 124u:case 125u:return {0,1};
    case 122u:case 123u:case 136u:return {0,2};
    case 101u:case 103u:case 110u:case 111u:return {-5,5};
    case 67u:return {30,100};
    default:return {1,0};
  }
}
// Value validation only: the existing route-specific permission, receipt,
// installation, paired-page and owner predicates remain in the callers.
constexpr bool service_write_values_valid(unsigned d,unsigned target,unsigned original,
                                          unsigned start,unsigned stop) noexcept {
  if(target>65535u||original>65535u)return false;
  if(const auto* p=service_writable_parameter(d)){
    const ServiceRawRange range{p->lo,p->hi};
    if(!service_raw_in_range(range,target))return false;
    // Keep the locally commissioned DHW asymmetry exactly: start can
    // correct an invalid old start; stop must have a valid old value.
    if(d==13u)return stop>=31u&&stop<=65u&&target<stop;
    if(d==20u)return start>=30u&&start<=55u&&service_raw_in_range(range,original)&&target>=31u&&target>start;
    return service_raw_in_range(range,original);
  }
  const auto range=reference_only_service_range(d);
  return service_raw_in_range(range,target)&&service_raw_in_range(range,original);
}
struct ServiceRequirement {
  unsigned flag;
  uint16_t address,minimum,maximum,alternate;
  uint32_t write_age;
};
inline constexpr ServiceRequirement service_requirements[] = {
  {Tank,0x0541u,1u,65535u,0u,0u},
  {Buffer,0x0536u,1u,65535u,0u,0u},
  {Current,0x0538u,1u,1u,0u,0u},
  {Aux,0x0456u,1u,6u,0u,210000u},
  {Mode,0x0553u,1u,1u,3u,300000u},
  {Cooling,1352u,1u,65535u,0u,0u},
};
constexpr bool service_requirement_matches(const ServiceRequirement& r,uint16_t value) noexcept {
  return (value>=r.minimum&&value<=r.maximum)||(r.alternate&&value==r.alternate);
}
constexpr bool service_display_value(const ServiceParameter& d,uint16_t raw,int& tenths) noexcept {
  const int value=(d.signed_word&&raw>=0x8000u?int(raw)-65536:int(raw))*d.tenths_factor;
  if(value<d.read_lo||value>d.read_hi)return false;
  tenths=value;return true;
}
// OEM 2.1.105-s1 configuration definitions, shared by the exact legacy
// and modern iTec families. These are READ semantics only. Do not substitute
// them for the stricter existing XTR write rules or their session guards.
// OEM conditions for this subset are all positive-register predicates.
struct OemServiceReadSpec {int minimum,maximum;unsigned dependencies;};
constexpr bool oem_service_read_spec(const ServiceParameter& d,bool legacy,OemServiceReadSpec& out) noexcept {
  if(d.evidence!=ServiceEvidence::OemFormula)return false;
  out={d.descriptor==13u?290:d.read_lo,
       d.descriptor==80u&&legacy?80:d.read_hi,
       d.descriptor==16u?unsigned(Aux):d.descriptor==50u?unsigned(Cooling):d.read_dependencies};
  return true;
}
constexpr bool oem_service_display_value(const ServiceParameter& d,const OemServiceReadSpec& s,uint16_t raw,int& tenths) noexcept {
  const int value=(d.signed_word&&raw>=0x8000u?int(raw)-65536:int(raw))*d.tenths_factor;
  if(value<s.minimum||value>s.maximum)return false;
  tenths=value;return true;
}
// OEM significant-register projection for the existing admitted page map.
// A dependency is itself useful data even when its installation is absent.
// Unknown dependency: request its page, but do not assume the dependent
// setting exists. This plans a read scope only, never grants TX.
constexpr uint64_t config_page_bit(uint16_t address) noexcept {
  const auto g=config_word(address);
  return g.page<31u?uint64_t(1)<<g.page:0u;
}
// The existing fast User/clock refresh footprint is derived from the
// registry, without changing its cadence or scope on any iTec model.
constexpr uint64_t itec_user_periodic_scope() noexcept {
  uint64_t scope=config_page_bit(1770u); // existing RTC page
  for(const auto& d:itec_user_parameters){
    scope|=config_page_bit(d.address);
    if(d.dependency)scope|=config_page_bit(d.dependency);
  }
  return scope;
}
static_assert(itec_user_periodic_scope()==((uint64_t(1)<<0)|(uint64_t(1)<<3)|(uint64_t(1)<<4)|(uint64_t(1)<<16)|(uint64_t(1)<<29)));
// The same significant-register traversal builds the refresh scope and
// the current-source word-level data readiness view. A target visitor
// never creates a receipt; callers can ignore it for scope-only use.
template<class ReadWord,class VisitWord> uint64_t oem_user_read_scope(ReadWord&& read,VisitWord&& visit){
  uint64_t scope=config_page_bit(1770u);
  for(uint16_t word=1770u;word<=1776u;++word)visit(word);
  for(const auto& d:itec_user_parameters){
    if(d.dependency){
      scope|=config_page_bit(d.dependency);
      uint16_t value=0;
      if(!read(d.dependency,value)||!oem_positive_word(value))continue;
    }
    scope|=config_page_bit(d.address);
    visit(d.address);
  }
  return scope;
}
template<class ReadWord> uint64_t oem_user_read_scope(ReadWord&& read){
  return oem_user_read_scope(read,[](uint16_t){});
}
// XTR uses its existing commissioned read descriptors (including local mappings),
// not the non-XTR OEM subset or its different installation predicates.
template<class ReadWord,class VisitWord> uint64_t oem_service_read_scope(bool legacy,ReadWord&& read,VisitWord&& target,bool xtr=false) {
  uint64_t scope=0;
  auto visit=[&](const ServiceParameter& d){
    OemServiceReadSpec spec{};
    if(xtr)spec.dependencies=d.read_dependencies;
    else if(!oem_service_read_spec(d,legacy,spec))return;
    bool applicable=true;
    for(const auto& req:service_requirements){
      if(!(spec.dependencies&req.flag))continue;
      scope|=config_page_bit(req.address);
      uint16_t value=0;
      if(!read(req.address,value)||(xtr?!service_requirement_matches(req,value):!oem_positive_word(value)))applicable=false;
    }
    const auto g=service_geometry(d.descriptor);
    if(applicable&&g.word<g.count){
      const uint16_t address=uint16_t(g.page+g.word);
      scope|=config_page_bit(address);
      target(address);
    }
  };
  for(const auto& d:itec_service_writable)visit(d);
  for(const auto& d:itec_service_read_only)visit(d);
  return scope;
}
template<class ReadWord> uint64_t oem_service_read_scope(bool legacy,ReadWord&& read){
  return oem_service_read_scope(legacy,read,[](uint16_t){});
}
// Derived, ephemeral configuration readiness for the supported iTec subset.
// The transport lifecycle is independent: neither a READY plan nor a
// missing data word can grant/revoke the qualified transport session.
// Explicit and periodic maintenance share the same derived demand; neither grants authority.
struct OemConfigDemand {
  bool identity=false;
  uint64_t scope=0,missing_conditions=0,missing_values=0,excluded=0;
  constexpr const char* stage() const noexcept {
    return !identity?"identity":missing_conditions?"installation":
      missing_values?"parameters":excluded?"partial topology":"data ready";
  }
  constexpr uint64_t next_scope(uint64_t permitted) const noexcept {
    if(!identity)return 0;
    permitted&=scope&~excluded;
    if(const auto conditions=missing_conditions&permitted)return conditions;
    if(const auto values=missing_values&permitted)return values;
    // A held missing word is not a reason to reread unrelated fresh pages.
    return (missing_conditions||missing_values)?0u:permitted;
  }
  // Periodic maintenance never refreshes a healthy page just because it is relevant.
  constexpr uint64_t periodic_scope(uint64_t permitted,uint64_t overdue) const noexcept {
    if(!identity)return 0;
    permitted&=scope&~excluded&overdue;
    if(const auto conditions=missing_conditions&permitted)return conditions;
    return missing_values&permitted;
  }
};
// OEM 2.1.105 inverse formulas are single-word identity or value/5.
// Derive raw ranges from the version-specific display formula; the
// existing XTR write descriptors and their commissioned bounds stay intact.
// Installation-only definitions are metadata, NOT experimental write grants.
enum class OemTestStep : uint8_t { Either, Decrease, Increase, InstallationOnly, EnableOnly };
// Direct-address OEM conditions (historical hydraulic selector name retained).
enum class OemHydraulicKind : uint8_t { None, Curve, Constant, Pool, ExternalAux, Eco5OptimumMin, Installation, EnergyPerformance };
// Exact identity in the two supplied Eco5 gateway captures. Do not infer the
// Total HQ contributor's firmware/product or broaden to all Eco models.
constexpr bool eco5_optimum_profile(uint16_t version,uint16_t model) noexcept {
 return universal::Registry::eco5_optimum_model(version,model);
}
constexpr uint16_t service_address(unsigned descriptor) noexcept {
 const auto g=service_geometry(descriptor);return uint16_t(g.page+g.word);
}
// Seven matching addresses reuse the existing Service geometry. Offset 10
// is the additional Eco circulation Delta T. Bounds here are observational
// display envelopes from the public Eco source, NOT OEM write ranges.
struct EcoOptimumRead {uint16_t address;int minimum,maximum;};
inline constexpr EcoOptimumRead eco5_optimum_reads[]={
 {service_address(60u),0,100},{service_address(61u),0,100},
 {service_address(62u),0,100},{service_address(64u),0,100},
 {service_address(65u),0,100},{service_address(68u),20,80},
 {service_address(69u),20,80},{uint16_t(service_geometry(60u).page+10u),0,30}
};
static_assert(eco5_optimum_reads[0].address==1170u&&eco5_optimum_reads[3].address==1174u&&
              eco5_optimum_reads[7].address==1180u);
struct OemServiceWrite {
  unsigned descriptor;const char* label;OemTestStep step;
  // Direct OEM mappings are not legacy XTR Service descriptor IDs.
  uint16_t address=0;int minimum=0,maximum=0;
  OemHydraulicKind hydraulic=OemHydraulicKind::None;unsigned circuit=0;
  uint16_t minimum_version=0;
};
inline constexpr OemServiceWrite oem_service_writes[] = {
  {14u,"DHW Production Time",OemTestStep::Either},
  {13u,"DHW Start Temperature",OemTestStep::Either},
  {20u,"DHW Stop Temperature",OemTestStep::Either},
  {18u,"DHW Lower Sensor Influence",OemTestStep::Either},
  {19u,"DHW Eco Lower Sensor Influence",OemTestStep::Either},
  {15u,"Legionella Interval",OemTestStep::Decrease},
  {16u,"Legionella Minimum Duration",OemTestStep::Increase},
  {100u,"Calibration Outdoor",OemTestStep::Either},
  {101u,"Calibration System Supply",OemTestStep::Either},
  {102u,"Calibration Supply",OemTestStep::Either},
  {103u,"Calibration Return",OemTestStep::Either},
  {104u,"Calibration DHW Lower",OemTestStep::Either},
  {105u,"Calibration DHW Upper",OemTestStep::Either},
  {110u,"Calibration Tank",OemTestStep::Either},
  {111u,"Calibration Buffer Tank",OemTestStep::Either},
  {50u,"Cooling Room Sensor Selection",OemTestStep::InstallationOnly},
  {80u,"Auxiliary Maximum Stage",OemTestStep::InstallationOnly},
  {82u,"Auxiliary Maximum Current",OemTestStep::InstallationOnly},
  {160u,"Circuit 1 Heating Curve",OemTestStep::Either,1020u,22,56,OemHydraulicKind::Curve,1u},
  {161u,"Circuit 1 Heating Minimum",OemTestStep::Either,1021u,10,50,OemHydraulicKind::Curve,1u},
  {162u,"Circuit 1 Heating Maximum",OemTestStep::Either,1022u,40,85,OemHydraulicKind::Curve,1u},
  {163u,"Circuit 1 Curve Correction +5",OemTestStep::Either,1023u,-5,5,OemHydraulicKind::Curve,1u},
  {164u,"Circuit 1 Curve Correction 0",OemTestStep::Either,1024u,-5,5,OemHydraulicKind::Curve,1u},
  {165u,"Circuit 1 Curve Correction -5",OemTestStep::Either,1025u,-5,5,OemHydraulicKind::Curve,1u},
  {166u,"Circuit 1 Constant Temperature",OemTestStep::Either,1028u,10,55,OemHydraulicKind::Constant,1u},
  {167u,"Circuit 2 Heating Curve",OemTestStep::Either,1040u,22,56,OemHydraulicKind::Curve,2u},
  {168u,"Circuit 2 Heating Minimum",OemTestStep::Either,1041u,10,50,OemHydraulicKind::Curve,2u},
  {169u,"Circuit 2 Heating Maximum",OemTestStep::Either,1042u,40,85,OemHydraulicKind::Curve,2u},
  {170u,"Circuit 2 Curve Correction +5",OemTestStep::Either,1043u,-5,5,OemHydraulicKind::Curve,2u},
  {171u,"Circuit 2 Curve Correction 0",OemTestStep::Either,1044u,-5,5,OemHydraulicKind::Curve,2u},
  {172u,"Circuit 2 Curve Correction -5",OemTestStep::Either,1045u,-5,5,OemHydraulicKind::Curve,2u},
  {173u,"Circuit 2 Constant Temperature",OemTestStep::Either,1048u,10,55,OemHydraulicKind::Constant,2u},
  {174u,"Pool Start Temperature",OemTestStep::Either,1051u,3,39,OemHydraulicKind::Pool,0u},
  {175u,"Pool Stop Temperature",OemTestStep::Either,1052u,5,40,OemHydraulicKind::Pool,0u},
  {176u,"External Auxiliary PID Heat Limit",OemTestStep::Either,1115u,10,110,OemHydraulicKind::ExternalAux,0u},
  {177u,"External Auxiliary Temperature Offset",OemTestStep::Either,1117u,-5,0,OemHydraulicKind::ExternalAux,0u},
  // Local/cross-model candidate, NOT a Connect OEM range. Captured Eco5
  // minimum 80 / maximum 90; one upward step only, then exact restore.
  {178u,"Eco5 2.3.2 TEST Optimum Heating Min 80 to 81",OemTestStep::Increase,service_address(64u),80,81,OemHydraulicKind::Eco5OptimumMin,0u},
  // Original Connect installation settings; no generic write grant.
  {179u,"Auxiliary Max Stage With Compressor",OemTestStep::InstallationOnly,1084u,0,5,OemHydraulicKind::Installation,0u,242u},
  {180u,"External Auxiliary Enabled",OemTestStep::InstallationOnly,1114u,0,1,OemHydraulicKind::Installation},
  {181u,"Pool Enabled",OemTestStep::InstallationOnly,1331u,0,1,OemHydraulicKind::Installation},
  {182u,"Circuit 1 Installation Mode",OemTestStep::InstallationOnly,1332u,0,2,OemHydraulicKind::Installation},
  {183u,"Circuit 2 Installation Mode",OemTestStep::InstallationOnly,1333u,0,2,OemHydraulicKind::Installation},
  {184u,"Buffer Tank Enabled",OemTestStep::InstallationOnly,1334u,0,1,OemHydraulicKind::Installation},
  {185u,"EQ Tank Enabled",OemTestStep::InstallationOnly,1345u,0,1,OemHydraulicKind::Installation},
  {186u,"Zoning Enabled",OemTestStep::InstallationOnly,1346u,0,2,OemHydraulicKind::Installation,0u,231u},
  {187u,"Cooling Installation Enabled",OemTestStep::InstallationOnly,1352u,0,1,OemHydraulicKind::Installation},
  {188u,"Split Installation Enabled",OemTestStep::InstallationOnly,1353u,0,1,OemHydraulicKind::Installation,0u,230u},
  {189u,"TEST Energy Performance Enable 0 to 1",OemTestStep::EnableOnly,1347u,0,1,OemHydraulicKind::EnergyPerformance,0u,241u},
};
// Alternate XTR admits only direct OEM mappings with no existing write
// control for that address. Never substitute OEM bounds for XTR controls.
constexpr bool oem_service_xtr_extension(const OemServiceWrite& d) noexcept {
 if(d.step==OemTestStep::InstallationOnly||
    (d.hydraulic!=OemHydraulicKind::Curve&&d.hydraulic!=OemHydraulicKind::Constant&&
     d.hydraulic!=OemHydraulicKind::Pool&&d.hydraulic!=OemHydraulicKind::ExternalAux&&
     d.hydraulic!=OemHydraulicKind::EnergyPerformance))return false;
 for(const auto& x:itec_service_writable)if(service_address(x.descriptor)==d.address)return false;
 for(const auto& x:itec_user_parameters)if(x.address==d.address)return false;
 return true;
}
constexpr unsigned oem_service_xtr_extension_count() noexcept {
 unsigned n=0;for(const auto& d:oem_service_writes)if(oem_service_xtr_extension(d))++n;return n;
}
static_assert(oem_service_xtr_extension_count()==19u);
struct OemServiceWriteSpec {int minimum,maximum;unsigned dependencies;};
constexpr const OemServiceWrite* oem_service_write(unsigned descriptor) noexcept {
  for(const auto& d:oem_service_writes)if(d.descriptor==descriptor)return &d;
  return nullptr;
}
constexpr bool oem_service_write_spec(unsigned descriptor,bool legacy,OemServiceWriteSpec& out) noexcept {
  for(const auto& write:oem_service_writes){
    if(write.descriptor!=descriptor)continue;
    if(legacy&&write.minimum_version>=230u)return false;
    if(write.hydraulic!=OemHydraulicKind::None){
      if(config_word(write.address).page>=31u||write.minimum>write.maximum)return false;
      out={write.minimum,write.maximum,0u};return true;
    }
    const auto convert=[&](const ServiceParameter& d){
      OemServiceReadSpec read{};
      if(d.tenths_factor<=0||!oem_service_read_spec(d,legacy,read)||
         read.minimum%d.tenths_factor||read.maximum%d.tenths_factor)return false;
      out={read.minimum/d.tenths_factor,read.maximum/d.tenths_factor,read.dependencies};
      return true;
    };
    for(const auto& d:itec_service_writable)if(d.descriptor==descriptor)return convert(d);
    for(const auto& d:itec_service_read_only)if(d.descriptor==descriptor)return convert(d);
    return false;
  }
  return false;
}
// Same OEM installation predicates as the shared read decoder. A false
// condition is not a stale value; the caller records actual missing reads.
template<class Read> bool oem_hydraulic_applicable(const OemServiceWrite& d,Read&& read){
  switch(d.hydraulic){
    case OemHydraulicKind::Curve:return universal::oem_itec_distribution_curve_configured(read,d.circuit==2u);
    case OemHydraulicKind::Constant:return universal::oem_distribution_configured(read,false,d.circuit==2u,true);
    case OemHydraulicKind::Pool:{uint16_t q=0;return read(1331u,q)&&q>0u&&q<32768u;}
    // OEM condition >0; the documented installation selector has only 0/1.
    case OemHydraulicKind::ExternalAux:{uint16_t q=0;return read(1114u,q)&&q==1u;}
    case OemHydraulicKind::EnergyPerformance:return true; // version gated in dispatcher
    case OemHydraulicKind::Eco5OptimumMin:{uint16_t q=0;return read(service_address(62u),q)&&q==90u;}
    default:return false;
  }
}
constexpr uint16_t oem_hydraulic_pair_first(const OemServiceWrite& d){
  if(d.hydraulic==OemHydraulicKind::Pool)return 1051u;
  if(d.hydraulic==OemHydraulicKind::Curve)
    return d.circuit==2u?1041u:1021u;
  return 0u;
}
// Every experimental load must obtain the actual condition words and
// paired settings, in addition to the selected word. This is a read plan,
// not permission to modify a dependent setting.
template<class Visit> void oem_service_write_words(unsigned descriptor,bool legacy,Visit&& visit){
  OemServiceWriteSpec spec{};
  if(!oem_service_write_spec(descriptor,legacy,spec))return;
  const auto* d=oem_service_write(descriptor);
  if(d->hydraulic!=OemHydraulicKind::None){
    visit(d->address);
    if(d->hydraulic==OemHydraulicKind::ExternalAux)visit(1114u);
    if(d->hydraulic==OemHydraulicKind::Eco5OptimumMin)visit(service_address(62u));
    if(const auto first=oem_hydraulic_pair_first(*d)){visit(first);visit(uint16_t(first+1u));}
    return;
  }
  const auto g=service_geometry(descriptor);
  if(g.word>=g.count)return;
  visit(uint16_t(g.page+g.word));
  for(const auto& dep:service_requirements)if(spec.dependencies&dep.flag)visit(dep.address);
  if(descriptor==13u||descriptor==20u){visit(1053u);visit(1060u);}
}
inline constexpr unsigned oem_service_test_base=400u;
inline constexpr unsigned oem_service_test_max_descriptor=189u;
constexpr const OemServiceWrite* oem_service_test(unsigned key) noexcept {
  if(key<oem_service_test_base||key>oem_service_test_base+oem_service_test_max_descriptor)return nullptr;
  const auto* d=oem_service_write(key-oem_service_test_base);
  return d&&d->step!=OemTestStep::InstallationOnly?d:nullptr;
}
constexpr bool oem_service_test_step(const OemServiceWrite& d,int original,int target,bool restore) noexcept {
  if(d.step==OemTestStep::InstallationOnly||(target-original!=1&&original-target!=1))return false;
  if(d.step==OemTestStep::EnableOnly)return restore?(original==1&&target==0):(original==0&&target==1);
  // Never test disabling disinfection or making its schedule less protective.
  if(d.step==OemTestStep::Decrease||d.step==OemTestStep::Increase){
    if(original<=0||target<=0)return false;
    if(!restore&&((d.step==OemTestStep::Decrease&&target>=original)||
                 (d.step==OemTestStep::Increase&&target<=original)))return false;
  }
  return true;
}
inline unsigned oem_service_test_selection(const std::string& label){
  for(const auto& d:oem_service_writes)
    if(d.step!=OemTestStep::InstallationOnly&&label==d.label)return d.descriptor;
  return 0u;
}
constexpr bool oem_service_writes_valid() noexcept {
  unsigned active=0;
  for(const auto& d:oem_service_writes){
    OemServiceWriteSpec legacy{},modern{};
    if(oem_service_write(d.descriptor)!=&d||
       oem_service_write_spec(d.descriptor,true,legacy)!=(d.minimum_version<230u)||
       !oem_service_write_spec(d.descriptor,false,modern))return false;
    if(d.step!=OemTestStep::InstallationOnly)++active;
  }
  return active==35u&&sizeof(oem_service_writes)/sizeof(oem_service_writes[0])==48u;
}
static_assert(oem_service_writes_valid());
// The first cross-family Service write experiment uses the exact OEM
// tapwater_max_time definition (both CM930 iTec definition families).
// Keep the experimental key separate from XTR selector/routine HA keys.
inline constexpr unsigned oem_dhw_time_test_key=414u;
inline constexpr unsigned oem_dhw_time_descriptor=14u;
static_assert(service_parameter(oem_dhw_time_descriptor)->lo==5);
static_assert(service_parameter(oem_dhw_time_descriptor)->hi==40);
static_assert(service_geometry(oem_dhw_time_descriptor).page+service_geometry(oem_dhw_time_descriptor).word==1054u);
constexpr bool service_parameters_valid() noexcept {
  unsigned oem=0;
  for(const auto& d:itec_service_writable){
    const auto g=service_geometry(d.descriptor);
    if(!d.key||!d.label||d.lo>d.hi||!d.tenths_factor||d.read_lo>d.read_hi||
       g.word>=g.count||config_word(uint16_t(g.page+g.word)).page>=32u||
       service_parameter(d.descriptor)!=&d)return false;
    for(const auto& other:itec_service_writable)
      if(&d!=&other&&d.key==other.key)return false;
    if(d.evidence==ServiceEvidence::OemFormula)++oem;
  }
  for(const auto& d:itec_service_read_only){
    const auto g=service_geometry(d.descriptor);
    if(d.key||d.label||!d.tenths_factor||d.read_lo>d.read_hi||
       g.word>=g.count||config_word(uint16_t(g.page+g.word)).page>=32u||
       service_parameter(d.descriptor)!=&d)return false;
    if(d.evidence==ServiceEvidence::OemFormula)++oem;
  }
  for(const auto& r:service_requirements)if(config_word(r.address).page>=32u)return false;
  return oem==18u;
}
static_assert(sizeof(itec_service_writable)/sizeof(itec_service_writable[0])==36u);
static_assert(sizeof(itec_service_read_only)/sizeof(itec_service_read_only[0])==6u);
static_assert(service_parameters_valid());
// RC11: read-only presentation descriptors, never consulted for write permission.
// Local accepted read range and existing word interpretation are authoritative.
// Optional dependency is descriptive; the reader's original freshness/applicability gate remains in force.
enum class ReadEncoding : uint8_t { Signed, Unsigned };
enum class ReadEvidence : uint8_t { OemFormula, OemConflict, LocalCandidate };
struct ReadDescriptor {
  uint16_t address;
  ReadEncoding encoding;
  float scale, minimum, maximum;
  uint16_t dependency;
  ReadEvidence evidence;
};
inline constexpr std::array<ReadDescriptor,30> read_descriptors = {{
  {0x0422u, ReadEncoding::Unsigned, 5.0f, 0.0f, 100.0f, 0x0000u, ReadEvidence::OemFormula},
  {0x0423u, ReadEncoding::Unsigned, 5.0f, 0.0f, 30.0f, 0x0000u, ReadEvidence::OemFormula},
  {0x0424u, ReadEncoding::Unsigned, 1.0f, 30.0f, 65.0f, 0x0000u, ReadEvidence::OemFormula},
  {0x043Cu, ReadEncoding::Unsigned, 1.0f, 0.0f, 5.0f, 0x0000u, ReadEvidence::OemFormula},
  {0x045Au, ReadEncoding::Unsigned, 1.0f, 0.0f, 1.0f, 0x0000u, ReadEvidence::OemFormula},
  {0x045Bu, ReadEncoding::Unsigned, 1.0f, 10.0f, 110.0f, 0x045Au, ReadEvidence::OemFormula},
  {0x045Du, ReadEncoding::Signed, 1.0f, -5.0f, 0.0f, 0x045Au, ReadEvidence::OemFormula},
  {0x046Au, ReadEncoding::Signed, 1.0f, -5.0f, 5.0f, 0x0000u, ReadEvidence::OemFormula},
  {0x046Bu, ReadEncoding::Signed, 1.0f, -5.0f, 5.0f, 0x0000u, ReadEvidence::OemFormula},
  {0x046Cu, ReadEncoding::Signed, 1.0f, -5.0f, 5.0f, 0x0000u, ReadEvidence::OemFormula},
  {0x046Du, ReadEncoding::Signed, 1.0f, -5.0f, 5.0f, 0x0541u, ReadEvidence::OemFormula},
  {0x046Eu, ReadEncoding::Signed, 1.0f, -5.0f, 5.0f, 0x0000u, ReadEvidence::OemFormula},
  {0x046Fu, ReadEncoding::Signed, 1.0f, -5.0f, 5.0f, 0x0000u, ReadEvidence::OemFormula},
  {0x0474u, ReadEncoding::Signed, 1.0f, -5.0f, 5.0f, 0x0541u, ReadEvidence::OemFormula},
  {0x0475u, ReadEncoding::Signed, 1.0f, -5.0f, 5.0f, 0x0536u, ReadEvidence::OemFormula},
  {0x0537u, ReadEncoding::Unsigned, 1.0f, 0.0f, 1.0f, 0x0000u, ReadEvidence::LocalCandidate},
  {0x0538u, ReadEncoding::Unsigned, 1.0f, 0.0f, 1.0f, 0x0000u, ReadEvidence::LocalCandidate},
  {0x0546u, ReadEncoding::Unsigned, 1.0f, 1.0f, 60.0f, 0x0000u, ReadEvidence::LocalCandidate},
  {0x0549u, ReadEncoding::Unsigned, 1.0f, 0.0f, 1.0f, 0x0000u, ReadEvidence::OemFormula},
  {0x0870u, ReadEncoding::Unsigned, 1.0f, 0.0f, 65535.0f, 0x0000u, ReadEvidence::OemFormula},
  {0x0872u, ReadEncoding::Unsigned, 1.0f, 0.0f, 65535.0f, 0x0000u, ReadEvidence::OemFormula},
  {0x0873u, ReadEncoding::Unsigned, 1.0f, 0.0f, 65535.0f, 0x0000u, ReadEvidence::OemFormula},
  {0x0876u, ReadEncoding::Unsigned, 1.0f, 0.0f, 65535.0f, 0x0000u, ReadEvidence::OemFormula},
  {0x0877u, ReadEncoding::Unsigned, 1.0f, 0.0f, 65535.0f, 0x0000u, ReadEvidence::OemFormula},
  {0x0878u, ReadEncoding::Unsigned, 1.0f, 0.0f, 65535.0f, 0x0000u, ReadEvidence::OemFormula},
  {0x0879u, ReadEncoding::Unsigned, 1.0f, 0.0f, 65535.0f, 0x0000u, ReadEvidence::OemFormula},
  {0x087Au, ReadEncoding::Unsigned, 1.0f, 0.0f, 65535.0f, 0x0000u, ReadEvidence::OemFormula},
  {0x087Bu, ReadEncoding::Signed, 1.0f, 0.0f, 32767.0f, 0x0000u, ReadEvidence::OemFormula},
  {0x087Cu, ReadEncoding::Signed, 1.0f, 0.0f, 32767.0f, 0x0000u, ReadEvidence::OemConflict},
  {0x087Du, ReadEncoding::Signed, 1.0f, 0.0f, 32767.0f, 0x0000u, ReadEvidence::OemConflict},
}};
constexpr size_t read_descriptor_index(uint16_t address) noexcept {
  for (size_t i=0;i<read_descriptors.size();++i)
    if (read_descriptors[i].address==address) return i;
  return read_descriptors.size();
}
constexpr bool valid_read_descriptors() noexcept {
  for (size_t i=0;i<read_descriptors.size();++i) {
    const auto& d=read_descriptors[i];
    if (i && d.address<=read_descriptors[i-1].address) return false;
    if (d.scale<=0 || d.minimum>d.maximum) return false;
    bool found=false;
    for (size_t p=0;p<native_app_page_starts.size();++p)
      if (d.address>=native_app_page_starts[p] && d.address<native_app_page_starts[p]+native_app_page_counts[p]) found=true;
    if (!found) return false;
  }
  return true;
}
static_assert(valid_read_descriptors());
template<uint16_t Address> inline float decode_read_value(uint16_t raw) noexcept {
  constexpr size_t index=read_descriptor_index(Address);
  static_assert(index<read_descriptors.size(), "No registered read descriptor");
  constexpr auto d=read_descriptors[index];
  const int32_t word=d.encoding==ReadEncoding::Signed && raw>=0x8000u ? int32_t(raw)-65536 : int32_t(raw);
  const float value=float(word)*d.scale;
  return value>=d.minimum && value<=d.maximum ? value : std::numeric_limits<float>::quiet_NaN();
}
} // namespace thermia_clean::parameter_registry

namespace thermia_clean::initializers {
inline constexpr auto svc58_is_install = [](unsigned d)->bool {return (d>=121u && d<=125u) || d==136u || d==140u;};

inline constexpr auto svc57_is_cal = [](unsigned d)->bool {return (d>=100u && d<=105u) || d==110u || d==111u;};

inline constexpr auto svc55_is_aux = [](unsigned d)->bool {return (d==80u || d==81u || d==82u || d==83u || d==91u);};

inline constexpr auto svc54_is_defrost = [](unsigned d)->bool {return d==70u || d==71u;};

inline constexpr auto svc52_is_optimum = [](unsigned d)->bool {return d>=60u && d<=69u && d!=63u;};

inline constexpr auto svc53_receipt_match = [](unsigned word,uint16_t target,const uint16_t* before,const uint16_t* after,unsigned count)->unsigned {
  if(count!=11u || word>=count || after[word]!=target)return 0u;
  bool coupled=false;
  for(unsigned i=0;i<count;i++) {
    if(i==word || before[i]==after[i])continue;
    // Local dev052 2026-11-25: 0498 80->81 also raised 0492 80->81.
    // Accept only this direction, this pair, and exact target equality.
    if(word==6u && i==0u && target>=30u && target<=100u &&
       target>before[6] && target>before[0] && after[0]==target)coupled=true;
    else return 0u;
  }
  return coupled?2u:1u;
};

inline constexpr auto svc52_pair_valid = [](unsigned d,unsigned target,const uint16_t* words)->bool {
  if(d==62u)return target>=words[4];
  if(d==64u)return target<=words[2];
  if(d==68u)return target>=words[9];
  if(d==69u)return target<=words[8];
  return true;
};

inline constexpr auto svc48_is_current = [](unsigned d)->bool {return (d>=33u && d<=36u) || (d>=45u && d<=52u);};

inline constexpr unsigned svc43_page(unsigned d) noexcept { return parameter_registry::service_geometry(d).page; }

inline constexpr unsigned svc43_count(unsigned d) noexcept { return parameter_registry::service_geometry(d).count; }

inline constexpr unsigned svc43_word(unsigned d) noexcept { return parameter_registry::service_geometry(d).word; }

inline constexpr unsigned svc43_mask(unsigned d) noexcept { return parameter_registry::service_geometry(d).mask; }

inline constexpr auto svc38_is_trial = [](unsigned off)->bool {return (off>=14u && off<=20u) || (off>=33u && off<=36u) || (off>=45u && off<=47u) || (off>=50u && off<=52u) || (off>=60u && off<=69u && off!=63u) || off==70u || off==71u || (off>=80u && off<=83u) || off==91u || (off>=100u && off<=105u) || off==110u || off==111u || (off>=121u && off<=125u) || off==136u || off==140u;};

inline constexpr auto svc61_heat_cool_pair = [](unsigned d,unsigned target,uint32_t epoch,uint32_t now,uint32_t floor,const auto& words,const auto& stamps,const auto& epochs)->bool {
  // SVC63: validate the prospective minimum/maximum pair from controller data.
  if(d==4u || d==5u) {
    const unsigned lo=1u, hi=2u;
    if(!epoch || epochs[lo]!=epoch || epochs[hi]!=epoch || !stamps[lo] || stamps[lo]!=stamps[hi] ||
       uint32_t(now-stamps[lo])>300000u || uint32_t(now-stamps[lo])>uint32_t(now-floor))return false;
    const unsigned minimum=d==4u?target:words[lo];
    const unsigned maximum=d==5u?target:words[hi];
    return minimum>=10u && minimum<=50u && maximum>=40u && maximum<=85u && minimum<=maximum;
  }
  if(d!=9u && d!=17u)return true;
  const unsigned ix=(d==9u?0x0445u:0x03EEu)-0x03E8u;
  if(!epoch || epochs[ix]!=epoch || !stamps[ix] || uint32_t(now-stamps[ix])>300000u || uint32_t(now-stamps[ix])>uint32_t(now-floor))return false;
  const unsigned heat=d==9u?target:words[ix];
  const unsigned cool=d==17u?target:words[ix];
  return heat<=30u && cool>=10u && cool<=50u &&
      cool>=heat+unsigned(parameter_registry::itec_heat_cool_separation);
};

inline constexpr auto svc38_valid = [](unsigned off,unsigned target,unsigned original,unsigned start,unsigned stop)->bool {
  return parameter_registry::service_write_values_valid(off,target,original,start,stop);
};

} // namespace thermia_clean::initializers

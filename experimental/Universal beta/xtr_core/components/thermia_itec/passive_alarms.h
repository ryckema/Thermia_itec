#pragma once
#include <array>
#include <cmath>
#include <cstdint>
#include <string>
#include "shared_core_helpers.h"
#include "oem_alarm_registry.h"
namespace thermia_clean::universal {
// Exact XTR reference profile only. Predicates from supplied Passive 1.1
// (OEM CM930 2.4.2). Do not use the bitmap to decode another model.
struct PassiveAlarms {
 enum Gate { always, split, circuit2, pool, firmware };
 struct Rule { const char* name; unsigned word,bit; Gate gate; int inhibit_word,inhibit_bit; };
 // Preserve the exact existing XTR per-bit order, labels and gate policy.
 // The common source registry now supplies the original 29 entries.
 static constexpr std::array<Rule,29> rules=[]{
  std::array<Rule,29> out{};unsigned i=0;
  for(const auto& r:OemAlarmView::rules)if((r.family&2u)&&r.reg!=2095u){
   const auto gate=r.gate==1353u?split:r.gate==1333u?circuit2:r.gate==1331u?pool:r.gate==2151u?firmware:always;
   out[i++]={r.label,unsigned(r.reg-2143u),r.bit,gate,r.inhibit?int(r.inhibit)-2143:-1,r.inhibit?int(r.inhibit_bit):-1};
  }
  return out;
 }();
 std::array<float,30> values{};
 bool page=false,odu=false;
 OemAlarmView::Result oem;bool oem_aggregate=false;
 PassiveAlarms(){values.fill(NAN);}
 void decode(const std::array<uint16_t,5>&w,bool valid, bool split_on,bool circuit2_on,bool pool_on,bool fw,
             uint16_t outdoor,bool outdoor_valid){
  values.fill(NAN);page=valid;odu=outdoor_valid&&outdoor!=0xffffu;
  for(auto x:w)if(x==0xffffu)page=false;
  if(page)for(unsigned i=0;i<rules.size();++i){const auto&r=rules[i];
   bool bit=(w[r.word]&(1u<<r.bit))!=0;
   if(r.inhibit_word>=0 && (w[r.inhibit_word]&(1u<<r.inhibit_bit)))bit=false;
   bool q=r.gate==always||(r.gate==split&&split_on)||(r.gate==circuit2&&circuit2_on)||(r.gate==pool&&pool_on)||(r.gate==firmware&&fw);
   // The supplied Passive 1.1 treats an asserted option bit without
   // proven applicability as unknown, never as a fault-free flag.
   values[i]=bit&&!q?NAN:float(bit);
  }
  if(odu)values[29]=float(bool(outdoor&0x0400u));
 }
 float active()const{if(oem_aggregate)return oem.active();bool unknown=false;for(float x:values){if(x==1)return 1;if(!std::isfinite(x))unknown=true;}return unknown?NAN:0;}
 float count()const{if(oem_aggregate)return oem.count();unsigned n=0;for(float x:values){if(!std::isfinite(x))return NAN;if(x==1)++n;}return float(n);}
 // RC14 operating-state overlay excludes connectivity/optional alarms and
 // the tank sensor from its narrower operating fault classification.
 bool operating_fault()const{constexpr unsigned i[]={0,1,2,3,4,6,7,8,9,10,11,12,16,17,18,19,20,21,25,26,27,29};for(auto k:i)if(values[k]==1)return true;return false;}
 std::string summary()const{
  if(oem_aggregate)return oem.summary();
  std::string out;bool missing=false;
  for(unsigned i=0;i<values.size();++i){if(!std::isfinite(values[i]))missing=true;else if(values[i]==1){if(!out.empty())out+="; ";out+=i==29?"Outdoor compressor down":rules[i].name;}}
  if(out.empty())return missing?"Unknown / incomplete mapped alarm sources":"None (fresh mapped sources only)";
  if(out.size()>210)out.resize(210);
  if(missing)out+="; partial coverage";
  return out;
 }
};
}

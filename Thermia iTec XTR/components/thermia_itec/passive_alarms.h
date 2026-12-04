#pragma once
#include <array>
#include <cmath>
#include <cstdint>
#include <string>
#include "shared_core_helpers.h"
namespace thermia_clean::universal {
// Exact XTR reference profile only. Predicates from supplied Passive 1.1
// (OEM CM930 2.4.2). Do not use the bitmap to decode another model.
struct PassiveAlarms {
 enum Gate { always, split, circuit2, pool, firmware };
 struct Rule { const char* name; unsigned word,bit; Gate gate; int inhibit_word,inhibit_bit; };
 static constexpr std::array<Rule,29> rules{{
 {"Auxiliary heater fault",0,2,always,-1,-1},
 {"Condenser pump fault",0,10,always,0,9},
 {"System circulation pump fault",0,11,always,-1,-1},
 {"Circulation pump fault",0,12,always,1,4},
 {"Outdoor temperature sensor fault",0,13,always,-1,-1},
 {"Tank sensor fault",0,14,always,-1,-1},
 {"Supply temperature sensor fault",0,15,always,-1,-1},
 {"System supply sensor fault",1,0,always,-1,-1},
 {"Return temperature sensor fault",1,1,always,-1,-1},
 {"Four-way valve fault",1,2,always,-1,-1},
 {"Buffer tank sensor fault",1,3,always,-1,-1},
 {"Hot water sensor fault",1,5,always,-1,-1},
 {"Hot water top sensor fault",1,6,always,-1,-1},
 {"Condenser inlet sensor fault (split)",1,9,split,-1,-1},
 {"Condenser outlet sensor fault (split)",1,10,split,-1,-1},
 {"Refrigerant 1 sensor fault (split)",1,11,split,-1,-1},
 {"Outdoor compressor fault",1,13,always,-1,-1},
 {"Outdoor unit fault",1,14,always,-1,-1},
 {"Outdoor communication kit fault",1,15,always,-1,-1},
 {"Room sensor fault",2,1,always,-1,-1},
 {"Unsupported HUB card version",2,2,always,-1,-1},
 {"Distribution circuit 1 sensor fault",2,3,always,-1,-1},
 {"Distribution circuit 2 sensor fault",2,4,circuit2,-1,-1},
 {"Pool sensor fault",2,5,pool,-1,-1},
 {"Unsupported outdoor unit",2,7,firmware,-1,-1},
 {"Indoor HUB communication fault",2,8,always,-1,-1},
 {"Communication kit fault",2,9,always,-1,-1},
 {"Expansion card communication fault",2,10,always,-1,-1},
 {"Internet gateway communication fault",2,11,always,-1,-1}
 }};
 std::array<float,30> values{};
 bool page=false,odu=false;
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
 float active()const{bool unknown=false;for(float x:values){if(x==1)return 1;if(!std::isfinite(x))unknown=true;}return unknown?NAN:0;}
 float count()const{unsigned n=0;for(float x:values){if(!std::isfinite(x))return NAN;if(x==1)++n;}return float(n);}
 // RC14 operating-state overlay excludes connectivity/optional alarms and
 // the tank sensor from its narrower operating fault classification.
 bool operating_fault()const{constexpr unsigned i[]={0,1,2,3,4,6,7,8,9,10,11,12,16,17,18,19,20,21,25,26,27,29};for(auto k:i)if(values[k]==1)return true;return false;}
 std::string summary()const{
  std::string out;bool missing=false;
  for(unsigned i=0;i<values.size();++i){if(!std::isfinite(values[i]))missing=true;else if(values[i]==1){if(!out.empty())out+="; ";out+=i==29?"Outdoor compressor down":rules[i].name;}}
  if(out.empty())return missing?"Unknown / incomplete mapped alarm sources":"None (fresh mapped sources only)";
  if(out.size()>210)out.resize(210);
  if(missing)out+="; partial coverage";
  return out;
 }
};
}

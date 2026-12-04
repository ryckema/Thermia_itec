#pragma once
// Observational FC04/FC23 only. Source mapping: RC14 telemetry_decoder.h;
// Eco corroboration in thermia-itec-docs PROTOCOL.md (direct sources).
// No session grant, TX, or register-cache mutation. No guessed model scaling.
#include <array>
#include <cstddef>
#include <cstdint>
#include <cmath>
namespace thermia_clean::universal {
struct DirectPassive {
 enum Key { supply,dhw_top,dhw_mid,outdoor,room,condenser_in,condenser_out,refrigerant1,discharge,refrigerant2,ambient,compressor_temp,high_pressure,odu_target,frequency,current_raw,fan,valve,odu_state,odu_flags,defrost_flag,condenser_delta,compressor_running,fan_running,key_count };
 struct Sample {float value=NAN;uint32_t stamp=0;bool valid=false;};
 struct Pending {uint8_t slave=0,fc=0;uint16_t start=0,count=0;uint32_t stamp=0;bool valid=false;};
 std::array<Sample,key_count> samples{};
 Pending pending{};
 uint32_t odu_receipts=0; // increment only on a matched outdoor response
 static uint16_t be(const uint8_t*p){return uint16_t(uint16_t(p[0])<<8)|p[1];}
 void clear(){samples={};pending={};}
 void expire(uint32_t now){for(auto &s:samples)if(s.valid&&uint32_t(now-s.stamp)>=30000u)s={};if(pending.valid&&uint32_t(now-pending.stamp)>250u)pending={};}
 float value(Key k,uint32_t now) const {if(unsigned(k)>=key_count)return NAN;const auto&s=samples[k];return s.valid&&uint32_t(now-s.stamp)<30000u?s.value:NAN;}
 void put(Key k,float v,float lo,float hi,uint32_t now){samples[k]={v,now,std::isfinite(v)&&v>=lo&&v<=hi};}
 // Called only for CRC-validated frames from the existing V5 parser.
 void observe(const uint8_t*b,size_t n,uint32_t now){
  const Pending prev=pending;pending={}; // one outstanding request; any intervening frame cancels it
  if(n<5)return;
  const auto slave=b[0],fc=b[1];
  if(prev.valid&&uint32_t(now-prev.stamp)<=250u&&slave==prev.slave&&fc==prev.fc&&n==size_t(5u+2u*prev.count)&&b[2]==2u*prev.count){
   auto raw=[&](unsigned i){return be(b+3u+2u*i);};
   auto signed_word=[&](unsigned i){const auto w=raw(i);return float(w<32768u?int(w):int(w)-65536);};
   if(slave==2&&fc==0x17){put(supply,signed_word(0),-49,149,now);put(dhw_top,signed_word(3),1,99,now);put(dhw_mid,signed_word(4),1,99,now);put(outdoor,signed_word(10),-49,69,now);}
   else if(slave==0x0a&&fc==0x17){put(room,signed_word(0)/10,-19.9f,59.9f,now);}
   else if(slave==0x1e&&fc==4){
    ++odu_receipts;
    const Key temp[]={condenser_in,condenser_out,refrigerant1,discharge,refrigerant2,ambient,compressor_temp};
    const float lower[]={-49.9f,-49.9f,-79.9f,-79.9f,-79.9f,-79.9f,-79.9f};
    const float upper[]={149.9f,149.9f,199.9f,249.9f,199.9f,99.9f,199.9f};
    for(unsigned i=0;i<7;++i)put(temp[i],signed_word(i)/10,lower[i],upper[i],now);
    put(high_pressure,float(raw(8))/10,0,99.9f,now);
    put(odu_target,signed_word(10)/10,-49.9f,149.9f,now);
    put(frequency,float(raw(11)),0,199,now);
    // Eco and XTR source scales differ: retain raw current separately, no fabricated A conversion.
    put(current_raw,float(raw(13)),0,65534,now);
    put(fan,float(raw(14)),0,4999,now);put(valve,float(raw(16)),0,9999,now);
    put(condenser_delta,value(condenser_out,now)-value(condenser_in,now),-200,200,now);
    put(compressor_running,std::isfinite(value(frequency,now))?float(raw(11)>0):NAN,0,1,now);
    put(fan_running,std::isfinite(value(fan,now))?float(raw(14)>0):NAN,0,1,now);
    if(prev.count>=22){put(odu_state,float(raw(20)),0,65534,now);put(odu_flags,float(raw(21)),0,65534,now);put(defrost_flag,raw(21)==65535u?NAN:float(bool(raw(21)&4u)),0,1,now);}
    else {samples[odu_state]={};samples[odu_flags]={};samples[defrost_flag]={};}
   }
   return;
  }
  if(fc==4&&slave==0x1e&&n==8&&be(b+2)==0u&&be(b+4)>=17u&&be(b+4)<=22u){pending={slave,fc,0,be(b+4),now,true};return;}
  if(fc!=0x17||n<13)return;
  const uint16_t rs=be(b+2),rc=be(b+4),ws=be(b+6),wc=be(b+8);
  if(!wc||wc>121u||uint32_t(ws)+wc>65536u||b[10]!=2u*wc||n!=13u+b[10])return;
  if((slave==2&&rs==0xa7f8u&&(rc==13u||rc==15u)&&ws==0xa80cu&&wc==7u)||
     (slave==0x0au&&rs==0xb3b0u&&rc==3u&&ws==0xb3c4u&&wc==3u))pending={slave,fc,rs,rc,now,true};
 }
};
} // namespace

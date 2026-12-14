#pragma once
#include <array>
#include <cmath>
#include <cstdint>
#include <algorithm>
#include <cstdio>
#include <string>
namespace thermia_clean::energy_review {
// Observation-only: no controller, UART, configuration or transaction references.
inline constexpr uint32_t pair_ttl_ms=10000u, max_interval_ms=7500u;
inline bool nonnegative(float v) { return std::isfinite(v) && v>=0.f; }
inline bool input_fresh(bool valid,uint32_t now,uint32_t stamp,uint32_t age,uint32_t ttl) {
  return valid && age<=ttl && uint32_t(now-stamp)<=ttl-age;
}
inline uint32_t remaining(uint32_t now,uint32_t stamp,uint32_t age,uint32_t ttl) {
  const uint32_t elapsed=now-stamp;
  return age<=ttl && elapsed<=ttl-age ? ttl-age-elapsed : 0u;
}
struct Pair {
  double measured=0, estimated=0; // integral of both signals, units chosen by caller
  uint64_t coverage_ms=0;
  uint32_t last=0, lifetime=0;
  float prev_measured=0, prev_estimated=0;
  bool pending=false;
  void disconnect(){pending=false;}
  void update(uint32_t now,float m,float e,bool valid,uint32_t ttl,double divisor) {
    valid=valid && nonnegative(m) && nonnegative(e) && ttl>0u;
    const uint32_t dt=now-last;
    if(valid && pending && dt && dt<=max_interval_ms && dt<=lifetime){
      measured+=(double(prev_measured)+m)*0.5*dt/divisor;
      estimated+=(double(prev_estimated)+e)*0.5*dt/divisor;
      coverage_ms+=dt;
    }
    pending=valid;last=now;lifetime=ttl;prev_measured=m;prev_estimated=e;
  }
  float hours() const {return float(double(coverage_ms)/3600000.0);}
  float measured_total() const {return coverage_ms?float(measured):NAN;}
  float estimated_total() const {return coverage_ms?float(estimated):NAN;}
  float bias_percent() const {return coverage_ms&&measured>0?float(100.0*(estimated/measured-1.0)):NAN;}
  float measured_to_estimated() const {return coverage_ms&&estimated>0?float(measured/estimated):NAN;}
};
struct Price {
  uint32_t stamp=0, duration=0;
  float value=0, low=0, high=0;
  bool valid=false;
  void accept(uint32_t now,float price,float lower,float upper,bool enabled,int seconds){
    // Explicit EUR/kWh; negative prices supported. TTL is remaining validity, not sample age.
    valid=enabled && seconds>0 && seconds<=3600 && std::isfinite(price) && std::isfinite(lower) && std::isfinite(upper) &&
      std::fabs(price)<=10.f && lower>=-10.f && upper<=10.f && lower<upper;
    if(valid){stamp=now;duration=uint32_t(seconds)*1000u;value=price;low=lower;high=upper;}
  }
  bool fresh(uint32_t now) const {return valid && uint32_t(now-stamp)<duration;}
  float current(uint32_t now) const {return fresh(now)?value:NAN;}
  const char* band(uint32_t now) const {return !fresh(now)?"Unknown / expired":value<=low?"Low price":value>=high?"High price":"Normal price";}
  float rate(uint32_t now,float watts) const {return fresh(now)&&nonnegative(watts)?value*watts/1000.f:NAN;}
};
struct State {
  Pair electrical;
  std::array<Pair,4> flow{}; // heating, DHW, cooling, defrost; never mix modes
  Price price;
  uint32_t model_stamp=0, model_lifetime=0;
  float model_power=NAN;
  bool model_valid=false;
  void break_input(unsigned i){if(i==0)electrical.disconnect();else for(auto &p:flow)p.disconnect();}
  void observe(uint32_t now, float measured_w, float estimated_w, uint32_t electric_ttl,
               float measured_flow, float estimated_flow, uint32_t flow_ttl, unsigned mode,
               bool reset_electrical,bool reset_flow,uint32_t model_ttl) {
    if(!price.fresh(now))price.valid=false; // latch expiry during existing 5 s observer, including millis wrap
    if(reset_electrical)electrical=Pair{};
    if(reset_flow)flow={};
    electrical.update(now,measured_w,estimated_w,electric_ttl>0,electric_ttl,3600000000.0);
    for(unsigned i=0;i<flow.size();++i)
      flow[i].update(now,measured_flow,estimated_flow,mode==i+1 && flow_ttl>0,flow_ttl,60000.0); // L/min * ms / 60000 -> L
    model_stamp=now;model_lifetime=model_ttl;model_power=estimated_w;model_valid=nonnegative(estimated_w)&&model_ttl>0;
  }
  float model_at(uint32_t now) const {return model_valid&&uint32_t(now-model_stamp)<model_lifetime?model_power:NAN;}
};
// Core 1.1 observation maps, independent axes; not an OEM performance model.
// Bin edges are presentation choices, never control or calibration thresholds.
struct PerformanceMap {
 static constexpr unsigned axes=4,bins=6,modes=3;
 struct Cell { double electric=0,thermal=0;uint64_t ms=0; };
 using Coordinates=std::array<float,axes>;
 using Ttls=std::array<uint32_t,axes>;
 std::array<std::array<std::array<Cell,bins>,axes>,modes> cells{};
 Coordinates previous{};Ttls previous_ttl{};
 uint32_t last=0,ttl=0;unsigned mode=0;float power=0,heat=0;bool pending=false;
 static int bin(unsigned axis,float x){
  static constexpr float edges[axes][5]={{-5,0,5,10,15},{20,30,40,50,60},{20,30,40,60,80},{20,30,40,50,60}};
  if(axis>=axes||!std::isfinite(x)||(axis==2?(x<=0||x>=200):(x<-100||x>150)))return -1;
  int i=0;while(i<5&&x>=edges[axis][i])++i;return i;
 }
 void disconnect(){pending=false;}
 void observe(uint32_t now,unsigned m,float e,float q,uint32_t life,const Coordinates& coordinates,const Ttls& lifetimes,bool reset=false){
  if(reset){cells={};disconnect();}
  const bool valid=m>=1&&m<=3&&std::isfinite(e)&&e>0&&nonnegative(q)&&life;
  const uint32_t dt=now-last;
  if(valid&&pending&&mode==m&&dt&&dt<=max_interval_ms&&dt<=ttl){
   const double ek=(double(power)+e)*.5*dt/3600000000.0,qk=(double(heat)+q)*.5*dt/3600000000.0;
   for(unsigned a=0;a<axes;++a){
    const int b=bin(a,coordinates[a]);
    if(b<0||b!=bin(a,previous[a])||!lifetimes[a]||dt>previous_ttl[a])continue;
    auto& c=cells[m-1][a][unsigned(b)];c.electric+=ek;c.thermal+=qk;c.ms+=dt;
   }
  }
  pending=valid;last=now;ttl=life;mode=m;power=e;heat=q;previous=coordinates;previous_ttl=lifetimes;
 }
 // Each bin is [energy-weighted COP/EER, paired observation minutes].
 // Null ratio means no qualified energy; compact JSON stays under HA's 255 chars.
 std::string json(unsigned m,unsigned a) const {
  if(m<1||m>modes||a>=axes)return "[]";
  std::string out="[";
  for(const auto& c:cells[m-1][a]){
   if(out.size()>1)out+=',';
   char buffer[64];const double ratio=c.electric>0?c.thermal/c.electric:NAN;
   if(c.ms&&std::isfinite(ratio))std::snprintf(buffer,sizeof(buffer),"[%.4g,%.6g]",ratio,double(c.ms)/60000.0);
   else std::snprintf(buffer,sizeof(buffer),"[null,0]");
   out+=buffer;
  }
  out+=']';return out;
 }
};
inline PerformanceMap& performance_map(){static PerformanceMap m;return m;}
// Consume existing completed-run events; never synthesize an edge from a poll.
struct CycleReview {
 uint32_t last=0,source_count=0;bool pending=false;
 uint64_t completed=0,under5=0,under10=0,observed_ms=0;
 void disconnect(){pending=false;}
 void observe(uint32_t now,uint32_t count,uint32_t seconds,bool fresh){
  const uint32_t dt=now-last;
  if(fresh&&pending&&dt&&dt<=max_interval_ms){
   observed_ms+=dt;
   if(uint32_t(count-source_count)==1u){++completed;if(seconds<300)++under5;if(seconds<600)++under10;}
  }
  pending=fresh;last=now;source_count=count;
 }
 float value(unsigned field)const{
  if(!observed_ms)return NAN;
  if(field==0)return float(completed);
  if(field==1)return float(under5);
  if(field==2)return float(under10);
  if(field==3&&completed)return float(100.0*double(under5)/completed);
  if(field==4)return float(double(observed_ms)/3600000.0);
  return NAN;
 }
};
inline CycleReview& cycle_review(){static CycleReview c;return c;}
inline float starts_per_hour(uint64_t starts,uint64_t observed_ms){return observed_ms?float(3600000.0*double(starts)/observed_ms):NAN;}
} // namespace thermia_clean::energy_review

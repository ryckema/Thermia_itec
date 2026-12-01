#pragma once
#include <cmath>
#include <cstdint>
namespace thermia_clean::universal {
// Observation-only accumulators. No extrapolation across gaps, boot, unknown day
// or first observed running/off/defrost state. No persistent lifetime counters.
struct PassivePerformance {
 uint32_t day=0,prev_day=0,model=0,stamp=0,off_start=0,def_stamp=0,def_start=0;
 bool prev=false,off_known=false,def_prev=false,def_active=false,def_started=false,def_seen=false;
 float hz=0;
 uint64_t observed=0,running=0,def_total=0;
 double hz_ms=0;
 uint32_t starts=0,off_last=0,off_count=0,def_count=0,def_last=0;
 void continuity(){prev=false;off_known=false;def_prev=false;def_started=false;}
 void set_day(uint32_t d){if(day!=d){day=d;observed=running=0;hz_ms=0;starts=0;}}
 void qualify(uint32_t m){if(m&&model&&model!=m){auto d=day;*this={};day=d;}if(m)model=m;else continuity();}
 void expire(uint32_t now){if(prev&&uint32_t(now-stamp)>30000u){prev=false;off_known=false;}if(def_prev&&uint32_t(now-def_stamp)>30000u){def_prev=false;def_started=false;}}
 void sample(uint32_t now,float f,float def){
  expire(now);
  if(!std::isfinite(f)||f<0||f>=200){prev=false;off_known=false;}
  else {
   if(prev){const auto dt=uint32_t(now-stamp);if(day&&day==prev_day){observed+=dt;if(hz>0){running+=dt;hz_ms+=double(hz)*dt;}}
    if(hz==0&&f>0){if(day&&day==prev_day)++starts;if(off_known){off_last=uint32_t(now-off_start);++off_count;}off_known=false;}
    if(hz>0&&f==0){off_start=now;off_known=true;}
   }
   hz=f;stamp=now;prev=true;prev_day=day;
  }
  if(!std::isfinite(def)||(def!=0&&def!=1)){def_prev=false;def_started=false;return;}
  def_seen=true;bool active=def==1;
  if(def_prev){if(!def_active&&active){def_start=now;def_started=true;}
   if(def_active&&!active){if(def_started){def_last=uint32_t(now-def_start);def_total+=def_last;++def_count;}def_started=false;}}
  def_active=active;def_stamp=now;def_prev=true;
 }
 enum Key { today_starts,today_running,today_duty,today_hz,today_observed,current_off,last_off,defrost_count,defrost_last,defrost_mean };
 float value(Key k,uint32_t now,uint32_t current_day)const{
  const bool daily=day&&day==current_day&&observed;
  switch(k){
   case today_starts:return daily?float(starts):NAN;
   case today_running:return daily?float(double(running)/3600000):NAN;
   case today_duty:return daily?float(100.0*running/observed):NAN;
   case today_hz:return daily&&running?float(hz_ms/running):NAN;
   case today_observed:return daily?float(double(observed)/3600000):NAN;
   case current_off:return prev&&uint32_t(now-stamp)<=30000u?(hz>0?0.0f:off_known?float(uint32_t(stamp-off_start))/60000:NAN):NAN;
   case last_off:return off_count?float(off_last)/60000:NAN;
   case defrost_count:return def_seen?float(def_count):NAN;
   case defrost_last:return def_count?float(def_last)/60e3f:NAN;
   case defrost_mean:return def_count?float(double(def_total)/def_count/60000):NAN;
  }return NAN;
 }
};
}

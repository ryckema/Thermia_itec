#pragma once
#include "frame_parser.h"
#include "direct_passive.h"
#include "passive_alarms.h"
#include "passive_performance.h"
#include "model_decoder.h"
#include "model_session_evidence.h"
#include "propagated_temperature.h"
#include "universal_energy.h"
#include "publication.h"
namespace thermia_clean::universal {
struct Monitor {
 using Decoder=cm930_decode;
 ThermiaV5InlineCore::StreamParser parser;
 ThermiaV5InlineCore::FrameBatch batch;
 Identity identity;
 Decoder::Cache cache;
 DirectPassive direct;
 PassivePerformance performance;
 // RC14 source-specific commands are not actual pump speed or compressor production.
 DirectPassive::Sample pump_a80f,cycle_request,run_enable;
 uint32_t local_day=0;
 void set_day(uint32_t day){local_day=day;performance.set_day(day);}
 bool xtr(uint32_t now) const {return bus_fresh(now)&&Identity::recent(identity.words[0],now,300000u)&&identity.words[0].value==242u&&Identity::recent(identity.words[1],now,3600000u)&&identity.words[1].value==23u;}
 bool xtr_family(uint32_t now) const {
  return bus_fresh(now)&&Identity::recent(identity.words[0],now,300000u)&&
    Identity::recent(identity.words[1],now,3600000u)&&Registry::xtr_model(identity.words[0].value,identity.words[1].value);
 }
 bool controller_fresh(uint32_t now) const {return bus_fresh(now)&&(!identity.controller_seen||uint32_t(now-identity.last_controller)<=10000u);}
 static uint32_t passive_ttl(uint16_t reg){
  if(reg<1800)return 3600000u;
  if((reg>=0x085fu&&reg<0x0864u)||(reg>=0x0884u&&reg<0x08c0u)||
     (reg>=0x0820u&&reg<0x0832u)||(reg>=0x07d0u&&reg<0x07e3u)||
     (reg>=0x07e4u&&reg<0x07f5u)||(reg>=0x0848u&&reg<0x085fu))return 300000u;
  return 90000u;
 }
 // Existing cache, exact contiguous controller publication and shared receipt.
 // Do not infer a full page from individually observed words or a transport ACK.
 const uint16_t* page(uint16_t start,uint16_t count,uint32_t now,uint32_t ttl,uint32_t* receipt=nullptr) const {
  if(!controller_fresh(now)||!Decoder::Cache::allowed(start,count))return nullptr;
  const uint32_t stamp=cache.stamp_at(start);
  if(!stamp||uint32_t(now-stamp)>=ttl)return nullptr;
  bool shape=false;for(const auto&s:cache.shapes)if(s.start==start&&s.count==count&&s.stamp==stamp){shape=true;break;}
  if(!shape)return nullptr;
  if(!coherent_receipt_span(count,stamp,[&](unsigned i){return cache.stamp_at(uint16_t(start+i));},[](unsigned){return true;}))return nullptr;
  if(receipt)*receipt=stamp;
  return cache.page_words(start,count);
 }
 PassiveAlarms alarms(uint32_t now)const{
  PassiveAlarms a;
  cm930_universal::Words w_id;cm930_universal::Stamps s_id;inputs(w_id,s_id);
  a.oem=OemAlarmView::read<cm930_universal>(cache,w_id,s_id,now,identity.last_bus?identity.last_bus:1u,controller_fresh(now));
  a.oem_aggregate=true;
  if(!xtr_family(now))return a;
  const auto*p=page(0x085f,5,now,300000u),*o=page(0x0820,18,now,300000u),*opt=page(0x0532,18,now,3600000u),*mode=page(0x0546,20,now,3600000u);
  std::array<uint16_t,5>w{};if(p)std::copy_n(p,5,w.begin());
  auto enabled=[](uint16_t v){return v!=0xffffu&&v<=32767u&&v>0;};
  a.decode(w,p!=nullptr,mode&&enabled(mode[3]),opt&&enabled(opt[3]),opt&&enabled(opt[1]),true,o?o[15]:0xffffu,o!=nullptr);return a;
 }
 std::string history(unsigned i,uint32_t now)const{
  if(!xtr_family(now))return "Unknown / XTR history profile not qualified";
  const auto*p=page(0x0884,60,now,300000u);if(!p)return "Unknown / missing or stale history";
  std::array<uint16_t,60>w{};std::copy_n(p,60,w.begin());return core_helpers::thermia_inline_history_format(w,i,false);
 }
 // ATEC legacy history: 10x6 is corroborated by the genuine raw-22 capture.
 // Raw 22 does not establish a general CM930 firmware identity or grant writes.
 std::string history_atec(unsigned i,uint32_t now)const{
  const auto& v=identity.words[0];const auto& m=identity.words[2];
  if(!bus_fresh(now)||!Identity::recent(v,now,300000u)||!Identity::recent(m,now,3600000u))
   return "Unknown / ATEC legacy history identity incomplete";
  const auto resolved=cm930_universal::resolve(v.value,panel_hint);
  if(resolved!=220u&&resolved!=221u&&!(v.value==22u&&panel_hint==0u))
   return "Unknown / ATEC legacy history profile not qualified";
  if(!Registry::model_for(Registry::map_for(220u),m.value))
   return "Unknown / ATEC product not qualified";
  const auto*p=page(0x0884,60,now,300000u);if(!p)return "Unknown / missing or stale history";
  std::array<uint16_t,60>w{};std::copy_n(p,60,w.begin());
  if(core_helpers::thermia_inline_history_layout(w)!=6u)return "Unverified ATEC history layout (expected 10x6)";
  return core_helpers::thermia_inline_history_format(w,i,false);
 }
 std::string clock(uint32_t now)const{
  if(!xtr(now))return "Unknown / XTR clock profile not qualified";
  const auto*p=page(0x06ea,7,now,300000u);if(!p||p[6]>=7||core_helpers::svc27_wall_seconds(2000u+p[5],p[4],p[3],p[2],p[1],p[0])<0)return "Unknown / missing, invalid or stale clock";
  char out[80];std::snprintf(out,sizeof(out),"%04u-%02u-%02u %02u:%02u:%02u (last controller receipt)",2000u+p[5],unsigned(p[4]),unsigned(p[3]),unsigned(p[2]),unsigned(p[1]),unsigned(p[0]));return out;
 }
 float pump_primary(uint32_t now)const{return xtr(now)&&pump_a80f.valid&&uint32_t(now-pump_a80f.stamp)<=10000u?pump_a80f.value:NAN;}
 float pump_secondary(uint32_t now)const{if(!xtr(now))return NAN;const auto*p=page(0x07d0,19,now,30000u);return p&&p[16]<=100u?float(p[16]):NAN;}
 float supply_deviation(uint32_t now)const{
  if(!xtr(now)&&!eco(now))return NAN;
  uint32_t a=0,b=0;
  const auto*p=page(0x07d0,19,now,300000u,&a),*q=page(0x0848,23,now,300000u,&b);
  if(!p||!q)return NAN;
  const uint32_t aa=now-a,bb=now-b;if((aa>bb?aa-bb:bb-aa)>30000u)return NAN;
  const int actual=int16_t(p[0]),target=int16_t(q[1]);return actual>=-20&&actual<=90&&target>=-20&&target<=90?float(actual-target):NAN;
 }
 float qualified_defrost(uint32_t now)const{
  if(!xtr(now)&&!eco(now))return NAN;
  const auto&d=direct.samples[DirectPassive::defrost_flag];if(d.valid&&uint32_t(now-d.stamp)<=10000u)return d.value;
  // OEM fallback is corroborated on XTR only; no inferred defrost cycles from fallback.
  const auto*p=xtr(now)?page(0x0820,18,now,30000u):nullptr;return p&&p[15]!=0xffffu?float(bool(p[15]&4u)):NAN;
 }
 float performance_value(PassivePerformance::Key k,uint32_t now)const{
  if(k==PassivePerformance::current_off&&(!bus_fresh(now)||(!xtr(now)&&!eco(now))))return NAN;
  return performance.value(k,now,local_day);
 }
 std::string activity(uint32_t now)const{
  if(!xtr(now)&&!eco(now))return "Unknown / model not qualified";
  const float d=qualified_defrost(now);
  const auto&freq=direct.samples[DirectPassive::frequency];
  const float f=freq.valid&&uint32_t(now-freq.stamp)<=10000u?direct_value(DirectPassive::frequency,now):NAN;
  if(d==1)return "Defrosting";
  if(!std::isfinite(f))return "Unknown";
  const auto*mode=page(0x0864,4,now,30000u);const bool context=mode&&mode[1]!=0xffffu;
  const bool active=context&&(mode[1]&0x0083u);
  if(f==0){if(active)return "Compressor off / controller active";
   if(context&&d==0&&xtr(now)&&cycle_request.valid&&run_enable.valid&&uint32_t(now-cycle_request.stamp)<=10000u&&uint32_t(now-run_enable.stamp)<=10000u&&(!cycle_request.value||!run_enable.value))return "Standby";
   return "Compressor off";}
  // Production gate copied from RC14: frequency + context + BOTH direct command sources.
  const auto&flags=direct.samples[DirectPassive::odu_flags];
  const bool production=xtr(now)&&flags.valid&&uint32_t(now-flags.stamp)<=10000u&&cycle_request.valid&&run_enable.valid&&uint32_t(now-cycle_request.stamp)<=10000u&&uint32_t(now-run_enable.stamp)<=10000u;
  if(xtr(now)){const float current=direct_xtr_current(now);if(std::isfinite(current)&&current<0.2f)return "Starting";}
  if(!production)return "Running / mode unknown";
  if(cycle_request.value==0||run_enable.value==0)return "Running / no confirmed production";
  const unsigned modes=unsigned(flags.value)&0xe0u;switch(modes){case 0x20:return "Heating";case 0x40:return "Hot Water";case 0x80:return "Cooling";case 0:return "Running / no confirmed production";default:return "Running / multiple modes";}
 }
 std::string operating_state(uint32_t now)const{return alarms(now).operating_fault()?"Alarm":activity(now);}
 std::string quality(uint32_t now)const{
  const auto a=alarms(now);std::string q=bus_fresh(now)?"Bus live":"Bus stale";
  q+=xtr(now)?" | XTR reference":eco(now)?" | Eco 8 reference":" | model unqualified";
  q+=std::isfinite(direct_value(DirectPassive::frequency,now))?" | direct frequency fresh":" | frequency unknown";
  q+=a.oem.complete()?" | mapped alarm pages fresh":" | alarm coverage partial / unknown";
  q+=" | auxiliary activity unknown";return q;
 }
 std::string defrost_source(uint32_t now)const{
  if(!xtr(now)&&!eco(now))return "Unknown";
  const auto&d=direct.samples[DirectPassive::defrost_flag];if(d.valid&&uint32_t(now-d.stamp)<=10000u)return "Direct outdoor status bit 2";
  return std::isfinite(qualified_defrost(now))?"OEM controller fallback":"Unknown";
 }
 std::string pump_source(uint32_t now)const{return std::isfinite(pump_primary(now))?"A80F direct command (not measured speed)":"Unknown / primary missing";}
 void commands(const uint8_t*b,size_t n,uint32_t now){
  if(n<9u||b[0]!=0x1e||b[1]!=0x10)return;
  const uint16_t start=Identity::be(b+2),count=Identity::be(b+4);
  if(!count||count>123u||uint32_t(start)+count>65536u||b[6]!=2u*count||n!=9u+2u*count)return;
  auto one=[&](uint16_t addr,DirectPassive::Sample&s){if(start<=addr&&uint32_t(start)+count>addr){auto w=Identity::be(b+7u+2u*(addr-start));s={float(w!=0),now,w!=0xffffu};}};
  one(7,cycle_request);one(8,run_enable);
 }

 uint32_t frames=0;
 uint16_t panel_hint=0; // explicit passive hint only; never native permission
 struct Sample {uint16_t raw=0;uint32_t ms=0;bool valid=false;};
 Sample room_outdoor,accessory_outdoor,outputs_c,outputs_d;
 // Exact source identity from observed version/product, never selector-derived.
 bool bus_fresh(uint32_t now) const {return identity.bus_seen&&uint32_t(now-identity.last_bus)<10001u;}
 bool eco(uint32_t now)const{return bus_fresh(now)&&Identity::recent(identity.words[0],now,300000u)&&identity.words[0].value==230u&&Identity::recent(identity.words[1],now,3600000u)&&identity.words[1].value==4u;}
 bool fresh(const Sample&s,uint32_t now)const{return bus_fresh(now)&&s.valid&&uint32_t(now-s.ms)<30000u;}
 void clear(){cache.clear();direct.clear();performance.continuity();pump_a80f={};cycle_request={};run_enable={};room_outdoor={};accessory_outdoor={};outputs_c={};outputs_d={};}
 void expire(uint32_t now){
  direct.expire(now);performance.expire(now);
  for(auto*s:{&pump_a80f,&cycle_request,&run_enable})if(s->valid&&uint32_t(now-s->stamp)>30000u)*s={};
  // Retire expired stamps so they cannot become valid again after millis rollover.
  cache.expire_words(now,passive_ttl);
  for(auto &s:cache.shapes)if(s.stamp&&uint32_t(now-s.stamp)>=passive_ttl(s.start))s={};
  for(auto *s:{&room_outdoor,&accessory_outdoor,&outputs_c,&outputs_d})if(s->valid&&uint32_t(now-s->ms)>=30000u)s->valid=false;
  if(identity.bus_seen&&!bus_fresh(now)){clear();identity=Identity{};}
 }
 void observe(const uint8_t*b,size_t n,uint32_t now,bool direct_clean=true){
  if(!n)return;
  // Source-derived observation boundaries + contradictory product/firmware.
  const auto old=identity;
  bool reset=Identity::source_boundary(b,n,now,old.bus_seen,old.last_bus,old.controller_seen,old.last_controller);
  identity.observe(b,n,now,0);
  for(size_t i=0;i<3;++i)if(old.words[i].seen&&(!identity.words[i].seen||old.words[i].value!=identity.words[i].value))reset=true;
  if(reset)clear();
  cache.observe(b,n,now,false);
  if(direct_clean){
   const auto before=direct.odu_receipts;direct.observe(b,n,now);commands(b,n,now);
   const uint32_t model=xtr(now)?242023u:eco(now)?230004u:0u;performance.qualify(model);
   if(model&&direct.odu_receipts!=before)performance.sample(now,direct.value(DirectPassive::frequency,now),direct.value(DirectPassive::defrost_flag,now));
  }else {direct.pending={};performance.continuity();pump_a80f={};cycle_request={};run_enable={};}
  if(n<13||b[1]!=0x17)return;
  const auto rs=Identity::be(b+2),rc=Identity::be(b+4),ws=Identity::be(b+6),wc=Identity::be(b+8);
  if(!rc||rc>125||!wc||wc>121||uint32_t(rs)+rc>65536u||uint32_t(ws)+wc>65536u||b[10]!=2u*wc||n!=13u+b[10])return;
  auto contains=[&](uint16_t a){return a>=ws&&uint32_t(a)<uint32_t(ws)+wc;};
  auto read=[&](uint16_t a){return Sample{Identity::be(b+11+2u*(a-ws)),now,true};};
  if(direct_clean&&b[0]==2&&contains(0xa80f)){const auto x=read(0xa80f);pump_a80f={float(x.raw),now,x.raw<=100u};}
  if(b[0]==0x0a&&contains(0xb3c4))room_outdoor=read(0xb3c4);
  if(b[0]==0x06&&contains(0xafe0))accessory_outdoor=read(0xafe0);
  // Source RC3 requires complete A80C..A812 output block and exact observed Eco identity.
  if(b[0]==2&&contains(0xa80c)&&contains(0xa812)){
    outputs_c=read(0xa80c);outputs_d=read(0xa80d);
    if(!eco(now)){outputs_c.valid=false;outputs_d.valid=false;}
  }
 }
 void feed(const uint8_t*b,size_t n,uint32_t now){
  const auto drops=parser.drops,resync=parser.resync_steps;
  parser.feed_into(b,n,batch);
  const bool clean=drops==parser.drops&&resync==parser.resync_steps;
  if(!clean){direct.pending={};performance.continuity();}
  for(const auto &f:batch){++frames;observe(f.bytes.data(),f.bytes.size(),now,clean);}
 }
 float direct_value(DirectPassive::Key k,uint32_t now) const {
  if(!bus_fresh(now))return NAN;
  // These are direct iTec source mappings, not guessed ATEC semantics.
  const auto &v=identity.words[0];
  if(Identity::recent(v,now,300000u)&&cm930_behaviour::atec(cm930_universal::resolve(v.value,panel_hint)))return NAN;
  if(k>=DirectPassive::condenser_in&&k<DirectPassive::key_count){
   cm930_universal::Words w;cm930_universal::Stamps s;inputs(w,s);
   if(cm930_universal::observed_no_outdoor(w,s,now,identity.last_bus?identity.last_bus:1u))return NAN;
  }
  return direct.value(k,now);
 }
 float direct_xtr_current(uint32_t now) const {
  // Same observed XTR phase encoding as the native UART and OEM register decoder.
  if(!xtr_family(now))return NAN;
  const auto multiplier=Registry::xtr_current_multiplier(identity.words[0].value,identity.words[1].value);
  const float a=(direct_value(DirectPassive::current_raw,now)/10.0f)*float(multiplier);
  return a>=0.0f&&a<100.0f?a:NAN;
 }
 void inputs(cm930_universal::Words&w,cm930_universal::Stamps&s)const{
  w.fill(cm930_universal::unknown);s.fill(0);for(size_t i=0;i<3;++i)if(identity.words[i].seen){w[i]=identity.words[i].value;s[i]=identity.words[i].stamp?identity.words[i].stamp:1u;}
 }
 float value(Decoder::Key k,uint32_t now)const{
  if(!bus_fresh(now))return NAN;
  cm930_universal::Words w;cm930_universal::Stamps s;inputs(w,s);
  // Exact observed identity or explicit source RC3 panel hint, never a native grant.
  return Decoder::value(k,cache,w,s,now,identity.last_bus?identity.last_bus:1u,panel_hint);
 }
 std::string description(uint32_t now)const{
  if(!bus_fresh(now)||!Identity::recent(identity.words[0],now,300000u))return identity.describe(now,0);
  const auto raw=identity.words[0].value,v=cm930_universal::resolve(raw,panel_hint);
  if(v==cm930_universal::unknown||raw==v)return identity.describe(now,0);
  const auto*p=Registry::profile_for(v);const auto&w=identity.words[p->product_register==1337?1:2];
  const char*name=Identity::recent(w,now,3600000u)?Registry::model_for(Registry::map_for(v),w.value):nullptr;
  char out[180];std::snprintf(out,sizeof(out),"%s / %u.%u.%u / %s / PANEL HINT (raw %u)",p->name,unsigned(v/100),unsigned(v/10%10),unsigned(v%10),name?name:"product unknown or missing",unsigned(raw));return out;
 }
 std::string qualification(uint32_t now)const{
  if(!bus_fresh(now)||!Identity::recent(identity.words[0],now,300000u))return "RX ONLY / identity unavailable";
  const auto raw=identity.words[0].value,v=cm930_universal::resolve(raw,panel_hint);const auto*p=Registry::profile_for(v);if(!p)return "RX ONLY / unknown firmware";
  const auto&w=identity.words[p->product_register==1337?1:2];if(!Identity::recent(w,now,3600000u))return "RX ONLY / version-only read mapping / product awaiting page";
  const char*name=Registry::model_for(Registry::map_for(v),w.value);
  if(!name)return "RX ONLY / unknown product / semantics unavailable";
  if(raw!=v)return "RX ONLY / explicit panel hint / provisional";
  if(!Registry::exact(v))return "RX ONLY / OEM fallback / provisional";
  if(std::strcmp(name,"iTec NO_OUTDOOR_UNIT")==0)return "RX ONLY / NO OUTDOOR UNIT / no native authorization";
  return "RX ONLY / observed identity / no native authorization";
 }
 std::string behaviour(uint32_t now)const{
  if(!bus_fresh(now)||!Identity::recent(identity.words[0],now,300000u))return "Unknown";
  const auto v=identity.words[0].value;const auto*p=Registry::profile_for(v);if(!p||!Registry::exact(v))return "Unknown";
  const auto&w=identity.words[p->product_register==1337?1:2];if(!Identity::recent(w,now,3600000u)||!Registry::model_for(Registry::map_for(v),w.value))return "Unknown";
  return cm930_behaviour::describe(v,w.value);
 }
 std::string raw_identity(uint32_t now)const{
  if(!bus_fresh(now))return "Unavailable / bus stale";
  char out[128];std::snprintf(out,sizeof(out),"0867=%d 0539=%d 053C=%d (-1=missing/stale)",Identity::recent(identity.words[0],now,300000u)?int(identity.words[0].value):-1,Identity::recent(identity.words[1],now,3600000u)?int(identity.words[1].value):-1,Identity::recent(identity.words[2],now,3600000u)?int(identity.words[2].value):-1);return out;
 }
 std::string decoder_status(uint32_t now)const{
  if(!bus_fresh(now))return "Unavailable / bus stale";
  unsigned n=0;for(unsigned i=0;i<Decoder::key_count;++i)if(std::isfinite(value(Decoder::Key(i),now)))++n;
  char out[128];std::snprintf(out,sizeof(out),"RX ONLY / %u decoded values / %u cfg words / %u runtime words",n,cache.fresh_words(now,true),cache.fresh_words(now,false));return out;
 }
 std::string geometry(uint32_t now)const{
  if(!bus_fresh(now))return "Unavailable / bus stale";
  auto result=cache.geometry(now);
  if(!Identity::recent(identity.words[0],now,300000u)||!Registry::exact(identity.words[0].value))return result;
  const bool atec=cm930_behaviour::atec(identity.words[0].value);unsigned matches=0,other=0;
  for(const auto&s:cache.shapes)if(cm930_universal::recent(s.stamp,now,s.start<1800?3600000u:90000u)) {
    if(ObservedGeometry::matches(s.start,s.count,atec)>=0)++matches;else ++other;
  }
  char suffix[80];std::snprintf(suffix,sizeof(suffix)," | RC3 table match=%u other=%u",matches,other);return result+suffix;
 }
 std::string session_coverage(uint32_t now)const{
  using E=ModelSessionEvidence;
  if(!bus_fresh(now)||!Identity::recent(identity.words[0],now,300000u))return "RX ONLY / identity stale or incomplete";
  const uint16_t v=identity.words[0].value;const auto*p=Registry::profile_for(v);
  if(!p||!Registry::exact(v))return "RX ONLY / exact firmware required for RC3 coverage";
  const auto&w=identity.words[p->product_register==1337?1:2];
  if(!Identity::recent(w,now,3600000u)||!E::exact_outdoor(v,w.value))return "RX ONLY / exact outdoor identity required";
  const auto mask=E::observed_mask(cache.shapes,now,E::atec(v));
  using R=read_lifecycle::UniversalReadPolicy;
  R::Images images{};const bool is_atec=E::atec(v);
  for(unsigned i=0;i<31;++i){const auto&p=ObservedGeometry::data[i];uint32_t age=UINT32_MAX;bool conflict=false;
   for(const auto&sh:cache.shapes){if(sh.start!=p.address||!sh.stamp)continue;const auto a=uint32_t(now-sh.stamp);if(a>=3600000u)continue;
    if(a<age){age=a;images[i]={sh.stamp,sh.count};conflict=false;}else if(a==age&&images[i].qty!=sh.count)conflict=true;}
   if(conflict)images[i]={};
  }
  // Passive estimate only: no owned failures, frozen topology, calendar or session grant.
  const auto due=R::due(now,is_atec,images,R::requestable,0,0,0,R::requestable);
  const unsigned req=E::runtime_required(v,w.value);char buf[240];
  std::snprintf(buf,sizeof(buf),"RX ONLY / config %u/32 runtime core %u/%u | cold coverage %s retained coverage %s | periodic age due %u (reference) | NOT ACK OR SESSION PROOF",E::count(mask,0,32),E::count(mask,32,req),req,E::cold_coverage(mask,v,w.value)?"complete":"partial",E::retained_coverage(mask,v,w.value)?"complete":"partial",R::count(due,31));return buf;
 }
 std::string dhw_mode(uint32_t now)const{
  const float v=value(Decoder::dhw_mode,now);if(!std::isfinite(v)||!Identity::recent(identity.words[1],now,3600000u))return "Unavailable";
  return cm930_universal::dhw_mode_label(cm930_universal::resolve(identity.words[0].value,panel_hint),identity.words[1].value,unsigned(v));
 }
 float propagated(bool room,uint32_t now)const{const auto&s=room?room_outdoor:accessory_outdoor;return fresh(s,now)?propagated_outdoor(int16_t(s.raw)):NAN;}
 float eco_output(unsigned k,uint32_t now)const{
  if(!eco(now)||!fresh(outputs_c,now)||!fresh(outputs_d,now))return NAN;
  const auto c=outputs_c.raw,d=outputs_d.raw;switch(k){case 0:return float(bool(c&0x80));case 1:return float(bool(d&0x10));case 2:return float(bool(c&0x80)+2u*bool(d&0x10));case 3:return float(bool(c&2));case 4:return float(bool(c&4));case 5:return float(bool(c&8));default:return NAN;}
 }
};
inline Monitor& monitor(){static Monitor m;return m;}
} // namespace

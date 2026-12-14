#pragma once
// Original Universal RC3 typed core, moved out of the YAML RX lambda.
// MIT notice retained. Private migration only. No private approval provider.
#include "model_registry.h"
#include "model_build.h"
#include "model_geometry.h"
#include "model_decoder.h"
#include "read_lifecycle.h"
#include "session_policy.h"
#include "native_lifecycle_coordinator.h"
#include "read_transaction.h"
#include "fixed_register_buffers.h"
#include "native_build_policy.h"
#include "parameter_registry.h"
#include "pure_initializers.h"
#include <array>
#include <algorithm>
#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstring>
#include <cmath>
#include <string>
#include <vector>
#include "universal_user_controls.h"
namespace thermia_clean::universal_rc3 {
// The RC3 reference enabled this bounded INFO continuation; the XTR production
// policy keeps its own historical experiment disabled. No new authority.
inline constexpr bool rc3_info_continuation = true;
// Reuse the same descriptive identity and decode rules as passive mode.
struct cm930_universal : ::thermia_clean::universal::cm930_universal {
static void clear(Words& w,Stamps& s){w.fill(unknown);s.fill(0);}
// Called on CRC-valid owner RX. Preserve the native zero-stamp convention,
// firmware-drift invalidation and caller-owned receipt lifetimes.
static void observe(Words& w,Stamps& s,const uint8_t* b,size_t n,uint32_t now,uint32_t last_bus,uint32_t last_controller){
 using Identity=::thermia_clean::universal::Identity;
 if(Identity::source_boundary(b,n,now,last_bus!=0u,last_bus,last_controller!=0u,last_controller))clear(w,s);
 Words fields{};
 const uint8_t mask=Identity::export_fields(b,n,fields);
 if((mask&1u)&&s[0]&&w[0]!=fields[0])clear(w,s);
 for(unsigned i=0;i<3u;++i)if(mask&(1u<<i)){w[i]=fields[i];s[i]=now?now:1u;}
}
static std::string describe(const Words &w,const Stamps &s,uint32_t now,uint32_t bus,uint16_t hint) {
 if(!bus_fresh(bus,now)) return "UNAVAILABLE / bus stale";
 if(!recent(s[0],now,300000u)) return "UNAVAILABLE / firmware not observed or stale";
 const uint16_t v=resolve(w[0],hint); char text[200];
 const auto *p=profile_for(v);
 if(!p) {std::snprintf(text,sizeof(text),"UNKNOWN / raw firmware %u / %s",unsigned(w[0]),w[0]==22?"ambiguous legacy encoding; check display":"no OEM profile");return text;}
 const unsigned i=p->product_register==1337?1u:2u;
 const auto *m=map_for(v); const bool model_fresh=recent(s[i],now,3600000u);
 const char *name=model_fresh?model_for(m,w[i]):nullptr;
 const char *basis=(v!=w[0])?"PANEL HINT":(m && m->number!=v)?"OEM FALLBACK":"OBSERVED";
 if(name) std::snprintf(text,sizeof(text),"%s / %u.%u.%u / %s / %s",p->name,unsigned(v/100),unsigned(v/10%10),unsigned(v%10),name,basis);
 else if(model_fresh) std::snprintf(text,sizeof(text),"%s / %u.%u.%u / unknown model %u / %s",p->name,unsigned(v/100),unsigned(v/10%10),unsigned(v%10),unsigned(w[i]),basis);
 else std::snprintf(text,sizeof(text),"%s / %u.%u.%u / model awaiting page / %s",p->name,unsigned(v/100),unsigned(v/10%10),unsigned(v%10),basis);
 return text;
}
// Discovery build never transmits. XTR build is explicitly intended only for the existing verified installation.
// Do not introduce identity dependency before startup: the controller can withhold identity until native initialization.
// In XTR mode an observed contradictory full version or matching-version wrong product latches a stop.
static bool contradicts_xtr(const Words &w,const Stamps &s) {
 return s[0] && ((w[0]==22u || (w[0]>=100u && w[0]!=242u)) || (w[0]==242u && s[1] && w[1]!=23u));
}
};

// Single shared CM930 interpretation table and descriptive behaviour.
using cm930_decode = ::thermia_clean::universal::cm930_decode;
using cm930_behaviour = ::thermia_clean::universal::cm930_behaviour;

struct cm930_transport {
static bool atec(uint16_t v){const auto*p=cm930_universal::profile_for(v);return p&&(p->lo==220||p->lo==300);}
static bool exact(uint16_t v,uint16_t m){const auto*p=cm930_universal::map_for(v);return p&&p->number==v&&cm930_universal::model_for(p,m);}
// Raw 22 accepted only for Atec 2.2.0 with explicit matching panel hint.
static bool version_matches(uint16_t raw,uint16_t expected,uint16_t hint){return raw==expected||(raw==22&&expected==220&&hint==220);}
  using Page=::thermia_clean::universal::ObservedGeometry::Page;
  static constexpr const auto& pages() { return ::thermia_clean::universal::ObservedGeometry::pages(); }
  enum : unsigned { config_n=32, runtime_n=10 };
  static int page_index(uint16_t a,uint16_t n,bool is_atec=false){
    using L=::thermia_clean::native_engine::LifecycleCoordinator;
    return L::export_page_index(a,n,is_atec?L::ExportGeometry::atec:L::ExportGeometry::modern);
  }
static bool eligible_atec(uint16_t v,uint16_t m){return atec(v)&&m<6&&exact(v,m);}
static unsigned product_index(bool is_atec){return is_atec?2u:1u;}
using Mailbox=std::array<uint16_t,6>;
// Profile-specific read-only mailbox state based on Atec genuine DCM captures and fclauson documentation.
static const Mailbox& atec_idle() { static constexpr Mailbox data{0,0,0,0,1919,6}; return data; }
static const Mailbox& atec_resync() { static constexpr Mailbox data{0,0,32767,65535,128,7}; return data; }
static const Mailbox& modern_boot() { static constexpr Mailbox data{0,0,0,1,0x035f,6}; return data; }
};

struct cm930_atec_write {
// No UART access. One explicit Heat Stop step trial. No autonomous rollback or retry.
enum class Encoding {unsigned_word, twos_complement, positive_magnitude};
static bool encode(int value,int lo,int hi,Encoding e,uint16_t &out){
 if(value<lo||value>hi)return false;
 if(e==Encoding::unsigned_word){if(value<0||value>65535)return false;out=uint16_t(value);}
 else if(e==Encoding::twos_complement){if(value<-32768||value>32767)return false;out=uint16_t(int16_t(value));}
 else {if(value>0||value<-65535)return false;out=uint16_t(-value);}return true;
}
enum : uint16_t { start=1000,qty=13,target=1006,flag=1 };
using Image=std::array<uint16_t,qty>;
enum class Phase {idle,pulse1,pull1,gap,pulse2,pull2,panel,confirmed,uncertain};
struct Trial {
 Phase phase=Phase::idle; Image baseline{},desired{}; uint32_t stamp=0,began=0; unsigned gaps=0,pulses=0,pulls=0; uint16_t original=0;
 bool used=false,controller_echo=false; const char* reason="not requested";
 bool running()const{return phase>=Phase::pulse1&&phase<=Phase::pull2;}
 bool needs_panel()const{return phase==Phase::panel;}
 bool pending()const{return running()||needs_panel();}
 void cancel(const char*r){if(pending()){phase=Phase::uncertain;reason=r;}}
 // A controller update that was not physically acknowledged invalidates the write baseline.
 // Do not infer semantic acceptance from this unacknowledged frame.
 void invalidate(const char*r){stamp=0;cancel(r);}
 void observe_unacked(const Image& image){
  if(!stamp || image!=baseline)invalidate("unacknowledged controller page changed / inspect panel");
 }
 void observe(const Image& image,uint32_t now){
  if(pending()){
   if(image==desired){if(pulls)controller_echo=true;else cancel("target changed before delivery / inspect panel");}
   else if(image!=baseline){cancel("controller page changed / inspect panel");}
   else if(pulls){cancel("controller returned original page / inspect panel");}
  }
  baseline=image;stamp=now?now:1u;
 }
 bool arm(uint32_t now,int delta){
  if(used||!stamp||uint32_t(now-stamp)>90000u||(delta!=1&&delta!=-1))return false;
  uint16_t v=0;if(!encode(int(baseline[target-start])+delta,0,40,Encoding::unsigned_word,v)||baseline[target-start]>40)return false;
  original=baseline[target-start];desired=baseline;desired[target-start]=v;began=now;used=true;phase=Phase::pulse1;reason="await first mailbox";return true;
 }
 void tick(uint32_t now){if(running()&&uint32_t(now-began)>=35000u)cancel("write delivery timeout / inspect panel");}
 uint16_t signal()const{return phase==Phase::pulse1||phase==Phase::pulse2?flag:0;}
 bool can_pull()const{return phase==Phase::pull1||phase==Phase::pull2;}
 void mailbox_sent(){
  if(phase==Phase::pulse1){++pulses;phase=Phase::pull1;reason="await first controller read";}
  else if(phase==Phase::gap){if(++gaps==2){phase=Phase::pulse2;reason="await second mailbox";}}
  else if(phase==Phase::pulse2){++pulses;phase=Phase::pull2;reason="await second controller read";}
 }
 void page_sent(){if(phase==Phase::pull1){++pulls;phase=Phase::gap;reason="two idle mailbox polls";}
  else if(phase==Phase::pull2){++pulls;phase=Phase::panel;reason="two deliveries / panel check required";}}
 bool confirm_panel(){if(!needs_panel())return false;phase=Phase::confirmed;reason="owner reports panel matched target";return true;}
 std::string status()const{char s[180];std::snprintf(s,sizeof(s),"%s | pulses %u/2 pulls %u/2 | original %u target %u | FC16 %s | %s",used?(phase==Phase::confirmed?"PANEL REPORTED":phase==Phase::uncertain?"INCONCLUSIVE":needs_panel()?"DELIVERED / NOT CONFIRMED":"RUNNING"):"OFF",pulses,pulls,unsigned(original),unsigned(desired[target-start]),controller_echo?"matched":"not observed",reason);return s;}
};
};

struct cm930_modern {
static bool eligible(uint16_t v,uint16_t m){const auto*p=cm930_universal::profile_for(v);return p&&p->lo==230&&::thermia_clean::universal::Registry::itec_outdoor(v,m);}
// U022: OEM legacy identities share CM930 flags; native geometry is still a trial.
static bool eligible_legacy(uint16_t v,uint16_t m){const auto*p=cm930_universal::profile_for(v);return p&&p->lo==111&&::thermia_clean::universal::Registry::itec_outdoor(v,m);}
static uint16_t crc(const uint8_t*b,size_t n){uint16_t c=0xffff;for(size_t i=0;i<n;++i){c^=b[i];for(int j=0;j<8;++j)c=(c&1)?uint16_t((c>>1)^0xa001):uint16_t(c>>1);}return c;}
static bool crc_ok(const uint8_t*b,size_t n){return n>=5&&crc(b,n-2)==uint16_t(b[n-2]|(uint16_t(b[n-1])<<8));}
static void seal(uint8_t*b,size_t n){uint16_t c=crc(b,n-2);b[n-2]=uint8_t(c);b[n-1]=uint8_t(c>>8);}
static bool challenge(const uint8_t*b,size_t n){return cm930_universal::approval_boundary(b,n);}
static bool peer_reply(const uint8_t*b,size_t n){return b[0]==15&&((b[1]==16&&n==8)||(b[1]==23&&n==21&&b[2]==16)||(b[1]==3&&n!=8&&n==size_t(b[2])+5)||(b[1]&0x80));}
enum Phase:uint8_t{off,waiting,approval_sent,exporting,transport,stopped};
static_assert(off==0u&&waiting==1u&&approval_sent==2u&&exporting==3u&&transport==4u&&stopped==5u);
enum Kind:uint8_t{none,auth,ack,mailbox,setting,config_read,calendar_edit_page,user_edit_page};
enum class AlarmAction:uint8_t {none,entry,idle_poll,info_poll,data_ack,data_receipt,continuation};
enum : unsigned { max_config_words=33, max_reply=5+2*max_config_words };
struct ConfigImage {std::array<uint16_t,max_config_words> words{}; uint32_t stamp=0; uint16_t qty=0;};
struct Offer{Kind kind=none;std::array<uint8_t,max_reply> bytes{};size_t len=0;int page=-1;bool join=false; bool has_image=false;cm930_atec_write::Image image{};ConfigImage config{};bool alarm_page=false,alarm_clear=false;bool boost_status_seen=false,boost_status_active=false,boost_variant=false;AlarmAction retained_alarm=AlarmAction::none;uint32_t retained_request=0;};
template<bool SharedReference=false>
struct PolicyImpl : ::thermia_clean::read_transaction::MaskedSessionReceipts {
 using Policy=PolicyImpl<SharedReference>;
 using ReadPolicy=::thermia_clean::read_lifecycle::UniversalReadPolicy;
 using Lifecycle=::thermia_clean::native_engine::LifecycleCoordinator;
 using Machine=::thermia_clean::SessionLifecycle;
 // Explicit bounded retained admission in the common Policy. Separate the
 // OEM application RX evidence, physical ACK ledger and actual owned receipts.
 // No second sender, approval shortcut or credit for transport-only ACKs.
 using AlarmAction=cm930_modern::AlarmAction;
 struct AlarmEntry {
   bool enabled=false,admitted=false,alarm_origin=false,application_demand=false;
   uint8_t idle_polls=0;
   uint8_t frames=0,shapes=0,offers=0,info_mask=0,polls=0,runtime_offers=0;
   uint32_t window=0,last_alarm=0,controller=0,last_poll=0,application_rx=0;
   uint8_t normal_offers=0,export_repeats=0;
   uint16_t export_start=0,export_count=0;
   uint32_t last_normal=0,last_export=0;
   uint64_t transport_acks=0,application_receipts=0;
   // Local RX dispatch correlation only (not a protocol epoch or auth token).
   // A controller retransmission is a new request; a reused offer is not.
   uint32_t request_seq=0,served_seq=0,request_ms=0;
   uint16_t request_start=0,request_count=0,request_crc=0;
   uint8_t request_fc=0;
   // C5AZ normal-prefix and C5CV export transport geometry, not
   // an approval witness. Explicit exact XTR profile only.
   static constexpr bool normal_shape(uint16_t a,uint16_t n){
     return (a==0x042eu&&n==15u)||(a==0x0442u&&n==13u);
   }
   static constexpr bool export_shape(uint16_t a,uint16_t n){
     using G=::thermia_clean::universal::ObservedGeometry;
     const auto g=G::xtr_phase(a);
     // C5CV allow-list, including the final exact export terminator.
     return normal_shape(a,n)||((g.export_phase||a==0x06f4u)&&a>=0x042eu&&a<=0x06f4u&&
       g.expected&&(n==g.expected||(g.alt&&n==g.alt)));
   }
   static constexpr bool prefix_shape(uint16_t a,uint16_t n){
     // C5AY exact normal prefix excludes the separately handled 042E.
     return (a==0x03e8u&&n==14u)||(a==0x03fcu&&n==11u)||
       (a==0x0410u&&n==22u)||(a==0x0442u&&n==13u)||
       (a==0x0456u&&n==12u)||(a==0x046au&&n==18u)||
       (a==0x047eu&&n==19u)||(a==0x0492u&&n==11u)||
       (a==0x04a6u&&n==13u)||Lifecycle::reference_tail_index(a,n)>=0;
   }
   bool context_ready(uint32_t now)const{
     return enabled&&!in_progress()&&window&&uint32_t(now-window)>=3000u&&
       frames>=15u&&shapes>=3u&&controller&&uint32_t(now-controller)<=5000u;
   }
   bool normal_ready(uint32_t now)const{
     return context_ready(now)&&normal_offers>=3u&&last_normal&&uint32_t(now-last_normal)<=5000u;
   }
   bool export_ready(uint16_t a,uint16_t n,uint32_t now)const{
     return context_ready(now)&&export_repeats>=3u&&last_export&&
       uint32_t(now-last_export)<=5000u&&a==export_start&&n==export_count;
   }
   // Known reference geometry only, not a generic FC16 responder. The
   // locally unsupported 0834 and unknown shapes remain capture-only.
   static constexpr bool known_shape(uint16_t a,uint16_t n){
     const auto g=::thermia_clean::universal::ObservedGeometry::xtr_phase(a);
     return prefix_shape(a,n)||normal_shape(a,n)||export_shape(a,n)||
       (g.runtime_phase&&g.expected&&(n==g.expected||(g.alt&&n==g.alt)))||
       (a==0x085fu&&n==5u);
   }
   static constexpr bool application_shape(uint16_t a,uint16_t n){
     return known_shape(a,n)&&::thermia_clean::SessionPolicy::oem_application_export(a);
   }
   void reset(uint32_t now,bool enable) {
     *this=AlarmEntry{};enabled=enable;window=now?now:1u;
   }
   bool in_progress() const {return admitted;}
   bool idle_poll_ready()const {
     return admitted&&alarm_origin&&!application_demand&&idle_polls<13u;
   }
   bool info_anchor()const {return admitted&&application_demand;}
   bool application_rx_current(uint32_t now)const {
     // Same clean observation window as retained admission. This is RX
     // classification, not a controller approval or an owned receipt.
     return application_rx&&window&&uint32_t(now-application_rx)<30000u&&
       uint32_t(now-application_rx)<=uint32_t(now-window);
   }
   static constexpr uint64_t page_bit(int page){
     return page>=0&&page<int(cm930_transport::config_n+cm930_transport::runtime_n+1u)?
       (uint64_t(1)<<unsigned(page)):0u;
   }
   bool request_current(const uint8_t* b,size_t n,uint32_t now)const {
     return request_fc&&request_seq&&request_seq!=served_seq&&request_ms==now&&
       n>=8u&&b[0]==15u&&b[1]==request_fc&&
       ::thermia_clean::read_transaction::be16(b+2)==request_start&&
       ::thermia_clean::read_transaction::be16(b+4)==request_count&&
       ::thermia_clean::read_transaction::be16(b+n-2u)==request_crc;
   }
   bool continuation_ready(unsigned physical_tx)const {
     // Same C5CE completion gate: real INFO poll + both physical INFO
     // receipts + actual new history request. Full common qualification
     // remains independent of this bounded transport completion.
     return enabled&&info_anchor()&&polls!=0u&&
       (info_mask&3u)==3u&&physical_tx>=4u;
   }
   static constexpr uint8_t info_bit(uint16_t a,uint16_t n) {
     return a==0x0532u&&n==18u?1u:a==0x06f1u&&n==3u?2u:
       a==0x07d0u&&n==19u?4u:a==0x07e4u&&n==17u?8u:
       a==0x080cu&&n==18u?16u:0u;
   }
   // Existing reference INFO-pending projection; read requests only.
   static constexpr std::array<uint16_t,6> info_flags(uint8_t have) {
     return {0u,0u,uint16_t((have&2u)?0u:0x4000u),
       uint16_t((have&1u)?0u:0x8000u),
       uint16_t(0x0bu&~((have&4u)?1u:0u)&~((have&8u)?2u:0u)&~((have&16u)?8u:0u)),6u};
   }
   bool observe(const uint8_t* b,size_t n,uint32_t now) {
     // Observation is independent of permission. While OFF, enabled stays
     // false: this ledger can supply context, never a response or receipt.
     if(!in_progress()&&(!window||uint32_t(now-window)>=30000u))reset(now,enabled);
     request_fc=0;
     if(b[0]==15u&&((b[1]==3u&&n==8u)||(b[1]==16u&&n>=9u&&
        ::thermia_clean::read_transaction::exact_export_shape(
          ::thermia_clean::read_transaction::be16(b+4),b[6],n)))){
       if(!++request_seq)++request_seq;
       request_ms=now;request_fc=b[1];
       request_start=::thermia_clean::read_transaction::be16(b+2);
       request_count=::thermia_clean::read_transaction::be16(b+4);
       request_crc=::thermia_clean::read_transaction::be16(b+n-2u);
     }
     if(b[0]==2u)controller=now?now:1u;
     if(frames<255u)++frames;
     if(n==8u&&b[0]==15u&&b[1]==3u&&
        ::thermia_clean::read_transaction::be16(b+2)==0x0708u&&
        ::thermia_clean::read_transaction::be16(b+4)==6u)last_poll=now?now:1u;
     if(b[0]!=15u||b[1]!=16u||n<9u)return true;
     const uint16_t a=::thermia_clean::read_transaction::be16(b+2),q=::thermia_clean::read_transaction::be16(b+4);
     const auto g=::thermia_clean::universal::ObservedGeometry::xtr_phase(a);
     const bool exact=g.expected&&(q==g.expected||(g.alt&&q==g.alt))&&
       ::thermia_clean::read_transaction::exact_export_shape(q,b[6],n);
     if(g.shape_audit&&!exact){
       if(in_progress())return false;
       reset(now,enabled);return true;
     }
     // OEM _on_function16 classifies a received ordinary export even
     // before its RTU response succeeds. Excluded alarm/buffer pages
     // cannot seed application demand. This remains observation only.
     if(application_shape(a,q)&&::thermia_clean::read_transaction::exact_export_shape(q,b[6],n))
       application_rx=now?now:1u;
     if(g.shape_audit&&exact&&shapes<255u)++shapes;
     if(g.runtime_phase&&exact&&runtime_offers<255u)++runtime_offers;
     if(exact&&normal_shape(a,q)){
       if(normal_offers<255u)++normal_offers;
       last_normal=now?now:1u;
     }
     if(exact&&export_shape(a,q)){
       if(a!=export_start||q!=export_count||!last_export||uint32_t(now-last_export)>5000u)
         export_repeats=0u;
       export_start=a;export_count=q;last_export=now?now:1u;
       if(export_repeats<255u)++export_repeats;
     }
     if(a==0x085fu&&q==5u&&exact){
       if(offers<255u)++offers;
       last_alarm=now?now:1u;
     }
     return true;
   }
   bool ready(uint32_t now)const {
     // Three earlier offers plus the current isolated controller request.
     return enabled&&!in_progress()&&window&&uint32_t(now-window)>=3000u&&
       frames>=15u&&shapes>=3u&&offers>=4u&&
       Lifecycle::retained_alarm_context(offers,last_alarm,controller,now);
   }
   // The retained runtime admission context is independent of which
   // known runtime/INFO page the controller currently offers. Use the
   // same model geometry as ongoing transport, rather than a second
   // fixed list of starting pages. Existing evidence/identity/owner
   // gates remain; a first reply is transport-only.
   static constexpr bool first_runtime_shape(uint16_t a,uint16_t n){
     const auto g=::thermia_clean::universal::ObservedGeometry::xtr_phase(a);
     return g.runtime_phase&&g.expected&&(n==g.expected||(g.alt&&n==g.alt));
   }
   bool runtime_ready(uint32_t now)const {
     return enabled&&!in_progress()&&window&&uint32_t(now-window)>=3000u&&
       frames>=15u&&shapes>=3u&&runtime_offers>=3u&&last_poll&&
       uint32_t(now-last_poll)<=10000u&&controller&&uint32_t(now-controller)<=5000u;
   }
   const char* label()const{
     if(!admitted)return "XTR retained / wait controller evidence";
     if(!application_demand)return "XTR retained / transport ACK; wait application RX";
     if(!polls)return "XTR retained / application RX; wait INFO poll";
     return "XTR retained / INFO receipts and resync anchor";
   }
 } alarm_entry{};
 void phase_event(Machine::Event event){
  Machine::Evidence e{};e.qualified_once=qualified_once;
  Machine::universal(phase,event,e);
 }
 Phase phase=off;const char* reason="not armed";uint16_t version=0,model=0;
 uint32_t armed=0,started=0,last_service=0,witness=0,tx_ms=0,peer_ms=0,rx_seen=0,first_rx=0;
 uint32_t resync=0,drops=0,ambiguous=0,shadow=0;unsigned tx=0,mailboxes=0;
 bool used=false,peer=false,fw_seen=false,product_seen=false;
 bool is_atec=false,allow_rejoin=false,challenge_seen=false,resync_active=false,resync_pending=false,rejoined=false;
 uint16_t hint=0;uint32_t rejoin_poll=0,resync_started=0,last_runtime=0;unsigned rejoin_polls=0;
 cm930_atec_write::Trial write{};
 bool write_mode=false;
 // U014: explicit profile selection authorizes ongoing operation AFTER fresh transport qualification.
 bool ongoing=false, qualified_once=false, recovery_used=false, stopped_challenge=false;
 // In-RAM provenance of the exact explicit XTR retained route. Not an
 // identity witness, a saved authority bit, or permission to replay TX.
 bool xtr_retained_join=false;
 uint32_t stopped_since=0, requal_since=0, last_config_refresh=0;
 bool full_refresh=false;
 // U031: one observed XT configuration set per cold session, plus explicit refresh scope.
 uint64_t xt_observed_config=0;
 bool integrity_recovery_used=false;
 // U032: session qualification and maintenance transactions have separate lifetimes.
 bool maintenance_refresh=false;
 uint32_t refresh_failed_ms=0,alarm_request_ms=0,alarm_failed_ms=0;
 // U033: only Atec uses a transaction-wide backoff; iTec tracks missing pages individually.
 std::array<uint32_t,31> page_refresh_failed_ms{};
 const char* refresh_result="not requested";
 enum : uint32_t { refresh_backoff=120000u, alarm_refresh_age=240000u, alarm_wait=35000u };
 enum : uint32_t { config_ttl=90000u, atec_refresh_age=45000u, modern_refresh_age=60000u, full_refresh_age=1200000u };
 static_assert(config_ttl==ReadPolicy::config_ttl && atec_refresh_age==ReadPolicy::atec_age && modern_refresh_age==ReadPolicy::modern_age && full_refresh_age==ReadPolicy::full_age && refresh_backoff==ReadPolicy::backoff);
 // U030: selected exact Eco/E product mapping. Never alias unknown panel revisions.
 bool eco_profile()const{
  return !is_atec&&::thermia_clean::universal::Registry::eco_model(version,model);
 }
 bool xt_profile()const{return !is_atec&&ReadPolicy::xt_model(version,model);}
 unsigned runtime_required()const{return ReadPolicy::runtime_count_for(runtime_required_mask());}
 // Qualification, cold requests and runtime freshness use the same exact
 // family contract. The M 3N 2.4.2 is the locally verified reference;
 // the other identities require their own actual controller receipts.
 uint64_t runtime_required_mask()const{
  return ReadPolicy::runtime_mask_for(version,model,is_atec,
      Lifecycle::xtr_native_contract(version,model));
 }
 bool runtime_ready()const{const auto required=runtime_required_mask();return (page_mask&required)==required;}
 unsigned runtime_core_count()const{return ReadPolicy::runtime_count_for(page_mask&runtime_required_mask());}
 unsigned config_minimum()const{return ReadPolicy::config_minimum(xt_profile(),rejoined,xt_observed_config);}
 enum : uint64_t { requestable_config=ReadPolicy::requestable, all_config=ReadPolicy::all_config };
 // XT cold-export anchors: first heating page, product identity, documented export terminator.
 // Other known configuration pages need their own fresh image for feature use, not for transport.
 // The external XT10 report does not identify the missing page: do not guess an address.
 enum : uint64_t { xt_cold_core=ReadPolicy::xt_core };
 bool config_ready()const{
  return ReadPolicy::config_ready(page_mask,xt_profile(),rejoined,xt_observed_config);
 }
 uint64_t full_config_mask()const{return ReadPolicy::full_scope(xt_profile(),xt_observed_config);}
 bool integrity_retry_reason()const{
  return ::thermia_clean::SessionPolicy::foreign_loss(reason)==::thermia_clean::SessionPolicy::RecoveryCause::rx_resync;
 }
 bool recovery_budget_available(bool candidate=::thermia_clean::native_build_policy::experimental_retained_cold_fallback)const{
  using S=::thermia_clean::SessionPolicy;
  return S::foreign_recovery_budget(S::foreign_loss(reason),recovery_used,qualified_once,rejoined,stopped_challenge,is_atec,candidate);
 }
 bool recoverable()const{
  using S=::thermia_clean::SessionPolicy;
  return recovery_budget_available()&&S::foreign_recovery_safe(S::foreign_loss(reason),ongoing,qualified_once,rejoined,stopped_challenge,peer);
 }
 bool reset_for_recovery(uint32_t now){
  return Lifecycle::foreign_reset_for_recovery(*this,now);
 }
 // Explicit retry of an initial wait that sent nothing. Never use for a failed
 // authorization, a bus fault, a partially transmitted trial or a qualified owner.
 // Re-enter passive listening from scratch; retain any observed approval requirement.
 bool reset_after_empty_timeout(uint32_t key){
  return Lifecycle::foreign_reset_empty(*this,key,stopped,
    [](uint16_t v,uint16_t m){return ::thermia_clean::model_build::foreign_allowed(v,m);});
 }
 // Explicit retained retry or passive cold fallback, after the common
 // integrity and owner-conflict checks. Automatic fallback never retries
 // retained TX; the coordinator drops the retained qualification bit.
 bool reset_after_explicit_retained_timeout(uint32_t key,bool passive_cold=false){
  const bool entry_expired=alarm_entry.enabled&&!rejoined&&
    (std::strcmp(reason,"XTR retained entry expired")==0||
     std::strcmp(reason,"XTR retained evidence timeout")==0);
  const bool resync_expired=xtr_retained_join&&rejoined&&
    std::strcmp(reason,"modern retained resync timeout")==0;
  if(phase!=stopped||!ongoing||!used||qualified_once||(!passive_cold&&recovery_used)||
     peer||challenge_seen||stopped_challenge||write_mode||write.pending()||
     edit_pending()||user_pending()||
     !Lifecycle::xtr_native_contract(version,model)||key!=((uint32_t(version)<<16)|model)||
     !(entry_expired||resync_expired))return false;
  *this=Policy{}; // forget all old observations, receipts, pending TX and echo
  return true;
 }
 // Only timeout without an approval transmission or a bounded retained
 // attempt may return to passive cold listening. No failed auth, post-auth
 // export, identity contradiction, ABORT or integrity stop can enter here.
 bool reset_to_passive_cold_after_timeout(uint32_t key){
  if(!Lifecycle::cold_model_supported(key)||key!=((uint32_t(version)<<16)|model)||
     is_atec||phase!=stopped||!ongoing||!used||qualified_once||peer||
     write_mode||write.pending()||edit_pending()||user_pending())return false;
  if(reset_after_explicit_retained_timeout(key,true))return true;
  if(std::strcmp(reason,"approval wait expired")!=0||tx||rejoined||stopped_challenge)return false;
  *this=Policy{}; // a new real request must be observed; no previous grant
  return true;
 }
 using ConfigBank=::thermia_clean::ConfigurationRegisterBank<::thermia_clean::universal::ObservedGeometry,cm930_transport::config_n,SharedReference>;
 static_assert(ConfigBank::stored_words==703u);
 static_assert(!SharedReference||ConfigBank::local_words==563u);
 ConfigBank config_images{};
 void invalidate_source(uint32_t now){
  const bool enabled=active()&&alarm_entry.enabled&&!alarm_entry.in_progress();
  Lifecycle::foreign_invalidate_source<cm930_transport>(*this,now,transport,exporting);
  alarm_entry.reset(now,active()&&enabled);
 }
 // Source-boundary transition belongs to the existing session owner policy.
 // Stop before invalidating receipts for an established owner; preserve the
 // distinction between a mismatched identity and a recoverable source loss.
 // A source boundary alone is not proof of a physical controller restart.
 void stop_and_invalidate_source(const char* why,uint32_t now){
  stop(why);invalidate_source(now);
 }
 void on_source_boundary(const cm930_universal::Words& w,const cm930_universal::Stamps& t,
                         const uint8_t* bytes,size_t size,uint32_t now,uint32_t last_controller_rx=0u){
  if(!active()){
   if(phase==off)alarm_entry.reset(now,false);
   return;
  }
  // An approval offer is itself an observation-cache boundary. Preserve
  // only the current passive controller witness across that logical
  // boundary, not across a physical gap or any established/retained owner.
  // All actual receipts, identity and request authority are still retired.
  const bool same_live_source=rx_seen&&uint32_t(now-rx_seen)<5000u&&
    last_controller_rx&&uint32_t(now-last_controller_rx)<5000u;
  const uint32_t current_witness=(phase==waiting&&!peer&&!tx&&!qualified_once&&
    !rejoined&&!alarm_entry.in_progress()&&same_live_source&&
    challenge(bytes,size)&&crc_ok(bytes,size)&&witness&&
    uint32_t(now-witness)<=10000u&&
    (!source_floor||uint32_t(now-witness)<=uint32_t(now-source_floor)))?witness:0u;
  const uint32_t receipt=now?now:1u;
  const unsigned pi=product_index();
  if(t[0]==receipt&&!matches_version(w[0])){
   stop_and_invalidate_source("controller firmware mismatch",now);
  }else if(t[pi]==receipt&&w[pi]!=model){
   stop_and_invalidate_source("controller product mismatch",now);
  }else if(ongoing&&(qualified_once||rejoined||alarm_entry.in_progress())){
   stop_and_invalidate_source(challenge(bytes,size)?"new approval challenge during trial":"controller observation reset",now);
  }else {
   invalidate_source(now);
   if(phase==waiting&&current_witness)witness=current_witness;
  }
 }
 // Atec normal setting pulls are observed. Eco captures show these two modern shapes
 // following real write signals, NOT proof of ordinary reads. Only a fresh, unchanged
 // controller image may be offered on the explicitly selected ongoing read-only beta.
 // No write flag, calendar, command or invented register is introduced.
 static bool normal_atec_read(uint16_t a,uint16_t c){return (a==1000&&c==13)||(a==1040&&c==21)||(a==1070&&c==15)||(a==1350&&c==20);}
 static bool normal_modern_read(uint16_t a,uint16_t c){return (a==1000&&c==14)||(a==1070&&c==15);}
 bool config_scope(uint16_t a,uint16_t c)const{return is_atec?normal_atec_read(a,c):(ongoing&&qualified_once&&!write_mode&&normal_modern_read(a,c));}
 bool config_image_fresh(int i,uint16_t c,uint32_t now)const{
  if(i<0||i>=int(cm930_transport::config_n))return false;
  return ::thermia_clean::read_transaction::MaskedRegisterView{
    config_images[i],page_mask,failed_refresh_pages,uint64_t(1)<<i,source_floor}.fresh(c,now,config_ttl);
 }
 // A maintenance transaction temporarily withdraws receipt authority.
 // Presentation alone may reuse the prior committed, nonfailed image during
 // that same live transaction. No receipt, timestamp, TTL, wire reply,
 // scheduling, or write predicate is changed. ATEC has no restore ledger.
 uint64_t display_config_receipts(uint32_t now)const{
  if(!maintenance_refresh||!ongoing||!transport_session(now)||write_mode||
     write.pending()||edit_pending()||user_pending())return page_mask;
  return page_mask|(uint64_t(refresh_restore_mask)&refresh_scope&~failed_refresh_pages);
 }
 // A delivered scalar withdraws the owned receipt, but its original
 // page remains available to presentation only, without renewing authority.
 uint32_t display_scalar_stamp(unsigned i,uint32_t now,uint32_t ttl)const{
  using R=::thermia_clean::read_transaction::RegisterReceipt;
  if(i>=cm930_transport::config_n||i!=user.page||!transport_session(now)||
     !user_pending()||!user_same_session()||!scalar_user_key(user.key)||
     user.key==5u||user.key==6u||
     (user.state!=user_delivered&&user.state!=user_gap)||
     uint32_t(now-user.began)>=35000u)return 0u;
  const auto& im=config_images[i];
  const uint64_t bit=uint64_t(1)<<i;
  if(im.stamp||(page_mask&bit)||!(failed_refresh_pages&bit)||
     !im.qty||im.qty!=user.qty||im.words!=user.baseline||
     !R::fresh(user.stamp,now,ttl)||!R::source_current(user.stamp,source_floor,now))return 0u;
  return user.stamp;
 }
 // Strict by default: only the explicit HA display paths opt in.
 bool owned_config_image_fresh(int i,uint16_t count,uint32_t now,uint32_t ttl,bool display=false)const{
  if(i<0||i>=int(cm930_transport::config_n))return false;
  const auto& im=config_images[i];const auto& pg=cm930_transport::pages()[i];
  if(cm930_transport::page_index(pg.address,count,is_atec)!=i)return false;
  if(display&&im.qty==count&&count&&count<=im.words.size()&&display_scalar_stamp(unsigned(i),now,ttl))return true;
  return ::thermia_clean::read_transaction::MaskedRegisterView{
     im,display?display_config_receipts(now):page_mask,failed_refresh_pages,uint64_t(1)<<i,source_floor}.owned_fresh(count,now,ttl);
 }
 // U016 read-only calendar: reuse the existing controller-origin, physically ACKed
 // config_images and page receipts. No separate cache, UART path, calendar FC03 or write flag.
 using CalendarLayout=::thermia_clean::CalendarRegisterLayout;
 enum : unsigned { calendar_first=CalendarLayout::first, calendar_pages=CalendarLayout::pages,
                   calendar_page_words=CalendarLayout::page_words, calendar_block=CalendarLayout::block,
                   calendar_slots=CalendarLayout::slots, calendar_record_words=CalendarLayout::record_words };
 enum : uint32_t { calendar_refresh_age=240000u, calendar_ttl=300000u };
 // Complete presentation blocks, never used for writes or receipt authority.
 struct CalendarPresentationBlock {
  std::array<uint16_t,calendar_block> words{};
  uint32_t stamp=0,floor=0,session=0;
 };
 mutable std::array<CalendarPresentationBlock,CalendarLayout::functions> calendar_presentation{};
 static bool calendar_page(int i){return i>=int(calendar_first)&&i<int(calendar_first+calendar_pages);}
 bool calendar_session(uint32_t now)const{
  return active()&&phase>=exporting&&qualified_once&&fw_seen&&product_seen&&!peer&&
    ::thermia_clean::SessionPolicy::transport_receipts_fresh(now,last_runtime,last_service,60000u,30000u);
 }
 // A qualified transport and its live receipt horizon are the same base
 // authority for writes, maintenance and selected-route diagnostics.
 bool transport_session(uint32_t now)const{return phase==transport&&calendar_session(now);}
 bool calendar_page_fresh(unsigned p,uint32_t now)const{
  if(p>=calendar_pages)return false;
  return owned_config_image_fresh(int(calendar_first+p),calendar_page_words,now,calendar_ttl);
 }
 unsigned calendar_count(uint32_t now)const{
  unsigned n=0;if(!calendar_session(now))return n;
  for(unsigned p=0;p<calendar_pages;++p)if(calendar_page_fresh(p,now))++n;
  return n;
 }
 bool calendar_block_ready(unsigned f,uint32_t now)const{
  if(f>=4u||!calendar_session(now))return false;
  for(unsigned p=f*calendar_block/calendar_page_words;p<=(f*calendar_block+calendar_block-1u)/calendar_page_words;++p)
    if(!calendar_page_fresh(p,now))return false;
  return true;
 }
 // Hold a complete confirmed function rather than mixing old and new pages.
 bool capture_calendar_display(unsigned f,uint32_t now)const{
  if(f>=CalendarLayout::functions||!calendar_block_ready(f,now))return false;
  const unsigned base=f*calendar_block;
  if(calendar_word(base+96u)>255u)return false;
  auto& snap=calendar_presentation[f];uint32_t oldest=0u;
  for(unsigned p=base/calendar_page_words;p<=(base+calendar_block-1u)/calendar_page_words;++p){
   const auto stamp=config_images[calendar_first+p].stamp;
   const uint32_t age=now-stamp;if(age>oldest)oldest=age;
  }
  for(unsigned j=0;j<calendar_block;++j)snap.words[j]=calendar_word(base+j);
  snap.stamp=now-oldest;snap.floor=source_floor;snap.session=started;return true;
 }
 const CalendarPresentationBlock* calendar_display_block(unsigned f,uint32_t now)const{
  using R=::thermia_clean::read_transaction::RegisterReceipt;
  if(f>=CalendarLayout::functions||!calendar_session(now))return nullptr;
  const bool editing=edit_pending()&&edit.f==f;
  if(!editing&&calendar_block_ready(f,now))
   return capture_calendar_display(f,now)?&calendar_presentation[f]:nullptr;
  const auto& snap=calendar_presentation[f];
  if(!transport_session(now)||write_mode||write.pending()||
     snap.floor!=source_floor||snap.session!=started||
     !R::fresh(snap.stamp,now,calendar_ttl)||!R::source_current(snap.stamp,source_floor,now))return nullptr;
  if(editing)return edit_same_session()&&uint32_t(now-edit.began)<edit_timeout_ms()?&snap:nullptr;
  if(!maintenance_refresh||!resync_started)return nullptr;
  const unsigned base=f*calendar_block;
  for(unsigned p=base/calendar_page_words;p<=(base+calendar_block-1u)/calendar_page_words;++p){
   const unsigned i=calendar_first+p;const uint64_t bit=uint64_t(1)<<i;
   const auto& im=config_images[i];
   if((failed_refresh_pages&bit)||!((page_mask|refresh_scope)&bit)||
      !R::source_current(im.stamp,source_floor,now)||!R::fresh(im.stamp,now,calendar_ttl))return nullptr;
  }
  return &snap;
 }
 bool calendar_display_block_ready(unsigned f,uint32_t now)const{
  return calendar_display_block(f,now)!=nullptr;
 }
 uint16_t calendar_word(unsigned offset)const{
  return CalendarLayout::word(offset,[&](unsigned page){return config_images[calendar_first+page].words;});
 }
 uint64_t due_calendar_mask(uint32_t now)const{
  uint64_t mask=0;
  for(unsigned p=0;p<calendar_pages;++p){const unsigned i=calendar_first+p;const auto &im=config_images[i];
   if(!calendar_page_fresh(p,now)||uint32_t(now-im.stamp)>=calendar_refresh_age)mask|=uint64_t(1)<<i;}
  return mask;
 }
 static bool calendar_empty(const std::array<uint16_t,calendar_record_words>&r){
  static constexpr std::array<uint16_t,calendar_record_words> empty{{0,0,0,31,12,0,0,0,31,12,0,0}};
  return r==empty;
 }
 bool calendar_record_from_block(unsigned f,unsigned slot,uint32_t now,
      std::array<uint16_t,calendar_record_words>&r,bool&programmed,bool display)const{
  if(slot>=calendar_slots)return false;
  if(display){
   const auto* snap=calendar_display_block(f,now);if(!snap)return false;
   programmed=(snap->words[96u]&(1u<<slot))!=0;
   for(unsigned j=0;j<calendar_record_words;++j)r[j]=snap->words[slot*calendar_record_words+j];
   return true;
  }
  if(!calendar_block_ready(f,now))return false;
  const unsigned base=f*calendar_block;const uint16_t bitmap=calendar_word(base+96u);
  if(bitmap>255u)return false;
  programmed=(bitmap&(1u<<slot))!=0;
  for(unsigned j=0;j<calendar_record_words;++j)r[j]=calendar_word(base+slot*calendar_record_words+j);
  return true;
 }
 // The existing HA callback calls calendar_record. All editor callers
 // use the explicit owned variant; held presentation cannot feed a write.
 bool calendar_record(unsigned f,unsigned slot,uint32_t now,std::array<uint16_t,calendar_record_words>&r,bool&programmed)const{
  return calendar_record_from_block(f,slot,now,r,programmed,true);
 }
 bool calendar_record_owned(unsigned f,unsigned slot,uint32_t now,std::array<uint16_t,calendar_record_words>&r,bool&programmed)const{
  return calendar_record_from_block(f,slot,now,r,programmed,false);
 }
 // U035: Eco8 controller reports a function-level boolean, not an active-slot bitmap.
 int calendar_activity(unsigned f,uint32_t now)const{
  if(f>=4u||is_atec||!cm930_universal::eco8_reference(version,model)||!calendar_session(now))return -1;
  const unsigned offset=f*calendar_block+97u;
  if(!calendar_page_fresh(offset/calendar_page_words,now))return -1;
  const unsigned raw=calendar_word(offset);
  return raw<=1u?int(raw):-1;
 }
 std::string calendar_summary(unsigned f,uint32_t now)const{
  const bool editing=edit_pending()&&edit.f==f;
  if(!editing&&calendar_block_ready(f,now)&&calendar_word(f*calendar_block+96u)>255u)
   return "Invalid controller calendar metadata";
  const auto* snap=calendar_display_block(f,now);
  if(!snap)return "Unavailable - awaiting current calendar pages";
  const bool held=editing||!calendar_block_ready(f,now);
  const unsigned bitmap=snap->words[96u],raw=snap->words[97u];
  unsigned used=0,reserved=0;
  for(unsigned slot=0;slot<calendar_slots;++slot){
   std::array<uint16_t,calendar_record_words> r{};
   for(unsigned j=0;j<calendar_record_words;++j)r[j]=snap->words[slot*calendar_record_words+j];
   if(bitmap&(1u<<slot)){if(calendar_empty(r))reserved|=1u<<slot;else used|=1u<<slot;}
  }
  char out[180];
  if(!is_atec&&cm930_universal::eco8_reference(version,model)){
   const int active=held?(raw<=1u?int(raw):-1):calendar_activity(f,now);
   std::snprintf(out,sizeof(out),"Programmed %u/8 (0x%02X); reserved empty %u; controller function %s",
    unsigned(__builtin_popcount(used)),used,unsigned(__builtin_popcount(reserved)),active==1?"ACTIVE":active==0?"INACTIVE":"UNKNOWN");
  }else std::snprintf(out,sizeof(out),"Programmed %u/8 (0x%02X); reserved empty %u; controller active word %u (meaning not verified)",
    unsigned(__builtin_popcount(used)),used,unsigned(__builtin_popcount(reserved)),raw);
  return std::string(out)+(editing?" | last confirmed / transaction pending":held?" | last confirmed / refresh pending":"");
 }
 std::string calendar_status(uint32_t now)const{
  if(!calendar_session(now))return "Unavailable - native session not qualified or stale";
  const unsigned n=calendar_count(now);char out[96];
  std::snprintf(out,sizeof(out),"%s | %u/12 pages | %u/396 words | read-only",n==calendar_pages?"CURRENT":"REFRESHING",n,n*calendar_page_words);
  return out;
 }
 // Only the compiled XTR family needs all four blocks for independent
 // occupancy verification. Keep the unshared value-policy geometry for
 // cross-model host/reference comparisons. No receipt or wire scope changes.
 static constexpr unsigned calendar_edit_full_words=CalendarLayout::functions*CalendarLayout::block;
 static constexpr unsigned calendar_edit_block_words=(!SharedReference||::thermia_clean::model_build::xtr)?calendar_edit_full_words:CalendarLayout::block;
 static_assert(calendar_edit_full_words==392u&&CalendarLayout::block==98u);
 // U018: sequential, controller-confirmed calendar record editing. No bitmap writes.
 // Eco-derived occupancy is experimental outside the documented Eco profile.
 enum EditPhase:uint8_t { edit_idle,edit_staged,edit_queued,edit_signalled,edit_delivered,edit_confirmed,edit_failed,edit_restored,edit_verify,edit_gap };
 struct CalendarEdit {
  EditPhase state=edit_idle; const char *why="load a calendar slot";
  unsigned f=0,slot=0,page=0,done=0,total=0;uint32_t began=0;
  uint16_t bitmap=0,expected_bitmap=0;bool restoring=false,occupancy_change=false,original_programmed=false;
  std::array<uint16_t,12> original{},before{},target{},partial{};
  // Desired bytes are a view of the original page plus the immutable
  // selected target record; no second persistent 33-word image.
  std::array<uint16_t,33> baseline{};
  constexpr uint16_t desired_word(unsigned k) const noexcept {
   if(page<CalendarLayout::first||page>=CalendarLayout::first+CalendarLayout::pages)return baseline[k];
   return CalendarLayout::desired_record_word(baseline[k],(page-CalendarLayout::first)*CalendarLayout::page_words+k,
      CalendarLayout::record_offset(f,slot),target);
  }
  constexpr std::array<uint16_t,33> desired_image() const noexcept {
   std::array<uint16_t,33> out{};
   for(unsigned k=0;k<out.size();++k)out[k]=desired_word(k);
   return out;
  }
  // XTR occupancy needs the same full record/bitmap baseline as the
  // reference editor. Other families continue using the first 98 words.
  std::array<uint16_t,calendar_edit_block_words> block{};
  unsigned verify_page=0;uint16_t verify_bit=0,verify_remaining=0;
  unsigned pulls=0,gaps=0;uint32_t page_stamp=0;
  uint32_t session=0,floor=0;uint16_t version=0,model=0;bool atec=false;
 } edit{};
 // One explicit deferred Calendar Apply/Clear in the existing editor.
 // Comparison data only: never a receipt, wire offer or additional grant.
 struct DeferredCalendar {
  bool active=false,refresh_requested=false,alarm_requested=false,report=false;
  unsigned f=0,slot=0;uint32_t queued=0,session=0,floor=0;
  uint16_t version=0,model=0;bool programmed=false;
  std::array<uint16_t,12> original{},desired{},input{};
  const char* reason=nullptr;
 } calendar_deferred{};
 void cancel_deferred_calendar(const char* reason){
  if(calendar_deferred.active){calendar_deferred.active=false;calendar_deferred.reason=reason;calendar_deferred.report=true;edit.why=reason;}
 }
 uint32_t edit_alarm_stamp=0;bool edit_alarm_clear=false;
 // Connect RegisterUpdate: at most three physical attempts for the same
 // scalar target after a mismatching controller export. Ordinary XTR HA
 // only; the existing one-shot tests, commands and restores are unchanged.
 static constexpr unsigned routine_scalar_attempt_limit=3u;
 // U019: explicit user-level parameter edit, one fresh controller page.
 enum UserPhase:uint8_t { user_idle,user_staged,user_queued,user_signalled,user_gap,user_delivered,user_confirmed,user_failed,user_restored };
 struct UserRule {unsigned page,offset;int lo,hi;const char*name;};
 struct UserEdit {UserPhase state=user_idle;const char*why="load a supported setting";
  unsigned key=0,page=0,qty=0,gaps=0,pulls=0;uint32_t began=0,stamp=0,delivered_ms=0;
  uint16_t original=0,target=0;bool restoring=false,boost_reset_seen=false,routine_retry=false;int64_t rtc_expected=-1;
  uint32_t experiment_session=0,experiment_floor=0;
  uint16_t experiment_version=0,experiment_model=0;
  std::array<uint16_t,33> baseline{},desired{};
 } user{};
 // Presentation-only summaries of replaced terminal scalar transactions.
 // These strings never enter admission, readback, retries or wire encoding.
 std::string last_user_scalar_result{},last_service_scalar_result{};
 bool scalar_service_lane(unsigned k)const{
  return oem_service_test_key(k)||::thermia_clean::universal_user_controls::xtr_service_test(k);
 }
 void remember_scalar_result(){
  if(user.state!=user_confirmed&&user.state!=user_restored&&user.state!=user_failed)return;
  if(user.key==5u||user.key==6u)return;
  char b[112];
  std::snprintf(b,sizeof(b),"%s | %s | original %d target %d",
    user.state==user_confirmed?"CONFIRMED":user.state==user_restored?"RESTORED":"INCONCLUSIVE / HELD",
    user_rule(user.key).name,user_value(user.key,user.original),user_value(user.key,user.target));
  (scalar_service_lane(user.key)?last_service_scalar_result:last_user_scalar_result)=b;
 }
 const char* queue_display_reason()const{
  if(!service_queue_count&&!user_pending()&&!edit_pending()&&
     std::strncmp(service_queue_reason,"DISPATCHED",10u)==0)return "IDLE";
  return service_queue_reason;
 }
 std::string scalar_lane_status(bool service,uint32_t now)const{
  const auto& last=service?last_service_scalar_result:last_user_scalar_result;
  const bool same=user.state!=user_idle&&scalar_service_lane(user.key)==service;
  std::string status=same?user_status(now):(service?"IDLE / no Service transaction":"IDLE / no User transaction");
  if(!last.empty()&&(!same||user_pending()||user.state==user_staged)){
   if(status.size()>135u)status.resize(135u);
   status+=" | last: ";status+=last;
  }
  if(status.size()>255u)status.resize(255u);
  return status;
 }
 // Presentation receipt only: preserve the last command outcome when a
 // subsequent scalar transaction reuses UserEdit. Never grants authority.
 struct CommandReceipt {
  UserPhase state=user_idle;uint32_t began=0,session=0,floor=0;
 };
 CommandReceipt clock_receipt{},boost_receipt{};
 void record_command_result(UserPhase state){
  if(user.key!=5u&&user.key!=6u)return;
  auto& r=user.key==6u?clock_receipt:boost_receipt;
  if(state==user_queued)r={state,user.began,started,source_floor};
  else if(r.began==user.began)r.state=state;
 }
 bool command_receipt_current(const CommandReceipt& r)const{
  return r.began&&r.session==started&&r.floor==source_floor&&source_floor;
 }
 // Pending HA intents only: one scalar transaction, one native owner.
 // Reference Service capacity and intent lifetime; retries belong only to
 // the active ordinary XTR scalar transaction, never to the queue.
 static constexpr unsigned service_queue_capacity=(::thermia_clean::native_build_policy::service_parameter_control||(::thermia_clean::native_build_policy::user_parameter_control&&::thermia_clean::model_build::xtr))?18u:0u;
 static constexpr unsigned scalar_queue_words=::thermia_clean::parameter_registry::scalar_queue_words;
 static_assert(scalar_queue_words<=max_config_words&&scalar_queue_words<=255u);
 static_assert(::thermia_clean::universal_user_controls::service_direct_base+140u<=65535u);
 struct ServiceIntent {
  uint32_t queued=0;
  std::array<uint16_t,scalar_queue_words> snapshot{};
  uint16_t tag=0;int16_t target=0;
  uint8_t page=0,qty=0;
  bool routine=false,refresh_requested=false,alarm_requested=false;
  // Match a full offer/baseline exactly, including its implicit zero tail.
  // Never truncate a larger incoming image into a match.
  template<size_t N> bool snapshot_matches(const std::array<uint16_t,N>& full)const{
   return qty&&qty<=snapshot.size()&&
     ::thermia_clean::CurrentPageView<const uint16_t>(snapshot.data(),snapshot.size())==full;
  }
 };
 static_assert(sizeof(ServiceIntent)<=60u,"Compact scalar intent exceeded storage budget");
 std::array<ServiceIntent,service_queue_capacity> service_queue{};
 unsigned service_queue_count=0;bool service_queue_dispatching=false;
 uint32_t service_queue_session=0,service_queue_floor=0;
 uint16_t service_queue_version=0,service_queue_model=0;
 const char* service_queue_reason="IDLE";
 uint32_t boost_status_stamp=0;bool boost_status_active=false;
 bool eco8_commands()const{return !is_atec&&::thermia_clean::universal::Registry::eco8_reference_model(version,model);}
 bool itec_commands()const{return !is_atec&&(eligible(version,model)||legacy_profile());}
 bool boost_idle(uint32_t now)const{return boost_status_stamp&&uint32_t(now-boost_status_stamp)<=30000u&&!boost_status_active;}
 static constexpr unsigned oem_dhw_time_test_key=::thermia_clean::parameter_registry::oem_dhw_time_test_key;
 static bool oem_service_test_key(unsigned k){return ::thermia_clean::parameter_registry::oem_service_test(k)!=nullptr;}
 // Do not lose the saved rollback image by loading a different UserEdit.
 bool oem_service_test_locked()const{
  return oem_service_test_key(user.key)&&(user.state==user_staged||user_pending()||user.state==user_confirmed);
 }
 bool oem_service_test_profile()const{
  return ::thermia_clean::native_build_policy::service_parameter_control&&
    itec_commands()&&::thermia_clean::model_build::foreign_allowed(version,model);
 }
 bool oem_service_test_allowed(const ::thermia_clean::parameter_registry::OemServiceWrite& d)const{
  using namespace ::thermia_clean::parameter_registry;
  if(!oem_service_test_profile()||version<d.minimum_version)return false;
  const bool xtr=::thermia_clean::universal::Registry::xtr_model(version,model);
  if(xtr)return oem_service_xtr_extension(d);
  return d.hydraulic!=OemHydraulicKind::Eco5OptimumMin||eco5_optimum_profile(version,model);
 }
 // All scalar iTec User and Service transactions use the same source
 // binding, including the existing alternate XTR Service dispatcher.
 // This is transaction identity, not a new authorization or model grant.
 bool itec_scalar_user_key(unsigned k)const{
  return !is_atec&&::thermia_clean::parameter_registry::itec_user_parameter(k)!=nullptr;
 }
 bool user_bound_source_key(unsigned k)const{
  return itec_scalar_user_key(k)||oem_service_test_key(k)||
    ::thermia_clean::universal_user_controls::xtr_service_test(k)!=nullptr;
 }
 bool user_same_session()const{
  return ::thermia_clean::read_transaction::ConfigurationTransactionGate::source_matches(
    *this,user.experiment_session,user.experiment_floor,user.experiment_version,user.experiment_model);
 }
 bool oem_service_test_same_session()const{return oem_service_test_key(user.key)&&user_same_session();}
 UserRule user_rule(unsigned k)const{
  if(const auto* d=::thermia_clean::parameter_registry::oem_service_test(k)){
   using namespace ::thermia_clean::parameter_registry;
   OemServiceWriteSpec spec{};
   if(!oem_service_write_spec(d->descriptor,legacy_profile(),spec))return {99,99,0,0,"Unknown"};
   if(d->hydraulic!=OemHydraulicKind::None){
    const auto g=config_word(d->address);
    return {g.page,g.offset,spec.minimum,spec.maximum,d->label};
   }
   const auto g=service_geometry(d->descriptor);
   const int page=cm930_transport::page_index(g.page,g.count,false);
   if(page<0)return {99,99,0,0,"Unknown"};
   return {unsigned(page),g.word,spec.minimum,spec.maximum,d->label};
  }
  if(const auto* t=::thermia_clean::universal_user_controls::xtr_service_test(k)){
   const auto g=::thermia_clean::parameter_registry::service_geometry(t->descriptor);
   const int page=cm930_transport::page_index(g.page,g.count,false);
   return {page<0?99u:unsigned(page),g.word,t->lo,t->hi,t->label};
  }
  if(const auto* a=::thermia_clean::universal_user_controls::atec_test(k))return {a->page,a->offset,a->lo,a->hi,a->label};
  // ATEC historical offset and commands are deliberately unchanged.
  if(is_atec&&k==3u)return {2,19,0,1,"Hot water enabled"};
  if(k==5u)return is_atec?UserRule{2,20,0,0,"Hot water boost"}:UserRule{3,2,0,0,"Hot water boost"};
  if(k==6u)return {29,0,0,59,"RTC sync"};
  if(const auto* d=::thermia_clean::parameter_registry::itec_user_parameter(k)){
   const auto g=::thermia_clean::parameter_registry::config_word(d->address);
   return {g.page,g.offset,d->minimum,d->maximum,d->label};
  }
  return {99,99,0,0,"Unknown"};
 }
 bool user_profile(unsigned k)const{
  if(!ongoing||write_mode)return false;
  if(const auto* d=::thermia_clean::parameter_registry::oem_service_test(k))
   return oem_service_test_allowed(*d);
  if(::thermia_clean::universal_user_controls::xtr_service_test(k))
   return ::thermia_clean::native_build_policy::service_parameter_control&&
    !is_atec&&::thermia_clean::universal::Registry::xtr_model(version,model)&&
    ::thermia_clean::model_build::foreign_allowed(version,model);
  if(::thermia_clean::universal_user_controls::atec_test(k))
   return !::thermia_clean::native_build_policy::read_only&&is_atec&&version==220u&&cm930_transport::eligible_atec(version,model);
  if(k>17u)return false;
  if(k==5u||k==6u)return is_atec?cm930_transport::eligible_atec(version,model):itec_commands();
  // Atec OEM definitions do not provide the iTec DHW mode or cooling desired register.
  if(is_atec&&(k==14u||k==16u))return false;
  return is_atec?cm930_transport::eligible_atec(version,model):(eligible(version,model)||legacy_profile());
 }
 static bool scalar_user_key(unsigned k){return oem_service_test_key(k)||::thermia_clean::parameter_registry::itec_user_parameter(k)||::thermia_clean::universal_user_controls::xtr_service_test(k)||::thermia_clean::universal_user_controls::atec_test(k);}
 int user_value(unsigned k,uint16_t raw)const{
  if(const auto* d=::thermia_clean::parameter_registry::itec_user_parameter(k))
   return ::thermia_clean::parameter_registry::decode_scalar(*d,raw);
  return user_rule(::thermia_clean::universal_user_controls::canonical_service_key(k)).lo<0?int(static_cast<int16_t>(raw)):int(raw);
 }
 static uint16_t user_dependency(unsigned k){
  const auto* d=::thermia_clean::parameter_registry::itec_user_parameter(k);
  return d?d->dependency:0u;
 }
 bool user_cooling_key(unsigned k)const{return user_dependency(k)!=0u;}
 bool user_dependency_fresh(unsigned k,uint32_t now,bool display=false)const{
  const auto address=user_dependency(k);
  if(!address)return true;
  const auto g=::thermia_clean::parameter_registry::config_word(address);
  if(g.page>=cm930_transport::config_n)return false;
  const auto& im=config_images[g.page];
  return g.offset<im.qty&&owned_config_image_fresh(g.page,im.qty,now,config_ttl,display);
 }
 bool user_dependency_present(unsigned k,uint32_t now,bool display=false)const{
  const auto address=user_dependency(k);
  if(!address)return true;
  if(!user_dependency_fresh(k,now,display))return false;
  const auto g=::thermia_clean::parameter_registry::config_word(address);
  const uint16_t raw=config_images[g.page].words[g.offset];
  return is_atec?raw!=0u: ::thermia_clean::parameter_registry::oem_positive_word(raw);
 }
 // U039: XT/XTR commissioning manual AWIXT01CG0210 sections 7.3/7.6; do not infer a 3 K rule for Eco/Atec.
 bool xt_xtr_pair_policy()const{return xt_profile()||(!is_atec&&::thermia_clean::universal::Registry::xtr_model(version,model));}
 static unsigned descriptor_user_key(unsigned d){
  if(::thermia_clean::universal_user_controls::service_direct_test(d))return d;
  return ::thermia_clean::universal_user_controls::descriptor_key(d);
 }
 bool user_word_fresh(unsigned k,uint32_t now,bool display=false)const{
  const auto r=user_rule(k);if(r.page>=cm930_transport::config_n)return false;
  const auto& im=config_images[r.page];const auto& pg=cm930_transport::pages()[r.page];
  return r.offset<im.qty&&owned_config_image_fresh(int(r.page),im.qty,now,config_ttl,display)&&
   (!legacy_profile()||im.qty==pg.count);
 }
 bool pair_source_fresh(unsigned k,uint32_t now)const{return !xt_xtr_pair_policy()||(k!=2u&&k!=17u)||user_word_fresh(k==2u?17u:2u,now);}
 // XTR-family Service display: read only from exact controller-origin,
 // acknowledged images. Reuse the existing observed-setting callback with
 // a separate namespace; these keys are deliberately NOT user write keys.

 bool xtr_service_read_word(uint16_t address,uint16_t& out,uint32_t now,uint32_t age=0,bool display=false)const{
  return read_owned_config(address,now,out,age,true,display);
 }
 bool xtr_service_observed(unsigned d,uint32_t now,int& tenths,bool display=false)const{
  // A qualified controller image can be displayed in every native profile.
  if(!::thermia_clean::native_build_policy::native_transport||
     is_atec||!ongoing||write_mode||phase!=transport||!calendar_session(now)||
     (version!=242u&&version!=243u)||model<21u||model>27u||
     !::thermia_clean::model_build::foreign_allowed(version,model))return false;
  const auto* rule=::thermia_clean::parameter_registry::service_parameter(d);
  if(!rule)return false;
  for(const auto& requirement: ::thermia_clean::parameter_registry::service_requirements){
   if(!(rule->read_dependencies&requirement.flag))continue;
   uint16_t value=0;
   if(!xtr_service_read_word(requirement.address,value,now,0u,display)||
      !::thermia_clean::parameter_registry::service_requirement_matches(requirement,value))return false;
  }
  const auto g=::thermia_clean::parameter_registry::service_geometry(d);
  uint16_t raw=0;
  if(g.word>=g.count||!xtr_service_read_word(uint16_t(g.page+g.word),raw,now,0u,display))return false;
  return ::thermia_clean::parameter_registry::service_display_value(*rule,raw,tenths);
 }
 // OEM formulas for non-reference iTec families. A recognized parameter
 // is not a session grant: only committed current-source controller images
 // are accepted, including previously admitted shorter FC16 pages when
 // the actual requested word exists. No outgoing request is created here.
 bool oem_service_observed(unsigned d,uint32_t now,int& tenths,bool display=false)const{
  if(!::thermia_clean::native_build_policy::native_transport||
     !itec_commands()||!ongoing||write_mode||phase!=transport||!calendar_session(now)||
     !::thermia_clean::model_build::foreign_allowed(version,model))return false;
  const auto* rule=::thermia_clean::parameter_registry::service_parameter(d);
  ::thermia_clean::parameter_registry::OemServiceReadSpec spec{};
  if(!rule||!::thermia_clean::parameter_registry::oem_service_read_spec(*rule,legacy_profile(),spec))return false;
  for(const auto& requirement: ::thermia_clean::parameter_registry::service_requirements){
   if(!(spec.dependencies&requirement.flag))continue;
   uint16_t value=0;
   if(!read_owned_config(requirement.address,now,value,0u,false,display)||!::thermia_clean::parameter_registry::oem_positive_word(value))return false;
  }
  const auto g=::thermia_clean::parameter_registry::service_geometry(d);
  uint16_t raw=0;
  if(g.word>=g.count||!read_owned_config(uint16_t(g.page+g.word),now,raw,0u,false,display))return false;
  return ::thermia_clean::parameter_registry::oem_service_display_value(*rule,spec,raw,tenths);
 }
 // The M release's dependencies are preserved on the alternate controller-image path.
 // Missing dependencies are refreshed by the existing scheduler, never guessed.
 bool xtr_service_write_dependencies(unsigned d,uint32_t now,uint64_t& missing)const{
  const auto* rule=::thermia_clean::parameter_registry::service_parameter(d);
  if(!rule)return true; // historical non-Service/default behavior
  bool ok=true;
  for(const auto& requirement: ::thermia_clean::parameter_registry::service_requirements){
   if(!(rule->write_dependencies&requirement.flag))continue;
   uint16_t value=0;
   const bool fresh=xtr_service_read_word(requirement.address,value,now,requirement.write_age);
   const auto g=::thermia_clean::parameter_registry::config_word(requirement.address);
   if(!fresh&&g.page<cm930_transport::config_n)missing|=uint64_t(1)<<g.page;
   if(!fresh||!::thermia_clean::parameter_registry::service_requirement_matches(requirement,value))ok=false;
  }
  return ok;
 }
 bool xtr_service_target_ok(unsigned k,int target,uint32_t now)const{
  // Preserve the prior Service-only write predicate after separating read visibility.
  if(!::thermia_clean::native_build_policy::service_parameter_control)return false;
  const auto* t=::thermia_clean::universal_user_controls::xtr_service_test(k);
  if(!t||target<t->lo||target>t->hi)return false;
  const auto g=::thermia_clean::parameter_registry::service_geometry(t->descriptor);
  const int i=cm930_transport::page_index(g.page,g.count,false);
  int display=0;uint64_t missing=0;uint16_t original=0,start=0,stop=0;
  if(i<0||!xtr_service_observed(t->descriptor,now,display)||
     !xtr_service_read_word(uint16_t(g.page+g.word),original,now,config_ttl)||
     !xtr_service_write_dependencies(t->descriptor,now,missing))return false;
  if(t->descriptor==13u||t->descriptor==20u){
   if(!xtr_service_read_word(0x041Du,start,now,config_ttl)||
      !xtr_service_read_word(0x0424u,stop,now,config_ttl))return false;
  }
  const auto desired=uint16_t(target);
  if(!::thermia_clean::initializers::svc38_valid(t->descriptor,desired,original,start,stop))return false;
  if(::thermia_clean::initializers::svc52_is_optimum(t->descriptor)&&
     !::thermia_clean::initializers::svc52_pair_valid(t->descriptor,desired,config_images[unsigned(i)].words.data()))return false;
  return true;
 }
 // Display only; a value is never an authorization or an optimistic write echo.
 bool user_observed(unsigned k,uint32_t now,int& out,bool display=false)const{
  if(k>=1000u&&k<=1140u){
   // Preserve the established alternate XTR interpretation. The other iTec
   // families use only the directly OEM-backed subset, never local XTR rules.
   if(!is_atec&&::thermia_clean::universal::Registry::xtr_model(version,model))
    return xtr_service_observed(k-1000u,now,out,display);
   return oem_service_observed(k-1000u,now,out,display);
  }
  if(!scalar_user_key(k)||!user_profile(k)||!calendar_session(now)||!user_word_fresh(k,now,display)||!atec_test_aux_ok(k,now))return false;
  if(!user_dependency_present(k,now,display))return false;
  const auto r=user_rule(k);const int v=user_value(k,config_images[r.page].words[r.offset]);
  if(v<r.lo||v>r.hi)return false;
  out=v;return true;
 }
 bool atec_test_aux_ok(unsigned k,uint32_t now)const{
  const auto* a=::thermia_clean::universal_user_controls::atec_test(k);
  if(!a||!a->needs_aux)return true;
  const auto& im=config_images[5];
  return owned_config_image_fresh(5,im.qty,now,config_ttl)&&
    cm930_transport::page_index(1110u,im.qty,true)==5&&im.words[0]>=1u&&im.words[0]<=6u;
 }
 // Same effective bounds for direct HA dispatch and staged/physical validation.
 // Keep the generic OEM read range: an existing controller value outside a
 // narrower XT/XTR panel range must remain observable and can be corrected.
 UserRule user_static_target_rule(unsigned k)const{
  auto r=user_rule(k);
  if(const auto* d=::thermia_clean::parameter_registry::itec_user_parameter(k))
   r.lo=::thermia_clean::parameter_registry::scalar_target_minimum(*d,xt_xtr_pair_policy());
  return r;
 }
 bool user_scalar_target_limits(unsigned k,uint32_t now,int& lo,int& hi)const{
  const auto r=user_static_target_rule(k);lo=r.lo;hi=r.hi;
  // Heating minimum/maximum share the same current controller image.
  if(k==7u||k==8u){
   const auto& im=config_images[0];if(im.qty<=2u)return false;
   if(k==7u){
    const int maximum=int(im.words[2]);if(maximum<40||maximum>85)return false;
    if(maximum<hi)hi=maximum;
   }else{
    const int minimum=int(im.words[1]);if(minimum<10||minimum>50)return false;
    if(minimum>lo)lo=minimum;
   }
  }
  // Existing XT/XTR 3 K panel separation, never inferred for other families.
  if(xt_xtr_pair_policy()&&(k==2u||k==17u)){
   if(!pair_source_fresh(k,now))return false;
   if(k==2u){
    const int cool=int(config_images[4].words[3]);if(cool<10||cool>50)return false;
    constexpr int gap=::thermia_clean::parameter_registry::itec_heat_cool_separation;
    if(cool-gap<hi)hi=cool-gap;
   }else{
    const int heat=int(config_images[0].words[6]);if(heat<0||heat>30)return false;
    constexpr int gap=::thermia_clean::parameter_registry::itec_heat_cool_separation;
    if(heat+gap>lo)lo=heat+gap;
   }
  }
  return lo<=hi;
 }
 // Evaluate installation applicability on the same strict owned receipts
 // at LOAD and at ARM/delivery. A known absent feature is not stale data.
 // For an OEM OR condition a successful alternative needs no other receipt.
 bool oem_service_conditions_ready(const ::thermia_clean::parameter_registry::OemServiceWrite& test,
                                   uint32_t now,uint64_t& missing)const{
  using namespace ::thermia_clean::parameter_registry;
  missing=0;
  OemServiceWriteSpec spec{};
  if(!oem_service_test_allowed(test)||!oem_service_write_spec(test.descriptor,legacy_profile(),spec))return false;
  const auto read=[&](uint16_t address,uint16_t& raw){
   if(read_owned_config(address,now,raw,config_ttl,true))return true;
   missing|=config_page_bit(address);return false;
  };
  if(test.hydraulic!=OemHydraulicKind::None){
   const bool applicable=oem_hydraulic_applicable(test,read);
   if(applicable)missing=0;
   return applicable;
  }
  for(const auto& dep:service_requirements)if(spec.dependencies&dep.flag){
   uint16_t raw=0;
   if(!read(dep.address,raw))continue;
   if(!oem_positive_word(raw)){missing=0;return false;}
  }
  return !missing;
 }
 bool user_target_ok(unsigned k,int target,uint32_t now)const{
  const auto r=user_static_target_rule(k);if(target<r.lo||target>r.hi||!atec_test_aux_ok(k,now))return false;
  if(const auto* test=::thermia_clean::parameter_registry::oem_service_test(k)){
   using namespace ::thermia_clean::parameter_registry;
   OemServiceWriteSpec spec{};int observed=0;uint16_t raw=0;uint64_t missing_conditions=0;
   if(!oem_service_conditions_ready(*test,now,missing_conditions))return false;
   if(test->hydraulic!=OemHydraulicKind::None){
    const auto read=[&](uint16_t addr,uint16_t& value){return read_owned_config(addr,now,value,config_ttl,true);};
    if(!oem_service_test_profile()||!oem_service_write_spec(test->descriptor,legacy_profile(),spec)||
       !read(test->address,raw))return false;
    const int original=user_value(k,raw);
    if(original<spec.minimum||original>spec.maximum)return false;
    if(const auto first=oem_hydraulic_pair_first(*test)){
     uint16_t lo=0,hi=0;
     if(!read(first,lo)||!read(uint16_t(first+1u),hi))return false;
     const bool pool=test->hydraulic==OemHydraulicKind::Pool;
     if(pool?(lo<3u||lo>39u||hi<5u||hi>40u||lo>=hi):
             (lo<10u||lo>50u||hi<40u||hi>85u||lo>hi))return false;
     const int next_lo=test->address==first?target:int(lo);
     const int next_hi=test->address==first+1u?target:int(hi);
     if(pool?next_lo>=next_hi:next_lo>next_hi)return false;
    }
    return true;
   }
   const auto* d=service_parameter(test->descriptor);
   const auto g=service_geometry(test->descriptor);
   if(!oem_service_test_profile()||!oem_service_write_spec(test->descriptor,legacy_profile(),spec)||
      !oem_service_observed(test->descriptor,now,observed)||
      !read_owned_config(uint16_t(g.page+g.word),now,raw,config_ttl,true)||
      observed!=user_value(k,raw)*d->tenths_factor)return false;
   if((test->step==OemTestStep::Decrease||test->step==OemTestStep::Increase)&&(raw==0u||target<=0))return false;
   if(test->descriptor==13u||test->descriptor==20u){
    uint16_t start=0,stop=0;
    if(!read_owned_config(1053u,now,start,config_ttl,true)||
       !read_owned_config(1060u,now,stop,config_ttl,true)||
       start<29u||start>55u||stop<30u||stop>65u||start>=stop)return false;
    if(test->descriptor==13u?target>=int(stop):target<=int(start))return false;
   }
   return true;
  }
  if(::thermia_clean::universal_user_controls::xtr_service_test(k))return xtr_service_target_ok(k,target,now);
  int lo=0,hi=0;
  if(!user_scalar_target_limits(k,now,lo,hi)||target<lo||target>hi)return false;
  // OEM condition: user cooling controls exist only where cooling is installed (1352 > 0).
  return user_dependency_present(k,now);
 }
 // RTC civil fields: payload basis explicitly selected, expected panel/local readback separate.
 // Calculate a monotonic civil timestamp, including rollover, without relying on ESP timezone in the core.
 template<class Words> static int64_t rtc_seconds(const Words&w){
  if(w.size()<7u)return -1;
  const unsigned y=w[5],m=w[4],d=w[3];
  if(y>99u||m<1u||m>12u||d<1u||w[0]>59u||w[1]>59u||w[2]>23u||w[6]>6u)return -1;
  const unsigned md[]={31,28,31,30,31,30,31,31,30,31,30,31};
  if(d>md[m-1]+unsigned(m==2u&&y%4u==0u))return -1;
  unsigned days=0;for(unsigned i=0;i<y;++i)days+=365u+unsigned(i%4u==0u);
  for(unsigned i=1;i<m;++i)days+=md[i-1]+unsigned(i==2u&&y%4u==0u);
  days+=d-1u;if((days+5u)%7u!=w[6])return -1; // 2000-01-01 was Saturday
  return int64_t(days)*86400+int64_t(w[2])*3600+int64_t(w[1])*60+w[0];
 }
 // A clock advances normally while a transaction is in flight. Compare against
 // the controller-origin baseline at its receipt time, or the expected local
 // result of the first Atec delivery. Never accept arbitrary changed time.
 static bool rtc_tracks(int64_t got,int64_t anchor,uint32_t age){
  if(got<0||anchor<0||age>125000u)return false;
  const int64_t elapsed=age/1000u;return got>=anchor+elapsed-2&&got<=anchor+elapsed+2;
 }
 template<class Image> bool clock_progress(const Image&im,uint32_t now)const{
  if(user.key!=6u||im.qty!=7u||!im.stamp||uint32_t(now-im.stamp)>config_ttl)return false;
  const int64_t got=rtc_seconds(im.words);
  return rtc_tracks(got,rtc_seconds(user.baseline),uint32_t(im.stamp-user.stamp))||
   (is_atec&&user.pulls==1u&&rtc_tracks(got,user.rtc_expected,uint32_t(im.stamp-user.delivered_ms)));
 }
 bool user_pending()const{return user.state==user_queued||user.state==user_signalled||user.state==user_gap||user.state==user_delivered;}
 void user_clear_verify(){
  if(is_atec&&user.state==user_delivered&&user.page<31u){const unsigned w=user.page<16u?3u:2u;const uint16_t bit=uint16_t(1u<<(user.page%16u));flags[w]&=uint16_t(~bit);served[w]&=uint16_t(~bit);}
 }
 void user_fail(const char*r,bool retire=false){
  cancel_deferred_calendar("CANCELLED / preceding scalar transaction failed; inspect panel");
  if(service_queue_count)service_queue_cancel(r);
  if(user.state==user_staged||user_pending()){
   user_clear_verify();user.state=user_failed;user.why=r;record_command_result(user_failed);
  }else if(user.state==user_confirmed&&user_bound_source_key(user.key)&&(retire||!user_same_session())){
   // Source retirement revokes the old rollback authority, not the fact
   // that the previous controller confirmed it. Retain the recorded values
   // for the operator; never keep an impossible OEM rollback lock or retry.
   user.state=user_failed;user.why="previous setting confirmed; session ended or source retired / inspect panel; no automatic restore";
  }
 }
 bool user_context(unsigned k,uint32_t now)const{
  using namespace ::thermia_clean::read_transaction;
  return user_profile(k)&&transport_session(now)&&ConfigurationTransactionGate::idle(*this,ConfigurationLane::scalar);
 }
 bool user_image_ok(unsigned k,uint32_t now)const{
  const auto r=user_rule(k);if(r.page>=cm930_transport::config_n)return false;
  const auto &im=config_images[r.page];const auto &p=cm930_transport::pages()[r.page];
  if(!user_word_fresh(k,now)||user_value(k,im.words[r.offset])<r.lo||user_value(k,im.words[r.offset])>r.hi)return false;
  if((legacy_profile()||oem_service_test_key(k))&&im.qty!=p.count)return false; // no unverified alternate write geometry.
  if(oem_service_test_key(k)&&!user_target_ok(k,user_value(k,im.words[r.offset]),now))return false;
  if(::thermia_clean::universal_user_controls::xtr_service_test(k)){
   if(im.qty!=p.count||!xtr_service_target_ok(k,user_value(k,im.words[r.offset]),now))return false;
  }
  // No replay of a live command in the DHW settings image (iTec 1072).
  if(!is_atec&&r.page==3u&&im.words[2]!=0u)return false;
  if(is_atec&&r.page==2u&&(im.qty!=21u||im.words[20]!=0u))return false;
  if(!atec_test_aux_ok(k,now))return false;
  if(k==5u)return is_atec||boost_idle(now);
  if(k==6u)return im.qty==7u&&rtc_seconds(im.words)>=0;
  return true;
 }
 bool user_load(unsigned k,uint32_t now,bool explicit_oem_test=false){
  if(service_queue_count&&!service_queue_dispatching)return false;
  k=::thermia_clean::universal_user_controls::canonical_service_key(k);
  if(oem_service_test_locked())return false;
  if(oem_service_test_key(k)&&!explicit_oem_test)return false;
  if(user_bound_source_key(k)&&(!started||!source_floor))return false;
  if(user_pending()||!scalar_user_key(k))return false;
  if(!user_context(k,now)){user.why="load held: supported qualified profile / idle session required";return false;}
  const auto r=user_rule(k);
  if(const auto* test=::thermia_clean::parameter_registry::oem_service_test(k)){
   using namespace ::thermia_clean::parameter_registry;
   uint64_t missing=0;
   // Resolve installation first. Do not fetch a setting for a feature
   // already proven absent. Unknown conditions request only their pages.
   if(!oem_service_conditions_ready(*test,now,missing)){
    const uint64_t request=missing&full_config_mask();
    if(request)begin_refresh(now,request,false);
    user.why=missing?"OEM test load held: installation receipt required; load again":
                      "OEM test load held: installation condition not met";
    return false;
   }
   oem_service_write_words(test->descriptor,legacy_profile(),[&](uint16_t address){
    uint16_t raw=0;
    if(!read_owned_config(address,now,raw,config_ttl,true))missing|=config_page_bit(address);
   });
   if(missing){
    const uint64_t request=missing&full_config_mask();
    if(request)begin_refresh(now,request,false);
    user.why="OEM test load held: refresh selected setting and dependencies; load again";return false;
   }
   if(test->hydraulic==OemHydraulicKind::Eco5OptimumMin&&
      user_value(k,config_images[r.page].words[r.offset])!=80){
    user.why="Eco5 bounded test requires captured original minimum 80";return false;
   }
   if(test->step==OemTestStep::EnableOnly&&user_value(k,config_images[r.page].words[r.offset])!=0){
    user.why="OEM enable-only test requires original setting off";return false;
   }
   // A present but inapplicable installation condition is not stale data.
   if(!user_target_ok(k,user_value(k,config_images[r.page].words[r.offset]),now)){
    user.why="OEM test load held: OEM range, installation or paired setting not valid";return false;
   }
  }
  if(const auto* t=::thermia_clean::universal_user_controls::xtr_service_test(k)){
   uint64_t missing=0;
   if(!xtr_service_write_dependencies(t->descriptor,now,missing)){
    if(missing)begin_refresh(now,missing,false);
    user.why="Service load held: refresh auxiliary/mode or check installed equipment";return false;
   }
  }
  if(!atec_test_aux_ok(k,now)){
   if(!owned_config_image_fresh(5,config_images[5].qty,now,config_ttl))begin_refresh(now,uint64_t(1)<<5,false);
   user.why="ATEC top heating test held: fresh enabled auxiliary setting required";return false;
  }
  if(user_cooling_key(k)){
   const auto g=::thermia_clean::parameter_registry::config_word(user_dependency(k));
   if(!user_dependency_fresh(k,now)){if(g.page<cm930_transport::config_n)begin_refresh(now,uint64_t(1)<<g.page,false);user.why="load held: refresh cooling installation setting; load again";return false;}
   if(!user_dependency_present(k,now)){user.why="cooling not installed/enabled in OEM configuration";return false;}
  }
  if(!pair_source_fresh(k,now)){begin_refresh(now,uint64_t(1)<<user_rule(k==2u?17u:2u).page,false);user.why="load held: refresh linked XT/XTR heating/cooling setting";return false;}
  if(!user_image_ok(k,now)||!edit_alarm_ok(now)){
   if(!user_image_ok(k,now))begin_refresh(now,uint64_t(1)<<r.page,false);
   else request_alarm(now);
   user.why="load held: awaiting fresh setting and clear alarm export; load again";return false;
  }
  remember_scalar_result();
  user=UserEdit{};user.state=user_staged;user.key=k;user.page=r.page;user.qty=config_images[r.page].qty;user.baseline=config_images[r.page].words.template snapshot<max_config_words>();
  user.original=user.baseline[r.offset];user.target=user.original;user.began=now;
  // Record the existing source witness for presentation on every scalar.
  // The user_bound_source_key write guards remain unchanged.
  user.experiment_session=started;user.experiment_floor=source_floor;
  user.experiment_version=version;user.experiment_model=model;
  user.why="loaded: record original panel value, stage target";return true;
 }
 // A confirmed iTec scalar edit (User or Service) owns one word, not
 // unrelated settings. Explicit restore may rebase on a fresh current
 // page only in the same source/session, while the selected raw word
 // still equals the independently confirmed target.
 template<class Image> bool user_arm_page_matches(unsigned k,const Image& im,unsigned page,unsigned offset,bool restore)const{
  if(page!=user.page||im.qty!=user.qty||offset>=im.qty)return false;
  if(restore&&user_bound_source_key(k))return user_same_session()&&im.words[offset]==user.target;
  return im.words==(restore?user.desired:user.baseline);
 }
 bool user_arm(unsigned k,int target,uint32_t now,bool restore=false,bool explicit_oem_test=false){
  if(service_queue_count&&!service_queue_dispatching)return false;
  k=::thermia_clean::universal_user_controls::canonical_service_key(k);
  if(oem_service_test_key(k)&&!explicit_oem_test)return false;
  if(user_bound_source_key(k)&&(user.key!=k||!user_same_session()))return false;
  if constexpr (!::thermia_clean::native_build_policy::user_parameter_control) return false;
  if(user_pending()||!scalar_user_key(k))return false;
  if(!user_context(k,now)||!edit_alarm_ok(now)||!user_image_ok(k,now)||user.key!=k||(!restore&&user.state!=user_staged)||(restore&&user.state!=user_confirmed)){user.why="apply held: load / fresh image / clear alarm required";return false;}
  const auto r=user_rule(k);const auto&im=config_images[r.page];const int current=user_value(k,im.words[r.offset]);
  if((!restore&&uint32_t(now-user.began)>300000u)||!user_arm_page_matches(k,im,r.page,r.offset,restore)){user.state=user_failed;user.why="loaded page changed or expired; inspect panel / reload";return false;}
  if(restore)target=user_value(k,user.original);
  if(const auto* test=::thermia_clean::parameter_registry::oem_service_test(k))
   if(!::thermia_clean::parameter_registry::oem_service_test_step(*test,current,target,restore))return false;
  const bool step_only=oem_service_test_key(k)||((is_atec||legacy_profile())&&k<=2u)||k==::thermia_clean::universal_user_controls::xtr_service_heating_time||::thermia_clean::universal_user_controls::atec_test(k);
  if(!user_target_ok(k,target,now)||target==current||(step_only&&target+1!=current&&current+1!=target)){user.why="invalid/no change or OEM setting condition not met";return false;}
  user.baseline=im.words.template snapshot<max_config_words>();user.desired=im.words.template snapshot<max_config_words>();user.desired[r.offset]=uint16_t(target);user.target=uint16_t(target);user.stamp=im.stamp;user.began=now;user.gaps=0;user.pulls=0;user.restoring=restore;user.routine_retry=false;user.state=user_queued;user.why="await one write signal and exact controller pull";return true;
 }
 // One deliberate individual HA edit uses precisely the same load/arm transaction.
 // Keep a previous confirmed rollback image if an attempted new edit is rejected.
 bool user_direct(unsigned k,int target,uint32_t now){
  if(service_queue_count&&!service_queue_dispatching)return false;
  if constexpr (!::thermia_clean::native_build_policy::user_parameter_control) return false;
  // Only the tagged, explicitly granted HA dispatcher can enter this Service lane.
  const bool service=::thermia_clean::universal_user_controls::service_direct_test(k)!=nullptr;
  k=::thermia_clean::universal_user_controls::canonical_service_key(k);
  if(oem_service_test_key(k)||user_pending()||(!service&&::thermia_clean::universal_user_controls::xtr_service_test(k))||::thermia_clean::universal_user_controls::atec_test(k))return false;
  // Do not schedule a refresh or replace the staged/confirmed transaction for
  // a known-invalid ordinary iTec HA target. If a necessary receipt is stale,
  // let the existing LOAD path request it; never infer installation or bounds.
  if(itec_scalar_user_key(k)||service){
   const auto r=user_static_target_rule(k);
   if(target<r.lo||target>r.hi){
    user.why="individual setting held: target outside model range";return false;
   }
   // XTR Service has its own dependency refresh in LOAD. Only its static
   // limits are checked here; do not mistake a stale Service dependency
   // for an inapplicable installed feature.
   if(!service&&user_word_fresh(k,now)&&pair_source_fresh(k,now)&&user_dependency_fresh(k,now)&&
      !user_target_ok(k,target,now)){
    user.why="individual setting held: paired setting or installation condition";return false;
   }
  }
  const auto previous=user;
  if(user_load(k,now)&&user_arm(k,target,now))return true;
  const char* reason=user.why;user=previous;user.why=reason;return false;
 }
 // Queue admission is reached only after consumption of the existing
 // ordinary Service one-shot grant; each new intent requires a new grant.
 bool service_queue_source()const{
  return ::thermia_clean::read_transaction::ConfigurationTransactionGate::source_matches(
    *this,service_queue_session,service_queue_floor,service_queue_version,service_queue_model);
 }
 void service_queue_cancel(const char* why){
  service_queue_count=0;service_queue_session=0;service_queue_floor=0;
  service_queue_reason=why;
 }
 bool service_ha_ready(uint32_t now)const{
  if constexpr (!::thermia_clean::native_build_policy::service_parameter_control)return false;
  if(is_atec||!::thermia_clean::universal::Registry::xtr_model(version,model)||
     !::thermia_clean::model_build::foreign_allowed(version,model)||!ongoing||
     !transport_session(now)||!started||!source_floor||write_mode||write.pending()||
     edit_pending()||resync_active||resync_pending||!edit_alarm_ok(now))return false;
  if(service_queue_count&&(!service_queue_source()||service_queue_count>=service_queue_capacity))return false;
  return !user_pending()||
    (::thermia_clean::universal_user_controls::xtr_service_test(user.key)&&user_same_session());
 }
 // Routine scalar admission records an intent, never a new receipt or TX
 // grant. The existing HA session switch is checked by the dispatcher.
 // A suspended/aged page is a comparison baseline only; dispatch still
 // requires a strict current owned image and all original semantic guards.
 // User and Service use one source-bound routine FIFO, distinguished
 // only by the already existing tagged Service descriptor namespace.
 bool routine_scalar_key(unsigned tag,unsigned& key)const{
  using namespace ::thermia_clean;
  const bool xtr=universal::Registry::xtr_model(version,model);
  if(!native_build_policy::user_parameter_control||is_atec||
     !model_build::foreign_allowed(version,model)||
     (!xtr&&(!native_build_policy::experimental_non_xtr_scalar_routine||!itec_commands())))return false;
  if(const auto* t=universal_user_controls::service_direct_test(tag)){
   if(!xtr||!native_build_policy::service_parameter_control)return false;
   key=t->key;return true;
  }
  key=tag;
  return itec_scalar_user_key(key);
 }
 void routine_queue_cancel_scope(bool service,const char* why){
  unsigned keep=0;
  for(unsigned i=0;i<service_queue_count;++i){
   const bool is_service=::thermia_clean::universal_user_controls::service_direct_test(service_queue[i].tag)!=nullptr;
   if(is_service!=service)service_queue[keep++]=service_queue[i];
  }
  if(keep==service_queue_count)return;
  service_queue_count=keep;
  if(!keep)service_queue_cancel(why);else service_queue_reason=why;
 }
 unsigned routine_scalar_submit(unsigned tag,int target,uint32_t now){
  unsigned key=0;
  if(!routine_scalar_key(tag,key)||!user_profile(key)||!transport_session(now)||!started||!source_floor||
     write_mode||write.pending()||oem_service_test_locked()||
     service_queue_count>=service_queue_capacity)return 0;
  const auto limits=user_static_target_rule(key);
  if(target<limits.lo||target>limits.hi)return 0;
  if(service_queue_count&&!service_queue_source())return 0;
  if(user_pending()&&(!user_bound_source_key(user.key)||!user_same_session()))return 0;
  const auto r=user_rule(key);
  if(r.page>=cm930_transport::config_n)return 0;
  const auto im=config_images[r.page];
  const uint64_t bit=uint64_t(1)<<r.page;
  if(!im.qty||im.qty>scalar_queue_words||im.words.size()>scalar_queue_words||r.offset>=im.qty||
     im.qty!=cm930_transport::pages()[r.page].count||
     !((page_mask|uint64_t(refresh_restore_mask))&bit)||(failed_refresh_pages&bit)||
     !::thermia_clean::read_transaction::RegisterReceipt::source_current(im.stamp,source_floor,now))return 0;
  if(edit_alarm_stamp&&!edit_alarm_clear)return 0;
  for(unsigned i=0;i<service_queue_count;++i)
   if(!service_queue[i].routine||(service_queue[i].tag==tag&&service_queue[i].target==target))return 0;
  if(user_pending()&&user.key==key&&user_value(user.key,user.target)==target)return 0;
  // Reuse the same queue and source marker; no second write engine.
  if(!service_queue_count){
   service_queue_session=started;service_queue_floor=source_floor;
   service_queue_version=version;service_queue_model=model;
  }
  auto& next=service_queue[service_queue_count++];
  next=ServiceIntent{};next.routine=true;
  next.tag=uint16_t(tag);next.target=int16_t(target);next.page=uint8_t(r.page);next.qty=uint8_t(im.qty);next.queued=now?now:1u;
  next.snapshot=im.words.template snapshot<scalar_queue_words>();
  service_queue_reason="QUEUED / await current setting and idle lane";
  // Do not dispatch an older head synchronously from a newly appended
  // request: the return code must describe this exact newly admitted intent.
  if(service_queue_count>1u||user_pending()||edit_pending())return 2u;
  service_queue_tick(now);
  if(service_queue_count)return 2u;
  if(user_pending()&&user.key==key&&user_value(user.key,user.target)==target)return 1u;
  return 0u; // cancellation or already set is not a new transaction
 }
 // 0 rejected/no new write, 1 active scalar transaction, 2 queued intent.
 unsigned service_ha_submit(unsigned tag,int target,uint32_t now,bool routine=false){
  if(routine)return ::thermia_clean::universal_user_controls::service_direct_test(tag)?routine_scalar_submit(tag,target,now):0u;
  const auto* t=::thermia_clean::universal_user_controls::service_direct_test(tag);
  if(!t||!service_ha_ready(now)||target<t->lo||target>t->hi)return 0;
  if(!user_pending()&&!service_queue_count)return user_direct(tag,target,now)?1u:0u;
  if(!::thermia_clean::universal_user_controls::xtr_service_test(user.key)||
     !user_same_session()||!user_image_ok(t->key,now)||!user_target_ok(t->key,target,now))return 0;
  const auto r=user_rule(t->key);const auto im=config_images[r.page];
  if(!im.qty||im.qty>scalar_queue_words||im.words.size()>scalar_queue_words)return 0;
  for(unsigned i=0;i<service_queue_count;++i)
   if(service_queue[i].tag==tag&&service_queue[i].target==target)return 0;
  if(user_pending()&&user.key==t->key&&user_value(user.key,user.target)==target)return 0;
  if(!service_queue_count){
   service_queue_session=started;service_queue_floor=source_floor;
   service_queue_version=version;service_queue_model=model;
  }
  auto& next=service_queue[service_queue_count++];
  next=ServiceIntent{};
  next.tag=uint16_t(tag);next.target=int16_t(target);next.page=uint8_t(r.page);next.qty=uint8_t(im.qty);next.queued=now?now:1u;
  next.snapshot=im.words.template snapshot<scalar_queue_words>();
  service_queue_reason="QUEUED / awaiting prior controller confirmation";
  return 2u;
 }
 // Only the independently committed, already accepted Service readback
 // may advance a same-page queued baseline. No optimistic rebase.
 void service_queue_receipt(const Offer& o){
  if(!service_queue_count)return;
  if(!service_queue_source()){service_queue_cancel("CANCELLED / source changed");return;}
  for(unsigned i=0;i<service_queue_count;++i){
   auto& q=service_queue[i];if(q.page!=user.page)continue;
   if(q.qty!=o.config.qty||!q.qty||q.qty>scalar_queue_words){
    service_queue_cancel("CANCELLED / queued page geometry changed");return;
   }
   // Retain full-image equality including the unused zero tail.
   if(q.snapshot_matches(o.config.words))continue;
   if(!q.snapshot_matches(user.baseline)||
      !::thermia_clean::read_transaction::service_queue_rebase(q.snapshot.data(),user.baseline.data(),o.config.words.data(),q.qty)){
    service_queue_cancel("CANCELLED / queued page changed");return;
   }
  }
 }
 // Existing scalar transaction lane owns all wire operations. A routine
 // intent may initiate one targeted read preflight and one alarm read;
 // neither is a write retry. A failed/mismatched read cancels the intent.
 void routine_scalar_tick(uint32_t now){
  auto& q=service_queue[0];
  if(!service_queue_source()||!transport_session(now)||!ongoing||
     (edit_alarm_stamp&&!edit_alarm_clear)){
   service_queue_cancel("CANCELLED / source or alarm changed");return;
  }
  if(!q.queued||uint32_t(now-q.queued)>=90000u){
   service_queue_cancel("CANCELLED / queued intent expired");return;
  }
  if(user_pending()||edit_pending())return;
  unsigned key=0;
  if(!routine_scalar_key(q.tag,key)||!user_profile(key)){service_queue_cancel("CANCELLED / setting unavailable");return;}
  if(!user_context(key,now))return; // do not overtake native maintenance
  const auto r=user_rule(key);
  if(r.page!=q.page||r.page>=cm930_transport::config_n||!q.qty||q.qty>scalar_queue_words||r.offset>=q.qty){
   service_queue_cancel("CANCELLED / setting geometry changed");return;
  }
  uint64_t missing=0;
  if(!owned_config_image_fresh(int(q.page),q.qty,now,config_ttl))missing|=uint64_t(1)<<q.page;
  bool deps=true;
  if(const auto* t=::thermia_clean::universal_user_controls::service_direct_test(q.tag))
   deps=xtr_service_write_dependencies(t->descriptor,now,missing);
  else {
   if(!user_dependency_fresh(key,now)){
    const auto g=::thermia_clean::parameter_registry::config_word(user_dependency(key));
    if(g.page<cm930_transport::config_n)missing|=uint64_t(1)<<g.page;
   }
   if(!pair_source_fresh(key,now))missing|=uint64_t(1)<<user_rule(key==2u?17u:2u).page;
   deps=user_dependency_present(key,now);
  }
  if(missing){
   if(q.refresh_requested||(missing&~refresh_allowed_mask(now))||!begin_refresh(now,missing,false)){
    service_queue_cancel("CANCELLED / fresh setting or dependency unavailable");return;
   }
   q.refresh_requested=true;service_queue_reason="QUEUED / refreshing selected page and dependencies";return;
  }
  if(!deps||config_images[q.page].words!=q.snapshot){
   service_queue_cancel("CANCELLED / dependency or original page changed");return;
  }
  if(!edit_alarm_ok(now)){
   if(q.alarm_requested||!request_alarm(now)){service_queue_cancel("CANCELLED / clear alarm receipt unavailable");return;}
   q.alarm_requested=true;service_queue_reason="QUEUED / waiting for clear controller alarm receipt";return;
  }
  if(!user_image_ok(key,now)||!user_target_ok(key,q.target,now)){
   service_queue_cancel("CANCELLED / current setting or target invalid");return;
  }
  const bool already=user_value(key,q.snapshot[r.offset])==q.target;
  const unsigned tag=q.tag;const int target=q.target;
  service_queue_dispatching=true;
  const bool accepted=already||user_direct(tag,target,now);
  service_queue_dispatching=false;
  if(!accepted){service_queue_cancel("CANCELLED / queued edit failed revalidation");return;}
  // Existing routine authorization admitted this exact intent. The
  // transaction may re-offer the same value after real mismatching FC16;
  // no new grant, command retry or scope expansion.
  // The new non-XTR scalar candidate retains the existing single delivery.
  if(!already)user.routine_retry=::thermia_clean::universal::Registry::xtr_model(version,model);
  for(unsigned i=1;i<service_queue_count;++i)service_queue[i-1]=service_queue[i];
  --service_queue_count;
  service_queue_reason=already?"ALREADY SET / no TX":"DISPATCHED / awaiting controller confirmation";
 }
 void service_queue_tick(uint32_t now){
  if(!service_queue_count)return;
  if(service_queue[0].routine){routine_scalar_tick(now);return;}
  if(!service_queue_source()||!transport_session(now)||!ongoing||
     !edit_alarm_ok(now)||!::thermia_clean::universal_user_controls::xtr_service_test(user.key)||
     !user_same_session()){
   service_queue_cancel("CANCELLED / source, alarm or transaction changed");return;
  }
  const auto q=service_queue[0];
  if(!q.queued||uint32_t(now-q.queued)>=90000u){
   service_queue_cancel("CANCELLED / queued intent expired");return;
  }
  if(user_pending())return;
  if(user.state!=user_confirmed&&user.state!=user_restored){
   service_queue_cancel("CANCELLED / previous transaction not confirmed");return;
  }
  const auto* t=::thermia_clean::universal_user_controls::service_direct_test(q.tag);
  if(!t){service_queue_cancel("CANCELLED / unknown Service descriptor");return;}
  if(!user_context(t->key,now))return; // existing scalar lane/maintenance owns the bus
  const auto r=user_rule(t->key);
  if(r.page!=q.page||!q.qty||q.qty>scalar_queue_words||r.offset>=q.qty||
     !owned_config_image_fresh(int(q.page),q.qty,now,config_ttl)||
     config_images[q.page].words!=q.snapshot){
   service_queue_cancel("CANCELLED / queued source changed or stale");return;
  }
  const bool already=user_value(t->key,q.snapshot[r.offset])==q.target;
  service_queue_dispatching=true;
  const bool accepted=already||user_direct(q.tag,q.target,now);
  service_queue_dispatching=false;
  if(!accepted){service_queue_cancel("CANCELLED / queued edit failed revalidation");return;}
  for(unsigned i=1;i<service_queue_count;++i)service_queue[i-1]=service_queue[i];
  --service_queue_count;
  service_queue_reason=already?"ALREADY SET / no TX":"DISPATCHED / awaiting controller confirmation";
 }
 // A dedicated explicit test sequence. No generic User/Service dispatcher
 // may load, arm or directly write this experimental key. Same owner,
 // full-page transaction and authoritative readback as existing writes.
 bool oem_service_test_action(unsigned action,uint32_t now,unsigned descriptor=::thermia_clean::parameter_registry::oem_dhw_time_descriptor){
  using namespace ::thermia_clean::parameter_registry;
  if(!oem_service_test_profile())return false;
  if(action==3u){
   if(!oem_service_test_locked())return false;
   if(user.state==user_confirmed){user.state=user_failed;user.why="OEM test ABORT; restore recorded original manually on panel";}
   else user_fail("OEM test ABORT; inspect panel, restore original manually if delivered");
   return true;
  }
  if(descriptor>oem_service_test_max_descriptor)return false;
  const unsigned k=oem_service_test_base+descriptor;
  const auto* test=oem_service_test(k);if(!test||!oem_service_test_allowed(*test))return false;
  if(action==0u){
   if(oem_service_test_locked()){
    user.why="OEM test already loaded / restore or ABORT the recorded transaction";return false;
   }
   return user_load(k,now,true);
  }
  if(user.key!=k||!oem_service_test_same_session()){
   user.why="OEM test held: select the recorded transaction in the original session";return false;
  }
  if(action==1u){
   if(user.state!=user_staged)return false;
   const int initial=user_value(k,user.original);
   for(const int target:{initial+1,initial-1}){
    if(oem_service_test_step(*test,initial,target,false)&&user_target_ok(k,target,now))
     return user_arm(k,target,now,false,true);
   }
   user.why="OEM test held: no permitted one-step target";return false;
  }
  if(action==2u)return user_arm(k,0,now,true,true);
  return false;
 }
 // A command shares the user transaction; no separate mailbox or UART owner, no automatic retry.
 bool command_arm(unsigned k,const std::array<uint16_t,7>&clock,uint32_t now,const std::array<uint16_t,7>*expected_local=nullptr){
  if constexpr (!::thermia_clean::native_build_policy::user_parameter_control) return false;
  if(service_queue_count||oem_service_test_locked()||user_pending()||k<5u||k>6u)return false;
  if(k==6u){std::array<uint16_t,33> check{};std::copy(clock.begin(),clock.end(),check.begin());
   if(rtc_seconds(check)<0){user.why="invalid HA time payload";return false;}
   if(expected_local){std::copy(expected_local->begin(),expected_local->end(),check.begin());if(rtc_seconds(check)<0){user.why="invalid expected local HA time";return false;}}
  }
  if(!user_context(k,now)){user.why="command held: supported qualified profile / idle session required";return false;}
  const auto r=user_rule(k);
  if(k==5u&&!is_atec&&!boost_idle(now)){
   if(itec_commands()&&(!boost_status_stamp||uint32_t(now-boost_status_stamp)>30000u)){
    flags[4]|=uint16_t(1u<<8);user.why="boost held: read-only status refresh requested; inspect panel and press again";
   }else user.why="boost held: current inactive status required";
   return false;
  }
  if(!user_image_ok(k,now)||!edit_alarm_ok(now)){
   if(!user_image_ok(k,now))begin_refresh(now,uint64_t(1)<<r.page,false);
   else request_alarm(now);
   user.why="command held: refresh required; inspect panel and press again";return false;
  }
  const auto&im=config_images[r.page];auto desired=im.words.template snapshot<max_config_words>();int64_t rtc_expected=-1;
  if(k==5u){if(im.words[is_atec?19u:0u]!=1u){user.why="boost held: hot water not enabled";return false;}desired[r.offset]=1u;}
  else {std::copy(clock.begin(),clock.end(),desired.begin());if(rtc_seconds(desired)<0){user.why="invalid HA time payload";return false;}
   auto expected=desired;if(expected_local)std::copy(expected_local->begin(),expected_local->end(),expected.begin());
   rtc_expected=rtc_seconds(expected);if(rtc_expected<0){user.why="invalid expected local HA time";return false;}
  }
  remember_scalar_result();
  user=UserEdit{};user.state=user_queued;user.key=k;user.page=r.page;user.qty=im.qty;user.stamp=im.stamp;user.began=now;
  user.baseline=im.words.template snapshot<max_config_words>();user.desired=desired;user.original=im.words[r.offset];user.target=desired[r.offset];user.rtc_expected=rtc_expected;
  record_command_result(user_queued);
  user.why=k==5u?(is_atec?"one-shot boost; await exact pull and controller boost-state readback":"one-shot boost; await exact pull and active runtime status"):(expected_local?"UTC payload; await controller LOCAL RTC readback":"local RTC payload; await controller LOCAL RTC readback");return true;
 }
 bool user_live(uint32_t now)const{
  if(user.routine_retry&&user.pulls>=routine_scalar_attempt_limit)return false;
  if(user_bound_source_key(user.key)&&!user_same_session())return false;
  if(!user_context(user.key,now)||!edit_alarm_ok(now)||!user_pending()||!user.stamp||uint32_t(now-user.stamp)>config_ttl||uint32_t(now-user.began)>=35000u)return false;
  if(user.key==5u&&!is_atec&&!boost_idle(now))return false;
  if(scalar_user_key(user.key)&&!user_target_ok(user.key,user_value(user.key,user.target),now))return false;
  // Recheck the same owned receipt used by LOAD/ARM, not only raw cache age.
  // ATEC's already-authorized identical second pull deliberately retires
  // its first delivery receipt; preserve that existing continuation.
  if(!(is_atec&&user.pulls==1u)&&
     !owned_config_image_fresh(int(user.page),user.qty,now,config_ttl))return false;
  const auto&im=config_images[user.page];
  // RTC is seven changing civil-time words, not a scalar setting. Permit only
  // bounded natural progression of the already controller-acknowledged image.
  if(user.key==6u){
   if(is_atec&&user.pulls==1u&&!im.stamp)return im.qty==user.qty&&im.words==user.baseline;
   return clock_progress(im,now);
  }
  // Second Atec pull is the already-authorized identical image; a contradictory controller export cancels it.
  if(is_atec&&user.pulls==1u)return im.qty==user.qty&&(im.words==user.baseline||im.words==user.desired);
  return im.qty==user.qty&&im.stamp&&uint32_t(now-im.stamp)<=config_ttl&&im.words==user.baseline;
 }
 uint16_t user_signal()const{return user.state==user_queued?uint16_t(1u<<(user.page%16u)):0u;}
 unsigned user_signal_word()const{return user.page<16u?1u:0u;}
 void user_mailbox(std::array<uint16_t,6>&out,uint32_t now)const{
  if(user_signal()&&user_live(now)){unsigned w=user_signal_word();out[w]|=user_signal();if(!is_atec)out[w+2u]|=user_signal();}
 }
 bool user_page_allowed(const Offer&o,uint16_t a,uint16_t c,uint32_t now)const{
  if(user.state!=user_signalled||!user_live(now)||o.kind!=user_edit_page||o.page!=int(user.page)||a!=cm930_transport::pages()[user.page].address||c!=user.qty||o.len!=5u+2u*c||o.bytes[0]!=15u||o.bytes[1]!=3u||o.bytes[2]!=2u*c)return false;
  for(unsigned k=0;k<c;++k)if(cm930_universal::be(o.bytes.data()+3u+2u*k)!=user.desired[k])return false;
  return true;
 }
 // Retry is possible only from the actual ACK-commit of a complete
 // controller FC16 after a delivered ordinary scalar edit. A timeout,
 // unacknowledged export, command, restore or one-shot test never enters
 // this path. Preserve the originally requested target and first deadline;
 // use the newest owned page as the base, not the previously sent image.
 bool user_retry_mismatch(const Offer& o,uint32_t now){
  if(!user.routine_retry||user.restoring||is_atec||
     !::thermia_clean::universal::Registry::xtr_model(version,model)||
     !(itec_scalar_user_key(user.key)||::thermia_clean::universal_user_controls::xtr_service_test(user.key))||
     user.state!=user_delivered||!user.pulls||user.pulls>=routine_scalar_attempt_limit||
     uint32_t(now-user.began)>=35000u||!user_same_session()||
     !user_context(user.key,now)||!edit_alarm_ok(now)||o.kind!=ack||o.len!=8u||
     o.page!=int(user.page)||o.config.qty!=user.qty)return false;
  const auto r=user_rule(user.key);
  if(r.page!=user.page||r.page>=cm930_transport::config_n||r.offset>=user.qty||
     user.qty!=cm930_transport::pages()[r.page].count||
     !owned_config_image_fresh(int(r.page),user.qty,now,config_ttl))return false;
  const auto& im=config_images[r.page];
  if(im.stamp!=(now?now:1u)||im.words!=o.config.words)return false;
  const int current=user_value(user.key,im.words[r.offset]);
  const int target=user_value(user.key,user.target);
  // A selected value that already matches is not a mismatch to retry.
  // Keep the existing strict full-image/coupled acceptance classification.
  if(current==target||!user_image_ok(user.key,now)||!user_target_ok(user.key,target,now))return false;
  if(user.key==::thermia_clean::universal_user_controls::xtr_service_heating_time&&
     current+1!=target&&target+1!=current)return false;
  user.baseline=im.words.template snapshot<max_config_words>();
  user.desired=user.baseline;user.desired[r.offset]=user.target;
  user.stamp=im.stamp;user.gaps=0;user.state=user_queued;
  user.why="controller target mismatch; retry same scalar from fresh FC16";
  return true;
 }
 const char* user_mismatch_reason()const{
  return user.routine_retry&&user.pulls>=routine_scalar_attempt_limit?
    "controller FC16 mismatch / three attempts exhausted; inspect panel":
    "controller FC16 mismatch; inspect panel; no eligible retry";
 }
 void user_readback(const Offer&o,uint32_t now){
  if(!user_pending()||o.page!=int(user.page))return;
  if(user_bound_source_key(user.key)&&!user_same_session()){user_fail("setting session changed; inspect panel");return;}
  if(o.config.qty!=user.qty){user_fail("controller page geometry changed; inspect panel");return;}
  if(user.state==user_delivered){
   user_clear_verify(); // Controller-origin, ACKed export, not our own transmitted image.
   if(user.key==5u){
    if(is_atec){
     if(o.config.words==user.desired){user.state=user_confirmed;record_command_result(user_confirmed);user.why="controller FC16 reports Atec boost active; verify panel";}
     else if(o.config.words==user.baseline)user.why="boost delivered; controller not yet reporting active; no repeat";
     else user_fail("Atec boost readback differs from authorized image; inspect panel");
    }else {
     if(o.config.qty>2u&&o.config.words[2]==0u)note_eco8_boost_reset();
     user.why="boost delivered; awaiting new active runtime status, not command-page ACK";
    }
    return;}
   if(user.key==6u){const int64_t got=rtc_seconds(o.config.words),sent=user.rtc_expected;
    const int64_t elapsed=uint32_t(now-user.delivered_ms)/1000u;
    if(got>=0&&sent>=0&&got>=sent-2&&got<=sent+elapsed+2){user.state=user_confirmed;record_command_result(user_confirmed);user.why="controller RTC matches sent local time; verify panel";}
    else {user_fail("controller RTC mismatch; restore time on panel; no retry");}return;}
   if(o.config.words==user.desired){user.state=user.restoring?user_restored:user_confirmed;user.why="controller FC16 matches full page; verify panel";}
   else if(const auto* t=::thermia_clean::universal_user_controls::xtr_service_test(user.key)){
    // Same narrow coupled receipt as the locally verified reference Service
    // path (dev052): raising 0498 can also raise 0492 to the same value.
    // Accept only on independent post-delivery FC16, never at TX admission.
    // Keep desired as the sent image; rollback remains selected-word only.
    const auto g=::thermia_clean::parameter_registry::service_geometry(t->descriptor);
    if(::thermia_clean::initializers::svc52_is_optimum(t->descriptor)&&
       user.page<cm930_transport::config_n&&cm930_transport::pages()[user.page].address==g.page&&
       user.qty==g.count&&
       ::thermia_clean::initializers::svc53_receipt_match(g.word,user.target,user.baseline.data(),o.config.words.data(),user.qty)==2u){
     user.state=user.restoring?user_restored:user_confirmed;
     user.why="controller FC16 confirms selected setting and known coupled Optimum adjustment; verify panel";
    }else if(!user_retry_mismatch(o,now))user_fail(user_mismatch_reason());
   }else if(!user_retry_mismatch(o,now))user_fail(user_mismatch_reason());
   if(user.state==user_confirmed||user.state==user_restored)service_queue_receipt(o);
   return;}
  if(user.key==6u){auto im=o.config;im.stamp=now?now:1u;if(!clock_progress(im,now))user_fail("RTC changed unexpectedly before delivery; inspect panel");return;}
  if(is_atec&&user.pulls==1u){if(o.config.words!=user.baseline&&o.config.words!=user.desired)user_fail("controller changed during two-pull sequence; inspect panel");}
  else if(o.config.words!=user.baseline)user_fail("controller page changed before delivery; inspect panel");
 }
 // A cleared Eco8 command word is a controller report, not proof of
 // running top-up. Only the already admitted runtime status can confirm.
 void note_eco8_boost_reset(){
  if(eco8_commands()&&user.key==5u&&user.pulls==1u&&
     (user.state==user_delivered||user.state==user_confirmed))
   user.boost_reset_seen=true;
 }
 const char* boost_runtime_label(uint32_t now)const{
  using R=::thermia_clean::read_transaction::RegisterReceipt;
  if(!itec_commands()||!calendar_session(now)||
     !R::source_current(boost_status_stamp,source_floor,now)||
     !R::fresh(boost_status_stamp,now,30000u))return "unknown / stale";
  return boost_status_active?"active":"inactive";
 }
 std::string user_status(uint32_t now=::esphome::millis())const{
  const char* names[]={"IDLE","STAGED","QUEUED","SIGNALLED","GAP","DELIVERED / not confirmed","CONFIRMED","INCONCLUSIVE / HELD","RESTORED"};
  if(user.key==5u&&!is_atec){
   std::string result=user.state==user_confirmed?"TOP-UP CONFIRMED":names[user.state];
   if(user.boost_reset_seen)result+=" | controller command word cleared";
   result+=" | current top-up: ";result+=boost_runtime_label(now);
   if(user.state!=user_confirmed){result+=" | ";result+=user.why;}
   return result;
  }
  if(user.key==5u||user.key==6u)return std::string(names[user.state])+" | "+user_rule(user.key).name+" | "+user.why;
  const bool historical=user_bound_source_key(user.key)&&(!active()||!user_same_session())&&
    (user.state==user_confirmed||user.state==user_restored);
  char b[220];std::snprintf(b,sizeof(b),"%s | %s | original %d target %d | pulls %u/%u | %s",
    historical?"HISTORICAL / source retired":names[user.state],user_rule(user.key).name,
    user_value(user.key,user.original),user_value(user.key,user.target),user.pulls,user.routine_retry?routine_scalar_attempt_limit:(is_atec?2u:1u),
    historical?"inspect panel / no automatic restore":user.why);
  std::string status=b;
  // The descriptor label is shared with explicit one-shot TEST selection.
  // Change only routine transaction presentation, never the descriptor key.
  if(user.routine_retry){
   const std::string prefix="XTR SERVICE TEST ";
   const auto at=status.find(prefix);
   if(at!=std::string::npos)status.replace(at,prefix.size(),"XTR SERVICE ");
  }
  if(service_queue_count)status+=" | shared queue "+std::to_string(service_queue_count)+"/18 | "+service_queue_reason;
  else if(std::strncmp(service_queue_reason,"CANCELLED",9u)==0||
          std::strncmp(service_queue_reason,"ALREADY SET",11u)==0)status+=" | "+std::string(service_queue_reason);
  if(status.size()>255u)status.resize(255u);
  return status;
 }
 bool edit_pending()const{return edit.state==edit_queued||edit.state==edit_signalled||edit.state==edit_delivered||edit.state==edit_verify||edit.state==edit_gap;}
 void edit_clear_verify(){if(edit.verify_bit){flags[2]&=uint16_t(~edit.verify_bit);served[2]&=uint16_t(~edit.verify_bit);edit.verify_bit=0;}}
 void edit_fail(const char*r,bool retire=false){
  cancel_deferred_calendar(r);
  if(edit.state==edit_staged||edit_pending()){
   edit_clear_verify();edit.verify_remaining=0;edit.state=edit_failed;edit.why=r;
  }else if(retire&&edit.state==edit_confirmed){
   edit.state=edit_failed;edit.why="previous record confirmed; session ended or source retired / inspect panel; reload required";
  }
 }
 // A calendar load/restore belongs to the controller source that supplied
 // the record, not merely to a later page with coincidentally equal words.
 bool edit_same_session()const{
  return ::thermia_clean::read_transaction::ConfigurationTransactionGate::source_matches(
    *this,edit.session,edit.floor,edit.version,edit.model)&&edit.atec==is_atec;
 }
 bool edit_independent_occupancy()const{
  // XTR validity is independent of record content; Eco prefix inference
  // is contradicted by XTR evidence. Keep controller-owned validity bits.
  return !is_atec&&::thermia_clean::universal::Registry::xtr_model(version,model);
 }
 bool edit_profile()const{
  const bool supported=is_atec?cm930_transport::eligible_atec(version,model):(eligible(version,model)||legacy_profile());
  return supported&&ongoing&&!write_mode&&!write.pending()&&!user_pending();
 }
 bool edit_alarm_ok(uint32_t now)const{return edit_alarm_clear&&edit_alarm_stamp&&uint32_t(now-edit_alarm_stamp)<=300000u;}
 bool edit_context(uint32_t now)const{
  using namespace ::thermia_clean::read_transaction;
  return !service_queue_count&&edit_profile()&&transport_session(now)&&ConfigurationTransactionGate::idle(*this,ConfigurationLane::calendar);
 }
 static std::array<uint16_t,12> empty_record(){return {{0,0,0,31,12,0,0,0,31,12,0,0}};}
 // Match the existing XTR CAL26 input contract, not Eco's weekly limit.
 // This is source parity only; midnight/overnight acceptance still needs
 // explicit controller readback. Other model rules stay unchanged.
 static bool weekly_interval(unsigned start,unsigned end,unsigned days,bool xtr=false){
  return start<=1439u&&end<=1439u&&days&&days<=127u&&
    (xtr?start!=end:(start>0u&&start<end));
 }
 static bool weekly_record(const std::array<uint16_t,12>&r,bool xtr=false){
  return r[0]==1u&&r[1]<60u&&r[2]<24u&&r[6]<60u&&r[7]<24u&&
    weekly_interval(r[2]*60u+r[1],r[7]*60u+r[6],r[11],xtr);
 }
 unsigned edit_date_min_year()const{return (is_atec||legacy_profile()||edit_independent_occupancy())?0u:20u;}
 static bool valid_date(unsigned y,unsigned m,unsigned d,unsigned min_year=20u){
  if(y<min_year||y>99u||m<1u||m>12u||d<1u)return false;
  const unsigned md[]={31,28,31,30,31,30,31,31,30,31,30,31};return d<=md[m-1]+unsigned(m==2u&&y%4u==0u);
 }
 static bool date_record(const std::array<uint16_t,12>&r,unsigned min_year=20u){
  if(r[0]||r[11]||r[1]>=60u||r[2]>=24u||r[6]>=60u||r[7]>=24u||!valid_date(r[5],r[4],r[3],min_year)||!valid_date(r[10],r[9],r[8],min_year))return false;
  auto key=[](unsigned y,unsigned m,unsigned d,unsigned h,unsigned mi){return ((((y*13u+m)*32u+d)*24u+h)*60u+mi);};
  return key(r[5],r[4],r[3],r[2],r[1])<key(r[10],r[9],r[8],r[7],r[6]);
 }
 bool edit_record_ok(const std::array<uint16_t,12>&r)const{return calendar_empty(r)||weekly_record(r,edit_independent_occupancy())||date_record(r,edit_date_min_year());}
 uint16_t edit_derived_bitmap(unsigned f,unsigned slot,const std::array<uint16_t,12>&r)const{
  uint16_t bm=0;for(unsigned i=0;i<8u;++i){std::array<uint16_t,12>x{};for(unsigned k=0;k<12u;++k)x[k]=calendar_word(f*98u+i*12u+k);if(i==slot)x=r;if(!calendar_empty(x))bm=uint16_t((1u<<(i+1u))-1u);}return bm;
 }
 bool edit_load(unsigned f,unsigned slot,uint32_t now){
  if(edit_pending())return false;
  if(!started||!source_floor||!edit_context(now)||calendar_count(now)!=12u){edit.why="load denied: qualified supported session and all calendar pages required";return false;}
  std::array<uint16_t,12> r{};bool set=false;
  if(!calendar_record_owned(f,slot,now,r,set)||
     (!edit_independent_occupancy()&&(!edit_record_ok(r)||(!set&&!calendar_empty(r))))){
   edit.why="load denied: invalid or inconsistent slot";return false;
  }
  // XTR CAL26 can correct or clear an existing malformed/unprogrammed
  // record. LOAD does not authorize restoring an invalid original.
  if((is_atec||legacy_profile())&&(!set||calendar_empty(r))){edit.why="Atec/legacy: only existing programmed records; create/delete not validated";return false;}
  if(edit_independent_occupancy()&&calendar_word(f*98u+97u)>255u){edit.why="XTR calendar metadata invalid";return false;}
  edit=CalendarEdit{};edit.state=edit_staged;edit.f=f;edit.slot=slot;edit.original=r;edit.before=r;edit.original_programmed=set;edit.bitmap=calendar_word(f*98u+96u);edit.began=now;
  edit.session=started;edit.floor=source_floor;edit.version=version;edit.model=model;edit.atec=is_atec;
  edit.why=(!edit_record_ok(r)||(!set&&!calendar_empty(r)))?
    "loaded XTR inconsistent record: correct or clear; invalid original restore not supported":
    "loaded: record original on panel; choose weekly/date/delete action";
  if(!edit_alarm_ok(now)){
   request_alarm(now);
   edit.why="loaded: awaiting clear alarm page and fresh calendar; reload if changed";}return true;
 }
 bool edit_xtr_occupancy()const{return edit_independent_occupancy()&&edit.occupancy_change;}
 bool edit_block_matches(uint32_t now)const{
  if(edit_xtr_occupancy()){
   if constexpr(calendar_edit_block_words!=calendar_edit_full_words)return false;
   else {
    if(calendar_count(now)!=calendar_pages)return false;
    // Same reference policy: all records exact, all unrelated occupied
    // validity bits stable, empty holes in selected function may normalize.
    return ::thermia_clean::reference_calendar_unchanged(
      [&](unsigned offset){return calendar_word(offset);},edit.block,edit.f,edit.slot);
   }
  }
  if(!calendar_block_ready(edit.f,now))return false;
  for(unsigned k=0;k<96u;++k){const unsigned off=edit.slot*12u;const uint16_t want=k>=off&&k<off+12u?edit.partial[k-off]:edit.block[k];if(calendar_word(edit.f*98u+k)!=want)return false;}return true;
 }
 // Only the final independent full calendar read receives the reference
 // read window. No extension of the existing 35 s write-delivery budget.
 uint32_t edit_timeout_ms()const{
  return edit_xtr_occupancy()&&edit.state==edit_verify&&edit.partial==edit.target?60000u:35000u;
 }
 bool edit_live(uint32_t now)const{
  if(!edit_same_session())return false;
  if(is_atec&&edit.pulls==1u){
   // First delivery invalidates the page receipt; only the already authorized second identical image is eligible.
   if(!edit_context(now)||!edit_alarm_ok(now)||!calendar_page(int(edit.page))||!edit.page_stamp||uint32_t(now-edit.page_stamp)>calendar_ttl)return false;
   const auto&im=config_images[edit.page];
   if(im.qty!=33u||(im.words!=edit.baseline&&im.words!=edit.desired_image()))return false;
   for(unsigned p=0;p<calendar_pages;++p)if(calendar_first+p!=edit.page&&!calendar_page_fresh(p,now))return false;
   for(unsigned k=0;k<96u;++k){const unsigned off=edit.slot*12u;
    const uint16_t got=calendar_word(edit.f*98u+k);
    if(k>=off&&k<off+12u){if(got!=edit.before[k-off]&&got!=edit.target[k-off])return false;}
    else if(got!=edit.block[k])return false;}
   return calendar_word(edit.f*98u+96u)==edit.bitmap;
  }
  return edit_context(now)&&edit_alarm_ok(now)&&calendar_count(now)==12u&&calendar_page(int(edit.page))&&edit_block_matches(now)&&calendar_word(edit.f*98u+96u)==edit.bitmap&&config_images[edit.page].qty==33u&&config_images[edit.page].words==edit.baseline;
 }
 bool edit_next_page(uint32_t now){
  if(!edit_same_session()||!edit_context(now)||!edit_alarm_ok(now)||!edit_block_matches(now))return false;
  const unsigned off=edit.f*98u+edit.slot*12u;unsigned page=0;
  const bool tail_first=edit_xtr_occupancy()&&!calendar_empty(edit.target)&&
    edit.before[0]==0u&&edit.target[0]==1u;
  for(unsigned k=0;k<12u;++k)if(edit.partial[k]!=edit.target[k]){
   const unsigned candidate=calendar_first+(off+k)/33u;
   if(!page||(tail_first?candidate>page:candidate<page))page=candidate;
  }
  if(!page)return false;
  edit.page=page;edit.baseline=config_images[page].words.template snapshot<max_config_words>();edit.pulls=0;edit.gaps=0;edit.page_stamp=config_images[page].stamp;
  edit.state=edit_queued;edit.why=is_atec?"await first Atec signal and exact page pull":"await one mailbox and exact page pull";return true;
 }
 bool edit_arm_record(unsigned f,unsigned slot,const std::array<uint16_t,12>&desired,uint32_t now,bool restore=false){
  if constexpr (!::thermia_clean::native_build_policy::user_parameter_control) return false;
  if(edit_pending())return false;
  if(!edit_context(now)||!edit_alarm_ok(now)||calendar_count(now)!=12u){edit.why="apply held: fresh qualified calendar and clear alarm page required";return false;}
  if(edit.f!=f||edit.slot!=slot||(!restore&&edit.state!=edit_staged)||(restore&&edit.state!=edit_confirmed)){edit.why="apply held: load selected slot first (restore only after confirmation)";return false;}
  if(!edit_same_session()){edit.state=edit_failed;edit.why="calendar source changed; inspect panel / reload";return false;}
  if(restore&&desired!=edit.original){edit.why="restore held: original record required";return false;}
  if(restore&&edit_independent_occupancy()&&!calendar_empty(edit.original)&&
     (!edit_record_ok(edit.original)||!edit.original_programmed)){
   edit.why="restore held: original record/validity was inconsistent; inspect panel";return false;
  }
  if(!restore&&uint32_t(now-edit.began)>300000u){edit_fail("staged edit expired; reload");return false;}
  std::array<uint16_t,12>r{};bool set=false;
  if(!calendar_record_owned(f,slot,now,r,set)||r!=(restore?edit.target:edit.original)){
   edit.state=edit_failed;edit.why="controller record changed; reload / inspect panel";return false;
  }
  const uint16_t current_bitmap=calendar_word(f*98u+96u);
  if(!edit_record_ok(desired)||desired==r){edit.why="invalid record or no change";return false;}
  const bool independent=edit_independent_occupancy();
  // Repair a nonempty, unprogrammed XTR record using the existing full
  // occupancy-verification path. Never write the controller's bitmap.
  const bool occ=calendar_empty(r)!=calendar_empty(desired)||(independent&&!set&&!calendar_empty(r));
  // A staged APPLY still requires its loaded occupancy. Explicit RESTORE
  // owns the selected record, not later unrelated controller changes.
  // Nonempty targets must still be programmed. Both content-prefix
  // and XTR reserved-empty slots can change reservation after deletion.
  const bool selected_was_set=(edit.bitmap&(1u<<slot))!=0u;
  const bool empty_restore=restore&&occ&&!is_atec&&!legacy_profile();
  if((!restore&&current_bitmap!=edit.bitmap)||
     (restore&&(!calendar_empty(r)?!set:
                (!empty_restore&&set!=selected_was_set)))){
   edit.state=edit_failed;edit.why="controller slot validity changed; reload / inspect panel";return false;
  }
  // For XTR repairs, the full final controller read must confirm the new
  // nonempty record and selected programmed bit; no inferred validity.
  // U021: OEM shared page flags + Atec two-pulse upper-page precedent. Calendar acceptance is experimental.
  // Only already-programmed records; do not assume Eco occupancy semantics or atomic cross-page edits.
  if(is_atec||legacy_profile()){
   if(!set||calendar_empty(r)||calendar_empty(desired)||weekly_record(r)!=weekly_record(desired)){edit.why="Atec/legacy: existing same-type program only; no create/delete/convert";return false;}
   unsigned changed_page=99u;
   for(unsigned k=0;k<12u;++k)if(r[k]!=desired[k]){const unsigned pg=(f*98u+slot*12u+k)/33u;
    if(changed_page!=99u&&pg!=changed_page){edit.why="Atec/legacy: one changed calendar page per test; split edit or use panel";return false;}changed_page=pg;}
  }
  if(occ&&!independent&&edit_derived_bitmap(f,slot,r)!=current_bitmap){edit.why="occupancy semantics differ from Eco evidence; no create/delete";return false;}
  if(!independent&&!restore&&calendar_empty(r)&&!calendar_empty(desired)){for(unsigned i=0;i<slot;++i){std::array<uint16_t,12>x{};bool used=false;if(!calendar_record_owned(f,i,now,x,used)||calendar_empty(x)){edit.why="choose lowest empty slot";return false;}}}
  if(independent&&occ){
   if constexpr(calendar_edit_block_words!=calendar_edit_full_words){edit.why="XTR calendar geometry not compiled";return false;}
   else {
    for(unsigned k=0;k<calendar_edit_full_words;++k)edit.block[k]=calendar_word(k);
    for(unsigned g=0;g<CalendarLayout::functions;++g)if(edit.block[g*98u+96u]>255u||edit.block[g*98u+97u]>255u){edit.why="XTR invalid calendar metadata";return false;}
   }
  }else for(unsigned k=0;k<CalendarLayout::block;++k)edit.block[k]=calendar_word(f*98u+k);
  edit.bitmap=current_bitmap;
  capture_calendar_display(f,now);
  edit.before=r;edit.partial=r;edit.target=desired;edit.occupancy_change=occ;
  // XTR final validity is controller-derived and checked semantically,
  // not predicted from record content; expected_bitmap is Eco-only here.
  edit.expected_bitmap=occ&&!independent?edit_derived_bitmap(f,slot,desired):edit.bitmap;
  edit.restoring=restore;edit.began=now;edit.done=0;edit.total=0;
  unsigned last=99u;for(unsigned k=0;k<12u;++k)if(r[k]!=desired[k]){unsigned pg=(f*98u+slot*12u+k)/33u;if(pg!=last){++edit.total;last=pg;}}
  if(!edit_next_page(now)){edit.state=edit_failed;edit.why="cannot prepare first page";return false;}return true;
 }
 bool edit_arm(unsigned f,unsigned slot,unsigned start,unsigned end,unsigned days,uint32_t now,bool restore=false){
  if(restore)return edit_arm_record(f,slot,edit.original,now,true);
  const bool xtr=edit_independent_occupancy();
  if(!weekly_interval(start,end,days,xtr)){edit.why=xtr?"invalid XTR weekly interval (different start/end, 00:00..23:59) or days":"invalid weekly interval (00:01..23:59, no overnight) or days";return false;}
  std::array<uint16_t,12>r{{1,uint16_t(start%60u),uint16_t(start/60u),31,12,0,uint16_t(end%60u),uint16_t(end/60u),31,12,0,uint16_t(days)}};
  // Preserve non-semantic date words on an existing weekly record.
  if(weekly_record(edit.original,xtr)||(xtr&&!calendar_empty(edit.original))){
   // CAL26 preserves ignored date words on an existing XTR record, even
   // when switching type. New weekly records use canonical empty dates.
   r=edit.original;r[0]=1u;r[1]=start%60u;r[2]=start/60u;r[6]=end%60u;r[7]=end/60u;r[11]=days;
  }
  return edit_arm_record(f,slot,r,now);
 }
 bool edit_date(unsigned f,unsigned slot,unsigned start,unsigned end,unsigned from,unsigned to,uint32_t now){
  if(start>1439u||end>1439u||from>991231u||to>991231u)return false;
  std::array<uint16_t,12>r{{0,uint16_t(start%60u),uint16_t(start/60u),uint16_t(from%100u),uint16_t(from/100u%100u),uint16_t(from/10000u),uint16_t(end%60u),uint16_t(end/60u),uint16_t(to%100u),uint16_t(to/100u%100u),uint16_t(to/10000u),0}};
  if(!date_record(r,edit_date_min_year())){edit.why="invalid date range (YYMMDD, check profile year range)";return false;}return edit_arm_record(f,slot,r,now);
 }
 uint16_t edit_signal()const{return edit.state==edit_queued?uint16_t(1u<<(edit.page-16u)):0u;}
 bool edit_page_allowed(const Offer&o,uint16_t a,uint16_t c,uint32_t now)const{
  if(edit.state!=edit_signalled||!edit_live(now)||uint32_t(now-edit.began)>=35000u||o.kind!=calendar_edit_page||c!=33u||o.page!=int(edit.page)||a!=cm930_transport::pages()[edit.page].address||o.len!=71u||o.bytes[0]!=15||o.bytes[1]!=3||o.bytes[2]!=66)return false;
  for(unsigned k=0;k<33u;++k){if(cm930_universal::be(o.bytes.data()+3+2*k)!=edit.desired_word(k))return false;}return true;
 }
 void edit_finish_page(uint32_t now){
  if(!edit_same_session()){edit_fail("calendar source changed; inspect panel; no retry");return;}
  const uint16_t bm=calendar_word(edit.f*98u+96u);
  if(!edit_block_matches(now)||bm>255u||(!edit.occupancy_change&&bm!=edit.bitmap)||
     (edit.occupancy_change&&!edit_xtr_occupancy()&&bm!=edit_derived_bitmap(edit.f,edit.slot,edit.partial))){
   edit_fail("controller bitmap/record mismatch; inspect panel; no retry");return;
  }
  edit.bitmap=bm;++edit.done;
  if(edit.partial!=edit.target){if(!edit_next_page(now))edit_fail("partial change; cannot prepare next page; restore on panel");return;}
  if(edit_xtr_occupancy()){
   if(!calendar_empty(edit.target)&&!(bm&(1u<<edit.slot))){
    edit_fail("XTR record exact but controller did not program slot; inspect panel");return;
   }
   edit.state=edit.restoring?edit_restored:edit_confirmed;
   edit.why=calendar_empty(edit.target)?((bm&(1u<<edit.slot))?
     "XTR record empty; controller reserves slot; all other records unchanged":
     "XTR record empty; bit cleared; all other records unchanged"):
     "XTR exact record and programmed bit confirmed; all other records unchanged";
   return;
  }
  if(bm!=edit.expected_bitmap){edit_fail("final bitmap mismatch; inspect panel");return;}
  edit.state=edit.restoring?edit_restored:edit_confirmed;edit.why=edit.restoring?"original restored by controller FC16":"controller FC16 matches full record and occupancy; verify panel";
 }
 // Queue only existing, exact calendar read flags. A final cross-page
 // record must be confirmed again after the last modified page, rather
 // than relying on a receipt obtained before that last delivery.
 bool edit_verify_next(){
  // Same twelve final XTR reads, using the existing four-page read budget.
  const unsigned limit=edit_xtr_occupancy()&&edit.partial==edit.target?4u:1u;
  unsigned n=0;edit.verify_bit=0u;
  for(unsigned p=calendar_first;p<calendar_first+calendar_pages&&n<limit;++p){
   const uint16_t bit=uint16_t(1u<<(p-16u));
   if(!(edit.verify_remaining&bit))continue;
   if(!n)edit.verify_page=p;
   edit.verify_remaining&=uint16_t(~bit);edit.verify_bit|=bit;++n;
  }
  if(!n)return false;
  flags[2]|=edit.verify_bit;served[2]&=uint16_t(~edit.verify_bit);edit.state=edit_verify;
  edit.why="await fresh controller record/occupancy export before continuing";return true;
 }
 void edit_readback(const Offer&o,uint32_t now){
  if(edit_pending()&&!edit_same_session()){edit_fail("calendar source changed; inspect panel; no retry");return;}
  if constexpr(calendar_edit_block_words!=calendar_edit_full_words){
   if(edit_pending()&&edit_xtr_occupancy()){edit_fail("XTR calendar geometry not compiled");return;}
  }
  if(edit.state==edit_verify&&calendar_page(o.page)){
   const uint16_t bit=uint16_t(1u<<(unsigned(o.page)-16u));
   if((edit.verify_bit&bit)&&(served[2]&bit)){
    if(o.config.qty!=calendar_page_words||
       !calendar_page_fresh(unsigned(o.page)-calendar_first,now)){
     edit_fail("calendar verification receipt invalid; inspect panel; no retry");return;
    }
    flags[2]&=uint16_t(~bit);served[2]&=uint16_t(~bit);edit.verify_bit&=uint16_t(~bit);
    if(edit.verify_bit){
     for(unsigned p=calendar_first;p<calendar_first+calendar_pages;++p)
      if(edit.verify_bit&(1u<<(p-16u))){edit.verify_page=p;break;}
    }else if(!edit_verify_next())edit_finish_page(now);
    return;
   }
  }
  if(is_atec&&edit_pending()&&edit.pulls==1u&&o.page==int(edit.page)){
   if(o.config.qty!=33u||(o.config.words!=edit.baseline&&o.config.words!=edit.desired_image()))edit_fail("Atec export changed between pulls; inspect panel; no retry");
   return;
  }
  if(edit.state!=edit_delivered||o.page!=int(edit.page))return;
  if(is_atec)edit_clear_verify(); // post-delivery page read request, if still outstanding
  bool same=o.config.qty==33u;
  for(unsigned k=0;k<33u;++k){unsigned off=(edit.page-calendar_first)*33u+k;
   if(off<392u&&(off%98u==97u||(edit.occupancy_change&&off==edit.f*98u+96u)))continue;
   // The reference controller owns the opaque four-word calendar tail.
   // Preserve it on TX; it is not part of record/occupancy confirmation.
   if(edit_xtr_occupancy()&&off>=392u)continue;
   if(o.config.words[k]!=edit.desired_word(k))same=false;}
  if(!same){edit_fail("controller FC16 mismatch / inspect panel; no retry");return;}
  const unsigned off=edit.f*98u+edit.slot*12u;
  for(unsigned k=0;k<12u;++k)if(calendar_first+(off+k)/33u==edit.page){
   edit.partial[k]=edit.target[k];
   if constexpr(calendar_edit_block_words==calendar_edit_full_words){
    if(edit_xtr_occupancy())edit.block[off+k]=edit.target[k];
   }
  }
  const unsigned bp=calendar_first+(edit.f*98u+96u)/33u;
  const auto bit=[](unsigned page){return uint16_t(1u<<(page-16u));};
  // Legacy/ATEC retain their existing one-page, occupancy-read behaviour.
  // Modern iTec also confirms unchanged validity independently of content.
  edit.verify_remaining=bit(bp);
  if(!is_atec&&!legacy_profile()&&edit.partial==edit.target){
   edit.verify_remaining|=bit(calendar_first+off/33u);
   edit.verify_remaining|=bit(calendar_first+(off+11u)/33u);
  }
  edit.verify_remaining&=uint16_t(~bit(edit.page)); // this export just committed
  if(edit_xtr_occupancy()&&edit.partial==edit.target){
   // Reference CAL26 requires a new CAL12 read after the last write.
   // Reuse the existing sequential exact readback, not a second scheduler.
   edit.verify_remaining=0;
   for(unsigned page=calendar_first;page<calendar_first+calendar_pages;++page)
    edit.verify_remaining|=bit(page);
   edit.began=now; // final read-only verification, no more write pages
  }
  if(!edit_verify_next())edit_finish_page(now);
 }
 std::string edit_status()const{
  if(calendar_deferred.reason)return calendar_deferred.reason;
  if(user_pending()&&ongoing&&!write_mode)return "BUSY / shared User or Service transaction; calendar staging preserved";
  if(!edit_profile())return "Unavailable - use XTR editor or unsupported profile / discovery";
  if(edit.state!=edit_idle&&(!active()||!edit_same_session()))return "Historical calendar edit / session ended or source retired; inspect panel; reload required";
  const char *states[]={"IDLE","STAGED","QUEUED","SIGNALLED","DELIVERED / not confirmed","CONFIRMED","INCONCLUSIVE / HELD","RESTORED","VERIFY BITMAP","ATEC GAP"};
  char b[240];std::snprintf(b,sizeof(b),"%s | F%u slot %u | pages %u/%u | %s",states[edit.state],edit.f+1u,edit.slot+1u,edit.done,edit.total,edit.why);
  if(edit.state==edit_verify&&edit_xtr_occupancy()&&edit.partial==edit.target)
   return std::string(b)+" | verification "+std::to_string(calendar_pages-unsigned(__builtin_popcount(unsigned(edit.verify_bit|edit.verify_remaining))))+"/12";
  return b;
 }
 bool config_read_allowed(const Offer&o,uint16_t a,uint16_t c,uint32_t now)const{
  // During a read-only refresh, an already qualified same-session image may still
  // answer an exact pull until its original TTL. A refresh never renews its stamp.
  const bool continuous=ongoing&&qualified_once&&!write_mode;
  if(!active()||phase<exporting||!fw_seen||!product_seen||((resync_active||resync_pending)&&!continuous)||write.pending()||o.kind!=config_read||!config_scope(a,c)||!c||c>max_config_words||!::thermia_clean::read_transaction::WireMatch::read_reply(o.bytes.data(),o.len,c))return false;
  if(continuous&&!::thermia_clean::SessionPolicy::transport_receipts_fresh(now,last_runtime,last_service,60000u,30000u))return false;
  const int i=cm930_transport::page_index(a,c,is_atec);if(o.page!=i||!config_image_fresh(i,c,now))return false;
  const auto &p=config_images[i];
  // Atec top-up at 1060 is a command, never replay a nonzero command as a normal read.
  if(is_atec&&a==1040&&p.words[20]!=0)return false;
  if(!is_atec&&a==1070&&p.words[2]!=0)return false;
  for(unsigned j=0;j<c;++j)if(cm930_universal::be(o.bytes.data()+3+2*j)!=p.words[j])return false;
  return true;
 }
 bool arm_write(uint32_t now,int delta){return write_mode&&is_atec&&(version==220||version==310)&&cm930_transport::eligible_atec(version,model)&&phase==transport&&fw_seen&&product_seen&&!resync_active&&!resync_pending&&!alarm_request_ms&&!edit_pending()&&!user_pending()&&uint32_t(now-started)<=130000u&&tx<=175u&&arm_write_image(now,delta);}
 bool arm_write_image(uint32_t now,int delta){
  if constexpr (!::thermia_clean::native_build_policy::user_parameter_control) return false;if(!write.arm(now,delta))return false;config_images[0].stamp=0;return true;}
 bool setting_allowed(const Offer&o)const{
  if(!active()||phase!=transport||!fw_seen||!product_seen||!write_mode||!is_atec||!write.can_pull()||o.kind!=setting||o.len!=31||o.bytes[0]!=15||o.bytes[1]!=3||o.bytes[2]!=26)return false;
  for(unsigned i=0;i<cm930_atec_write::qty;++i)if(cm930_universal::be(o.bytes.data()+3+2*i)!=write.desired[i])return false;
  return true;
 }
 bool legacy_profile()const{return !is_atec&&eligible_legacy(version,model);}
 bool legacy_write_offer_allowed(const Offer&o,uint16_t a,uint16_t c,uint32_t now)const{
   if(!legacy_profile())return true;
   if(o.kind==setting)return false;
   if(o.kind==calendar_edit_page)return edit.total==1u&&!edit.occupancy_change&&edit_page_allowed(o,a,c,now);
   if(o.kind==user_edit_page)return user_profile(user.key)&&user_page_allowed(o,a,c,now);
   if(o.kind==mailbox){
    if(o.len!=17u||!mailbox_allowed(o,now))return false;
    const bool writing=cm930_universal::be(o.bytes.data()+3)||cm930_universal::be(o.bytes.data()+5);
    return !writing||(user_profile(user.key)&&user_signal()!=0u&&user_live(now))||
      (edit.total==1u&&!edit.occupancy_change&&edit_signal()!=0u&&edit_live(now));
   }
   return true;
 }
 bool matches_version(uint16_t raw)const{return is_atec?cm930_transport::version_matches(raw,version,hint):raw==version;}
 unsigned product_index()const{return cm930_transport::product_index(is_atec);}
 bool mailbox_allowed(const Offer&o,uint32_t now=0u)const{
  if(o.len!=17||o.kind!=mailbox||o.bytes[0]!=15||o.bytes[1]!=3||o.bytes[2]!=12)return false;
  auto expected=flags;
  if(alarm_request_ms){
   if(write_mode||write.pending()||edit_pending()||user_pending()||resync_active||resync_pending||flags[0]||flags[1]||flags[2]||flags[3])return false;
   if(!is_atec)expected[4]=uint16_t(1u<<7); // defer other runtime requests until alarm completes
  }
  if(write_mode&&is_atec&&phase==transport&&fw_seen&&product_seen&&!resync_active&&!resync_pending)expected[1]=write.signal();
  if(o.join)return false;
  const uint16_t sig=edit_signal();
  if(sig){if(!now||!edit_live(now)||uint32_t(now-edit.began)>=35000u)return false;expected[0]=sig;if(!is_atec)expected[2]|=sig;}
  const uint16_t us=user_signal();
  if(us){if(!now||sig||!user_live(now))return false;user_mailbox(expected,now);}
  if((expected[0]&&expected[0]!=sig&&!(us&&user_signal_word()==0u&&expected[0]==us))||
     (expected[1]&&(!write_mode||!is_atec||expected[1]!=cm930_atec_write::flag)&&!(us&&user_signal_word()==1u&&expected[1]==us)))return false;
  for(unsigned i=0;i<6;++i)if(cm930_universal::be(o.bytes.data()+3+2*i)!=expected[i])return false;
  return true;
 }
 std::array<uint16_t,6> flags{},served{};
 // Eco/iTec read-only resynchronization: at most four outstanding mapped configuration pages.
 // 31 requestable pages; the final bootstrap-only page is not required on retained rejoin.
 bool cold_completion_active()const{
  return resync_active&&!maintenance_refresh&&!rejoined&&!qualified_once&&phase==exporting;
 }
 // A committed ordinary export has already advanced the real owner to
 // exporting. This is not an alternate admission or approval path.
 bool initial_cold_export()const{
  return !is_atec&&used&&started&&source_floor&&phase==exporting&&
         !rejoined&&!qualified_once&&!maintenance_refresh&&!peer;
 }
 // OEM INFO/runtime requests may be satisfied by unsolicited exports.
 // After the autonomous tail and first mailbox, request only missing
 // prerequisites for the existing completion planner. No new cache or
 // receipt authority, no request for the non-requestable bootstrap tail.
 void reconcile_cold_prerequisites(uint32_t now,bool enabled){
  if(!enabled||!initial_cold_export()||!ongoing||!oem_config_profile()||
     !mailboxes||!(page_mask&ReadPolicy::bit(31))||resync_active||resync_pending||resync_started||
     write_mode||write.pending()||edit_pending()||user_pending()||alarm_request_ms||
     flags[0]||flags[1]||!last_service||uint32_t(now-last_service)>30000u||
     uint32_t(now-started)>=180000u||tx>=200u)return;
  // The existing exact product page is requestable. If its owned receipt
  // exists but identity is absent/contradictory, do not manufacture identity
  // or indefinitely request the same image.
  if(!product_seen&&!(page_mask&ReadPolicy::bit(15)))flags[3]|=uint16_t(1u<<15);
  // OEM selector geometry: required runtime pages in existing catalog order;
  // the alarm group occupies the gap between runtime groups 6 and 8.
  // Qualification and cold prerequisite planning share the same mask.
  // Iterate only existing requestable runtime selectors, not history.
  // Use the selected XTR contract in both lanes; other models retain
  // their existing masks. A candidate still requires actual receipts.
  const auto missing=runtime_required_mask()&~page_mask;
  for(unsigned i=0;i<9u;++i){
   if(missing&ReadPolicy::bit(cm930_transport::config_n+i))
    flags[4]|=uint16_t(1u<<(i<7u?i:i+1u));
  }
 }
 // Only after the controller's original export terminator, exact identity,
 // runtime and mailbox receipts. The existing cold admission is unchanged.
 // Reuse the retained group machinery and deadlines, but never mark rejoined.
 bool begin_oem_cold_completion(uint32_t now,bool enabled){
  if(!enabled||is_atec||!oem_config_profile()||!used||!ongoing||phase!=exporting||
     qualified_once||rejoined||peer||!started||!source_floor||!fw_seen||!product_seen||
     !mailboxes||!runtime_ready()||config_ready()||!(page_mask&ReadPolicy::bit(31))||
     resync_active||resync_pending||resync_started||maintenance_refresh||
     write_mode||write.pending()||edit_pending()||user_pending()||alarm_request_ms||
     flags[0]||flags[1]||flags[2]||flags[3]||
     uint32_t(now-started)>=180000u||tx>=200u||
     !::thermia_clean::SessionPolicy::transport_receipts_fresh(now,last_runtime,last_service,60000u,30000u))return false;
  const auto plan=oem_config_demand(now);
  if(!plan.identity||!ReadPolicy::cold_completion_group(page_mask,xt_profile(),xt_observed_config,plan,version))return false;
  resync_started=now?now:1u;resync_active=true;
  modern_next_group(now);
  return resync_active;
 }
 void modern_next_group(uint32_t now=0u){
  if(is_atec||!resync_active)return;
  const bool cold=cold_completion_active();
  // XT may satisfy its existing partial cold contract with a different
  // spontaneous committed export. Retire only cold-owned group intents
  // once the original contract is met, even if a mailbox was already sent.
  // Never credit the unreceived page or relax the qualification predicate.
  if(cold&&config_ready()){
   flags[2]=flags[3]=0;served[2]=served[3]=0;
  }
  if(flags[2]||flags[3])return;
  const uint64_t scope=maintenance_refresh?refresh_scope:(full_config_mask()|refresh_scope);
  // Only the candidate cold lane uses dynamic priority. Retained and
  // maintenance keep their existing exact group selection.
  uint64_t group=0;
  if(cold){
   const auto plan=oem_config_demand(now);
   if(!plan.identity){stop("cold completion identity lost");return;}
   group=ReadPolicy::cold_completion_group(page_mask,xt_profile(),xt_observed_config,plan,version);
  }else group=ReadPolicy::next_group(scope,page_mask);
  for(unsigned i=0;i<31;++i)if(group&ReadPolicy::bit(i)){
    const unsigned word=i<16?3:2,bit=i%16;
    flags[word]|=uint16_t(1u<<bit);
  }
  if(!group){resync_active=false;if(!maintenance_refresh)refresh_scope=0;}
 }
 // U015: cache images used for FC03 have a 90s TTL. Schedule a refresh ahead of
 // expiry, not a 20-minute timer with an 18-minute stale window. Full Atec resync
 // is the captured path; modern only requests due pages in its existing <=4-bit groups.
 uint64_t refresh_allowed_mask(uint32_t now)const{
  return ReadPolicy::allowed(now,is_atec,full_config_mask(),refresh_failed_ms,page_refresh_failed_ms);
 }
 bool periodic_config_page(unsigned i)const{return ReadPolicy::periodic(i,is_atec);}
 uint64_t due_config_mask(uint32_t now)const{
  return ReadPolicy::due(now,is_atec,config_images,full_config_mask(),is_atec?0u:due_calendar_mask(now),failed_refresh_pages,retry_refresh_pages,refresh_allowed_mask(now));
 }
 // OEM data readiness begins once the existing controller identity
 // witnesses are present, including during cold/retained export. Derive
 // from the same current-source receipts rather than a second state machine.
 // Reading extended OEM fields does not grant maintenance or write authority.
 bool oem_extended_read_profile()const{
  return ::thermia_clean::native_build_policy::native_transport&&itec_commands()&&
    ::thermia_clean::model_build::foreign_allowed(version,model);
 }
 bool oem_config_profile()const{return oem_extended_read_profile();}
 bool oem_xtr_config_profile()const{
  return oem_config_profile()&&::thermia_clean::universal::Registry::xtr_model(version,model);
 }
 ::thermia_clean::parameter_registry::OemConfigDemand oem_config_demand(uint32_t now,uint32_t maximum_age=0u)const{
  using namespace ::thermia_clean::parameter_registry;
  OemConfigDemand plan{};
  if(!oem_config_profile()||!ongoing||write_mode||!active()||phase<exporting||
     !fw_seen||!product_seen||peer||!source_floor||
     (phase==transport&&!transport_session(now)))return plan;
  return cm930_decode::derive_itec_config_demand(version,model,legacy_profile(),oem_xtr_config_profile(),
    full_config_mask(),[&](uint16_t address,uint16_t& value,bool primary){
      return read_owned_config(address,now,value,maximum_age,primary);
    });
 }
 // Reuse the same committed-image reader and exact identity gate as the
 // dynamic demand. The OEM configuration subset does not qualify transport,
 // confer write permission or assert that runtime/alarm data is complete.
 ReadPolicy::OemParameterConfigCoverage oem_parameter_config_coverage(uint32_t now,
     const ::thermia_clean::parameter_registry::OemConfigDemand& plan)const{
  return ReadPolicy::oem_parameter_config_coverage(plan.identity?version:0u,[&](uint16_t address){
    uint16_t ignored=0;return read_owned_config(address,now,ignored);
  });
 }
 // Explicit one-shot test uses the same demand as periodic maintenance.
 // Existing non-XTR one-shot retains its previous fallback; XTR is targeted only.
 uint64_t oem_service_refresh_scope(uint32_t now)const{
  if(!transport_session(now))return 0;
  const auto plan=oem_config_demand(now);
  return plan.next_scope(full_config_mask()&refresh_allowed_mask(now)&ReadPolicy::requestable);
 }
 // Additional targeted maintenance uses admitted current-source receipts.
 // Once the existing slow sweep deadline is reached, the opt-in scheduler
 // may also request overdue pages outside the OEM priority union, in groups
 // of at most four. The legacy sweep and explicit one-shot stay unchanged.
 uint64_t oem_periodic_refresh_scope(uint32_t now,bool full_oem=true,bool general_fallback=false)const{
  if(!transport_session(now)||!oem_config_profile())return 0;
  const auto permitted=full_config_mask()&refresh_allowed_mask(now)&ReadPolicy::requestable;
  uint64_t overdue=0;
  for(unsigned i=0;i<31u;++i){
   const auto bit=ReadPolicy::bit(i);
   if(!(permitted&bit))continue;
   const auto im=config_images[i];const auto& pg=cm930_transport::pages()[i];
   // A valid shorter image missing a word is not a reason to request the
   // same healthy page on every tick. Invalid nonempty geometry is held.
   if(im.qty&&cm930_transport::page_index(pg.address,im.qty,is_atec)!=int(i))continue;
   const uint32_t ttl=calendar_page(i)?uint32_t(calendar_ttl):
     periodic_config_page(i)?uint32_t(config_ttl):uint32_t(full_refresh_age);
   if(!owned_config_image_fresh(int(i),im.qty,now,ttl))overdue|=bit;
  }
  if(!overdue)return 0;
  const auto plan=oem_config_demand(now,full_refresh_age);
  // One bounded transaction of at most four pages. After acknowledged
  // receipts, a later normal scheduler tick derives demand anew.
  if(full_oem){
   const auto group=ReadPolicy::oem_periodic_group(permitted,overdue,plan,version);
   if(group||!general_fallback||!plan.identity||!ReadPolicy::oem_startup_packages(version).all)return group;
   // A historic last_config_refresh remains a sweep timestamp, not a
   // fabricated fresh full snapshot. Recompute the actual remaining due
   // pages on subsequent ticks; a held page cannot block other candidates.
   return ReadPolicy::next_group(permitted&overdue&~plan.excluded,0u);
  }
  return ReadPolicy::next_group(plan.periodic_scope(permitted,overdue),0u);
 }
 bool request_oem_service_refresh(uint32_t now){
  // Preserve the scope of the existing explicitly initiated test. No
  // silent expansion of its physical requests by the new periodic candidate.
  const auto targeted=oem_periodic_refresh_scope(now,false);
  const auto scope=targeted?targeted:(oem_xtr_config_profile()?0u:oem_service_refresh_scope(now));
  if(!scope||!begin_refresh(now,scope,false))return false;
  if(targeted)refresh_result="OEM targeted periodic candidate / one-shot pending";
  return true;
 }
 // Explicit one-group experiment for the expanded periodic planner.
 // The usual scheduler remains responsible for alarm/User/calendar/retry
 // work. Do not start a parallel lane or arm the automatic candidate.
 uint64_t request_oem_periodic_trial(uint32_t now){
  if(is_atec||!source_floor||!last_service||uint32_t(now-last_service)>=10000u||
     !edit_alarm_stamp||uint32_t(now-edit_alarm_stamp)>=alarm_refresh_age||
     alarm_request_ms||due_config_mask(now))return 0u;
  const bool full_due=last_config_refresh&&uint32_t(now-last_config_refresh)>=full_refresh_age;
  const uint64_t scope=oem_periodic_refresh_scope(now,true,full_due);
  if(!scope||ReadPolicy::count(scope,31u)>4u||!begin_refresh(now,scope,false))return 0u;
  refresh_result="OEM dynamic one-group trial / pending";
  return refresh_scope;
 }
 bool begin_refresh(uint32_t now,uint64_t mask,bool all){
  if(!maintenance_refresh&&!edit_pending()&&transport_session(now))
   for(unsigned f=0;f<CalendarLayout::functions;++f)capture_calendar_display(f,now);
  return ::thermia_clean::read_transaction::MaintenanceCoordinator::begin<Policy,cm930_transport>(*this,now,mask,all,transport);
 }
 // Only maintenance may time out without revoking the session. Initial/retained
 // qualification still requires fresh evidence and retains its original deadlines.
 void finish_refresh(uint32_t now,bool timeout){
  ::thermia_clean::read_transaction::MaintenanceCoordinator::finish<Policy,cm930_transport>(*this,now,timeout,max_config_words);
 }
 // All native configuration readers consume the same committed controller
 // image. Passive observations remain useful for runtime telemetry, but
 // cannot substitute a missing/failed/old-session configuration receipt.
 int config_display_index(uint16_t reg)const{
  for(unsigned i=0;i<cm930_transport::config_n;++i){
   const auto& q=cm930_transport::pages()[i];
   const unsigned qty=is_atec&&q.alt?q.alt:q.count;
   if(reg>=q.address&&uint32_t(reg)<uint32_t(q.address)+qty)return int(i);
  }
  return -1;
 }
 // Reuse the exact read TTL and source-qualified image check for reporting.
 // Coverage is over requestable pages, not the bootstrap-only terminator;
 // a complete page is not proof of every OEM word or of write permission.
 uint32_t owned_config_ttl(unsigned i)const{
  return calendar_page(int(i))?uint32_t(calendar_ttl):periodic_config_page(i)?uint32_t(config_ttl):3600000u;
 }
 struct CurrentConfigCoverage {uint64_t required=0,fresh=0;};
 // The default remains the strict receipt ledger. HA may explicitly ask
 // for still-current presentation images while a receipt is withdrawn.
 CurrentConfigCoverage current_config_coverage(uint32_t now,bool display=false)const{
  CurrentConfigCoverage c{};c.required=full_config_mask()&ReadPolicy::requestable;
  if(!transport_session(now))return c;
  for(unsigned i=0;i<cm930_transport::config_n;++i){
   const auto bit=ReadPolicy::bit(i);if(!(c.required&bit))continue;
   const auto& im=config_images[i];
   if(im.qty&&owned_config_image_fresh(int(i),im.qty,now,owned_config_ttl(i),display))c.fresh|=bit;
  }
  return c;
 }
 // Diagnostic projection only: a delivered edit withdraws its own page
 // until authoritative controller export. Keep the actual failed/receipt
 // ledger unchanged; an unrelated failure must never become "pending".
 uint64_t pending_semantic_readback_mask(uint32_t now)const{
  if(!transport_session(now))return 0;
  uint64_t pending=0;
  if((user.state==user_delivered||user.state==user_gap)&&user_same_session()&&user.page<cm930_transport::config_n)
   pending|=ReadPolicy::bit(user.page);
  if((edit.state==edit_delivered||edit.state==edit_gap||edit.state==edit_verify)&&edit_same_session()&&edit.page<cm930_transport::config_n)
   pending|=ReadPolicy::bit(edit.page);
  return pending&failed_refresh_pages&~page_mask;
 }
 bool read_owned_config(uint16_t reg,uint32_t now,uint16_t& out,uint32_t age=0,bool primary=false,bool display=false)const{
  const int i=config_display_index(reg);
  if(i<0)return false;
  const auto& q=cm930_transport::pages()[i];const auto& im=config_images[i];
  const uint32_t ttl=owned_config_ttl(unsigned(i));
  const bool geometry=(!primary||im.qty==q.count)&&
      cm930_transport::page_index(q.address,im.qty,is_atec)==i;
  if(display&&geometry&&reg>=q.address&&uint32_t(reg-q.address)<im.qty&&
     uint32_t(reg-q.address)<im.words.size()&&display_scalar_stamp(unsigned(i),now,ttl)&&
     (!age||::thermia_clean::read_transaction::RegisterReceipt::fresh(user.stamp,now,age))){
   out=im.words[reg-q.address];return true;
  }
  return ::thermia_clean::read_transaction::MaskedRegisterView{
    im,display?display_config_receipts(now):page_mask,failed_refresh_pages,uint64_t(1)<<i,source_floor}.read(
      q.address,reg,now,ttl,age,geometry,out);
 }
 bool display_register_available(uint16_t reg,uint32_t now,bool hold=false)const{
  if(!is_atec&&(reg==2008u||reg==2063u))
   return ::thermia_clean::universal::oem_itec_distribution_present(
    [&](uint16_t address,uint16_t& out){return read_owned_config(address,now,out,0u,false,hold);},reg==2063u);
  uint16_t ignored=0;
  return config_display_index(reg)<0||read_owned_config(reg,now,ignored,0u,false,hold);
 }
 // Non-owning input to the existing shared decoder; no copied words, new
 // cache, timestamps or qualification state.
 struct DisplaySource {
  const Policy& policy;
  const cm930_decode::Cache& observed;
  bool hold=false;
  bool get(uint16_t reg,uint32_t now,uint16_t& out)const{
   if(reg>=2000u)return policy.display_register_available(reg,now,hold)&&observed.get(reg,now,out);
   return policy.read_owned_config(reg,now,out,0u,false,hold)&&uint32_t(now-stamp_at(reg))<3600000u;
  }
  uint32_t stamp_at(uint16_t reg)const{
   if(reg>=2000u)return observed.stamp_at(reg);
   const int i=policy.config_display_index(reg);
   if(i<0)return 0u;
   return hold&&!policy.config_images[i].stamp&&policy.user.page==unsigned(i)&&
     policy.user_pending()&&policy.user_same_session()&&
     (policy.user.state==user_delivered||policy.user.state==user_gap)?
     policy.user.stamp:policy.config_images[i].stamp;
  }
  unsigned has(uint16_t start,uint16_t qty,uint32_t now)const{
   if(start>=2000u)return observed.has(start,qty,now);
   const int i=policy.config_display_index(start);uint16_t ignored=0;
   return i>=0&&qty&&cm930_transport::pages()[i].address==start&&
     policy.config_images[i].qty==qty&&get(start,now,ignored)&&get(uint16_t(start+qty-1u),now,ignored);
  }
 };
 bool xtr_read_identity(const cm930_decode::Words& w,const cm930_decode::Stamps& s,
                        uint32_t now,uint32_t bus,uint16_t panel_hint)const{
  return !is_atec&&ongoing&&qualified_once&&phase==transport&&fw_seen&&product_seen&&!peer&&
    ::thermia_clean::universal::Registry::xtr_model(version,model)&&w[0]==version&&
    cm930_decode::qualified_version(w,s,now,bus,panel_hint)==version&&
    cm930_universal::recent(s[1],now,3600000u)&&w[1]==model;
 }
 // Runtime observations and committed configuration remain distinct sources.
 bool xtr_runtime_page_current(const cm930_decode::Cache& observed,uint16_t start,uint16_t count,
                               uint32_t now,uint32_t ttl)const{
  const int page=cm930_transport::page_index(start,count,false);
  const uint32_t stamp=observed.stamp_at(start);
  using R=::thermia_clean::read_transaction::RegisterReceipt;
  if(page<0||!(page_mask&(uint64_t(1)<<page))||
     !R::fresh(stamp,now,ttl)||!R::source_current(stamp,source_floor,now)||
     !observed.has(start,count,now))return false;
  return ::thermia_clean::read_lifecycle::coherent_receipt_span(count,stamp,
    [&](unsigned j){return observed.stamp_at(uint16_t(start+j));},[](unsigned){return true;});
 }
 // Existing XTR display consumers only: no read request, write or new cache.
 bool xtr_runtime_word(uint16_t reg,uint16_t& out,const cm930_decode::Cache& observed,
                       const cm930_decode::Words& w,const cm930_decode::Stamps& s,
                       uint32_t now,uint32_t bus,uint16_t panel_hint,uint32_t ttl=90000u)const{
  if(!ttl||!xtr_read_identity(w,s,now,bus,panel_hint))return false;
  uint16_t start=0,count=0;
  if(reg>=2000u&&reg<2019u){start=2000u;count=19u;}
  else if(reg>=2020u&&reg<2037u){start=2020u;count=17u;}
  else if(reg>=2060u&&reg<2078u){start=2060u;count=18u;}
  else if(reg>=2080u&&reg<2098u){start=2080u;count=18u;}
  else if(reg>=2120u&&reg<2143u){start=2120u;count=23u;}
  else if(reg>=2148u&&reg<2152u){start=2148u;count=4u;}
  else if(reg>=2160u&&reg<2177u){start=2160u;count=17u;}
  else return false;
  if(start==2080u&&cm930_universal::observed_no_outdoor(w,s,now,bus))return false;
  return xtr_runtime_page_current(observed,start,count,now,ttl)&&observed.get(reg,now,out);
 }
 bool xtr_config_word(uint16_t reg,uint16_t& out,uint32_t age,
                      const cm930_decode::Words& w,const cm930_decode::Stamps& s,
                      uint32_t now,uint32_t bus,uint16_t panel_hint,bool display=false)const{
  return age&&xtr_read_identity(w,s,now,bus,panel_hint)&&calendar_session(now)&&
    read_owned_config(reg,now,out,age,true,display);
 }
 static bool xtr_hydraulic_key(cm930_decode::Key key){
  return key==cm930_decode::return_temp||key==cm930_decode::sys_supply;
 }
 static bool xtr_activity_key(cm930_decode::Key key){
  using D=cm930_decode;
  return key==D::heat_active||key==D::dhw_active||key==D::dhw_topup_active||
    key==D::defrost_building||key==D::defrost_dhw||key==D::cooling_active||
    key==D::heating_queued||key==D::dhw_queued||key==D::cooling_queued||
    key==D::pool_heat_active||key==D::outdoor_stop_active||key==D::concrete_drying_active||
    key==D::pool_queued||key==D::concrete_drying_queued;
 }
 static bool xtr_counter_key(cm930_decode::Key key){
  using D=cm930_decode;
  return key==D::compressor_hours||key==D::heating_hours||key==D::cooling_hours||
    key==D::dhw_hours||key==D::aux1_hours||key==D::aux2_hours||
    key==D::aux3_hours||key==D::external_aux_hours||key==D::defrost_count;
 }
 float display_value(cm930_decode::Key key,const cm930_decode::Cache& observed,
                     const cm930_decode::Words& w,const cm930_decode::Stamps& s,
                     uint32_t now,uint32_t bus,uint16_t hint,bool hold=false)const{
  if(!active()||!ongoing||!qualified_once)return NAN;
  if(cm930_decode::eco5_optimum_key(key)&&
     (!oem_extended_read_profile()||write_mode||phase!=transport||!calendar_session(now)||
      !::thermia_clean::parameter_registry::eco5_optimum_profile(version,model)||
      w[0]!=version||w[1]!=model))return NAN;
  if(cm930_decode::extended_itec_key(key)){
   if(!oem_extended_read_profile()||write_mode||phase!=transport||!calendar_session(now)||w[0]!=version||
      w[1]!=model||!cm930_universal::recent(s[1],now,3600000u))return NAN;
   const int profile=cm930_decode::index(version);
   if(profile!=0&&profile!=2)return NAN;
   const auto& f=cm930_decode::descriptors()[key].fields[profile];
   if(f.reg>=2000u){
    bool current=false;
    for(unsigned i=cm930_transport::config_n;i<cm930_transport::config_n+cm930_transport::runtime_n;++i){
     const auto& pg=cm930_transport::pages()[i];
     if(f.reg>=pg.address&&uint32_t(f.reg)<uint32_t(pg.address)+pg.count){
      current=xtr_runtime_page_current(observed,pg.address,pg.count,now,90000u);break;
     }
    }
    if(!current)return NAN;
   }
  }
  // XTR native relay/ODU/activity/counter presentation uses the existing observed controller image.
  // A prior own runtime receipt establishes session coverage, not an ACK of
  // every subsequent observed sample. Require one current coherent page.
  const bool xtr_relay_key=key>=cm930_decode::aux_stage1_output&&key<=cm930_decode::aux_potential_free_output;
  const bool xtr_odu_key=key==cm930_decode::itec_odu_setpoint||key==cm930_decode::itec_odu_limit_ratio||
    key==cm930_decode::itec_odu_flow_detected||key==cm930_decode::itec_odu_fourway_status||
    key==cm930_decode::itec_odu_refrigerant_code||key==cm930_decode::itec_odu_split_code;
  const bool xtr_activity=xtr_activity_key(key),xtr_counter=xtr_counter_key(key),xtr_hydraulic=xtr_hydraulic_key(key);
  if((xtr_relay_key||xtr_odu_key||xtr_activity||xtr_counter||xtr_hydraulic)&&::thermia_clean::universal::Registry::xtr_model(version,model)){
   const uint16_t start=(xtr_relay_key||xtr_hydraulic)?2000u:xtr_odu_key?2080u:xtr_activity?2148u:2160u;
   const uint16_t count=(xtr_relay_key||xtr_hydraulic)?19u:xtr_odu_key?18u:xtr_activity?4u:17u;
   // Preserve the relay's 60s bound; use the existing 90s observed-runtime TTL otherwise.
   const uint32_t ttl=xtr_relay_key?60000u:90000u;
   if(!xtr_read_identity(w,s,now,bus,hint)||
      !xtr_runtime_page_current(observed,start,count,now,ttl))return NAN;
  }
  return cm930_decode::value(key,DisplaySource{*this,observed,hold},w,s,now,bus,hint);
 }
 bool request_alarm(uint32_t now){
  using namespace ::thermia_clean::read_transaction;
  if(!ongoing||!transport_session(now)||!ConfigurationTransactionGate::idle(*this,ConfigurationLane::maintenance)||
    (alarm_failed_ms&&uint32_t(now-alarm_failed_ms)<refresh_backoff))return false;
  alarm_request_ms=now?now:1u;flags[4]|=uint16_t(1u<<7);served[4]&=uint16_t(~(1u<<7));return true;
 }
 void cancel_alarm_request(){
  if(!alarm_request_ms)return;
  alarm_request_ms=0;flags[4]&=uint16_t(~(1u<<7));served[4]&=uint16_t(~(1u<<7));
 }
 void finish_alarm(uint32_t now,bool timeout){
  if(!alarm_request_ms){if(!timeout)alarm_failed_ms=0;return;}
  cancel_alarm_request();
  if(timeout){alarm_failed_ms=now?now:1u;edit_alarm_stamp=0;edit_alarm_clear=false;}
  else alarm_failed_ms=0;
 }
 std::array<uint8_t,max_reply> echo{};size_t echo_len=0;bool echo_consumed=false;
 bool active()const{return phase>=waiting&&phase<=transport;}
 // U037: one authorization boundary for every Universal profile. No reference replay fallback.
 // The local provider performs authorization; this function only transports its result.
 using ApprovalProvider=bool (*)(const uint8_t*,uint8_t*);
 bool approval_ready(uint32_t now,bool isolated)const{
  return phase==waiting&&!peer&&isolated&&witness&&uint32_t(now-witness)<=10000u;
 }
 bool build_private_approval(const uint8_t* req,size_t n,uint32_t now,bool isolated,
                             bool enabled,ApprovalProvider provider,std::array<uint8_t,21>&out)const{
  out.fill(0);
  if(!enabled||!provider||!Lifecycle::private_provider_model_supported(version,model)||!approval_ready(now,isolated)||!req||!challenge(req,n)||!crc_ok(req,n))return false;
  std::array<uint8_t,16> response{};
  if(!provider(req+11,response.data()))return false;
  out[0]=15;out[1]=23;out[2]=16;
  std::copy(response.begin(),response.end(),out.begin()+3);
  seal(out.data(),out.size());return true;
 }
 void stop(const char*r){
  Lifecycle::foreign_stop(*this,r,stopped);
 }
 bool arm(uint32_t now,uint16_t v,uint16_t m,uint32_t rs,uint32_t dr,uint32_t am,uint32_t sh,bool target_atec=false,uint16_t panel_hint=0,bool rejoin=false,bool retained_alarm_trial=false){
  if(Lifecycle::entry(!used,
       ::thermia_clean::model_build::foreign_allowed(v,m)&&!peer&&
       (target_atec?cm930_transport::eligible_atec(v,m):(eligible(v,m)||eligible_legacy(v,m)))&&!sh,
       ::thermia_clean::SessionPolicy::passive_listen_ready(now,first_rx,rx_seen))
      !=Lifecycle::EntryDecision::ready)return false;
  const bool retained=retained_alarm_trial&&rejoin&&!target_atec&&Lifecycle::xtr_native_contract(v,m)&&!am&&!sh&&!challenge_seen;
  // Same clean observation window as the passive reference admission.
  // Never inherit a stale window, another source, or changed RX counters.
  const bool carry=retained&&phase==off&&!alarm_entry.in_progress()&&
    alarm_entry.window&&uint32_t(now-alarm_entry.window)<30000u&&
    rx_seen&&uint32_t(now-rx_seen)<2000u&&
    ::thermia_clean::SessionPolicy::integrity_unchanged(rs,resync,dr,drops,am,ambiguous,sh,shadow);
  config_images.begin_alternate_route();
  Lifecycle::foreign_arm(*this,now,v,m,rs,dr,am,sh,target_atec,panel_hint,rejoin,waiting);
  if(carry)alarm_entry.enabled=true;
  else alarm_entry.reset(now,retained);
  xtr_retained_join=false; // must earn the transport anchor again in this attempt
  return true;
 }
 void tick(uint32_t now,bool abort,uint32_t rs,uint32_t dr,uint32_t am,uint32_t sh,bool schedule=true){
  // Before admission, keep the same integrity baseline as the evidence.
  // Do not change stopped-session counters: recovery uses those to fence TX.
  if(phase==off){
   if(abort||peer||challenge_seen||!rx_seen||uint32_t(now-rx_seen)>=2000u||
      !::thermia_clean::SessionPolicy::integrity_unchanged(rs,resync,dr,drops,am,ambiguous,sh,shadow))
     alarm_entry.reset(now,false);
   resync=rs;drops=dr;ambiguous=am;shadow=sh;
  }
  Lifecycle::foreign_tick<cm930_transport>(*this,now,abort,rs,dr,am,sh,schedule,waiting,approval_sent,exporting,transport);
  if(schedule)service_queue_tick(now);
  if(phase==waiting&&alarm_entry.enabled&&!challenge_seen&&
     (uint32_t(now-armed)>=55000u||tx>=40u))
    stop(alarm_entry.in_progress()?"XTR retained entry expired":"XTR retained evidence timeout");
 }
 // Peer latch is maintained even while unarmed. One exact prompt self-echo is consumed at most once.
 // Optional metadata-only event trace. The active engine defers
 // logging until after the synchronous response path. No provider
 // internals or keys are logged.
 static uint32_t& cold_challenge_count(){static uint32_t count=0u;return count;}
 void trace_cold_challenge(const uint8_t*b,size_t n,uint32_t now)const{
#if defined(THERMIA_COLD_CHALLENGE_TRACE) && THERMIA_COLD_CHALLENGE_TRACE
  if(!crc_ok(b,n)||!challenge(b,n))return;
  // Preserve the existing metadata counter and recognition criteria.
  auto& count=cold_challenge_count();if(count!=0xffffffffu)++count;
  ESP_LOGW("cm930u_cold","COLD CHALLENGE RX / count=%u / t=%u / phase=%u / bytes=%u / CRC=OK",
    unsigned(count),unsigned(now),unsigned(phase),unsigned(n));
#else
  (void)b;(void)n;(void)now;
#endif
 }
 void observe(const uint8_t*b,size_t n,uint32_t now,bool trace=true){
  if(!crc_ok(b,n))return;
  if(trace)trace_cold_challenge(b,n,now);
  if((phase==off||(phase==waiting&&alarm_entry.enabled&&!alarm_entry.in_progress()))&&
     (!rx_seen||uint32_t(now-rx_seen)>=2000u))
    alarm_entry.reset(now,phase==waiting&&alarm_entry.enabled);
  // A fresh frame after a real RX gap must not revive an old passive
  // admission window. Use the existing listen freshness boundary even
  // when the gap ends between periodic recovery/admission ticks.
  if((phase==off||phase==stopped)&&
     !::thermia_clean::SessionPolicy::receipt_fresh(now,rx_seen,10000u))
   first_rx=0u;
  rx_seen=now;
  if(!first_rx)first_rx=now?now:1u;
  if(challenge(b,n)){challenge_seen=true;if(phase!=off&&phase!=waiting)stopped_challenge=true;}
  if(peer_reply(b,n)){
   if(active()&&!echo_consumed&&echo_len==n&&uint32_t(now-tx_ms)<=100u&&std::equal(b,b+n,echo.begin())){echo_consumed=true;return;}
   peer=true;peer_ms=now;if(active())stop("foreign gateway reply");return;
  }
  if(phase==off&&!used&&!peer&&!challenge_seen){
   alarm_entry.observe(b,n,now); // passive only; never credit page_mask
  }else if(phase==waiting&&alarm_entry.enabled&&!challenge_seen){
   if(!alarm_entry.observe(b,n,now)){stop("XTR retained entry geometry changed");return;}
   // No response is sent here. Only the already physically admitted
   // retained episode can turn current OEM application RX into read demand.
   activate_retained_application_demand(now);
  }
  if(phase==waiting&&allow_rejoin&&!challenge_seen){
   if(n==8&&b[0]==15&&b[1]==3&&cm930_universal::be(b+2)==0x0708&&cm930_universal::be(b+4)==6){
    if(!rejoin_poll||uint32_t(now-rejoin_poll)>=1000u){++rejoin_polls;rejoin_poll=now;}
   }
  }
  if(phase==waiting&&is_atec&&n==27&&b[0]==2&&b[1]==23&&cm930_universal::be(b+2)==0xa7f8&&(cm930_universal::be(b+4)==13||cm930_universal::be(b+4)==15)&&cm930_universal::be(b+6)==0xa80c&&cm930_universal::be(b+8)==7&&b[10]==14){
   // Atec controller-origin state, not the XTR-specific cold value predicate. Genuine approval still required.
   witness=now;
  }
  if(phase==waiting&&!is_atec&&n==27&&b[0]==2&&b[1]==23&&cm930_universal::be(b+2)==0xa7f8&&cm930_universal::be(b+4)==15&&cm930_universal::be(b+6)==0xa80c&&cm930_universal::be(b+8)==7&&b[10]==14){
   // U031: shared iTec controller-origin shape; presence, never authorization.
   // Both preparation and final owner require the genuine private provider for all Universal cold starts.
   witness=now;
  }
 }
 void identity(const cm930_universal::Words&w,const cm930_universal::Stamps&s,uint32_t now){
  if(!active())return;
  // Only observations from this explicit arm are authority. Lost provenance revokes writes.
  // Do not count past identity as current after the observer clears its stamps.
  const unsigned pi=product_index();
  bool fw_current=s[0]&&uint32_t(now-s[0])<=uint32_t(now-(source_floor?source_floor:armed))&&cm930_universal::recent(s[0],now,300000u);
  bool product_current=s[pi]&&uint32_t(now-s[pi])<=uint32_t(now-(source_floor?source_floor:armed))&&cm930_universal::recent(s[pi],now,3600000u);
  if((fw_seen&&!fw_current)||(product_seen&&!product_current)){
   // Match on_source_boundary: a retained session in its first export
   // is already an owner, even before full transport qualification.
   if(ongoing&&(qualified_once||rejoined||alarm_entry.in_progress())){stop_and_invalidate_source("controller observation reset",now);return;}
   invalidate_source(now);if(!active())return;fw_current=fw_current&&s[0]==now;product_current=product_current&&s[pi]==now;
  }
  // U022: runtime-version request bit (0864, includes 0867) is reasserted before
  // the 5-minute observational identity TTL. Never extend identity from our own TX.
  if(ongoing&&qualified_once&&!is_atec&&fw_current&&uint32_t(now-s[0])>=240000u)flags[4]|=uint16_t(1u<<8);
  // Contradictions abort even before first TX.
  if(fw_current){if(!matches_version(w[0])){stop("controller firmware mismatch");return;}fw_seen=true;}
  if(product_current){if(w[pi]!=model){stop("controller product mismatch");return;}product_seen=true;}
 }
 // OEM application event and transport admission are distinct. Read
 // demand may follow a current received ordinary export even when its
 // own ACK has not yet been sent. A physical admitted entry is mandatory.
 void activate_retained_application_demand(uint32_t now){
  auto& e=alarm_entry;
  if(phase!=waiting||!e.enabled||!e.admitted||!ongoing||!allow_rejoin||
     challenge_seen||peer||!armed||uint32_t(now-armed)>=55000u||
     write_mode||write.pending()||edit_pending()||user_pending()||
     e.application_demand||!e.application_rx_current(now))return;
  e.application_demand=true;
  flags=AlarmEntry::info_flags(e.info_mask);
 }
 // Rechecked at the actual shared UART owner, before any physical TX.
 bool retained_offer_current(const Offer& o)const {
  const auto& e=alarm_entry;
  return o.retained_alarm!=AlarmAction::none&&phase==waiting&&e.enabled&&
    e.request_fc&&o.retained_request&&o.retained_request==e.request_seq&&
    o.retained_request!=e.served_seq;
 }
 // Explicit exact-XTR retained trial. The initial admission conditions
 // are unchanged; after admission, known controller exports are handled
 // by geometry and current receipts, not an expected page order.
 Offer prepare_retained_alarm(const uint8_t*b,size_t n,uint32_t now,bool isolated){
  Offer o;
  auto& e=alarm_entry;
  if(!e.enabled||!ongoing||!allow_rejoin||challenge_seen||peer||phase!=waiting||
     !isolated||!armed||uint32_t(now-armed)>=55000u||tx>=40u||
     !e.controller||uint32_t(now-e.controller)>5000u||
     write_mode||write.pending()||edit_pending()||user_pending()||
     !e.request_current(b,n,now))return o;
  if(b[1]==3u&&n==8u&&cm930_universal::be(b+2)==0x0708u&&
     cm930_universal::be(b+4)==6u){
   const bool idle=e.idle_poll_ready()&&flags==std::array<uint16_t,6>{};
   const bool info=e.info_anchor()&&e.polls<13u;
   if(!idle&&!info)return o;
   o.kind=mailbox;o.len=17u;o.retained_alarm=idle?AlarmAction::idle_poll:AlarmAction::info_poll;
   o.retained_request=e.request_seq;
   ::thermia_clean::read_transaction::WireMatch::encode_read_reply(o.bytes.data(),6u,flags,crc);
   return o;
  }
  if(b[1]!=16u||n<9u)return o;
  const uint16_t a=cm930_universal::be(b+2),q=cm930_universal::be(b+4);
  const int page=cm930_transport::page_index(a,q,false);
  const uint64_t bit=AlarmEntry::page_bit(page);
  if(!bit||!AlarmEntry::known_shape(a,q)||
     !::thermia_clean::read_transaction::exact_export_shape(q,b[6],n))return o;
  if(a==0x085fu){
   // Same two locally verified alarm images as the reference responder.
   for(unsigned j=0;j<5u;++j){
    const auto v=cm930_universal::be(b+7u+2u*j);
    if(v&&(j!=2u||v!=0x0800u))return o;
   }
  }
  if(a<=1337u&&uint32_t(a)+q>1337u&&cm930_universal::be(b+7u+2u*(1337u-a))!=model){
   stop("controller product mismatch");return o;
  }
  if(a<=2151u&&uint32_t(a)+q>2151u&&cm930_universal::be(b+7u+2u*(2151u-a))!=version){
   stop("controller firmware mismatch");return o;
  }
  const auto ack_offer=[&](AlarmAction action){
   o.kind=ack;o.page=page;o.len=8u;o.retained_alarm=action;o.retained_request=e.request_seq;
   ::thermia_clean::read_transaction::WireMatch::encode_export_ack(o.bytes.data(),{a,q},crc);
  };
  if(!e.admitted){
   if(tx)return o;
   const bool initial=(e.runtime_ready(now)&&AlarmEntry::first_runtime_shape(a,q))||
     (e.normal_ready(now)&&AlarmEntry::normal_shape(a,q))||
     (e.export_ready(a,q,now)&&AlarmEntry::export_shape(a,q))||
     (e.ready(now)&&a==0x085fu&&q==5u);
   if(initial)ack_offer(AlarmAction::entry);
   return o;
  }
  // Existing C5CE transition: never infer a history receipt or complete
  // qualification from a poll. A genuine subsequent controller export
  // must still carry this transition through the physical owner.
  if(a==0x0884u&&e.continuation_ready(tx)&&product_seen){
   ack_offer(AlarmAction::continuation);return o;
  }
  // A distinct, currently observed controller request can be answered
  // again within the original time/TX budget. Receipt bits are idempotent;
  // no new owner or retransmit loop. The 1.8.48 local A/B trace showed
  // the reference answers the second controller alarm export as well.
  // Deduplicate by consumed RX event, never by register-page bitmap.
  // Alarm, buffer and history are never INFO receipts here.
  const bool receipt=e.info_anchor()&&e.polls&&
    AlarmEntry::application_shape(a,q)&&a!=0x0884u&&
    (AlarmEntry::info_bit(a,q)!=0u||page>=int(cm930_transport::config_n));
  if(receipt){
   if(page<int(cm930_transport::config_n)){
    if(q>max_config_words)return o;
    o.config.qty=q;
    ::thermia_clean::read_transaction::copy_controller_words(b,q,o.config.words.data());
   }
   ack_offer(AlarmAction::data_receipt);return o;
  }
  ack_offer(AlarmAction::data_ack);
  return o;
 }
 void commit_retained_alarm(const Offer& o,uint32_t now){
  auto& e=alarm_entry;
  if(!retained_offer_current(o)){stop("XTR retained request already served or stale");return;}
  e.served_seq=o.retained_request;
  if(o.retained_alarm==AlarmAction::idle_poll){
   if(!e.idle_poll_ready()||flags!=std::array<uint16_t,6>{}||
      o.kind!=mailbox||!mailbox_allowed(o,now)){
    stop("XTR retained idle poll out of scope");return;
   }
   ++e.idle_polls;return;
  }
  if(o.retained_alarm==AlarmAction::info_poll){
   if(!e.info_anchor()||e.polls>=13u||o.kind!=mailbox||!mailbox_allowed(o,now)){
    stop("XTR retained INFO poll out of scope");return;
   }
   ++e.polls;++mailboxes;return;
  }
  const uint16_t a=cm930_universal::be(o.bytes.data()+2),q=cm930_universal::be(o.bytes.data()+4);
  const uint64_t bit=AlarmEntry::page_bit(o.page);
  if(o.kind!=ack||o.len!=8u||!bit||!AlarmEntry::known_shape(a,q)||
     cm930_transport::page_index(a,q,false)!=o.page){
   stop("XTR retained invalid transport receipt");return;
  }
  if(o.retained_alarm==AlarmAction::entry){
   if(e.admitted||tx!=1u){stop("XTR retained duplicate entry");return;}
   e.admitted=true;e.alarm_origin=a==0x085fu;e.transport_acks|=bit;
   if(AlarmEntry::application_shape(a,q))e.application_rx=now?now:1u;
   activate_retained_application_demand(now);
   return; // physical entry is never owned application receipt
  }
  if(!e.admitted){stop("XTR retained no physical entry");return;}
  if(o.retained_alarm==AlarmAction::continuation){
   if(a!=0x0884u||!e.continuation_ready(tx-1u)||!product_seen){
    stop("XTR retained continuation not proven");return;
   }
   e.reset(now,false);
   xtr_retained_join=true;
   Lifecycle::foreign_retained_sent<Policy,cm930_transport>(*this,now,unsigned(o.page),exporting);
   return;
  }
  if(o.retained_alarm==AlarmAction::data_ack){
   // The current RX sequence was consumed above. A new valid alarm
   // request can reuse this page without earning application credit.
   e.transport_acks|=bit;
   if(AlarmEntry::application_shape(a,q))e.application_rx=now?now:1u;
   activate_retained_application_demand(now);
   return;
  }
  if(o.retained_alarm!=AlarmAction::data_receipt||!e.info_anchor()||!e.polls||
     !AlarmEntry::application_shape(a,q)||a==0x0884u||
     (o.page<int(cm930_transport::config_n)&&!AlarmEntry::info_bit(a,q))){
   stop("XTR retained INFO receipt invalid");return;
  }
  if(o.page<int(cm930_transport::config_n)){
   const auto& pg=cm930_transport::pages()[o.page];
   auto stored=config_images[o.page];
   if(!::thermia_clean::read_transaction::commit_config_image(
      {a,q},{pg.address,o.config.qty},o.config,stored,now)){
    stop("XTR retained INFO image invalid");return;
   }
  }else last_runtime=now;
  e.transport_acks|=bit;e.application_receipts|=bit;
  Lifecycle::foreign_export_receipt(*this,unsigned(o.page));
  e.info_mask|=AlarmEntry::info_bit(a,q);
  flags=AlarmEntry::info_flags(e.info_mask);
 }
 Offer prepare(const uint8_t*b,size_t n,uint32_t now,bool isolated,const uint8_t*approved_response=nullptr){
  Offer o;if(!active()||!crc_ok(b,n)||b[0]!=15||peer_reply(b,n))return o;
  if(challenge(b,n)){
   if(phase!=waiting||alarm_entry.in_progress()){stop("new approval challenge during trial");return o;}
   if(!witness||uint32_t(now-witness)>10000u)return o;
   if(!isolated)return o;
   if(!approved_response){stop("approval provider unavailable or declined request");return o;}
   if(approved_response[0]!=15||approved_response[1]!=23||approved_response[2]!=16||!crc_ok(approved_response,21)){stop("invalid approval response");return o;}
   o.kind=auth;o.len=21;std::copy(approved_response,approved_response+21,o.bytes.begin());return o;
  }
  if(phase<approval_sent){
   // The explicit XTR trial uses one retained admission/receipt path.
   // Other profiles and the existing legitimate cold provider are unchanged.
   if(alarm_entry.enabled)return prepare_retained_alarm(b,n,now,isolated);
   // An already-approved session, not a cold-start shortcut. Actual 25 Sep Atec capture:
   // repeated runtime FC16 + mailbox offers while DCM absent, first runtime ACK, then resync poll.
   if(Lifecycle::entry(allow_rejoin&&!challenge_seen,phase==waiting&&isolated,
       rejoin_polls>=2&&rejoin_poll&&uint32_t(now-rejoin_poll)<=10000u&&b[1]==16&&n>=9)
      !=Lifecycle::EntryDecision::ready)return o;
   const uint16_t a=cm930_universal::be(b+2),c=cm930_universal::be(b+4);const int i=cm930_transport::page_index(a,c,is_atec);
   if(i<int(cm930_transport::config_n)||i>=int(cm930_transport::config_n+cm930_transport::runtime_n)||!::thermia_clean::read_transaction::exact_export_shape(c,b[6],n))return o;
   const bool version_page=a<=2151u&&uint32_t(a)+c>2151u;
   if(version_page&&!matches_version(cm930_universal::be(b+7+2u*(2151u-a)))){stop("rejoin firmware mismatch");return o;}
   // New modern path needs a fresh matching version witness before joining, never a challenge response shortcut.
   if(!is_atec&&((legacy_profile()&&!version_page)||(!fw_seen&&!version_page)))return o;
   o.kind=ack;o.join=true;o.page=i;o.len=8;::thermia_clean::read_transaction::WireMatch::encode_export_ack(o.bytes.data(),{a,c},crc);return o;
  }
  if(b[1]==16&&n>=9){
   const uint16_t a=cm930_universal::be(b+2),c=cm930_universal::be(b+4);const int i=cm930_transport::page_index(a,c,is_atec);
   if(i<0||!::thermia_clean::read_transaction::exact_export_shape(c,b[6],n)){
    const bool boost_variant=eco8_commands()&&qualified_once&&fw_seen&&product_seen&&!resync_active&&!resync_pending&&
      user.key==5u&&user.pulls==1u&&(user.state==user_delivered||user.state==user_confirmed)&&uint32_t(now-user.began)<35000u&&
      a==1070u&&c>=3u&&c<=20u&&::thermia_clean::read_transaction::exact_export_shape(c,b[6],n)&&cm930_universal::be(b+11)==0u;
    if(boost_variant){
     if(!isolated){config_images[3].stamp=0;user_fail("alternate boost export not acknowledged; inspect panel");return o;}
     o.kind=ack;o.page=3;o.boost_variant=true;o.len=8;::thermia_clean::read_transaction::WireMatch::encode_export_ack(o.bytes.data(),{a,c},crc);return o;
    }
    stop("unqualified FC16 geometry");return o;}
   // OEM accepts ordinary controller exports after valid approval, not only the first settings page.
   // Keep the existing no-response behavior for the two early non-acceptance pages;
   // do not terminate a valid startup just because one is offered first (Piotr ECO-SESS03).
   if(phase==approval_sent&&!::thermia_clean::SessionPolicy::oem_application_export(a))return o;
   // Do not ACK any identity page inconsistent with the configured target, even if observer resets.
   for(uint16_t reg:{uint16_t(is_atec?1340:1337),uint16_t(2151)})if(reg>=a&&uint32_t(reg)<uint32_t(a)+c){const auto raw=cm930_universal::be(b+7+2u*(reg-a));if(reg==2151?!matches_version(raw):raw!=model){stop("identity page mismatch");return o;}}
   if(is_atec&&a==cm930_atec_write::start&&c==cm930_atec_write::qty){
    o.has_image=true;for(unsigned j=0;j<c;++j)o.image[j]=cm930_universal::be(b+7+2*j);
    if(!isolated)write.observe_unacked(o.image);
   }
   // U034: cache every exact controller configuration page, not just write baselines.
   // config_scope/user_rule/edit_profile remain the independent outbound authority.
   if(i<int(cm930_transport::config_n)){
    if(c>max_config_words)return Offer{};
    o.config.qty=c;
    ::thermia_clean::read_transaction::copy_controller_words(b,c,o.config.words.data());
    auto old=config_images[i];
    if(!isolated&&is_atec&&edit_pending()&&calendar_page(i)){edit_fail("Atec calendar export not acknowledged; inspect panel");::thermia_clean::read_transaction::ReceiptLedger::invalidate_owned_page(page_mask,uint64_t(1)<<i,old.stamp);phase_event(Machine::Event::configuration_changed);}
    if(!isolated&&user_pending()&&i==int(user.page)){user_fail("setting export not acknowledged; inspect panel");::thermia_clean::read_transaction::ReceiptLedger::invalidate_owned_page(page_mask,uint64_t(1)<<i,old.stamp);phase_event(Machine::Event::configuration_changed);}
    // Only skip normal changed-image invalidation for a valid isolated ticking
    // RTC in an explicitly armed command. Cache is updated only by commit.
    auto incoming_clock=o.config;incoming_clock.stamp=now?now:1u;
    const bool ticking_clock=isolated&&user_pending()&&user.key==6u&&i==int(user.page)&&clock_progress(incoming_clock,now);
    if(old.stamp&&(old.qty!=c||old.words!=o.config.words)&&!ticking_clock){::thermia_clean::read_transaction::ReceiptLedger::invalidate_owned_page(page_mask,uint64_t(1)<<i,old.stamp);phase_event(Machine::Event::configuration_changed);if(!isolated){write.cancel("configuration page changed without ACK / inspect panel");if(user_pending()&&i==int(user.page))user_fail("unacknowledged page changed; inspect panel");}}
   }
    if(itec_commands()&&a==0x0864u&&c==4u){
     if(!isolated){boost_status_stamp=0;if(user_pending()&&user.key==5u)user_fail("boost status not acknowledged; inspect panel");}
     else {o.boost_status_seen=true;o.boost_status_active=(cm930_universal::be(b+9)&4u)!=0u;}
    }
   if(a==0x085fu&&c==5u){
    o.alarm_page=true;o.alarm_clear=true;
    for(unsigned j=0;j<5u;++j)if(cm930_universal::be(b+7+2*j)!=0u)o.alarm_clear=false;
    if(!o.alarm_clear||!isolated){edit_alarm_stamp=0;edit_alarm_clear=false;edit_fail("alarm or unacknowledged alarm export; inspect panel");user_fail("alarm or unacknowledged alarm export; inspect panel");}
   }
   if(!isolated)return Offer{};
   o.kind=ack;o.page=i;o.len=8;::thermia_clean::read_transaction::WireMatch::encode_export_ack(o.bytes.data(),{a,c},crc);
   return o;
  }
  if(b[1]==3&&n==8){
   if(cm930_universal::be(b+2)!=0x0708||cm930_universal::be(b+4)!=6){
    if(user_pending()&&cm930_universal::be(b+2)==cm930_transport::pages()[user.page].address){
     if(user.state==user_signalled&&isolated&&cm930_universal::be(b+4)==user.qty&&user_live(now)){
      o.kind=user_edit_page;o.page=int(user.page);o.len=5u+2u*user.qty;
      ::thermia_clean::read_transaction::WireMatch::encode_read_reply(o.bytes.data(),user.qty,user.desired,crc);
      if(user_page_allowed(o,cm930_universal::be(b+2),uint16_t(user.qty),now))return o;
     }
     if(!isolated)return Offer{};
     stop("user setting pull outside armed scope / inspect panel");return Offer{};
    }
    if(edit_pending()&&edit.page>=calendar_first&&edit.page<calendar_first+calendar_pages&&cm930_universal::be(b+2)==cm930_transport::pages()[edit.page].address){
     if(edit.state==edit_signalled&&isolated&&cm930_universal::be(b+4)==33u&&edit_live(now)){
      o.kind=calendar_edit_page;o.page=int(edit.page);o.len=71u;
      ::thermia_clean::read_transaction::WireMatch::encode_read_reply(o.bytes.data(),33u,edit.desired_image(),crc);
      if(edit_page_allowed(o,cm930_universal::be(b+2),33u,now))return o;
     }
     if(!isolated)return Offer{};
     // Do not send a second modified page, or substitute an unqualified image.
     stop("calendar pull outside armed scope / inspect panel");return Offer{};
    }
    if(write_mode&&is_atec&&phase==transport&&write.can_pull()&&cm930_universal::be(b+2)==cm930_atec_write::start&&cm930_universal::be(b+4)==cm930_atec_write::qty&&isolated){
      o.kind=setting;o.len=31;
      ::thermia_clean::read_transaction::WireMatch::encode_read_reply(o.bytes.data(),cm930_atec_write::qty,write.desired,crc);
      return o;
    }
    // Only exact known profile pages; no synthesized data or setting flag.
    const uint16_t a=cm930_universal::be(b+2),c=cm930_universal::be(b+4);const int i=cm930_transport::page_index(a,c,is_atec);
    if(config_scope(a,c)&&i>=0&&i<int(cm930_transport::config_n)&&c<=max_config_words){
     const bool continuous=ongoing&&qualified_once&&!write_mode&&!write.pending()&&fw_seen&&product_seen;
     if(continuous&&!isolated)return Offer{}; // no collision, no retrying an old slot
     if(continuous&&!config_image_fresh(i,c,now)){
      if(!is_atec&&config_images[i].qty&&config_images[i].qty!=c)return Offer{}; // different observed geometry; do not loop
      begin_refresh(now,uint64_t(1)<<i,false);return Offer{}; // await a new controller export, not a fabricated FC03 reply
     }
     if(continuous&&((is_atec&&a==1040u&&config_images[i].words[20]!=0u)||(!is_atec&&a==1070u&&config_images[i].words[2]!=0u)))return Offer{};
    if(isolated){
      o.kind=config_read;o.page=i;o.len=5u+2u*c;
      ::thermia_clean::read_transaction::WireMatch::encode_read_reply(o.bytes.data(),c,config_images[i].words,crc);
      if(config_read_allowed(o,a,c,now))return o;
     }
    }
    stop("non-mailbox FC03 refused: no qualified image or scope");return Offer{};
   }
   if(phase==approval_sent||!isolated)return o;
   o.kind=mailbox;o.len=17;
   auto outgoing=flags; if(alarm_request_ms&&!is_atec)outgoing[4]=uint16_t(1u<<7); if(write_mode&&is_atec&&phase==transport&&fw_seen&&product_seen&&!resync_active&&!resync_pending)outgoing[1]=write.signal();
   if(edit_signal()){
    if(!edit_live(now)||uint32_t(now-edit.began)>=35000u)edit_fail("calendar baseline stale before mailbox");
    else {outgoing[0]=edit_signal();if(!is_atec)outgoing[2]|=edit_signal();}
   }
   if(user_signal()){if(!user_live(now))user_fail("user baseline stale before mailbox");else user_mailbox(outgoing,now);}
   ::thermia_clean::read_transaction::WireMatch::encode_read_reply(o.bytes.data(),6u,outgoing,crc);return o;
  }
  stop("unsupported gateway request");return o;
 }
 void commit(const Offer&o,uint32_t now,
             bool cold_candidate=::thermia_clean::native_build_policy::experimental_oem_cold_completion){
  if(!active()||!o.len||o.kind==none)return;
  ++tx;tx_ms=now;last_service=now;echo=o.bytes;echo_len=o.len;echo_consumed=false;
  if(o.retained_alarm!=AlarmAction::none){commit_retained_alarm(o,now);return;}
  if(o.kind==auth){alarm_entry.reset(now,false);Lifecycle::foreign_approval_sent<Policy,cm930_transport>(*this,now,approval_sent);return;}
  if(o.join){
   alarm_entry.reset(now,false);
   Lifecycle::foreign_retained_sent<Policy,cm930_transport>(*this,now,unsigned(o.page),exporting);
   return;
  }
  if(o.kind==setting){config_images[0].stamp=0;write.page_sent();return;}
  if(o.kind==config_read)return; // never refresh controller provenance from our own reply
  if(o.kind==user_edit_page){failed_refresh_pages|=uint64_t(1)<<user.page;if(is_atec&&user.key==6u&&user.pulls==0u){user.baseline=config_images[user.page].words.template snapshot<max_config_words>();user.stamp=config_images[user.page].stamp;}++user.pulls;user.delivered_ms=now;::thermia_clean::read_transaction::ReceiptLedger::invalidate_owned_page(page_mask,uint64_t(1)<<user.page,config_images[user.page].stamp);
   user.state=is_atec&&user.key!=5u&&user.pulls==1u?user_gap:user_delivered;user.why=user.state==user_gap?"first delivery; await two idle polls then second signal":"page delivered; awaiting controller FC16";
   if(is_atec&&user.state==user_delivered){const unsigned w=user.page<16u?3u:2u;const uint16_t bit=uint16_t(1u<<(user.page%16u));flags[w]|=bit;served[w]&=uint16_t(~bit);user.why="page delivered; read-only controller verification requested";}return;}
  if(o.kind==calendar_edit_page){
   ++edit.pulls;failed_refresh_pages|=uint64_t(1)<<edit.page;::thermia_clean::read_transaction::ReceiptLedger::invalidate_owned_page(page_mask,uint64_t(1)<<edit.page,config_images[edit.page].stamp);
   if(is_atec&&edit.pulls==1u){edit.state=edit_gap;edit.why="first Atec pull delivered; two idle polls before second signal";return;}
   edit.state=edit_delivered;edit.why="modified page delivered; awaiting controller FC16";
   if(is_atec){edit.verify_page=edit.page;edit.verify_bit=uint16_t(1u<<(edit.page-16u));flags[2]|=edit.verify_bit;served[2]&=uint16_t(~edit.verify_bit);}
   return; }
  if(o.kind==ack){
   if(o.boost_variant){
    // Existing exact Eco8 short export has been ACKed; do not credit it
    // as a complete configuration image or as runtime acceptance.
    note_eco8_boost_reset();
    ::thermia_clean::read_transaction::ReceiptLedger::invalidate_owned_page(page_mask,uint64_t(1)<<3,config_images[3].stamp);phase_event(Machine::Event::bootstrap_variant);return;
   }
   // U034: a configuration receipt is valid only after the actual ACK commit
   // has installed its complete, exact-shape controller image. Never clear a
   // request/cooldown based on a transport-only or image-less config offer.
   if(o.page<0||o.page>=int(cm930_transport::config_n+cm930_transport::runtime_n+1u))return;
   if(o.page<int(cm930_transport::config_n)){
    const auto &q=cm930_transport::pages()[o.page];
    if(!o.config.qty||o.config.qty>max_config_words||o.len!=8u||
       cm930_transport::page_index(q.address,o.config.qty,is_atec)!=o.page)return;
    auto stored=config_images[o.page];
    if(!::thermia_clean::read_transaction::commit_config_image(
       {cm930_universal::be(o.bytes.data()+2),cm930_universal::be(o.bytes.data()+4)},
       {q.address,o.config.qty},o.config,stored,now))return;
   }
   if(o.has_image)write.observe(o.image,now);
   Lifecycle::foreign_export_receipt(*this,unsigned(o.page));
   const uint16_t a=cm930_transport::pages()[o.page].address;
   if(o.alarm_page){finish_alarm(now,false);edit_alarm_stamp=now?now:1u;edit_alarm_clear=o.alarm_clear;if(!o.alarm_clear){edit_fail("controller alarm / inspect panel");user_fail("controller alarm / inspect panel");}}
   edit_readback(o,now);user_readback(o,now);
   if(o.boost_status_seen){boost_status_stamp=now?now:1u;boost_status_active=o.boost_status_active;
    if(boost_status_active&&user.key==5u&&user_pending()){
     if(user.state==user_delivered){user.state=user_confirmed;record_command_result(user_confirmed);user.why="new controller top-up status active; verify boost on panel; no automatic stop";}
     else user_fail("boost already active before delivery; no retry");
    }
   }
   if(o.page>=int(cm930_transport::config_n)&&
      (runtime_required_mask()&ReadPolicy::bit(unsigned(o.page))))last_runtime=now;
   if(is_atec&&resync_active&&a==0x06f1){if(maintenance_refresh)finish_refresh(now,false);else {resync_active=false;flags=cm930_transport::atec_idle();}} // genuine resync last page
   if(!is_atec){
   const bool cold_initial=cold_candidate&&initial_cold_export();
   if((resync_active||cold_initial)&&o.page>=0&&o.page<31){
    const unsigned word=o.page<16?3u:2u,bit=unsigned(o.page)%16u;const uint16_t mask=uint16_t(1u<<bit);
    // A complete, committed current-source controller export satisfies a
    // cold-owned read intent whether or not its mailbox was already served.
    // Retained resync, maintenance and semantic readback keep their own rules.
    const bool cold_received=(cold_completion_active()||cold_initial)&&(flags[word]&mask);
    if((served[word]&mask)||cold_received||(maintenance_refresh&&(refresh_scope&(uint64_t(1)<<o.page)))){flags[word]&=uint16_t(~mask);served[word]&=uint16_t(~mask);}
   }
   const uint16_t targets[]={0x03e8,0x07d0,0x07e4,0x07f8,0x080c,0x0820,0x0848,0x0864,0x0870,0x085f};
   const unsigned bits[]={0,0,1,2,3,4,6,8,9,7};
   for(unsigned i=0;i<10;++i)if(a==targets[i]){unsigned w=i?4:3;uint16_t mask=uint16_t(1u<<bits[i]);if((served[w]&mask)||(cold_initial&&(flags[w]&mask))){flags[w]&=uint16_t(~mask);served[w]&=uint16_t(~mask);}}
   // 0834 is required by the existing runtime mask and has an OEM read
   // selector. Retire that newly scheduled intent only in the cold lane.
   if(cold_initial&&a==0x0834u){const uint16_t mask=uint16_t(1u<<5);flags[4]&=uint16_t(~mask);served[4]&=uint16_t(~mask);}
   modern_next_group(now);if(maintenance_refresh&&!resync_active)finish_refresh(now,false);
  }}else if(o.kind==mailbox){
   if(user.state==user_queued&&cm930_universal::be(o.bytes.data()+3u+2u*user_signal_word())==user_signal()){user.state=user_signalled;user.why="write signal delivered; await exact pull";}
   else if(user.state==user_gap&&++user.gaps==2u){user.state=user_queued;user.why="await second Atec write signal";}
   if(edit.state==edit_queued&&cm930_universal::be(o.bytes.data()+3)==edit_signal()){edit.state=edit_signalled;edit.why="write signal delivered; await exact page pull";}
   else if(is_atec&&edit.state==edit_gap&&++edit.gaps==2u){edit.state=edit_queued;edit.why="await second Atec write signal";}
   if(is_atec&&resync_pending){resync_pending=false;resync_active=true;resync_started=now;}++mailboxes;if(write_mode&&is_atec&&phase==transport&&fw_seen&&product_seen&&!resync_active&&!resync_pending)write.mailbox_sent();for(unsigned i=0;i<6;++i)served[i]|=uint16_t(flags[i]&cm930_universal::be(o.bytes.data()+3u+2u*i));}
  Lifecycle::foreign_transport_qualified(*this,now,exporting,transport);
 }
 unsigned count(unsigned start,unsigned n)const{unsigned c=0;for(unsigned i=start;i<start+n;++i)c+=unsigned((page_mask>>i)&1u);return c;}
 unsigned runtime_count()const{return count(cm930_transport::config_n,cm930_transport::runtime_n);}
 std::string status()const{char b[220];const char*p=phase==off?"OFF":phase==waiting?"WAIT":phase==approval_sent?"APPROVAL SENT":phase==exporting?"EXPORT":phase==transport?"TRANSPORT OBSERVED":"STOPPED";std::snprintf(b,sizeof(b),"%s | %s | cfg %u/32 observed (min %u), runtime %u/10 (core %u/%u), mailbox %u, TX %u | identity %u/%u",p,phase==stopped||phase==off?reason:(phase==waiting&&alarm_entry.enabled)?(challenge_seen?"XTR retained / new approval required":alarm_entry.label()):legacy_profile()?(rejoined?(resync_active?"legacy retained resync beta":"legacy retained DCM / user test beta"):"legacy cold DCM / user test beta"):is_atec?(resync_pending?"ATEC rejoin awaiting resync":resync_active?"ATEC read-only resync":rejoined?"ATEC rejoin read-only":"ATEC cold read-only"):rejoined?(maintenance_refresh?"modern retained refresh":resync_active?"modern retained resync":"modern retained read-only"):"modern cold read-only",count(0,32),config_minimum(),runtime_count(),runtime_core_count(),runtime_required(),mailboxes,tx,unsigned(fw_seen),unsigned(product_seen));
  // Existing status, not a new HA entity. Evaluate at the latest observed
  // RX/commit snapshot; the external existing RX watchdog remains live.
  if(oem_config_profile()&&active()&&rx_seen){
   const uint32_t snapshot=int32_t(tx_ms-rx_seen)>0?tx_ms:rx_seen;
   const auto plan=oem_config_demand(snapshot);
   std::string report=std::string(b)+" | cfg data@RX: "+plan.stage();
   const auto coverage=oem_parameter_config_coverage(snapshot,plan);
   if(coverage.required){
    char part[48];
    std::snprintf(part,sizeof(part)," | OEM map cfg %u/%u geom %u boot %u",
      ReadPolicy::count(coverage.covered,32),ReadPolicy::count(coverage.required,32),
      ReadPolicy::count(coverage.geometry,32),
      ReadPolicy::count(coverage.missing&~ReadPolicy::requestable,32));
    if(report.size()+std::strlen(part)<=255u)report+=part;
   }
   return report;
  }
  return b;}
};
using Policy=PolicyImpl<false>;
using RuntimePolicy=PolicyImpl<true>;
};

} // namespace thermia_clean::universal_rc3

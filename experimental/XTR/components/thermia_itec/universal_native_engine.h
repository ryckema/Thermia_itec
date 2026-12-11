#pragma once
// The existing RC3 model policy is owned by the shared receive/session engine.
// No new permission, provider, physical sender or authorization is introduced.
#include "native_session_engine.h"
#include "native_lifecycle_coordinator.h"
#include "universal_rc3_native_policy.h"
#include "migration_runtime.h"
#include "shared_core_helpers.h"
#include "legacy_refresh_service_migration.h"
#include "publication.h"
namespace thermia_clean::native_engine {
using namespace esphome;
struct ForeignTransactionConfig {
  bool modern_enabled, atec_enabled, private_approval_enabled, atec_write_enabled;
};
struct ForeignTransactionRefs {
  const std::array<uint16_t, 3>& cm930u_words;
  const std::array<uint32_t, 3>& cm930u_stamps;
  const bool& cm930u_native_conflict;
  const bool& svc32_peer_latched;
  const bool& write_active;
  const bool& w2r36_abort_latched;
  const uint32_t& thermia_parser_resync_count;
  const uint32_t& thermia_rx_buffer_drop_count;
  const uint32_t& s92_v5_ambiguous_count;
  const uint32_t& s92_v5_crc_shadow_disagreements;
  const uint8_t& cm930u_trial_route;
  const uint32_t& s92_v5_pending_bytes;
};
class UniversalNativeEngine : public NativeSessionEngine {
  using cm930_modern = universal_rc3::cm930_modern;
  using cm930_universal = universal_rc3::cm930_universal;
  using cm930_atec_write = universal_rc3::cm930_atec_write;
  using cm930_decode = universal_rc3::cm930_decode;
  migration_runtime::Runtime& rt_;
  cm930_modern::RuntimePolicy& policy_;
  cm930_decode::Cache& cache_;
  // One explicit HA clock-read intent. Only the existing maintenance
  // coordinator owns the wire request and the receipt ledger.
  struct ClockReadIntent {uint32_t began=0,session=0,floor=0;bool sync=false;} clock_read_{};
public:
  explicit UniversalNativeEngine(migration_runtime::Runtime& rt)
      :rt_(rt),policy_(rt.native_policy),cache_(rt.native_observed){}
  UniversalNativeEngine(const UniversalNativeEngine&)=delete;
  UniversalNativeEngine& operator=(const UniversalNativeEngine&)=delete;
  auto& policy() { return policy_; }
  auto& cache() { return cache_; }
  template<class AppTransition,class PagedStatus,class RuntimeActive>
  void reference_event(int event,uint32_t now,AppTransition&& app,
                       PagedStatus&& paged_status,RuntimeActive&& runtime_active){
    reference_transition(rt_,event,now,app,paged_status,runtime_active);
  }
  // Existing one-second reference read lanes run against the same Runtime
  // as the Universal maintenance policy; no timer or independent TX owner.
  template<class B> void periodic_reference_reads(B& refs,uint32_t tick,bool diagnostics){
    read_lifecycle::ReferenceServiceDemand priority{};
    if constexpr(::thermia_clean::native_build_policy::experimental_reference_oem_priority)
      priority=reference_service_demand(tick);
    legacy_refresh_migration(refs,tick,diagnostics,rt_.reference_read_cadence,priority);
  }
  // Reference XTR (242/23): a non-owning decoder view of the existing
  // committed register metadata and already-published runtime page images.
  // The reference path has no qualified 2020/2040 source here; do not
  // substitute passive observations or request a new page for these keys.
  struct ReferenceOemSource {
    const migration_runtime::Runtime& rt;
    uint32_t stamp_at(uint16_t reg)const{
      // Existing exact CRC-checked controller runtime mirrors; no new cache.
      if(reg>=2000u&&reg<2019u)return rt.cache.c5dn_hydraulic_rx_ms;
      if(reg>=2060u&&reg<2078u)return rt.cache.c5dn_optional_actual_rx_ms;
      if(reg>=2120u&&reg<2143u)return rt.cache.c5dn_targets_rx_ms;
      if(reg>=2080u&&reg<2098u)return rt.telemetry.w2r65_0820_ms;
      if(reg>=2160u&&reg<2177u)return rt.telemetry.w2r65_0870_ms;
      if(reg>=1000u&&reg<1800u)return rt.cache.native_register_metadata[0][reg-1000u];
      return 0u;
    }
    bool get(uint16_t reg,uint32_t now,uint16_t& out)const{
      const auto& s=rt.session;
      if(reg>=1000u&&reg<1800u){
        if(!core_helpers::native_register_fresh(true,reg,s.write_arm_ms,now,300000u,
             s.native_session_order_floor,rt.cache.svc1_words,rt.cache.native_register_metadata))return false;
        out=rt.cache.svc1_words[reg-1000u];return true;
      }
      const uint32_t stamp=stamp_at(reg);
      if(!stamp||uint32_t(now-stamp)>=90000u||
         !core_helpers::native_stamp_since_floor(stamp,s.native_session_order_floor,now))return false;
      if(reg>=2000u&&reg<2019u){out=rt.cache.c5dn_hydraulic_words[reg-2000u];return true;}
      if(reg>=2060u&&reg<2078u){out=rt.cache.c5dn_optional_actual_words[reg-2060u];return true;}
      if(reg>=2120u&&reg<2143u){out=rt.cache.c5dn_targets_words[reg-2120u];return true;}
      if(reg>=2080u&&reg<2098u){out=rt.telemetry.w2r65_0820_words[reg-2080u];return true;}
      if(reg>=2160u&&reg<2177u){out=rt.telemetry.w2r65_0870_words[reg-2160u];return true;}
      return false;
    }
    unsigned has(uint16_t start,uint16_t count,uint32_t now)const{
      if(!count)return 0;
      const uint32_t stamp=stamp_at(start);uint16_t out=0;
      return read_lifecycle::coherent_receipt_span(count,stamp,
        [&](unsigned j){return stamp_at(uint16_t(start+j));},
        [&](unsigned j){return get(uint16_t(start+j),now,out);})?1u:0u;
    }
  };
  bool reference_oem_source_ready(uint32_t now)const{
    const auto& u=rt_.universal;const auto& s=rt_.session;const auto& t=rt_.transport;
    if(!::thermia_clean::native_build_policy::native_transport||!::thermia_clean::model_build::xtr||
       u.cm930u_trial_route||u.cm930u_native_conflict||
       u.cm930u_pending_start||!s.write_config_synced||!s.native_session_order_floor||
       !::thermia_clean::SessionPolicy::reference_operational_242(
         s.write_active,s.write_stage,s.write_arm_ms,s.main01_m6_session_epoch,
         s.main01_native_accepted_epoch,s.main01_m6_session_state,
         s.main01_cm930_shadow_epoch,s.main01_cm930_shadow_version,s.main01_cm930_shadow_state)||
       s.w2r36_abort_latched||s.svc32_peer_latched||
       !cm930_universal::bus_fresh(t.thermia_last_valid_frame_ms,now)||
       u.cm930u_words[0]!=242u||u.cm930u_words[1]!=23u||
       !cm930_universal::recent(u.cm930u_stamps[0],now,300000u)||
       !cm930_universal::recent(u.cm930u_stamps[1],now,3600000u)||
       !core_helpers::native_stamp_since_floor(u.cm930u_stamps[0],s.native_session_order_floor,now)||
       !core_helpers::native_stamp_since_floor(u.cm930u_stamps[1],s.native_session_order_floor,now))return false;
    return true;
  }
  read_lifecycle::ReferenceServiceDemand reference_service_demand(uint32_t now)const{
    if(!reference_oem_source_ready(now))return {};
    const auto& s=rt_.session;const auto& c=rt_.cache;
    using namespace ::thermia_clean::parameter_registry;
    // Require coherent current-source primary pages; do not read passive
    // or desired images or expand the existing reference Service scope.
    const auto plan=cm930_decode::derive_itec_config_demand(242u,23u,false,true,
      read_lifecycle::reference_service_config_mask(),
      [&](uint16_t address,uint16_t& out,bool /* primary */){
        const auto w=config_word(address);
        if(w.page>=31u)return false;
        const auto& pg=::thermia_clean::universal::ObservedGeometry::data[w.page];
        const unsigned base=pg.address-1000u;
        if(base>=c.svc1_words.size()||pg.count>c.svc1_words.size()-base)return false;
        if(!read_lifecycle::coherent_page(c.native_register_metadata[0],c.native_register_metadata[1],
             base,pg.count,now,read_lifecycle::ServiceRefreshPolicy::due_ms,
             s.native_session_order_floor,s.write_arm_ms))return false;
        out=c.svc1_words[base+w.offset];return true;
      });
    return read_lifecycle::project_reference_service_demand(plan);
  }
  float read_reference_oem(cm930_decode::Key key,uint32_t now)const{
    if(!cm930_decode::extended_itec_key(key)||!reference_oem_source_ready(now))return NAN;
    const auto& u=rt_.universal;const auto& t=rt_.transport;
    return cm930_decode::value(key,ReferenceOemSource{rt_},u.cm930u_words,u.cm930u_stamps,now,
                               t.thermia_last_valid_frame_ms,242u);
  }
  // Existing HA consumers use the same runtime-owned registers as RX.
  // Selection and identity checks remain presentation-only, not TX grants.
  float read_display(unsigned key,uint32_t now,uint32_t saved,bool modern,bool atec,
                     uint16_t panel_hint,uint16_t expected_version,uint16_t expected_product) const {
    if(key>=cm930_decode::key_count)return NAN;
    const auto& u=rt_.universal;const auto& t=rt_.transport;
    // OEM logical range exceeds the observed native page length.
    // Show actual controller observations separately from owned images;
    // never extend a write baseline, credit coverage or request extra words.
    if(cm930_decode::power_limit_key(cm930_decode::Key(key))){
      if(u.cm930u_pending_start)return NAN;
      uint32_t floor=0;
      if(u.cm930u_trial_route){
        if(!selected_transport_current(now,false)||!policy_.oem_extended_read_profile()||
           u.cm930u_words[0]!=policy_.version||u.cm930u_words[1]!=policy_.model)return NAN;
        floor=policy_.source_floor;
      }else{
        if(!reference_oem_source_ready(now))return NAN;
        floor=rt_.session.native_session_order_floor;
      }
      return cm930_decode::power_limit_observation(cm930_decode::Key(key),cache_,
        u.cm930u_words,u.cm930u_stamps,now,t.thermia_last_valid_frame_ms,floor);
    }
    if(cm930_decode::eco5_optimum_key(cm930_decode::Key(key))){
      if(u.cm930u_pending_start||!selected_session_source(now,false)||
         !::thermia_clean::parameter_registry::eco5_optimum_profile(policy_.version,policy_.model))return NAN;
      return policy_.display_value(cm930_decode::Key(key),cache_,u.cm930u_words,u.cm930u_stamps,
                                   now,t.thermia_last_valid_frame_ms,policy_.version,selected_transport_current(now,false));
    }
    if(cm930_decode::extended_itec_key(cm930_decode::Key(key))){
      if(!u.cm930u_trial_route)return read_reference_oem(cm930_decode::Key(key),now);
      if(!selected_session_source(now,false)||!policy_.oem_extended_read_profile())return NAN;
      return policy_.display_value(cm930_decode::Key(key),cache_,u.cm930u_words,u.cm930u_stamps,
                                   now,t.thermia_last_valid_frame_ms,policy_.version,selected_transport_current(now,false));
    }
    uint16_t hint=u.cm930u_trial_route?uint16_t(u.cm930u_trial_target>>16):panel_hint;
    if((key>=10u&&key<=29u)||key>=54u){
      if(LifecycleCoordinator::foreign_context(modern,atec,u.cm930u_trial_route,saved,u.cm930u_pending_start)){
        const uint32_t selected=u.cm930u_trial_route?u.cm930u_trial_target:(saved&0x7fffffffu);
        const uint16_t expected=selected?uint16_t(selected>>16):expected_version;
        const uint16_t product=selected?uint16_t(selected):expected_product;
        const auto* profile=cm930_universal::profile_for(expected);
        if(!profile||u.cm930u_native_conflict)return NAN;
        hint=expected;
        const unsigned pi=profile->product_register==1337u?1u:2u;
        if(cm930_decode::qualified_version(u.cm930u_words,u.cm930u_stamps,now,t.thermia_last_valid_frame_ms,hint)!=expected||
           !cm930_universal::recent(u.cm930u_stamps[pi],now,3600000u)||u.cm930u_words[pi]!=product)return NAN;
      }
    }
    const uint32_t target=u.cm930u_trial_target;
    const auto& p=policy_;
    const bool xtr_relay=u.cm930u_trial_route==1u&&::thermia_clean::universal::Registry::xtr_model(uint16_t(target>>16),uint16_t(target))&&key>=cm930_decode::aux_stage1_output&&key<=cm930_decode::aux_potential_free_output;
    if(xtr_relay&&(!p.ongoing||!p.qualified_once||!p.active()||p.version!=uint16_t(target>>16)||p.model!=uint16_t(target)))return NAN;
    const bool xtr_odu=u.cm930u_trial_route==1u&&::thermia_clean::universal::Registry::xtr_model(uint16_t(target>>16),uint16_t(target))&&
      (key==cm930_decode::itec_odu_setpoint||key==cm930_decode::itec_odu_limit_ratio||
       key==cm930_decode::itec_odu_flow_detected||key==cm930_decode::itec_odu_fourway_status||
       key==cm930_decode::itec_odu_refrigerant_code||key==cm930_decode::itec_odu_split_code||
       cm930_modern::Policy::xtr_hydraulic_key(cm930_decode::Key(key))||
       cm930_modern::Policy::xtr_activity_key(cm930_decode::Key(key))||
       cm930_modern::Policy::xtr_counter_key(cm930_decode::Key(key)));
    // A selected common XTR route must not fall through to unowned observations
    // or the reference route on STOP, stale identity or owner conflict.
    if(xtr_odu&&(!selected_session_source(now,false)||!p.ongoing||!p.qualified_once||!p.active()))return NAN;
    if(u.cm930u_trial_route&&p.ongoing&&p.qualified_once&&p.active())
      return p.display_value(cm930_decode::Key(key),cache_,u.cm930u_words,u.cm930u_stamps,now,t.thermia_last_valid_frame_ms,hint,selected_transport_current(now,false));
    return cm930_decode::value(cm930_decode::Key(key),cache_,u.cm930u_words,u.cm930u_stamps,now,t.thermia_last_valid_frame_ms,hint);
  }
  // Both the observed user setting and the individual session token need
  // this exact route/identity/owner fence. It does not grant ownership.
  bool selected_session_source(uint32_t now,bool xtr_selected)const{
    const auto& u=rt_.universal;const auto& s=rt_.session;const auto& p=policy_;
    return u.cm930u_trial_route==(p.is_atec?2u:1u)&&!u.cm930u_native_conflict&&
      !s.w2r36_abort_latched&&!s.svc32_peer_latched&&!s.write_active&&!xtr_selected&&
      cm930_universal::bus_fresh(rt_.transport.thermia_last_valid_frame_ms,now)&&
      u.cm930u_trial_target==((uint32_t(p.version)<<16)|p.model);
  }
  bool selected_transport_current(uint32_t now,bool xtr_selected)const{
    return selected_session_source(now,xtr_selected)&&policy_.transport_session(now);
  }
  // Onboarding projects existing discovery and lifecycle. Explicit first
  // activation saves only an installation preference; the periodic cold
  // path owns admission. Initial manual selection uses the same cold preference;
  // deliberate recovery of a previously attempted route retains its own path.
  uint32_t onboarding_detected(uint32_t now)const{
    const auto& u=rt_.universal;
    return ::thermia_clean::model_build::observed_target(u.cm930u_words,u.cm930u_stamps,now,
      cm930_universal::bus_fresh(rt_.transport.thermia_last_valid_frame_ms,now));
  }
  bool onboarding_blocked(bool legacy,bool modern,bool atec)const{
    const auto& u=rt_.universal;const auto& s=rt_.session;const auto& t=rt_.transport;
    return legacy||modern||atec||policy_.peer||
      LifecycleCoordinator::route_conflict(u.cm930u_native_conflict,s.w2r36_abort_latched,
        s.svc32_peer_latched,s.c5bo_peer_native_reply_seen!=0u,s.write_active)||
      t.s92_v5_ambiguous_count||t.s92_v5_crc_shadow_disagreements;
  }
  uint32_t onboarding_candidate(uint32_t now,uint32_t saved,bool legacy,bool modern,bool atec,bool provider)const{
    const auto& u=rt_.universal;
    if(saved||u.cm930u_pending_start||
       !LifecycleCoordinator::initial_foreign_entry(policy_,u.cm930u_trial_route)||
       !u.cm930u_modern||onboarding_blocked(legacy,modern,atec))return 0u;
    const auto key=onboarding_detected(now);
    // Reuse exact compiled iTec eligibility and existing provider availability.
    // Detection and selection alone never qualify a session.
    return LifecycleCoordinator::saved_cold_candidate(2u,key,provider)?key:0u;
  }
  template<class Install,class Saved>
  uint32_t activate_onboarding(uint32_t now,Install& install,Saved& saved,
                               bool legacy,bool modern,bool atec,bool provider)const{
    const auto key=onboarding_candidate(now,saved,legacy,modern,atec,provider);
    return LifecycleCoordinator::save_cold_installation(install,saved,key,provider)?key:0u;
  }
  // Fresh install uses the same unqualified preference as Activate.
  // Persisted RX-only (install=2, saved=0) cannot enter this path.
  template<class Install,class Saved>
  uint32_t automatic_onboarding(uint32_t now,Install& install,Saved& saved,
                                bool legacy,bool modern,bool atec,bool provider)const{
    if(!LifecycleCoordinator::pristine_automatic_installation(install,saved))return 0u;
    return activate_onboarding(now,install,saved,legacy,modern,atec,provider);
  }
  std::string onboarding_status(uint32_t now,uint32_t saved,bool legacy,bool modern,bool atec,bool provider,uint8_t install=0u)const{
    const auto& u=rt_.universal;const auto& s=rt_.session;const auto& p=policy_;
    if(s.w2r36_abort_latched)return "Disabled / ABORT";
    if(legacy||modern||atec)return "Existing manual native route selected";
    if(onboarding_blocked(false,false,false))return "Connection conflict / check installation";
    if(selected_transport_current(now,false))return "Connected";
    if(u.cm930u_trial_route&&p.phase==cm930_modern::stopped)
      return saved?"Reconnecting / "+std::string(p.reason):"Connection stopped / "+std::string(p.reason);
    if(u.cm930u_trial_route&&p.active()){
      if(p.phase==cm930_modern::waiting&&!p.allow_rejoin&&!p.challenge_seen&&!p.tx&&
         cm930_universal::bus_fresh(rt_.transport.thermia_last_valid_frame_ms,now))
        return "Restart heat pump controller to complete connection";
      if(p.phase==cm930_modern::exporting)return "Synchronising settings";
      if(p.phase==cm930_modern::transport)return "Reconnecting";
      return "Connecting";
    }
    if(saved||u.cm930u_pending_start)return "Connecting / listening for controller";
    if(p.used)return "Connection stopped / "+std::string(p.reason);
    const auto key=onboarding_detected(now);
    if(install==2u)return key?"RX ONLY / "+::thermia_clean::model_build::label(key):"RX ONLY / detecting heat pump";
    if(!key)return "Automatic (DCM) / detecting heat pump";
    if(!LifecycleCoordinator::saved_cold_candidate(2u,key,provider))
      return ::thermia_clean::model_build::label(key)+" / detected / existing DCM provider not available for this model";
    if(!onboarding_candidate(now,saved,legacy,modern,atec,provider))
      return ::thermia_clean::model_build::label(key)+" / waiting for native admission readiness";
    return ::thermia_clean::model_build::label(key)+" / automatic DCM selection pending";
  }
  // Existing HA diagnostics consume the selected route's actual live policy.
  // Read only: no transition, refresh request, authority copy or TX grant.
  std::string selected_diagnostic(bool cache_status,uint32_t now,bool xtr_selected)const{
    const auto& u=rt_.universal;const auto& s=rt_.session;const auto& p=policy_;
    if(u.cm930u_native_conflict)return "UNIVERSAL / identity conflict / TX LOCKED";
    if(s.w2r36_abort_latched)return "UNIVERSAL / ABORTED / RX ONLY";
    if(xtr_selected||s.write_active||s.svc32_peer_latched||p.peer)
      return "UNIVERSAL / conflicting owner or peer / NOT QUALIFIED";
    if(u.cm930u_pending_start)return "UNIVERSAL / SELECTED / awaiting first qualification";
    if(!selected_session_source(now,xtr_selected))return "UNIVERSAL / selected source not current / NOT QUALIFIED";
    if(!p.active())return std::string("UNIVERSAL / ")+p.reason+" / RX ONLY";
    const bool ready=selected_transport_current(now,xtr_selected);
    const char* phase=ready?"NATIVE_TRANSPORT":p.phase==cm930_modern::transport?"TRANSPORT_STALE":"QUALIFYING";
    const char* alarm=p.alarm_request_ms?"PENDING":p.alarm_failed_ms?"FAILED":"IDLE";
    if(!cache_status){
      char b[220];
      std::snprintf(b,sizeof(b),"UNIVERSAL / %s / %s / recovery=%s / alarm=%s",
        ready?"OPERATION_LOCAL":phase,p.rejoined?"retained": "cold",
        p.recovery_used?"used":"not used",alarm);
      return b;
    }
    const auto coverage=p.current_config_coverage(now);
    using R=::thermia_clean::read_lifecycle::UniversalReadPolicy;
    const auto demand=p.oem_config_demand(now);
    const auto absent=coverage.required&~coverage.fresh;
    const auto verifying=absent&p.pending_semantic_readback_mask(now);
    const auto refreshing=absent&~p.failed_refresh_pages&(p.maintenance_refresh?p.refresh_scope:0u);
    const char* config=!ready?"SESSION_UNQUALIFIED":coverage.required&&!absent?"REQUESTABLE_FRESH":
      verifying&&absent==(refreshing|verifying)?"VERIFYING_WRITE":
      absent&&absent==refreshing?"REFRESHING":"PARTIAL_OR_STALE";
    char b[240];
    std::snprintf(b,sizeof(b),"UNIVERSAL / session=%s config=%s cfgFresh=%u/%u OEM=%s calendar=%u/12 refresh=%s alarm=%s",
      phase,config,R::count(coverage.fresh,32),R::count(coverage.required,32),
      p.oem_config_profile()?demand.stage():"N/A",p.calendar_count(now),
      p.maintenance_refresh?"PENDING":p.refresh_result,alarm);
    return b;
  }
  // Read-only projection of the selected model's actual receipt ledger.
  // Never restores receipt authority or calls a scheduler/transaction.
  template<class Emit>
  auto selected_service_pages_format(uint32_t now,bool xtr_selected,Emit emit)const{
    const auto& u=rt_.universal;const auto& p=policy_;
    if(u.cm930u_pending_start||!selected_session_source(now,xtr_selected)||!p.active()||p.peer)
      return emit(selected_diagnostic(false,now,xtr_selected));
    const bool ready=selected_transport_current(now,xtr_selected);
    const bool loading=!ready&&p.phase==cm930_modern::exporting;
    if(!ready&&!loading)return emit(selected_diagnostic(false,now,xtr_selected));
    using R=::thermia_clean::read_lifecycle::UniversalReadPolicy;
    auto coverage=p.current_config_coverage(now);
    // During export, count only current physically acknowledged page images.
    // These are received, not yet qualified as operational data.
    if(loading)for(unsigned i=0;i<32u;++i){
      const auto bit=R::bit(i);if(!(coverage.required&bit))continue;
      const auto& im=p.config_images[i];
      if(im.qty&&p.owned_config_image_fresh(int(i),im.qty,now,p.owned_config_ttl(i)))
        coverage.fresh|=bit;
    }
    const auto absent=coverage.required&~coverage.fresh;
    const auto verifying=absent&p.pending_semantic_readback_mask(now);
    const auto failed=absent&p.failed_refresh_pages&~verifying;
    const auto refreshing=absent&~(failed|verifying)&(p.maintenance_refresh?p.refresh_scope:0u);
    const auto missing=absent&~(failed|refreshing|verifying);
    char summary[64];
    std::snprintf(summary,sizeof(summary),"%u/%u%s",unsigned(R::count(coverage.fresh,32)),
      unsigned(R::count(coverage.required,32)),ready?" FRESH":" RECEIVED / synchronising");
    // 32 addresses * 5 chars plus all labels and header fit in 320 bytes.
    ::thermia_clean::publication::SummaryBuffer<320> out;out+=summary;
    if(ready&&coverage.required&&!absent)out+=" | ALL PAGES LOADED";
    auto append=[&](const char* label,uint64_t mask){
      if(!mask)return;
      out+=" | ";out+=label;out+=":";
      for(unsigned i=0;i<32u;++i)if(mask&R::bit(i)){
        char b[7];std::snprintf(b,sizeof(b)," %04X",unsigned(::thermia_clean::universal::ObservedGeometry::data[i].address));out+=b;
      }
    };
    append("Loaded",coverage.fresh);append("Refreshing",refreshing);append("Awaiting controller readback",verifying);append("Failed",failed);append("Missing",missing);
    return emit(out.view());
  }
  std::string selected_service_pages(uint32_t now,bool xtr_selected)const{
    return selected_service_pages_format(now,xtr_selected,[](std::string_view v){return std::string(v);});
  }
  template<class Entity>
  std::optional<std::string> selected_service_pages_if_changed(uint32_t now,bool xtr_selected,Entity& entity)const{
    return selected_service_pages_format(now,xtr_selected,[&](std::string_view v){
      return ::thermia_clean::publication::text_if_changed(v,entity);
    });
  }
  std::string selected_service_write_status(uint32_t now,bool xtr_selected)const{
    if(!::thermia_clean::native_build_policy::service_parameter_control)
      return "DISABLED / firmware profile / Service read only";
    if(!selected_transport_current(now,xtr_selected)||policy_.peer)
      return selected_diagnostic(false,now,xtr_selected);
    const auto& p=policy_;
    if(p.user.state==cm930_modern::RuntimePolicy::user_idle||
       !(p.oem_service_test_key(p.user.key)||::thermia_clean::universal_user_controls::xtr_service_test(p.user.key))){
      std::string out=p.scalar_lane_status(true,now);
      if(p.service_queue_count)out+=" | pending "+std::to_string(p.service_queue_count)+"/18 | "+p.queue_display_reason();
      else if(std::strncmp(p.service_queue_reason,"CANCELLED",9u)==0||
         std::strncmp(p.service_queue_reason,"ALREADY SET",11u)==0)out+=" | "+std::string(p.queue_display_reason());
      if(out.size()>255u)out.resize(255u);
      return out;
    }
    return p.scalar_lane_status(true,now); // presentation only
  }
  // Selection is not qualification. Shared read-only HA diagnostics must
  // select the Universal source even while its receipts are unavailable.
  bool universal_selected()const{return rt_.universal.cm930u_trial_route!=0u;}
  bool common_xtr_selected()const{
    const auto& u=rt_.universal;const uint32_t target=u.cm930u_trial_target;
    return u.cm930u_trial_route==1u&&::thermia_clean::universal::Registry::xtr_model(uint16_t(target>>16),uint16_t(target));
  }
  // Selection is not admission. Match the exact compiled iTec target and
  // retain the historical XTR opt-in; non-XTR scalar-only mode is build-off.
  bool routine_scalar_route_selected(bool xtr_opt_in)const{
    if(common_xtr_selected())return xtr_opt_in;
    if constexpr(!::thermia_clean::native_build_policy::experimental_non_xtr_scalar_routine||
                 !::thermia_clean::native_build_policy::user_parameter_control)return false;
    const auto& u=rt_.universal;const uint32_t target=u.cm930u_trial_target;
    const auto v=uint16_t(target>>16),m=uint16_t(target);
    return u.cm930u_trial_route==1u&&::thermia_clean::model_build::foreign_allowed(v,m)&&
      ::thermia_clean::universal::Registry::itec_outdoor(v,m);
  }
  // Existing selected-source clock and maintenance lanes, not a second cache.
  bool selected_clock_seconds(uint32_t now,int64_t& seconds)const{
    const auto& p=policy_;
    if(!universal_selected()||!selected_transport_current(now,false))return false;
    const auto page=p.user_rule(6u).page;
    if(page>=universal_rc3::cm930_transport::config_n||!p.owned_config_image_fresh(int(page),7u,now,p.config_ttl))return false;
    const auto& im=p.config_images[page];
    const auto civil=p.rtc_seconds(im.words);
    if(civil<0)return false;
    seconds=civil+uint32_t(now-im.stamp)/1000u;return true;
  }
  bool xtr_clock_seconds(uint32_t now,int64_t& seconds)const{
    return common_xtr_selected()&&selected_clock_seconds(now,seconds);
  }
  std::string selected_refresh_status(uint32_t now)const{
    if(!selected_transport_current(now,false))return selected_diagnostic(false,now,false);
    const auto& p=policy_;const auto c=p.current_config_coverage(now);
    using R=::thermia_clean::read_lifecycle::UniversalReadPolicy;
    const auto missing=c.required&~c.fresh;
    const auto verifying=missing&p.pending_semantic_readback_mask(now);
    const auto failed=missing&p.failed_refresh_pages&~verifying;
    char b[192];std::snprintf(b,sizeof(b),"AUTO / %u/%u FRESH / %s / awaiting write receipt=%u / failed=%u",
      R::count(c.fresh,32),R::count(c.required,32),p.maintenance_refresh?"PENDING":p.refresh_result,
      R::count(verifying,32),R::count(failed,32));
    return b;
  }
  bool xtr_maintenance_request(uint32_t now,unsigned kind,bool sync_after_read=false){
    if(!common_xtr_selected()||!selected_transport_current(now,false))return false;
    auto& p=policy_;
    if(kind==2u)return p.request_alarm(now);
    // The existing CURRENT button covers the original four setting pages.
    uint64_t mask=0;
    if(kind==1u)mask=uint64_t(1)<<p.user_rule(6u).page;
    else if(kind==0u)for(const uint16_t reg:{uint16_t(0x03e8),uint16_t(0x042e),uint16_t(0x0442),uint16_t(0x0546)}){
      const int page=p.config_display_index(reg);if(page>=0)mask|=uint64_t(1)<<page;
    }
    else return false;
    const auto allowed=mask&p.refresh_allowed_mask(now)&p.requestable_config;
    if(!allowed||allowed!=mask||(kind==1u&&clock_read_.began)||!p.begin_refresh(now,allowed,false))return false;
    if(kind==1u)clock_read_={now?now:1u,p.started,p.source_floor,sync_after_read};
    return true;
  }
  bool xtr_clock_read_pending()const{return clock_read_.began!=0u;}
  // -1 expired/retired, 0 no intent, 1 awaiting receipt, 2 read complete,
  // 3 explicit Sync Now may continue through its existing command button.
  int xtr_clock_read_progress(uint32_t now){
    if(!clock_read_.began)return 0;
    auto& p=policy_;
    if(!common_xtr_selected()||!selected_transport_current(now,false)||
       clock_read_.session!=p.started||clock_read_.floor!=p.source_floor||
       uint32_t(now-clock_read_.began)>120000u||
       (clock_read_.sync&&!routine_user_enabled(now))){
      clock_read_={};return -1;
    }
    const auto page=p.user_rule(6u).page;
    if(page>=universal_rc3::cm930_transport::config_n){clock_read_={};return -1;}
    const auto& im=p.config_images[page];int64_t seconds=0;
    if(!xtr_clock_seconds(now,seconds)||!im.stamp||int32_t(im.stamp-clock_read_.began)<0)return 1;
    if(clock_read_.sync&&(!p.user_context(6u,now)||p.service_queue_count||p.oem_service_test_locked()))return 1;
    const bool sync=clock_read_.sync;clock_read_={};return sync?3:2;
  }
  std::string selected_raw_config_page(uint16_t start,uint32_t now)const{
    const auto& p=policy_;
    if(!universal_selected()||!selected_transport_current(now,false))return "UNAVAILABLE / native source not current";
    const int page=p.config_display_index(start);
    if(page<0||universal_rc3::cm930_transport::pages()[page].address!=start)return "UNAVAILABLE / unknown page";
    const auto& im=p.config_images[page];
    if(!p.owned_config_image_fresh(page,im.qty,now,600000u))return "UNAVAILABLE / no fresh same-session page";
    char b[24];std::snprintf(b,sizeof(b),"%04X/%u raw:",unsigned(start),unsigned(im.qty));std::string out=b;
    for(unsigned j=0;j<im.qty;++j){std::snprintf(b,sizeof(b)," %04X",unsigned(im.words[j]));out+=b;}
    return out;
  }
  std::string xtr_raw_config_page(uint16_t start,uint32_t now)const{
    return common_xtr_selected()?selected_raw_config_page(start,now):"UNAVAILABLE / XTR source not selected";
  }
  std::string selected_command_status(uint32_t now,bool clock)const{
    const auto& p=policy_;const auto& r=clock?p.clock_receipt:p.boost_receipt;
    if(!r.began)return "NOT RUN / no command since current engine start";
    if(!selected_transport_current(now,false)||!p.command_receipt_current(r))
      return "HISTORICAL / command source retired; inspect panel";
    if(r.state==p.user_confirmed)return clock?
      "COMPLETE / POSITIVE / controller RTC readback confirmed":
      "COMPLETE / POSITIVE / controller top-up active observed; heat delivery not inferred";
    if(r.state==p.user_failed)return "COMPLETE / INCONCLUSIVE / inspect controller; no automatic retry";
    return p.user_status(now);
  }
  std::string xtr_command_status(uint32_t now,bool clock)const{
    return selected_command_status(now,clock);
  }
  bool read_xtr_runtime_word(uint16_t reg,uint32_t now,uint16_t& out,uint32_t ttl=90000u)const{
    const auto& u=rt_.universal;const auto& t=rt_.transport;
    return common_xtr_selected()&&selected_session_source(now,false)&&
      policy_.xtr_runtime_word(reg,out,cache_,u.cm930u_words,u.cm930u_stamps,now,
                              t.thermia_last_valid_frame_ms,uint16_t(u.cm930u_trial_target>>16),ttl);
  }
  bool read_xtr_config_word(uint16_t reg,uint32_t now,uint16_t& out,uint32_t age=300000u)const{
    const auto& u=rt_.universal;const auto& t=rt_.transport;
    return common_xtr_selected()&&selected_session_source(now,false)&&
      policy_.xtr_config_word(reg,out,age,u.cm930u_words,u.cm930u_stamps,now,
                             t.thermia_last_valid_frame_ms,uint16_t(u.cm930u_trial_target>>16));
  }
  // Read-only HA consumers may retain a still-fresh original image.
  // The strict reader above remains unchanged for every other caller.
  bool read_xtr_display_config_word(uint16_t reg,uint32_t now,uint16_t& out,uint32_t age=300000u)const{
    const auto& u=rt_.universal;const auto& t=rt_.transport;
    return common_xtr_selected()&&selected_transport_current(now,false)&&
      policy_.xtr_config_word(reg,out,age,u.cm930u_words,u.cm930u_stamps,now,
                             t.thermia_last_valid_frame_ms,uint16_t(u.cm930u_trial_target>>16),true);
  }
  // Existing Stop Trace RX-age diagnostics need the selected controller
  // observation, not the historical Reference XTR session epoch.
  // Age is diagnostic only: a stale age is not a fresh runtime value.
  float xtr_runtime_rx_age(uint16_t start,uint16_t count,uint32_t now)const{
    const auto& u=rt_.universal;const auto& t=rt_.transport;
    if(!common_xtr_selected()||!selected_transport_current(now,false)||
       !policy_.xtr_read_identity(u.cm930u_words,u.cm930u_stamps,now,t.thermia_last_valid_frame_ms,
                                 uint16_t(u.cm930u_trial_target>>16)))return NAN;
    const int page=universal_rc3::cm930_transport::page_index(start,count,false);
    const uint32_t stamp=cache_.stamp_at(start);
    using R=::thermia_clean::read_transaction::RegisterReceipt;
    if(page<0||!(policy_.page_mask&(uint64_t(1)<<page))||
       !R::source_current(stamp,policy_.source_floor,now))return NAN;
    bool exact=false;
    for(const auto& shape:cache_.shapes)
      if(shape.start==start&&shape.count==count&&shape.stamp==stamp){exact=true;break;}
    if(!exact||!::thermia_clean::read_lifecycle::coherent_receipt_span(count,stamp,
       [&](unsigned j){return cache_.stamp_at(uint16_t(start+j));},[](unsigned){return true;}))return NAN;
    return float(uint32_t(now-stamp))/1000.0f;
  }
  float read_user_setting(unsigned key,uint32_t now,bool xtr_selected)const{
    int value=0;
    return selected_session_source(now,xtr_selected)&&policy_.user_observed(key,now,value,selected_transport_current(now,xtr_selected))?float(value):NAN;
  }
  // Explicit HA test control; the shared native owner alone handles the
  // eventual controller exchange. No direct UART call or background retry.
  bool request_oem_service_refresh(uint32_t now){
    // Never dispatch this experiment into the qualified reference route.
    // A selected alternate XTR uses exactly the same owner/identity fence.
    return !rt_.universal.cm930u_pending_start&&selected_session_source(now,false)&&
      policy_.request_oem_service_refresh(now);
  }
  // Explicit activation only; retain the exact existing selected-owner fence.
  uint64_t request_oem_periodic_trial(uint32_t now){
    if(rt_.universal.cm930u_pending_start||!selected_session_source(now,false))return 0u;
    return policy_.request_oem_periodic_trial(now);
  }
  bool oem_service_test_action(unsigned action,uint32_t now,unsigned descriptor=14u){
    return !rt_.universal.cm930u_pending_start&&selected_session_source(now,false)&&
      policy_.oem_service_test_action(action,now,descriptor);
  }
  uint32_t individual_session(uint32_t now,bool xtr_selected)const{
    const auto& p=policy_;
    if(!selected_transport_current(now,xtr_selected)||!p.ongoing||p.write_mode||
       p.resync_active||
       p.resync_pending||p.user_pending()||p.edit_pending())return 0u;
    return p.started;
  }
  // Normal User controls reuse the existing explicit Write User lease.
  // On Universal its epoch is the actual current controller source floor;
  // the reference route cannot consume it (write_active is false here).
  uint32_t routine_user_session(uint32_t now,bool scalar_scope=false)const{
    return ::thermia_clean::native_build_policy::user_parameter_control&&
      (scalar_scope?routine_scalar_route_selected(true):common_xtr_selected())&&selected_transport_current(now,false)&&
      policy_.ongoing&&policy_.started&&policy_.source_floor&&!policy_.write_mode?
      policy_.source_floor:0u;
  }
  bool routine_user_enabled(uint32_t now,bool scalar_scope=false)const{
    const auto& t=rt_.transactions;
    const auto session=routine_user_session(now,scalar_scope);
    return session&&t.w2r25_heating_session_active&&t.w2r25_heating_session_epoch==session;
  }
  bool routine_user_enable(uint32_t now,bool scalar_scope=false){
    const auto session=routine_user_session(now,scalar_scope);
    if(!session)return false;
    auto& t=rt_.transactions;
    t.w2r25_heating_session_active=true;t.w2r25_heating_session_epoch=session;
    t.w2r77_auto_lease=false;t.w2r77_auto_requested=false;t.w2r77_auto_revoke_pending=false;
    return true;
  }
  void routine_user_disable(){
    if(clock_read_.sync)clock_read_={}; // revoke pending manual clock continuation immediately
    auto& t=rt_.transactions;
    t.w2r25_heating_session_active=false;t.w2r25_heating_session_epoch=0u;
    policy_.routine_queue_cancel_scope(false,"CANCELLED / Write User disabled");
    policy_.cancel_deferred_calendar("CANCELLED / Write User disabled");
    if(policy_.user_pending()&&!::thermia_clean::universal_user_controls::xtr_service_test(policy_.user.key))
      policy_.user_fail("Write User disabled / inspect panel after any delivered page");
    if(policy_.edit_pending())policy_.edit_fail("Write User disabled / inspect calendar after any delivered page");
  }
  // Existing Calendar HA staging fields are a UI projection, not a second
  // controller cache. All Apply/Clear operations use Policy::edit_*.
  bool routine_calendar_ready(uint32_t now)const{
    const auto& c=rt_.calendar;const auto& p=policy_;
    return routine_user_session(now)&&c.cal32_loaded&&
      c.cal32_source_epoch==p.source_floor&&c.cal32_selected>=1u&&c.cal32_selected<=32u&&
      p.edit_same_session()&&p.edit.f==(c.cal32_selected-1u)/8u&&
      p.edit.slot==(c.cal32_selected-1u)%8u&&!p.edit_pending()&&
      (p.edit.state==cm930_modern::RuntimePolicy::edit_staged||
       ((p.edit.state==cm930_modern::RuntimePolicy::edit_confirmed||
         p.edit.state==cm930_modern::RuntimePolicy::edit_restored)&&p.edit.target==c.cal26_original_record));
  }
  bool routine_calendar_dirty()const{
    const auto& c=rt_.calendar;
    if(!c.cal32_loaded)return false;
    const auto& r=c.cal26_original_record;
    const unsigned mode=policy_.calendar_empty(r)?1u:(r[0]==0u?0u:1u);
    if(c.cal26_stage_mode!=mode||c.cal32_stage!=c.cal32_original)return true;
    constexpr unsigned dates[]={3,4,5,8,9,10};
    for(unsigned k=0;k<6u;++k)if(c.cal26_dates[k]!=r[dates[k]])return true;
    return false;
  }
  bool routine_calendar_refresh(uint32_t now){
    auto& p=policy_;
    if(!routine_user_session(now)||p.edit_pending()||p.service_queue_count||p.calendar_deferred.active)return false;
    const uint64_t mask=((uint64_t(1)<<p.calendar_pages)-1u)<<p.calendar_first;
    // Explicit read only; do not create a pending write or mark a page fresh.
    if(!p.begin_refresh(now,mask,false))return false;
    auto& c=rt_.calendar;
    c.cal32_loaded=false;c.cal32_source_epoch=0u;c.cal32_need_hydrate=true;
    return true;
  }
  bool routine_calendar_select(unsigned selected){
    if(selected<1u||selected>32u||policy_.edit_pending())return false;
    policy_.calendar_deferred={}; // explicit selection/discard cancels unsent Apply
    auto& c=rt_.calendar;
    c.cal32_selected=uint8_t(selected);c.cal32_loaded=false;
    c.cal32_source_epoch=0u;c.cal32_need_hydrate=true;
    c.cal26_status_latched=false;
    return true;
  }
  void routine_calendar_project(const std::array<uint16_t,12>& r,bool programmed,uint32_t now){
    auto& c=rt_.calendar;
    c.cal26_original_record=r;c.cal32_programmed=programmed;c.cal32_mode=r[0];
    c.cal26_stage_mode=policy_.calendar_empty(r)?1u:(r[0]==0u?0u:1u);
    constexpr unsigned offsets[]={1,2,6,7,11},dates[]={3,4,5,8,9,10};
    for(unsigned k=0;k<5u;++k)c.cal32_original[k]=c.cal32_stage[k]=r[offsets[k]];
    for(unsigned k=0;k<6u;++k)c.cal26_dates[k]=r[dates[k]];
    c.cal32_source_epoch=policy_.source_floor;c.cal32_source_ms=now;
    c.cal32_loaded=true;c.cal32_need_hydrate=false;c.cal32_read_once=false;
    c.cal26_status_latched=false;
  }
  bool routine_calendar_sync(uint32_t now){
    auto& c=rt_.calendar;auto& p=policy_;
    if(p.calendar_deferred.active){
      routine_calendar_tick(now);
      if(!p.calendar_deferred.active){p.calendar_deferred.report=false;return true;}
      return false;
    }
    // Cancellation may also be raised by the scalar/lifecycle path before
    // this editor tick. Publish it once through the existing HA status.
    if(p.calendar_deferred.report){p.calendar_deferred.report=false;return true;}
    if(!routine_user_session(now)){
      c.cal32_loaded=false;c.cal32_source_epoch=0u;c.cal32_need_hydrate=true;return false;
    }
    if(p.edit_pending())return false;
    if(c.cal32_selected<1u||c.cal32_selected>32u)return false;
    const unsigned f=(c.cal32_selected-1u)/8u,slot=(c.cal32_selected-1u)%8u;
    if(c.cal32_loaded&&c.cal32_source_epoch==p.source_floor&&p.edit_same_session()&&
       p.edit.f==f&&p.edit.slot==slot&&!c.cal32_need_hydrate){
      if(p.edit.state==cm930_modern::RuntimePolicy::edit_confirmed||
         p.edit.state==cm930_modern::RuntimePolicy::edit_restored){
        std::array<uint16_t,12> r{};bool programmed=false;
        if(p.calendar_record_owned(f,slot,now,r,programmed)&&r==p.edit.target&&
           (r!=c.cal26_original_record||programmed!=c.cal32_programmed)){
          routine_calendar_project(r,programmed,now);return true;
        }
      }
      // When the user has not staged a change, reflect a newly committed
      // external panel edit. Do not overwrite a dirty or failed editor.
      if(p.edit.state==cm930_modern::RuntimePolicy::edit_staged&&!routine_calendar_dirty()){
        std::array<uint16_t,12> r{};bool programmed=false;
        if(p.calendar_record_owned(f,slot,now,r,programmed)&&
           (r!=c.cal26_original_record||programmed!=c.cal32_programmed)&&p.edit_load(f,slot,now)){
          routine_calendar_project(p.edit.original,p.edit.original_programmed,now);return true;
        }
      }
      return false; // never discard unsaved HA fields during maintenance
    }
    if(!p.edit_load(f,slot,now))return false;
    routine_calendar_project(p.edit.original,p.edit.original_programmed,now);return true;
  }
  std::array<uint16_t,12> routine_calendar_input()const{
    const auto& c=rt_.calendar;
    std::array<uint16_t,12> input{};
    input[0]=c.cal26_stage_mode;
    for(unsigned i=0;i<5u;++i)input[1u+i]=c.cal32_stage[i];
    for(unsigned i=0;i<6u;++i)input[6u+i]=c.cal26_dates[i];
    return input;
  }
  bool routine_calendar_target(bool clear,std::array<uint16_t,12>& target)const{
    const auto& c=rt_.calendar;const auto& p=policy_;
    target=p.empty_record();
    if(clear)return true;
    const auto& a=c.cal32_stage;const auto& d=c.cal26_dates;
    if(a[0]>59u||a[1]>23u||a[2]>59u||a[3]>23u)return false;
    if(c.cal26_stage_mode==1u){
      if(!p.weekly_interval(a[1]*60u+a[0],a[3]*60u+a[2],a[4],true))return false;
      if(!p.calendar_empty(c.cal26_original_record))target=c.cal26_original_record;
      target[0]=1u;target[1]=a[0];target[2]=a[1];target[6]=a[2];target[7]=a[3];target[11]=a[4];
    }else if(c.cal26_stage_mode==0u){
      target={{0u,a[0],a[1],d[0],d[1],d[2],a[2],a[3],d[3],d[4],d[5],0u}};
    }else return false;
    return p.edit_record_ok(target);
  }
  // Existing three-second editor sync consumes this one explicit intent.
  // Wait behind scalar work and maintenance; never replay a delivered write.
  void routine_calendar_tick(uint32_t now){
    auto& p=policy_;auto& c=rt_.calendar;auto& q=p.calendar_deferred;
    if(!q.active)return;
    auto cancel=[&](const char* reason){p.cancel_deferred_calendar(reason);};
    if(!routine_user_enabled(now)||!p.edit_same_session()||
       p.started!=q.session||p.source_floor!=q.floor||p.version!=q.version||p.model!=q.model||
       !c.cal32_loaded||c.cal32_source_epoch!=q.floor||
       c.cal32_selected!=q.f*8u+q.slot+1u||c.cal26_original_record!=q.original||
       c.cal32_programmed!=q.programmed||routine_calendar_input()!=q.input||
       (p.edit_alarm_stamp&&!p.edit_alarm_clear)){
      cancel("CANCELLED / Calendar source, input, enable or alarm changed");return;
    }
    if(uint32_t(now-q.queued)>=90000u){
      cancel("CANCELLED / deferred Calendar Apply expired");return;
    }
    if(p.edit_pending()||!p.edit_context(now))return;
    uint64_t missing=0u;
    for(unsigned i=0;i<p.calendar_pages;++i)
      if(!p.calendar_page_fresh(i,now))missing|=uint64_t(1)<<(p.calendar_first+i);
    if(missing){
      if(q.refresh_requested||(missing&~p.refresh_allowed_mask(now))||
         !p.begin_refresh(now,missing,false)){
        cancel("CANCELLED / fresh calendar receipt unavailable");return;
      }
      q.refresh_requested=true;q.reason="QUEUED / refreshing calendar pages";return;
    }
    std::array<uint16_t,12> current{};bool programmed=false;
    if(!p.calendar_record_owned(q.f,q.slot,now,current,programmed)||
       current!=q.original||programmed!=q.programmed){
      cancel("CANCELLED / controller record or programmed bit changed; reload");return;
    }
    if(!p.edit_alarm_ok(now)){
      if(q.alarm_requested||!p.request_alarm(now)){
        cancel("CANCELLED / clear controller alarm receipt unavailable");return;
      }
      q.alarm_requested=true;q.reason="QUEUED / waiting for clear controller alarm receipt";return;
    }
    // Load the unchanged record from fresh owned data, then use the exact
    // existing multi-page writer and independent occupancy verification.
    const auto desired=q.desired;const unsigned f=q.f,slot=q.slot;
    q.active=false;q.reason=nullptr;
    if(!p.edit_load(f,slot,now)||!p.edit_arm_record(f,slot,desired,now)){
      q.reason="CANCELLED / Calendar Apply failed revalidation; inspect editor";
      q.report=true;p.edit.why=q.reason;
    }
  }
  bool routine_calendar_apply(bool clear,uint32_t now){
    auto& c=rt_.calendar;auto& p=policy_;auto& q=p.calendar_deferred;
    if(q.active){p.edit.why=q.reason;return false;}
    if(!routine_user_enabled(now)||!routine_calendar_ready(now))return false;
    q={};
    std::array<uint16_t,12> desired{};
    if(!routine_calendar_target(clear,desired)||desired==c.cal26_original_record){
      p.edit.why="invalid record or no change";return false;
    }
    if(p.edit_alarm_stamp&&!p.edit_alarm_clear){p.edit.why="controller alarm active";return false;}
    q.active=true;q.queued=now;q.session=p.started;q.floor=p.source_floor;
    q.version=p.version;q.model=p.model;q.f=(c.cal32_selected-1u)/8u;q.slot=(c.cal32_selected-1u)%8u;
    q.original=c.cal26_original_record;q.programmed=c.cal32_programmed;
    q.desired=desired;q.input=routine_calendar_input();
    q.reason="QUEUED / await idle lane and fresh calendar receipt";p.edit.why=q.reason;
    routine_calendar_tick(now);
    return q.active||p.edit_pending();
  }
  // Ordinary Service grants may stage one additional intent while a prior
  // Service edit is pending. Generic User grants still require an idle lane.
  uint32_t service_ha_session(uint32_t now,bool xtr_selected,bool routine=false)const{
    if(!::thermia_clean::native_build_policy::service_parameter_control||
       !common_xtr_selected()||!selected_transport_current(now,xtr_selected)||!policy_.ongoing||
       !policy_.started||!policy_.source_floor)return 0u;
    // Routine enable is a source-bound use of the existing grant fields.
    // It survives maintenance/queue occupancy, not source retirement.
    // Every actual edit still enters service_ha_submit and its live guards.
    return routine?policy_.source_floor:(policy_.service_ha_ready(now)?policy_.started:0u);
  }
  // Existing explicit admission uses this engine's own policy and cache.
  template<class Transport,class Registry,class S,class A>
  void admit_foreign(S s,A a,ForeignAdmissionConfig cfg) {
    ::thermia_clean::native_engine::foreign_admission<Transport,Registry>(policy_,cache_,s,a,cfg);
  }
  // Existing one-second maintenance uses the very same policy as RX and TX
  // admission. No second instance, timer, authorization or retry is created.
  template<class Install,class Saved,class Label,class Start>
  void periodic_foreign(Install& install,Saved& saved,uint32_t tick,
                        bool modern,bool atec,Label&& label,Start&& start,bool automatic_cold=false) {
    auto& u=rt_.universal;auto& s=rt_.session;auto& t=rt_.transport;
    // Existing lifecycle tick remains the sole scheduler. Save a pristine
    // installation preference before ordinary admission; no direct start/TX.
    if(automatic_cold&&LifecycleCoordinator::pristine_automatic_installation(install,saved)){
      if(s.w2r36_abort_latched)install=2u;
      else automatic_onboarding(tick,install,saved,false,modern,atec,automatic_cold);
    }
    ::thermia_clean::native_engine::foreign_recovery(policy_,
      foreign_recoveryState{s.c5bo_peer_native_reply_seen,install,u.cm930u_native_conflict,
        u.cm930u_pending_start,saved,u.cm930u_trial_route,u.cm930u_trial_target,
        t.s92_v5_ambiguous_count,t.s92_v5_crc_shadow_disagreements,s.svc32_peer_latched,
        t.thermia_parser_resync_count,t.thermia_rx_buffer_drop_count,s.w2r36_abort_latched,s.write_active},
      foreign_recoveryActions{label,start},tick,modern,atec,cm930_modern::transport,cm930_modern::stopped,automatic_cold);
    if(!u.cm930u_trial_route&&!u.cm930u_trial_target&&!saved)u.cm930u_trial_label.clear();
  }
  // Reference watchdog retains its 250ms scheduling and synchronous stop
  // fence: recovery consumes the tick before any deadline action can run.
  template<class Recovery,class Deadlines>
  static void periodic_reference(Recovery&& recovery,Deadlines&& deadlines) {
    if(recovery())deadlines();
  }
  // Called in the original alternate route after common observations.
  // The synchronous send callback is the existing central owner, not a second sender.
  template<class ApprovalProvider,class OwnerSend,class PassivePublish>
  void process_foreign(const std::vector<uint8_t>& bytes,uint32_t now_ms,
                       bool cm930u_source_reset,bool cm930u_isolated_offer,
                       ForeignTransactionRefs s,ForeignTransactionConfig cfg,
                       ApprovalProvider&& approval_provider,OwnerSend&& owner_send,
                       PassivePublish&& passive_publish) {
    auto &policy=policy_;
    if(cm930u_source_reset)
      policy.on_source_boundary(s.cm930u_words,s.cm930u_stamps,bytes.data(),bytes.size(),now_ms,
        rt_.transport.thermia_last_s02_ms);
    policy.observe(bytes.data(),bytes.size(),now_ms,false);
    if(policy.active() && (s.cm930u_native_conflict || s.svc32_peer_latched || s.write_active))
      policy.stop("native owner or XTR identity lock");
    policy.tick(now_ms,s.w2r36_abort_latched,s.thermia_parser_resync_count,
      s.thermia_rx_buffer_drop_count,s.s92_v5_ambiguous_count,s.s92_v5_crc_shadow_disagreements);
    policy.identity(s.cm930u_words,s.cm930u_stamps,now_ms);
    std::array<uint8_t,21> approval{};
    const bool approved=policy.active() && cfg.private_approval_enabled && cm930_modern::challenge(bytes.data(),bytes.size()) &&
      approval_provider(bytes,approval);
    const auto offer=policy.prepare(bytes.data(),bytes.size(),now_ms,
      cm930u_isolated_offer,approved?approval.data():nullptr);
    if(offer.len) ::thermia_clean::read_transaction::dispatch_owned_response(
      [&](){return owner_send(offer.bytes.data(),offer.len,&offer);},
      [&](){
        policy.commit(offer,millis());
        ESP_LOGI("cm930u_tx","\033[1;31m[TX] Universal response sent / kind=%u / length=%u / total=%u\033[0m",
          unsigned(offer.kind),unsigned(offer.len),unsigned(policy.tx));
      },
      [&](){if(offer.retained_alarm!=cm930_modern::AlarmAction::none)
        policy.stop("XTR retained entry owner refused");}); // no retry or grant
    // Metadata-only event trace follows the original synchronous owner path.
    policy.trace_cold_challenge(bytes.data(),bytes.size(),now_ms);
    // U028: native reply timing remains ahead of observational publication.
    // Run even when policy is stopped, recovering or ABORT is latched.
    passive_publish(true);
  }
  // Admission only. The caller retains the original physical I/O and accounting.
  // Recheck the existing exact response policy at the original final boundary.
  template<class XtrSelected,class UartAvailable,class DirectionActive,class ReadWord,class ApprovalProvider>
  bool admit_foreign_offer(const std::vector<uint8_t>& bytes,uint8_t fc,
                           const uint8_t* payload,size_t length,const cm930_modern::Offer* modern,
                           bool owner_busy,bool cm930u_isolated_offer,
                           ForeignTransactionRefs s,ForeignTransactionConfig cfg,
                           XtrSelected&& xtr_selected,UartAvailable&& uart_available,
                           DirectionActive&& direction_active,ReadWord&& read_word,
                           ApprovalProvider&& approval_provider) {
    auto &policy=policy_;
    policy.tick(millis(),s.w2r36_abort_latched,s.thermia_parser_resync_count,
      s.thermia_rx_buffer_drop_count,s.s92_v5_ambiguous_count,s.s92_v5_crc_shadow_disagreements,false);
    if(!::thermia_clean::native_engine::LifecycleCoordinator::alternate_selected(cfg.modern_enabled,cfg.atec_enabled,s.cm930u_trial_route) || xtr_selected() ||
       ((cfg.modern_enabled || s.cm930u_trial_route==1u) && (cfg.atec_enabled || s.cm930u_trial_route==2u)) || policy.is_atec!=(cfg.atec_enabled || s.cm930u_trial_route==2u) ||
       !policy.active() || s.cm930u_native_conflict || owner_busy || s.write_active || s.svc32_peer_latched ||
       !cm930u_isolated_offer || s.s92_v5_pending_bytes || uart_available() ||
       direction_active() || payload!=modern->bytes.data() ||
       length!=modern->len || !length || length>cm930_modern::max_reply || !cm930_modern::crc_ok(payload,length)) {
      policy.stop("sole owner refused modern offer"); return false;
    }
    // No second TX path. Recheck exact response class at the common physical boundary.
    using Wire=::thermia_clean::read_transaction::WireMatch;
    const bool ack=modern->kind==cm930_modern::ack && fc==0x10u &&
      Wire::export_ack(bytes.data(),bytes.size(),payload,length);
    const bool mbx=modern->kind==cm930_modern::mailbox && fc==0x03u &&
      Wire::read_request(bytes.data(),bytes.size(),{0x0708u,6u}) &&
      Wire::read_reply(payload,length,6u) &&
      ((payload[3]==0u && payload[4]==0u) || (policy.edit_signal()!=0u && s.cm930u_trial_route==(policy.is_atec?2u:1u) && !s.cm930u_native_conflict) || (policy.user_signal()!=0u && policy.user_signal_word()==0u && s.cm930u_trial_route!=0u && !s.cm930u_native_conflict)) &&
      ((payload[5]==0u && payload[6]==0u) || (cfg.atec_write_enabled && policy.write_mode) || (policy.user_signal()!=0u && policy.user_signal_word()==1u && s.cm930u_trial_route!=0u && !s.cm930u_native_conflict)) &&
      policy.mailbox_allowed(*modern,millis());
    const bool setting=cfg.atec_write_enabled && (cfg.atec_enabled || s.cm930u_trial_route==2u) &&
      modern->kind==cm930_modern::setting && fc==0x03u && bytes.size()==8u &&
      read_word(bytes,2)==cm930_atec_write::start && read_word(bytes,4)==cm930_atec_write::qty &&
      policy.setting_allowed(*modern);
    const bool config_read=modern->kind==cm930_modern::config_read &&
      fc==0x03u && bytes.size()==8u && policy.config_read_allowed(*modern,read_word(bytes,2),read_word(bytes,4),millis());
    std::array<uint8_t,21> check{};
    const bool auth=modern->kind==cm930_modern::auth && length==21u && cfg.private_approval_enabled &&
      approval_provider(bytes,check) && std::equal(payload,payload+length,check.begin());
    const bool calendar_edit=modern->kind==cm930_modern::calendar_edit_page && fc==0x03u && bytes.size()==8u &&
      !s.cm930u_native_conflict && !s.w2r36_abort_latched && s.cm930u_trial_route==(policy.is_atec?2u:1u) &&
      policy.edit_page_allowed(*modern,read_word(bytes,2),read_word(bytes,4),millis());
    const bool user_edit=modern->kind==cm930_modern::user_edit_page && fc==0x03u && bytes.size()==8u &&
      !s.cm930u_native_conflict && !s.w2r36_abort_latched && s.cm930u_trial_route==(policy.is_atec?2u:1u) &&
      policy.user_page_allowed(*modern,read_word(bytes,2),read_word(bytes,4),millis());
    if(policy.legacy_profile() && !policy.legacy_write_offer_allowed(*modern,bytes.size()>=6u?read_word(bytes,2):0u,bytes.size()>=6u?read_word(bytes,4):0u,millis())) {policy.stop("legacy offer outside authorized user/calendar scope");return false;}
    if(!(ack||mbx||auth||setting||config_read||calendar_edit||user_edit)) {policy.stop("modern response class denied");return false;}
    if(modern->retained_alarm!=cm930_modern::AlarmAction::none&&!policy.retained_offer_current(*modern)){
      policy.stop("retained current request denied");return false;
    }
    delay_microseconds_safe(1000);
    if(uart_available() || s.w2r36_abort_latched) {
      policy.stop("bus not idle at final offer");return false;
    }
    return true;
  }
};
// One lazy engine instance shared by UART and interval callbacks. Reference
// watchdog entry is static and need not instantiate the alternate policy.
inline UniversalNativeEngine& native_engine_instance() {
  static UniversalNativeEngine engine(migration_runtime::runtime());
  return engine;
}
} // namespace thermia_clean::native_engine

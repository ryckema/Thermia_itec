#pragma once
#include <cstdint>
#include <cstddef>
#include <esphome/core/hal.h>
#include <esphome/core/log.h>
namespace thermia_clean::native_engine {
using namespace esphome;
// Shared descriptor verification. No permission or transport acceptance implied.
template<class Geometry>
inline bool descriptor_geometry_matches(const Geometry& geometry,uint8_t d,uint16_t saved_page,uint8_t saved_count,uint16_t page,uint8_t count,uint8_t word) {
  if (d < 1u || d > 25u || geometry.size() != 175u) return false;
  const size_t offset = 7u * (size_t(d) - 1u);
  return geometry[offset] == page && geometry[offset+1u] == count &&
         geometry[offset+2u] == word && saved_page == page && saved_count == count;
}
template<class Snapshot,class GeometryMatch>
inline bool descriptor_readback_matches(const Snapshot& snapshot,uint16_t saved_page,uint16_t target,const uint16_t *actual,uint8_t count,uint8_t word,uint8_t *other_changes,GeometryMatch& geometry_matches) {
  *other_changes = 0u;
  if (actual == nullptr || word >= count || count > 33u || !geometry_matches(saved_page,count,word)) return false;
  for (uint8_t i=0; i<count; ++i)
    if (i != word && actual[i] != snapshot[i]) ++(*other_changes);
  return actual[word] == target && *other_changes == 0u;
}
// Shared controller-origin legacy semantic readback, not a TX grant.
// Called inside the unchanged existing exact FC16 shape and session fences.
template<class T0,class T1,class T2,class T3,class T4,class T5,class T6,class T7,class T8,class T9,class T10,class T11,class T12,class T13,class T14,class T15,class T16,class T17,class T18,class T19,class T20,class T21,class T22,class T23,class T24,class T25,class T26,class T27,class T28,class T29,class T30,class T31,class T32,class T33,class T34,class T35,class T36,class T37,class T38,class T39,class T40,class T41,class T42>
struct LegacyReadbackState {
  T0& exp378_arm_ms;
  T1& exp378_cache_ms;
  T2& exp378_refresh_for_write;
  T3& exp379_arm_ms;
  T4& exp379_cache_ms;
  T5& exp379_dirty_mask;
  T6& exp379_refresh_for_write;
  T7& exp380_arm_ms;
  T8& exp380_cache_ms;
  T9& exp380_confirmed_mode;
  T10& exp380_refresh_for_write;
  T11& exp383_confirmed_link;
  T12& exp430_cache_ms;
  T13& exp430_confirmed_count;
  T14& exp430_count;
  T15& exp430_original;
  T16& exp430_page;
  T17& exp430_target;
  T18& exp430_word;
  T19& exp441_target_id;
  T20& exp442_cache_0442;
  T21& exp442_cache_0546;
  T22& exp444_cache_042e;
  T23& native_current_042e_confirmed_words;
  T24& native_current_042e_words;
  T25& native_current_0442_confirmed_words;
  T26& native_current_0442_words;
  T27& native_current_0546_words;
  T28& native_heating_cache_words;
  T29& native_legacy_desired_ms;
  T30& native_legacy_lifecycle_queue_ms;
  T31& native_legacy_lifecycle_state;
  T32& native_legacy_lifecycle_sync_valid;
  T33& native_legacy_original_value;
  T34& native_legacy_selector_ms;
  T35& native_legacy_target_value;
  T36& native_legacy_target_word;
  T37& native_rx_page_ms;
  T38& native_rx_page_valid;
  T39& native_transaction_state;
  T40& oemw_page_snapshot;
  T41& w2r26_hw_mode_pending;
  T42& write_config_synced;
};
template<class T0,class T1,class T2,class T3,class T4,class T5,class T6,class T7,class T8,class T9,class T10,class T11,class T12,class T13,class T14,class T15,class T16,class T17,class T18,class T19,class T20,class T21,class T22,class T23,class T24,class T25,class T26,class T27,class T28,class T29,class T30,class T31,class T32,class T33,class T34,class T35,class T36,class T37,class T38,class T39,class T40,class T41,class T42>
LegacyReadbackState(T0&,T1&,T2&,T3&,T4&,T5&,T6&,T7&,T8&,T9&,T10&,T11&,T12&,T13&,T14&,T15&,T16&,T17&,T18&,T19&,T20&,T21&,T22&,T23&,T24&,T25&,T26&,T27&,T28&,T29&,T30&,T31&,T32&,T33&,T34&,T35&,T36&,T37&,T38&,T39&,T40&,T41&,T42&)->LegacyReadbackState<T0,T1,T2,T3,T4,T5,T6,T7,T8,T9,T10,T11,T12,T13,T14,T15,T16,T17,T18,T19,T20,T21,T22,T23,T24,T25,T26,T27,T28,T29,T30,T31,T32,T33,T34,T35,T36,T37,T38,T39,T40,T41,T42>;
template<class T0,class T1,class T2,class T3,class T4,class T5,class T6,class T7,class T8,class T9,class T10,class T11,class T12,class T13,class T14,class T15>
struct LegacyReadbackActions {
  T0 exp378_current_mode;
  T1 exp378_opstart_ht_control;
  T2 exp378_status;
  T3 exp378_sww_enabled_control;
  T4 exp378_sww_mode_control;
  T5 exp378_verwarmingstijd_control;
  T6 exp379_cooling_active_control;
  T7 exp379_cooling_enabled_control;
  T8 exp379_cooling_temp_control;
  T9 exp379_cooling_time_control;
  T10 exp379_hyst_high_control;
  T11 exp379_hyst_low_control;
  T12 exp379_room_sensor_control;
  T13 exp379_status;
  T14 exp380_operation_mode_control;
  T15 exp380_status;
};
template<class T0,class T1,class T2,class T3,class T4,class T5,class T6,class T7,class T8,class T9,class T10,class T11,class T12,class T13,class T14,class T15>
LegacyReadbackActions(T0,T1,T2,T3,T4,T5,T6,T7,T8,T9,T10,T11,T12,T13,T14,T15)->LegacyReadbackActions<T0,T1,T2,T3,T4,T5,T6,T7,T8,T9,T10,T11,T12,T13,T14,T15>;
template<bool ExtraControls,class S,class A,class Bytes,class Decode,class Transition,class Geometry,class Match,class Pending>
inline void legacy_semantic_readback(S s,A a,const Bytes& bytes,uint16_t st,uint16_t ct,uint8_t bc,uint32_t now_ms,Decode& u16,Transition& native_transition,Geometry& w2r7_geometry_matches,Match& w2r7_fc16_matches,Pending& ha_oemw_value_pending) {
  auto native_legacy_store_snapshot = [&](uint8_t owner, const uint16_t *page, uint8_t count) {
    if (owner==0u && count==15u) {
      for (uint8_t i=0;i<15u;i++) s.native_current_042e_words[i]=page[i];
    } else if (owner==1u && count==13u) {
      for (uint8_t i=0;i<13u;i++) s.native_current_0442_words[i]=page[i];
    } else if (owner==2u && count==20u) {
      for (uint8_t i=0;i<20u;i++) s.native_current_0546_words[i]=page[i];
    }
  };
  // One exact controller-origin FC16 republish rule: selected word
  // must equal target and EVERY unselected word equal saved CURRENT.
  // Out-of-geometry target returns false, no speculative acceptance.
  auto native_legacy_exact_republish = [&](uint8_t owner, const uint16_t *page,
                                            uint8_t count, uint8_t word,
                                            uint16_t target, uint8_t *extra) -> bool {
    if (extra) *extra=0;
    const uint8_t expected_count=owner==0u?15u:(owner==1u?13u:(owner==2u?20u:0u));
    if (count!=expected_count || word>=count) return false;
    bool exact=true;
    for (uint8_t i=0;i<count;i++) {
      const uint16_t previous=owner==0u?s.native_current_042e_words[i]:
        (owner==1u?s.native_current_0442_words[i]:s.native_current_0546_words[i]);
      const uint16_t wanted=(i==word)?target:previous;
      if (page[i]!=wanted) {
        exact=false;
        if (extra && i!=word) ++(*extra);
      }
    }
    return exact;
  };
  // Original four transitions are centralized, including the
  // intentional 0546 NOOP difference (no arm/cache clear).
  // action 0=CURRENT cached / selector pending, 1=NOOP,
  // 2=exact FC16 confirmed, 3=ABORT/DISABLED (no retry).
  auto native_legacy_fc16_transition = [&](uint8_t owner, uint8_t action) {
    if (owner>=3u) return;
    if (action==0u) {
      s.native_legacy_lifecycle_state[owner]=2u;
    } else if (action==1u || action==2u) {
      s.native_legacy_lifecycle_state[owner]=0u;
      if (owner==0u) {
        s.exp378_refresh_for_write=false;
        if (action==1u || action==2u) { s.exp378_arm_ms=0; s.exp378_cache_ms=0; }
      } else if (owner==1u) {
        s.exp379_refresh_for_write=false;
        if (action==1u || action==2u) { s.exp379_arm_ms=0; s.exp379_cache_ms=0; }
      } else {
        s.exp380_refresh_for_write=false;
        if (action==2u) { s.exp380_arm_ms=0; s.exp380_cache_ms=0; }
      }
      if (action==2u) {
        s.native_legacy_selector_ms[owner]=0u;
        s.native_legacy_desired_ms[owner]=0u;
      }
    } else if (action==3u) {
      s.native_legacy_lifecycle_state[owner]=5u;
      s.native_legacy_lifecycle_queue_ms[owner]=0u;
      if (owner==0u) (void)0;
      else if (owner==1u) s.exp379_dirty_mask=0u;
      else { (void)0; (void)0; }
    }
  };

  // ===============================================================
  // DHW_NATIVE — persistent multi-control 0x042E/count15 semantic write.
  // FIX29: RX geometry is 042E/count15/byteCount30/len39, NOT 0546/count20.
  // Same proven page path as EXP377; exactly one word per transaction.
  // ===============================================================
  if (st==0x042E && ct==15 && bc==30 && bytes.size()==39) {
    uint16_t e378[15];
    for (uint8_t i=0;i<15;i++) e378[i]=u16(bytes,7+size_t(i)*2);
    for (uint8_t i=0;i<15;i++) s.exp444_cache_042e[i]=e378[i];
    s.native_rx_page_ms[1]=now_ms; s.native_rx_page_valid[1]=true;
    // W2R27: invalidate preview on any new controller-owned 042E page.
    // No tx path consumes the preview and no stale intent may survive refresh.
    if (s.w2r26_hw_mode_pending) {
      s.w2r26_hw_mode_pending=false;
      ESP_LOGI("thermia_w2r26","HW_MODE_PREVIEW_CLEARED reason=NEW_CONTROLLER_042E NO_TX=1");
    }

    // CACHED_WRITE generic descriptors: 13=042F/w1, 14=0433/w5.
    if (s.exp430_page==0x042E && s.exp430_count==15) {
      const uint8_t d=s.exp441_target_id, tw=s.exp430_word;
      const bool match=w2r7_geometry_matches(0x042E, 15, tw);
      if (match && s.native_transaction_state[0]==2) {
        for (uint8_t i=0;i<15;i++) s.oemw_page_snapshot[i]=e378[i];
        const uint16_t cur=e378[tw], target=s.exp430_target;
        s.exp430_original=cur; s.exp430_cache_ms=now_ms;
        // W2R64HW: the original 042E CURRENT-path range test
        // covered D13/D14 only. D24 (Hot Water ON/OFF) accepts
        // 0 and 1, while D13 accepts 0/1/2 (AWAY trial); D14
        // alone is bounded to 1..30. Preserve fail-closed
        // behavior for any unexpected descriptor or value.
        const bool source_ok=(d==13u) ? (cur<=2u) :
          (d==24u) ? (cur<=1u) :
          (d==25u) ? (cur==0u) :
          (d==14u && cur>=1u && cur<=30u);
        const bool target_ok=(d==13u) ? (target<=2u) :
          (d==24u) ? (target<=1u) :
          (d==25u) ? (target==1u) :
          (d==14u && target>=1u && target<=30u);
        if (!source_ok || !target_ok) {
          native_transition(5u /* SEMANTIC_ABORT_THEN_COUNT */);
          ESP_LOGE("thermia_cached_write",
            "\033[31m[CACHED_WRITE] ===== ABORT_RANGE page=042E reg=%04X word=%u id=%u original=%u target=%u NO_DESIRED_TX=1 =====\033[0m",
            unsigned(0x042E + tw),unsigned(tw),unsigned(d),unsigned(cur),unsigned(target));
        } else if (cur==target) {
          native_transition(2u /* SEMANTIC_IDLE_CLEAR_TIMES */);
          ESP_LOGE("thermia_cached_write",
            "\033[38;5;130m[CACHED_WRITE] ===== NOOP page=042E reg=%04X word=%u id=%u value=%u =====\033[0m",
            unsigned(0x042E + tw),unsigned(tw),unsigned(d),unsigned(cur));
        } else {
          native_transition(6u /* SEMANTIC_SOURCE_READY */, now_ms);
          ESP_LOGE("thermia_cached_write",
            "\033[38;5;130m[CACHED_WRITE] ===== CURRENT_CACHED page=042E count=15 reg=%04X word=%u id=%u original=%u target=%u =====\033[0m",
            unsigned(0x042E + tw),unsigned(tw),unsigned(d),unsigned(cur),unsigned(target));
        }
      } else if (match && s.native_transaction_state[0]==5) {
        uint8_t extra=0;
        const bool exact_fc16 = w2r7_fc16_matches(e378, 15, tw, &extra);
        const uint16_t observed=e378[tw];
        if (exact_fc16) {
          const uint16_t old=s.exp430_original, target=s.exp430_target;
          native_transition(1u /* SEMANTIC_CONFIRMED */);
          ESP_LOGE("thermia_cached_write",
            "\033[31m[CACHED_WRITE] ===== WRITE_CONFIRMED page=042E count=15 reg=%04X word=%u id=%u original=%u target=%u observed=%u extraDeltaWords=0 confirmed=%u =====\033[0m",
            unsigned(0x042E + tw),unsigned(tw),unsigned(d),unsigned(old),unsigned(target),unsigned(observed),unsigned(s.exp430_confirmed_count));
        } else {
          native_transition(4u /* SEMANTIC_ABORT_COUNTED */);
          ESP_LOGE("thermia_cached_write",
            "\033[31m[CACHED_WRITE] ===== CONFIRM_MISMATCH page=042E reg=%04X word=%u id=%u expected=%u observed=%u original=%u extraDeltaWords=%u NO_RETRY =====\033[0m",
            unsigned(0x042E + tw),unsigned(tw),unsigned(d),unsigned(s.exp430_target),unsigned(observed),unsigned(s.exp430_original),unsigned(extra));
        }
      }
    }
    s.native_legacy_lifecycle_sync_valid[0]=true;
    // Always retain newest authoritative controller values as OW.
    if (e378[0]<=1) s.native_current_042e_confirmed_words[0]=e378[0];
    if (e378[1]<=2) s.native_current_042e_confirmed_words[1]=e378[1];
    if (e378[5]>=1 && e378[5]<=30) s.native_current_042e_confirmed_words[5]=e378[5];
    if (e378[6]>=5 && e378[6]<=40) s.native_current_042e_confirmed_words[6]=e378[6];

    const bool active378=(s.native_legacy_lifecycle_state[0]>=1 && s.native_legacy_lifecycle_state[0]<=4) || (s.native_legacy_lifecycle_state[0]==6 && s.exp378_refresh_for_write);
    const uint8_t active_word=s.native_legacy_target_word[0];
    // Queued/in-flight NW wins visually; otherwise controller OW is shown.
    if (!(0u&(1u<<0)) && !(active378 && active_word==0) && e378[0]<=1 && !ha_oemw_value_pending(0x042Eu,0u)) ([&](){ if (!ha_oemw_value_pending(0x042Eu,0u)) a.exp378_sww_enabled_control(e378[0]==1); }());
    if (!(0u&(1u<<1)) && !(active378 && active_word==1) && !ha_oemw_value_pending(0x042Eu,1u)) {
      if (e378[1]==0) ([&](){ if (!ha_oemw_value_pending(0x042Eu,1u)) a.exp378_sww_mode_control("Comfort"); }());
      else if (e378[1]==1) ([&](){ if (!ha_oemw_value_pending(0x042Eu,1u)) a.exp378_sww_mode_control("Eco"); }());
      else if (e378[1]==2) ([&](){ if (!ha_oemw_value_pending(0x042Eu,1u)) a.exp378_sww_mode_control("Away"); }());
    }
    if (e378[2]<=1) {
      s.native_current_042e_confirmed_words[2]=e378[2];
      if (!(0u&(1u<<2)) && !(active378 && active_word==2))
        (void)0;
    }
    if (e378[1]==0) a.exp378_current_mode("Comfort");
    else if (e378[1]==1) a.exp378_current_mode("Eco");
    else if (e378[1]==2) a.exp378_current_mode("Away");
    else a.exp378_current_mode("Unknown");
    if constexpr (ExtraControls) { if (!(0u&(1u<<5)) && !(active378 && active_word==5) && !ha_oemw_value_pending(0x042Eu,5u)) ([&](){ if (!ha_oemw_value_pending(0x042Eu,5u)) a.exp378_opstart_ht_control(float(e378[5])); }()); }
    if constexpr (ExtraControls) { if (!(0u&(1u<<6)) && !(active378 && active_word==6) && !ha_oemw_value_pending(0x042Eu,6u)) a.exp378_verwarmingstijd_control(float(e378[6])); }

    if (s.native_legacy_lifecycle_state[0]==6 && !s.exp378_refresh_for_write) {
      s.native_legacy_lifecycle_state[0]=0;
      s.native_legacy_selector_ms[0]=0;
      a.exp378_status("READY / Hot Water controls synchronized from authoritative controller 042E page");
      ESP_LOGW("thermia_native_dhw","\033[38;5;130m[DHW_NATIVE] ===== CURRENT_042E_SYNC_CONFIRMED enabled=%u mode=%u opstartHT=%u heatingTime=%u W3_ONLY_REFRESH=1 NO_SETTING_TX=1 READY=1 =====\033[0m",
        unsigned(e378[0]),unsigned(e378[1]),unsigned(e378[5]),unsigned(e378[6]));
    } else if (s.native_legacy_lifecycle_state[0]==6 && s.exp378_refresh_for_write) {
      native_legacy_store_snapshot(0u, e378, 15u);
      s.exp378_cache_ms=now_ms;
      const uint8_t tw=s.native_legacy_target_word[0];
      const uint16_t tv=s.native_legacy_target_value[0];
      if (!(tw==0 || tw==1 || tw==5 || tw==6)) {
        native_legacy_fc16_transition(0u,3u);
        if (s.native_legacy_lifecycle_sync_valid[0]) {
          ([&](){ if (!ha_oemw_value_pending(0x042Eu,0u)) a.exp378_sww_enabled_control(s.native_current_042e_confirmed_words[0]==1); }());
          if (s.native_current_042e_confirmed_words[1]==0) ([&](){ if (!ha_oemw_value_pending(0x042Eu,1u)) a.exp378_sww_mode_control("Comfort"); }());
          else if (s.native_current_042e_confirmed_words[1]==1) ([&](){ if (!ha_oemw_value_pending(0x042Eu,1u)) a.exp378_sww_mode_control("Eco"); }());
          else if (s.native_current_042e_confirmed_words[1]==2) ([&](){ if (!ha_oemw_value_pending(0x042Eu,1u)) a.exp378_sww_mode_control("Away"); }());
          if (s.native_current_042e_confirmed_words[2]<=1) (void)0;
          if constexpr (ExtraControls) { ([&](){ if (!ha_oemw_value_pending(0x042Eu,5u)) a.exp378_opstart_ht_control(float(s.native_current_042e_confirmed_words[5])); }()); }
          if constexpr (ExtraControls) { ([&](){ if (!ha_oemw_value_pending(0x042Eu,6u)) a.exp378_verwarmingstijd_control(float(s.native_current_042e_confirmed_words[6])); }()); }
        }
        a.exp378_status("COMPLETE / INCONCLUSIVE / invalid target word / DHW_NATIVE disabled");
        ESP_LOGE("thermia_native_dhw","\033[31m[DHW_NATIVE] ===== ABORT_TARGET_WORD word=%u NO_SEMANTIC_TX DE=LOW =====\033[0m",unsigned(tw));
      } else {
        const uint16_t original=e378[tw];
        s.native_legacy_original_value[0]=original;
        bool source_ok=true, target_ok=true;
        if (tw==0) { source_ok=(original<=1); target_ok=(tv<=1); }
        else if (tw==1) { source_ok=(original<=2); target_ok=(tv<=2); }
        else if (tw==5) { source_ok=(original>=1 && original<=30); target_ok=(tv>=1 && tv<=30); }
        else if (tw==6) { source_ok=(original>=5 && original<=40); target_ok=(tv>=5 && tv<=40); }
        if (!source_ok || !target_ok) {
          native_legacy_fc16_transition(0u,3u);
          if (s.native_legacy_lifecycle_sync_valid[0]) {
            ([&](){ if (!ha_oemw_value_pending(0x042Eu,0u)) a.exp378_sww_enabled_control(s.native_current_042e_confirmed_words[0]==1); }());
            if (s.native_current_042e_confirmed_words[1]==0) ([&](){ if (!ha_oemw_value_pending(0x042Eu,1u)) a.exp378_sww_mode_control("Comfort"); }());
            else if (s.native_current_042e_confirmed_words[1]==1) ([&](){ if (!ha_oemw_value_pending(0x042Eu,1u)) a.exp378_sww_mode_control("Eco"); }());
            else if (s.native_current_042e_confirmed_words[1]==2) ([&](){ if (!ha_oemw_value_pending(0x042Eu,1u)) a.exp378_sww_mode_control("Away"); }());
            if constexpr (ExtraControls) { ([&](){ if (!ha_oemw_value_pending(0x042Eu,5u)) a.exp378_opstart_ht_control(float(s.native_current_042e_confirmed_words[5])); }()); }
            if constexpr (ExtraControls) { ([&](){ if (!ha_oemw_value_pending(0x042Eu,6u)) a.exp378_verwarmingstijd_control(float(s.native_current_042e_confirmed_words[6])); }()); }
          }
          a.exp378_status("COMPLETE / INCONCLUSIVE / source or target outside guarded range / DHW_NATIVE disabled");
          ESP_LOGE("thermia_native_dhw","\033[31m[DHW_NATIVE] ===== ABORT_RANGE word=%u original=%u target=%u NO_SEMANTIC_TX DE=LOW =====\033[0m",
            unsigned(tw),unsigned(original),unsigned(tv));
        } else if (tv==original) {
          native_legacy_fc16_transition(0u,1u);
          if (!(0u&uint16_t(1u<<tw))) {
            if (tw==0) ([&](){ if (!ha_oemw_value_pending(0x042Eu,0u)) a.exp378_sww_enabled_control(tv==1); }());
            else if (tw==1) { if (tv==0) ([&](){ if (!ha_oemw_value_pending(0x042Eu,1u)) a.exp378_sww_mode_control("Comfort"); }()); else if (tv==1) ([&](){ if (!ha_oemw_value_pending(0x042Eu,1u)) a.exp378_sww_mode_control("Eco"); }()); else ([&](){ if (!ha_oemw_value_pending(0x042Eu,1u)) a.exp378_sww_mode_control("Away"); }()); }
            else if (tw==2) (void)0;
            else if (ExtraControls && tw==5) ([&](){ if (!ha_oemw_value_pending(0x042Eu,5u)) a.exp378_opstart_ht_control(float(tv)); }());
            else if (ExtraControls && tw==6) ([&](){ if (!ha_oemw_value_pending(0x042Eu,6u)) a.exp378_verwarmingstijd_control(float(tv)); }());
          }
          a.exp378_status("READY / requested value already current / no semantic TX");
          ESP_LOGE("thermia_native_dhw","\033[38;5;130m[DHW_NATIVE] ===== NOOP reg=%04X word=%u current=%u target=%u fresh042E=1 NO_TX =====\033[0m",
            unsigned(0x042E + tw),unsigned(tw),unsigned(original),unsigned(tv));
        } else {
          native_legacy_fc16_transition(0u,0u);
          a.exp378_status("RUNNING / fresh 042E cached / wait next 0708 selector opportunity");
          ESP_LOGE("thermia_native_dhw","\033[38;5;130m[DHW_NATIVE] ===== FRESH_042E_CACHED reg=%04X word=%u original=%u target=%u cacheAge=0ms WAIT_0708 =====\033[0m",
            unsigned(0x042E + tw),unsigned(tw),unsigned(original),unsigned(tv));
        }
      }
    } else if (s.native_legacy_lifecycle_state[0]==4) {
      const uint8_t tw=s.native_legacy_target_word[0];
      const uint16_t target=s.native_legacy_target_value[0];
      uint8_t extra=0;
      const bool exact=native_legacy_exact_republish(0u,e378,15u,tw,target,&extra);
      if (exact && extra==0) {
        const uint16_t old=s.native_legacy_original_value[0];
        native_legacy_fc16_transition(0u,2u);
        if (!(0u&uint16_t(1u<<tw))) {
          if (tw==0) ([&](){ if (!ha_oemw_value_pending(0x042Eu,0u)) a.exp378_sww_enabled_control(target==1); }());
          else if (tw==1) { if (target==0) ([&](){ if (!ha_oemw_value_pending(0x042Eu,1u)) a.exp378_sww_mode_control("Comfort"); }()); else if (target==1) ([&](){ if (!ha_oemw_value_pending(0x042Eu,1u)) a.exp378_sww_mode_control("Eco"); }()); else ([&](){ if (!ha_oemw_value_pending(0x042Eu,1u)) a.exp378_sww_mode_control("Away"); }()); }
          else if (tw==2) { s.native_current_042e_confirmed_words[2]=target; (void)0; }
          else if (ExtraControls && tw==5) ([&](){ if (!ha_oemw_value_pending(0x042Eu,5u)) a.exp378_opstart_ht_control(float(target)); }());
          else if (ExtraControls && tw==6) ([&](){ if (!ha_oemw_value_pending(0x042Eu,6u)) a.exp378_verwarmingstijd_control(float(target)); }());
        }
        a.exp378_status("COMPLETE / POSITIVE / exact 042E republish / DHW_NATIVE reusable");
        ESP_LOGE("thermia_native_dhw","\033[31m[DHW_NATIVE] ===== WRITE_CONFIRMED reg=%04X word=%u original=%u target=%u observed=%u extraDeltaWords=0 TRANSACTION_CLOSED_READY=1 =====\033[0m",
          unsigned(0x042E + tw),unsigned(tw),unsigned(old),unsigned(target),unsigned(e378[tw]));
      } else {
        const uint16_t observed=(tw<15)?e378[tw]:0xFFFF;
        const uint16_t original=s.native_legacy_original_value[0];
        native_legacy_fc16_transition(0u,3u);
        if (s.native_legacy_lifecycle_sync_valid[0]) {
          ([&](){ if (!ha_oemw_value_pending(0x042Eu,0u)) a.exp378_sww_enabled_control(s.native_current_042e_confirmed_words[0]==1); }());
          if (s.native_current_042e_confirmed_words[1]==0) ([&](){ if (!ha_oemw_value_pending(0x042Eu,1u)) a.exp378_sww_mode_control("Comfort"); }());
          else if (s.native_current_042e_confirmed_words[1]==1) ([&](){ if (!ha_oemw_value_pending(0x042Eu,1u)) a.exp378_sww_mode_control("Eco"); }());
          else if (s.native_current_042e_confirmed_words[1]==2) ([&](){ if (!ha_oemw_value_pending(0x042Eu,1u)) a.exp378_sww_mode_control("Away"); }());
          if (s.native_current_042e_confirmed_words[2]<=1) (void)0;
          if constexpr (ExtraControls) { ([&](){ if (!ha_oemw_value_pending(0x042Eu,5u)) a.exp378_opstart_ht_control(float(s.native_current_042e_confirmed_words[5])); }()); }
          if constexpr (ExtraControls) { ([&](){ if (!ha_oemw_value_pending(0x042Eu,6u)) a.exp378_verwarmingstijd_control(float(s.native_current_042e_confirmed_words[6])); }()); }
        }
        a.exp378_status(extra==0 && observed==original ?
          "COMPLETE / NEGATIVE / controller retained original value / DHW_NATIVE disabled" :
          "COMPLETE / INCONCLUSIVE / 042E republish mismatch or extra delta / DHW_NATIVE disabled");
        ESP_LOGE("thermia_native_dhw","\033[31m[DHW_NATIVE] ===== REPUBLISH_MISMATCH reg=%04X word=%u expected=%u observed=%u original=%u extraDeltaWords=%u NO_RETRY DHW_NATIVE_DISABLED =====\033[0m",
          unsigned(0x042E + tw),unsigned(tw),unsigned(target),unsigned(observed),unsigned(original),unsigned(extra));
      }
    } else if (s.native_legacy_lifecycle_state[0]==0) {
      a.exp378_status("READY / controller 042E synchronized / persistent controls enabled");
    }
  }

  // ===============================================================
  // COOLING_NATIVE — persistent multi-control 0x0442/count13 cooling write.
  // First active stage is selector-only CURRENT refresh; bit4 is new.
  // ===============================================================
  if (st==0x0442 && ct==13 && bc==26 && bytes.size()==35) {
    uint16_t e379[13];
    for (uint8_t i=0;i<13;i++) e379[i]=u16(bytes,7+size_t(i)*2);
    // CONFIG_CACHE: authoritative complete 0442/count13 cache.
    for (uint8_t i=0;i<13;i++) s.exp442_cache_0442[i]=e379[i];
    s.native_rx_page_ms[2]=now_ms;
    s.native_rx_page_valid[2]=true;

    // CACHED_WRITE generic transaction on all locally proven production 0442 fields.
    if (s.exp430_page==0x0442 && s.exp430_count==13) {
      const uint8_t d=s.exp441_target_id, tw=s.exp430_word;
      const bool match=w2r7_geometry_matches(0x0442, 13, tw);
      if (match && s.native_transaction_state[0]==2) {
        for (uint8_t i=0;i<13;i++) s.oemw_page_snapshot[i]=e379[i];
        const uint16_t cur=e379[tw], target=s.exp430_target;
        s.exp430_original=cur; s.exp430_cache_ms=now_ms;
        bool source_ok=true,target_ok=true;
        if (d==2||d==20) { source_ok=cur>=5&&cur<=50; target_ok=target>=5&&target<=50; }
        else if (d==15||d==19) { source_ok=cur<=1; target_ok=target<=1; }
        else if (d==16) { source_ok=cur>=7&&cur<=40; target_ok=target>=7&&target<=40; }
        else if (d==17) {
          source_ok=cur>=10&&cur<=50;
          const uint16_t dynmin=s.write_config_synced?uint16_t((int(s.native_heating_cache_words[6])+3)>10 ? (int(s.native_heating_cache_words[6])+3) : 10):10;
          target_ok=target>=dynmin&&target<=50;
        } else if (d==18) { source_ok=cur>=5&&cur<=40; target_ok=target>=5&&target<=40; }

        if (!source_ok || !target_ok) {
          native_transition(5u /* SEMANTIC_ABORT_THEN_COUNT */);
          ESP_LOGE("thermia_cached_write",
            "\033[31m[CACHED_WRITE] ===== ABORT_RANGE page=0442 reg=%04X word=%u id=%u original=%u target=%u NO_DESIRED_TX=1 =====\033[0m",
            unsigned(0x0442+tw),unsigned(tw),unsigned(d),unsigned(cur),unsigned(target));
        } else if (cur==target) {
          native_transition(2u /* SEMANTIC_IDLE_CLEAR_TIMES */);
          ESP_LOGE("thermia_cached_write",
            "\033[38;5;130m[CACHED_WRITE] ===== NOOP page=0442 reg=%04X word=%u id=%u value=%u =====\033[0m",
            unsigned(0x0442+tw),unsigned(tw),unsigned(d),unsigned(cur));
        } else {
          native_transition(6u /* SEMANTIC_SOURCE_READY */, now_ms);
          ESP_LOGE("thermia_cached_write",
            "\033[38;5;130m[CACHED_WRITE] ===== CURRENT_CACHED page=0442 count=13 reg=%04X word=%u id=%u original=%u target=%u =====\033[0m",
            unsigned(0x0442+tw),unsigned(tw),unsigned(d),unsigned(cur),unsigned(target));
        }
      } else if (match && s.native_transaction_state[0]==5) {
        uint8_t extra=0;
        const bool exact_fc16 = w2r7_fc16_matches(e379, 13, tw, &extra);
        const uint16_t observed=e379[tw];
        if (exact_fc16) {
          const uint16_t old=s.exp430_original, target=s.exp430_target;
          native_transition(1u /* SEMANTIC_CONFIRMED */);
          ESP_LOGE("thermia_cached_write",
            "\033[31m[CACHED_WRITE] ===== WRITE_CONFIRMED page=0442 count=13 reg=%04X word=%u id=%u original=%u target=%u observed=%u extraDeltaWords=0 confirmed=%u =====\033[0m",
            unsigned(0x0442+tw),unsigned(tw),unsigned(d),unsigned(old),unsigned(target),unsigned(observed),unsigned(s.exp430_confirmed_count));
        } else {
          native_transition(4u /* SEMANTIC_ABORT_COUNTED */);
          ESP_LOGE("thermia_cached_write",
            "\033[31m[CACHED_WRITE] ===== CONFIRM_MISMATCH page=0442 reg=%04X word=%u id=%u expected=%u observed=%u original=%u extraDeltaWords=%u NO_RETRY =====\033[0m",
            unsigned(0x0442+tw),unsigned(tw),unsigned(d),unsigned(s.exp430_target),unsigned(observed),unsigned(s.exp430_original),unsigned(extra));
        }
      }
    }

    s.native_legacy_lifecycle_sync_valid[1]=true;
    if (e379[0]<=1) s.native_current_0442_confirmed_words[0]=e379[0];
    if (e379[1]>=7 && e379[1]<=40) s.native_current_0442_confirmed_words[1]=e379[1];
    if (e379[3]>=10 && e379[3]<=50) s.native_current_0442_confirmed_words[3]=e379[3];
    if (e379[7]>=5 && e379[7]<=40) s.native_current_0442_confirmed_words[7]=e379[7];
    if (e379[10]<=1) s.native_current_0442_confirmed_words[10]=e379[10];
    if (e379[11]>=5 && e379[11]<=50) s.native_current_0442_confirmed_words[11]=e379[11];
    if (e379[12]>=5 && e379[12]<=50) s.native_current_0442_confirmed_words[12]=e379[12];

    const bool active379=(s.native_legacy_lifecycle_state[1]>=1 && s.native_legacy_lifecycle_state[1]<=4) || (s.native_legacy_lifecycle_state[1]==6 && s.exp379_refresh_for_write);
    const uint8_t aw=s.native_legacy_target_word[1];
    if (!(s.exp379_dirty_mask&(1u<<0)) && !(active379 && aw==0) && e379[0]<=1 && !ha_oemw_value_pending(0x0442u,0u)) ([&](){ if (!ha_oemw_value_pending(0x0442u,0u)) a.exp379_cooling_enabled_control(e379[0]==1); }());
    if (!(s.exp379_dirty_mask&(1u<<1)) && !(active379 && aw==1) && e379[1]>=7 && e379[1]<=40 && !ha_oemw_value_pending(0x0442u,1u)) ([&](){ if (!ha_oemw_value_pending(0x0442u,1u)) a.exp379_cooling_temp_control(float(e379[1])); }());
    s.native_current_0442_confirmed_words[2]=e379[2];
    if (!(s.exp379_dirty_mask&(1u<<2)) && !(active379 && aw==2) && e379[2]<=120 && !ha_oemw_value_pending(0x0442u,2u)) (void)0;
    s.native_current_0442_confirmed_words[4]=e379[4];
    if (!(s.exp379_dirty_mask&(1u<<4)) && !(active379 && aw==4) && e379[4]<=2 && !ha_oemw_value_pending(0x0442u,4u)) {
      if (e379[4]==0) (void)0;
      else if (e379[4]==1) (void)0;
      else (void)0;
    }
    s.native_current_0442_confirmed_words[6]=e379[6];
    if (!(s.exp379_dirty_mask&(1u<<6)) && !(active379 && aw==6) && e379[6]<=100 && !ha_oemw_value_pending(0x0442u,6u)) (void)0;
    if (!(s.exp379_dirty_mask&(1u<<3)) && !(active379 && aw==3) && e379[3]>=10 && e379[3]<=50 && !ha_oemw_value_pending(0x0442u,3u)) ([&](){ if (!ha_oemw_value_pending(0x0442u,3u)) a.exp379_cooling_active_control(float(e379[3])); }());
    if constexpr (ExtraControls) { if (!(s.exp379_dirty_mask&(1u<<7)) && !(active379 && aw==7) && e379[7]>=5 && e379[7]<=40 && !ha_oemw_value_pending(0x0442u,7u)) ([&](){ if (!ha_oemw_value_pending(0x0442u,7u)) a.exp379_cooling_time_control(float(e379[7])); }()); }
    s.native_current_0442_confirmed_words[8]=e379[8]; s.native_current_0442_confirmed_words[9]=e379[9];
    if (!(s.exp379_dirty_mask&(1u<<8)) && !(active379 && aw==8) && e379[8]>=5 && e379[8]<=55 && !ha_oemw_value_pending(0x0442u,8u)) (void)0;
    if (!(s.exp379_dirty_mask&(1u<<9)) && !(active379 && aw==9) && e379[9]>=5 && e379[9]<=55 && !ha_oemw_value_pending(0x0442u,9u)) (void)0;
    if constexpr (ExtraControls) { if (!(s.exp379_dirty_mask&(1u<<10)) && !(active379 && aw==10) && e379[10]<=1 && !ha_oemw_value_pending(0x0442u,10u)) a.exp379_room_sensor_control(e379[10]==1); }
    if constexpr (ExtraControls) { if (!(s.exp379_dirty_mask&(1u<<11)) && !(active379 && aw==11) && e379[11]>=5 && e379[11]<=50 && !ha_oemw_value_pending(0x0442u,11u)) ([&](){ if (!ha_oemw_value_pending(0x0442u,11u)) a.exp379_hyst_low_control(float(e379[11])/10.0f); }()); }
    if constexpr (ExtraControls) { if (!(s.exp379_dirty_mask&(1u<<12)) && !(active379 && aw==12) && e379[12]>=5 && e379[12]<=50 && !ha_oemw_value_pending(0x0442u,12u)) ([&](){ if (!ha_oemw_value_pending(0x0442u,12u)) a.exp379_hyst_high_control(float(e379[12])/10.0f); }()); }

    auto rollback379=[&]() {
      if (!s.native_legacy_lifecycle_sync_valid[1]) return;
      ([&](){ if (!ha_oemw_value_pending(0x0442u,0u)) a.exp379_cooling_enabled_control(s.native_current_0442_confirmed_words[0]==1); }());
      ([&](){ if (!ha_oemw_value_pending(0x0442u,1u)) a.exp379_cooling_temp_control(float(s.native_current_0442_confirmed_words[1])); }());
      ([&](){ if (!ha_oemw_value_pending(0x0442u,3u)) a.exp379_cooling_active_control(float(s.native_current_0442_confirmed_words[3])); }());
      if constexpr (ExtraControls) { ([&](){ if (!ha_oemw_value_pending(0x0442u,7u)) a.exp379_cooling_time_control(float(s.native_current_0442_confirmed_words[7])); }()); }
      if constexpr (ExtraControls) { ([&](){ if (!ha_oemw_value_pending(0x0442u,10u)) a.exp379_room_sensor_control(s.native_current_0442_confirmed_words[10]==1); }()); }
      if constexpr (ExtraControls) { ([&](){ if (!ha_oemw_value_pending(0x0442u,11u)) a.exp379_hyst_low_control(float(s.native_current_0442_confirmed_words[11])/10.0f); }()); }
      if constexpr (ExtraControls) { ([&](){ if (!ha_oemw_value_pending(0x0442u,12u)) a.exp379_hyst_high_control(float(s.native_current_0442_confirmed_words[12])/10.0f); }()); }
    };

    if (s.native_legacy_lifecycle_state[1]==6 && !s.exp379_refresh_for_write) {
      s.native_legacy_lifecycle_state[1]=0; s.native_legacy_selector_ms[1]=0;
      a.exp379_status("READY / cooling controls synchronized from authoritative controller 0442 page");
      ESP_LOGW("thermia_native_cooling","\033[38;5;130m[COOLING_NATIVE] ===== CURRENT_0442_SYNC_CONFIRMED enabled=%u temp=%u activeAt=%u coolingTime=%u roomSensor=%u hystLowRaw=%u hystHighRaw=%u W3_ONLY_BIT4_REFRESH=POSITIVE NO_SETTING_TX=1 READY=1 =====\033[0m",
        unsigned(e379[0]),unsigned(e379[1]),unsigned(e379[3]),unsigned(e379[7]),unsigned(e379[10]),unsigned(e379[11]),unsigned(e379[12]));
    } else if (s.native_legacy_lifecycle_state[1]==6 && s.exp379_refresh_for_write) {
      native_legacy_store_snapshot(1u, e379, 13u);
      s.exp379_cache_ms=now_ms;
      const uint8_t tw=s.native_legacy_target_word[1]; const uint16_t tv=s.native_legacy_target_value[1];
      if (!(tw==0 || tw==1 || tw==3 || tw==7 || tw==10 || tw==12)) {
        native_legacy_fc16_transition(1u,3u); rollback379();
        a.exp379_status("COMPLETE / INCONCLUSIVE / invalid target word / COOLING_NATIVE disabled");
        ESP_LOGE("thermia_native_cooling","\033[31m[COOLING_NATIVE] ===== ABORT_TARGET_WORD word=%u NO_SEMANTIC_TX DE=LOW =====\033[0m",unsigned(tw));
      } else {
        const uint16_t original=e379[tw]; s.native_legacy_original_value[1]=original;
        bool source_ok=true, target_ok=true;
        if (tw==0 || tw==10) { source_ok=(original<=1); target_ok=(tv<=1); }
        else if (tw==1) { source_ok=(original>=7 && original<=40); target_ok=(tv>=7 && tv<=40); }
        else if (tw==3) {
          const uint16_t dynmin=s.write_config_synced?uint16_t((int(s.native_heating_cache_words[6])+3)>10 ? (int(s.native_heating_cache_words[6])+3) : 10):10;
          source_ok=(original>=10 && original<=50); target_ok=(tv>=dynmin && tv<=50);
        } else if (tw==7) { source_ok=(original>=5 && original<=40); target_ok=(tv>=5 && tv<=40); }
        else if (tw==12) { source_ok=(original>=5 && original<=50); target_ok=(tv>=5 && tv<=50); }
        if (!source_ok || !target_ok) {
          native_legacy_fc16_transition(1u,3u); rollback379();
          a.exp379_status("COMPLETE / INCONCLUSIVE / source or target outside guarded range / COOLING_NATIVE disabled");
          ESP_LOGE("thermia_native_cooling","\033[31m[COOLING_NATIVE] ===== ABORT_RANGE word=%u original=%u target=%u heatingStop=%u NO_SEMANTIC_TX DE=LOW =====\033[0m",
            unsigned(tw),unsigned(original),unsigned(tv),unsigned(s.native_heating_cache_words[6]));
        } else if (tv==original) {
          native_legacy_fc16_transition(1u,1u);
          if (!(s.exp379_dirty_mask&uint16_t(1u<<tw))) {
            if (tw==0) ([&](){ if (!ha_oemw_value_pending(0x0442u,0u)) a.exp379_cooling_enabled_control(tv==1); }());
            else if (tw==1) ([&](){ if (!ha_oemw_value_pending(0x0442u,1u)) a.exp379_cooling_temp_control(float(tv)); }());
            else if (tw==2) ([&](){ if (!ha_oemw_value_pending(0x0442u,2u)) (void)0; }());
            else if (tw==3) ([&](){ if (!ha_oemw_value_pending(0x0442u,3u)) a.exp379_cooling_active_control(float(tv)); }());
            else if (tw==4) { if (tv==0) (void)0; else if (tv==1) (void)0; else if (tv==2) (void)0; }
            else if (tw==6) ([&](){ if (!ha_oemw_value_pending(0x0442u,6u)) (void)0; }());
            else if (ExtraControls && tw==7) ([&](){ if (!ha_oemw_value_pending(0x0442u,7u)) a.exp379_cooling_time_control(float(tv)); }());
            else if (tw==8) ([&](){ if (!ha_oemw_value_pending(0x0442u,8u)) (void)0; }());
            else if (tw==9) ([&](){ if (!ha_oemw_value_pending(0x0442u,9u)) (void)0; }());
            else if (ExtraControls && tw==10) ([&](){ if (!ha_oemw_value_pending(0x0442u,10u)) a.exp379_room_sensor_control(tv==1); }());
            else if (ExtraControls && tw==12) ([&](){ if (!ha_oemw_value_pending(0x0442u,12u)) a.exp379_hyst_high_control(float(tv)/10.0f); }());
          }
          a.exp379_status("READY / requested cooling value already current / no semantic TX");
          ESP_LOGE("thermia_native_cooling","\033[38;5;130m[COOLING_NATIVE] ===== NOOP reg=%04X word=%u current=%u target=%u fresh0442=1 NO_TX =====\033[0m",
            unsigned(0x0442 + tw),unsigned(tw),unsigned(original),unsigned(tv));
        } else {
          native_legacy_fc16_transition(1u,0u);
          a.exp379_status("RUNNING / fresh 0442 cached / wait next 0708 selector opportunity");
          ESP_LOGE("thermia_native_cooling","\033[38;5;130m[COOLING_NATIVE] ===== FRESH_0442_CACHED reg=%04X word=%u original=%u target=%u cacheAge=0ms WAIT_0708 =====\033[0m",
            unsigned(0x0442 + tw),unsigned(tw),unsigned(original),unsigned(tv));
        }
      }
    } else if (s.native_legacy_lifecycle_state[1]==4) {
      const uint8_t tw=s.native_legacy_target_word[1];
      const uint16_t target=s.native_legacy_target_value[1];
      uint8_t extra=0;
      const bool exact=native_legacy_exact_republish(1u,e379,13u,tw,target,&extra);
      if (exact && extra==0) {
        const uint16_t old=s.native_legacy_original_value[1];
        native_legacy_fc16_transition(1u,2u);
        if (!(s.exp379_dirty_mask&uint16_t(1u<<tw))) {
          if (tw==0) ([&](){ if (!ha_oemw_value_pending(0x0442u,0u)) a.exp379_cooling_enabled_control(target==1); }());
          else if (tw==1) ([&](){ if (!ha_oemw_value_pending(0x0442u,1u)) a.exp379_cooling_temp_control(float(target)); }());
          else if (tw==2) { s.native_current_0442_confirmed_words[2]=target; ([&](){ if (!ha_oemw_value_pending(0x0442u,2u)) (void)0; }()); }
          else if (tw==3) ([&](){ if (!ha_oemw_value_pending(0x0442u,3u)) a.exp379_cooling_active_control(float(target)); }());
          else if (tw==4) { s.native_current_0442_confirmed_words[4]=target; if (target==0) (void)0; else if (target==1) (void)0; else (void)0; }
          else if (tw==6) { s.native_current_0442_confirmed_words[6]=target; ([&](){ if (!ha_oemw_value_pending(0x0442u,6u)) (void)0; }()); }
          else if (ExtraControls && tw==7) ([&](){ if (!ha_oemw_value_pending(0x0442u,7u)) a.exp379_cooling_time_control(float(target)); }());
          else if (tw==8) { s.native_current_0442_confirmed_words[8]=target; ([&](){ if (!ha_oemw_value_pending(0x0442u,8u)) (void)0; }()); }
          else if (tw==9) { s.native_current_0442_confirmed_words[9]=target; ([&](){ if (!ha_oemw_value_pending(0x0442u,9u)) (void)0; }()); }
          else if (ExtraControls && tw==10) ([&](){ if (!ha_oemw_value_pending(0x0442u,10u)) a.exp379_room_sensor_control(target==1); }());
          else if (ExtraControls && tw==12) ([&](){ if (!ha_oemw_value_pending(0x0442u,12u)) a.exp379_hyst_high_control(float(target)/10.0f); }());
        }
        a.exp379_status("COMPLETE / POSITIVE / exact 0442 republish / COOLING_NATIVE reusable");
        ESP_LOGE("thermia_native_cooling","\033[31m[COOLING_NATIVE] ===== WRITE_CONFIRMED reg=%04X word=%u original=%u target=%u observed=%u extraDeltaWords=0 TRANSACTION_CLOSED_READY=1 =====\033[0m",
          unsigned(0x0442 + tw),unsigned(tw),unsigned(old),unsigned(target),unsigned(e379[tw]));
      } else {
        const uint16_t observed=(tw<13)?e379[tw]:0xFFFF; const uint16_t original=s.native_legacy_original_value[1];
        native_legacy_fc16_transition(1u,3u); rollback379();
        a.exp379_status(extra==0 && observed==original ?
          "COMPLETE / NEGATIVE / controller retained original cooling value / COOLING_NATIVE disabled" :
          "COMPLETE / INCONCLUSIVE / 0442 republish mismatch or extra delta / COOLING_NATIVE disabled");
        ESP_LOGE("thermia_native_cooling","\033[31m[COOLING_NATIVE] ===== REPUBLISH_MISMATCH reg=%04X word=%u expected=%u observed=%u original=%u extraDeltaWords=%u NO_RETRY COOLING_NATIVE_DISABLED =====\033[0m",
          unsigned(0x0442 + tw),unsigned(tw),unsigned(target),unsigned(observed),unsigned(original),unsigned(extra));
      }
    } else if (s.native_legacy_lifecycle_state[1]==0) {
      a.exp379_status("READY / controller 0442 synchronized / persistent cooling controls enabled");
    }
  }



  // ===============================================================
  // OPERATION_NATIVE/OPTIONAL_CONFIG — 0x0546/count20 multi-target state:
  //   word13 0553 Operation Mode (PROVEN)
  //   word19 0559 TEST Link Integration (STRONGLY SUPPORTED)
  // ===============================================================
  if (st==0x0546 && ct==20 && bc==40 && bytes.size()==49) {
    uint16_t e380[20];
    for (uint8_t i=0;i<20;i++) e380[i]=u16(bytes,7+size_t(i)*2);
    // CONFIG_CACHE: authoritative complete 0546/count20 cache.
    for (uint8_t i=0;i<20;i++) s.exp442_cache_0546[i]=e380[i];
    s.native_rx_page_ms[3]=now_ms;
    s.native_rx_page_valid[3]=true;

    // NATIVE_WRITE generic transaction ownership for 0546/count20.
    if (w2r7_geometry_matches(0x0546, 20, 13)) {
      if (s.native_transaction_state[0]==2) {
        for (uint8_t i=0;i<20;i++) s.oemw_page_snapshot[i]=e380[i];
        const uint16_t cur=e380[13], target=s.exp430_target;
        s.exp430_original=cur; s.exp430_cache_ms=now_ms;
        // RC09F6: 0..4 are controller-origin accepted OEM operation
        // values. Keep exact readback, epoch/source and owner checks intact.
        if (!(cur<=4u && target<=4u)) {
          native_transition(5u /* SEMANTIC_ABORT_THEN_COUNT */);
          if (cur<=4u) ([&](){ if (!ha_oemw_value_pending(0x0546u,13u)) a.exp380_operation_mode_control(
          cur==0?"Off":cur==1?"Auto":cur==2?"Compressor":cur==3?"Auxiliary Heater":"Hot Water"); }());
          a.exp380_status("ABORT / NATIVE_WRITE 0553 source/target whitelist");
          ESP_LOGE("thermia_native_write","\033[31m[NATIVE_WRITE] ===== ABORT_ENUM page=0546 reg=0553 original=%u target=%u allowed=0..4 / EXACT_FC16_SOURCE_REQUIRED NO_DESIRED_TX=1 =====\033[0m",unsigned(cur),unsigned(target));
        } else if (cur==target) {
          native_transition(2u /* SEMANTIC_IDLE_CLEAR_TIMES */);
          ([&](){ if (!ha_oemw_value_pending(0x0546u,13u)) a.exp380_operation_mode_control(cur==0?"Off":cur==1?"Auto":cur==2?"Compressor":cur==3?"Auxiliary Heater":"Hot Water"); }());
          a.exp380_status("READY / NATIVE_WRITE no-op / 0553 already target");
          ESP_LOGE("thermia_native_write","\033[38;5;130m[NATIVE_WRITE] ===== NOOP page=0546 reg=0553 value=%u =====\033[0m",unsigned(cur));
        } else {
          native_transition(6u /* SEMANTIC_SOURCE_READY */, now_ms);
          a.exp380_status("RUNNING / NATIVE_WRITE current 0546 cached / wait desired selector");
          ESP_LOGE("thermia_native_write","\033[38;5;130m[NATIVE_WRITE] ===== CURRENT_CACHED page=0546 count=20 reg=0553 word=13 original=%u target=%u =====\033[0m",unsigned(cur),unsigned(target));
        }
      } else if (s.native_transaction_state[0]==5) {
        uint8_t extra=0;
        const bool exact_fc16 = w2r7_fc16_matches(e380, 20, 13, &extra);
        const uint16_t observed=e380[13];
        if (exact_fc16) {
          const uint16_t old=s.exp430_original, target=s.exp430_target;
          native_transition(1u /* SEMANTIC_CONFIRMED */);
          s.exp380_confirmed_mode=target; ([&](){ if (!ha_oemw_value_pending(0x0546u,13u)) a.exp380_operation_mode_control(target==0?"Off":target==1?"Auto":target==2?"Compressor":target==3?"Auxiliary Heater":"Hot Water"); }());
          a.exp380_status("COMPLETE / POSITIVE / NATIVE_WRITE exact 0553 confirmation");
          ESP_LOGE("thermia_native_write","\033[31m[NATIVE_WRITE] ===== WRITE_CONFIRMED page=0546 count=20 reg=0553 word=13 original=%u target=%u observed=%u extraDeltaWords=0 confirmed=%u =====\033[0m",
            unsigned(old),unsigned(target),unsigned(observed),unsigned(s.exp430_confirmed_count));
        } else {
          native_transition(4u /* SEMANTIC_ABORT_COUNTED */);
          if (observed==1) ([&](){ if (!ha_oemw_value_pending(0x0546u,13u)) a.exp380_operation_mode_control("Auto"); }());
          else if (observed==2) ([&](){ if (!ha_oemw_value_pending(0x0546u,13u)) a.exp380_operation_mode_control("Compressor"); }());
          a.exp380_status("ABORT / NATIVE_WRITE 0553 confirmation mismatch");
          ESP_LOGE("thermia_native_write","\033[31m[NATIVE_WRITE] ===== CONFIRM_MISMATCH page=0546 reg=0553 expected=%u observed=%u original=%u extraDeltaWords=%u NO_RETRY =====\033[0m",
            unsigned(s.exp430_target),unsigned(observed),unsigned(s.exp430_original),unsigned(extra));
        }
      }
    }

    if (e380[13]<=4) {
      s.native_legacy_lifecycle_sync_valid[2]=true;
      s.exp380_confirmed_mode=e380[13];
    }
    if (e380[19]<=1) s.exp383_confirmed_link=e380[19];

    const bool active380=(s.native_legacy_lifecycle_state[2]>=1 && s.native_legacy_lifecycle_state[2]<=4) || (s.native_legacy_lifecycle_state[2]==6 && s.exp380_refresh_for_write);
    const uint8_t active_word=s.native_legacy_target_word[2];

    if (!false && !(active380 && active_word==13) && e380[13]<=4 && !ha_oemw_value_pending(0x0546u,13u)) {
      if (e380[13]==0) ([&](){ if (!ha_oemw_value_pending(0x0546u,13u)) a.exp380_operation_mode_control("Off"); }());
      else if (e380[13]==1) ([&](){ if (!ha_oemw_value_pending(0x0546u,13u)) a.exp380_operation_mode_control("Auto"); }());
      else if (e380[13]==2) ([&](){ if (!ha_oemw_value_pending(0x0546u,13u)) a.exp380_operation_mode_control("Compressor"); }());
      else if (e380[13]==3) ([&](){ if (!ha_oemw_value_pending(0x0546u,13u)) a.exp380_operation_mode_control("Auxiliary Heater"); }());
      else if (e380[13]==4) ([&](){ if (!ha_oemw_value_pending(0x0546u,13u)) a.exp380_operation_mode_control("Hot Water"); }());
    }
    if (!false && !(active380 && active_word==19) && e380[19]<=1)
      (void)0;

    auto rollback380=[&]() {
      if (!s.native_legacy_lifecycle_sync_valid[2]) return;
      if (s.exp380_confirmed_mode==0) ([&](){ if (!ha_oemw_value_pending(0x0546u,13u)) a.exp380_operation_mode_control("Off"); }());
      else if (s.exp380_confirmed_mode==1) ([&](){ if (!ha_oemw_value_pending(0x0546u,13u)) a.exp380_operation_mode_control("Auto"); }());
      else if (s.exp380_confirmed_mode==2) ([&](){ if (!ha_oemw_value_pending(0x0546u,13u)) a.exp380_operation_mode_control("Compressor"); }());
      else if (s.exp380_confirmed_mode==3) ([&](){ if (!ha_oemw_value_pending(0x0546u,13u)) a.exp380_operation_mode_control("Auxiliary Heater"); }());
      else if (s.exp380_confirmed_mode==4) ([&](){ if (!ha_oemw_value_pending(0x0546u,13u)) a.exp380_operation_mode_control("Hot Water"); }());
      if (s.exp383_confirmed_link<=1) (void)0;
    };

    if (s.native_legacy_lifecycle_state[2]==6 && !s.exp380_refresh_for_write) {
      if (e380[13]<=4 && e380[19]<=1) {
        s.native_legacy_lifecycle_state[2]=0; s.native_legacy_selector_ms[2]=0;
        a.exp380_status("READY / 0546 controls synchronized from authoritative controller page");
        ESP_LOGW("thermia_native_operation","\033[38;5;130m[OPERATION_NATIVE] ===== CURRENT_0546_SYNC_CONFIRMED modeRaw=%u linkRaw=%u CURRENT_W2_BIT0=CONFIRMED NO_SETTING_TX=1 READY=1 =====\033[0m",
          unsigned(e380[13]),unsigned(e380[19]));
      } else {
        native_legacy_fc16_transition(2u,3u);
        a.exp380_status("COMPLETE / INCONCLUSIVE / 0546 enum outside accepted bounds / disabled");
        ESP_LOGE("thermia_native_optional","\033[31m[OPTIONAL_CONFIG] ===== ABORT_ENUM_0546 mode=%u link=%u expectedMode=0..4 expectedLink=0..1 NO_SEMANTIC_TX =====\033[0m",
          unsigned(e380[13]),unsigned(e380[19]));
      }
    } else if (s.native_legacy_lifecycle_state[2]==6 && s.exp380_refresh_for_write) {
      native_legacy_store_snapshot(2u, e380, 20u);

      const uint8_t tw=s.native_legacy_target_word[2];
      const uint16_t cur=(tw<20)?e380[tw]:0xFFFF;
      const uint16_t target=s.native_legacy_target_value[2];
      const bool valid_target=(tw==19 && cur<=1 && target<=1);
      if (!valid_target) {
        native_legacy_fc16_transition(2u,3u); rollback380();
        a.exp380_status("COMPLETE / INCONCLUSIVE / selected 0546 target outside accepted enum");
        ESP_LOGE("thermia_native_optional","\033[31m[OPTIONAL_CONFIG] ===== ABORT_TARGET_0546 reg=%04X word=%u original=%u target=%u NO_SEMANTIC_TX =====\033[0m",
          unsigned(0x0546+tw),unsigned(tw),unsigned(cur),unsigned(target));
      } else {
        s.native_legacy_original_value[2]=cur;
        s.exp380_cache_ms=millis();
        if (cur==target) {
          native_legacy_fc16_transition(2u,1u);
          if (tw==19 && !false) {
            (void)0;
          }
          a.exp380_status("COMPLETE / POSITIVE / no-op / selected 0546 word already at target");
          ESP_LOGE("thermia_native_optional","\033[38;5;130m[OPTIONAL_CONFIG] ===== NOOP reg=%04X word=%u current=%u target=%u fresh0546=1 NO_TX =====\033[0m",
            unsigned(0x0546+tw),unsigned(tw),unsigned(cur),unsigned(target));
        } else {
          native_legacy_fc16_transition(2u,0u);
          a.exp380_status("RUNNING / fresh 0546 cached / wait desired selector");
          ESP_LOGE("thermia_native_optional","\033[38;5;130m[OPTIONAL_CONFIG] ===== FRESH_0546_CACHED reg=%04X word=%u original=%u target=%u WAIT_0708 =====\033[0m",
            unsigned(0x0546+tw),unsigned(tw),unsigned(cur),unsigned(target));
        }
      }
    } else if (s.native_legacy_lifecycle_state[2]==4) {
      const uint8_t tw=s.native_legacy_target_word[2];
      const uint16_t target=s.native_legacy_target_value[2];
      const uint16_t old=s.native_legacy_original_value[2];
      uint8_t extra=0;
      const uint16_t observed=(tw<20)?e380[tw]:0xFFFF;
      const bool exact=native_legacy_exact_republish(2u,e380,20u,tw,target,&extra);
      if (exact && extra==0) {
        if (tw==19) s.exp383_confirmed_link=target;
        native_legacy_fc16_transition(2u,2u);
        if (tw==19 && !false) {
          (void)0;
        }
        a.exp380_status("COMPLETE / POSITIVE / exact 0559 TEST republish");
        ESP_LOGE("thermia_native_optional",
          "\033[31m[OPTIONAL_CONFIG] ===== WRITE_CONFIRMED reg=%04X word=%u original=%u target=%u observed=%u extraDeltaWords=0 TRANSACTION_CLOSED_READY=1 =====\033[0m",
          unsigned(0x0546+tw),unsigned(tw),unsigned(old),unsigned(target),unsigned(observed));
      } else {
        native_legacy_fc16_transition(2u,3u); rollback380();
        a.exp380_status(extra==0 && observed==old ?
          "COMPLETE / NEGATIVE / controller retained original 0546 value / disabled" :
          "COMPLETE / INCONCLUSIVE / 0546 republish mismatch or extra delta / disabled");
        ESP_LOGE("thermia_native_optional","\033[31m[OPTIONAL_CONFIG] ===== REPUBLISH_MISMATCH reg=%04X word=%u expected=%u observed=%u original=%u extraDeltaWords=%u NO_RETRY DISABLED =====\033[0m",
          unsigned(0x0546+tw),unsigned(tw),unsigned(target),unsigned(observed),unsigned(old),unsigned(extra));
      }
    } else if (s.native_legacy_lifecycle_state[2]==0 && e380[13]<=4 && e380[19]<=1) {
      a.exp380_status("READY / controller 0546 synchronized / Operation + TEST Link controls enabled");
    }
  }

}
}

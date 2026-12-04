#pragma once
#include "shared_core_helpers.h"
#include "read_transaction.h"
#include "parameter_registry.h"
#include "fixed_register_buffers.h"
#include <array>
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <functional>
#include <string>
#include <vector>
#include <limits>
#include <utility>
#include <cstdlib>
#include <ctime>
namespace thermia_clean::initializers {
inline constexpr auto native_runtime_fresh_mask = core_helpers::native_runtime_fresh_mask;

inline constexpr auto svc27_wall_seconds = core_helpers::svc27_wall_seconds;

inline constexpr auto thermia_inline_calendar_formatter = core_helpers::thermia_inline_calendar_formatter;

inline constexpr auto passive_alarm_profile = core_helpers::passive_alarm_profile;

inline constexpr auto passive_alarm_fresh = core_helpers::passive_alarm_fresh;

inline constexpr auto thermia_inline_history_source = core_helpers::thermia_inline_history_source;

inline constexpr auto thermia_inline_history_format = core_helpers::thermia_inline_history_format;

inline constexpr auto thermia_inline_history_layout = core_helpers::thermia_inline_history_layout;

inline constexpr auto native_owned_page_fresh = core_helpers::native_owned_page_fresh;

inline constexpr auto native_app_transition = [](read_transaction::AppEvent event,uint64_t scope,uint32_t epoch,uint32_t stamp,std::array<uint64_t,3>& mask,std::array<uint32_t,4>& t,std::array<uint8_t,2>& phase,std::array<bool,2>& flags,AppPageTimestamps& page_ms) {
  core_helpers::native_app_transition<true>(static_cast<uint8_t>(event),scope,epoch,stamp,mask,t,phase,flags,page_ms);
};

// One view over the existing XTR ledger, no additional storage or owner.
template<class Refresh> inline void native_app_event(Refresh& refresh,read_transaction::AppEvent event,uint64_t scope,uint32_t epoch,uint32_t stamp){
  native_app_transition(event,scope,epoch,stamp,refresh.native_app_masks,refresh.native_app_times,refresh.native_app_phase,refresh.native_app_flags,refresh.main01_m6_app_page_ms);
}

inline constexpr auto native_clock_terminal = core_helpers::native_clock_terminal;

inline constexpr auto native_owned_page_credit = core_helpers::native_owned_page_credit;

inline constexpr auto native_stamp_since_floor = core_helpers::native_stamp_since_floor;

inline constexpr auto native_receipt_order = core_helpers::native_receipt_order;

inline constexpr auto native_register_fresh = core_helpers::native_register_fresh;

inline constexpr auto native_current_page_slot = [](uint16_t start,uint16_t count,uint16_t byte_count,size_t frame_size)->int {
  const std::array<uint16_t,4> starts{{0x03E8u,0x042Eu,0x0442u,0x0546u}};
  const std::array<uint16_t,4> counts{{14u,15u,13u,20u}};
  for(unsigned i=0;i<starts.size();++i)
    if(start==starts[i] && count==counts[i] && byte_count==2u*counts[i] && frame_size==9u+2u*counts[i])return int(i);
  return -1;
};

inline constexpr auto native_bus_counters_clean = core_helpers::native_bus_counters_clean;

inline constexpr auto native_current_receipt_revoke = core_helpers::native_current_receipt_revoke;

inline constexpr auto native_physical_ledger_idle = core_helpers::native_physical_ledger_idle;

inline constexpr auto native_session_identity = core_helpers::native_session_identity;

inline constexpr auto native_service_transaction_busy = [](uint8_t state)->bool { return (state>=1u && state<=6u) || state==9u; };

inline constexpr auto native_refresh_admit = core_helpers::native_refresh_admit;

inline constexpr auto native_write_queue_empty = core_helpers::native_write_queue_empty;

inline constexpr auto native_current_refresh_reset = core_helpers::native_current_refresh_reset;

inline constexpr auto native_read_intents_revoke = core_helpers::native_read_intents_revoke;

inline constexpr auto native_current_refresh_begin = core_helpers::native_current_refresh_begin;

inline constexpr auto native_transaction_transition = [](unsigned event,uint32_t arg,bool selector_desired,std::array<uint8_t,2>& state,uint32_t& phase_ms,uint32_t& cache_ms,uint32_t& confirmed,uint32_t& aborted,uint8_t& result,bool& alert,bool& read) {
  switch(event) {
    case 1u: /* SEMANTIC_CONFIRMED */ confirmed++; state[0]=0; phase_ms=0; cache_ms=0; break;
    case 2u: /* SEMANTIC_IDLE_CLEAR_TIMES */ state[0]=0; phase_ms=0; cache_ms=0; break;
    case 4u: /* SEMANTIC_ABORT_COUNTED */ aborted++; state[0]=6; break;
    case 5u: /* SEMANTIC_ABORT_THEN_COUNT */ state[0]=6; aborted++; break;
    case 6u: /* SEMANTIC_SOURCE_READY */ state[0]=3; phase_ms=arg; break;
    case 7u: /* SEMANTIC_CACHED_SOURCE_READY */ state[0]=3; phase_ms=arg; break;
    case 8u: /* SEMANTIC_BEGIN */ cache_ms=0; phase_ms=arg; state[0]=1; break;
    case 9u: /* SEMANTIC_SELECTOR_DELIVERED */ phase_ms=arg; state[0]=selector_desired?4:2; break;
    case 10u: /* SEMANTIC_VALUE_DELIVERED */ phase_ms=arg; state[0]=5; break;
    case 11u: /* OEM_CANCEL */ state[1]=0; result=2; alert=false; read=false; break;
    case 13u: /* OEM_ACCEPT_RESULT_ONLY */ state[1]=0; result=1; break;
    case 14u: /* OEM_CLOSE_SINGLE */ state[1]=0; result=uint8_t(arg); break;
    case 15u: /* OEM_RELEASE_FLAGS */ state[1]=0; alert=false; read=false; break;
    case 16u: /* OEM_BEGIN */ state[1]=1; alert=true; read=true; break;
    case 21u: /* SEMANTIC_IDLE */ state[0]=0; break;
    case 22u: /* SEMANTIC_ABORT */ state[0]=6; break;
    case 24u: /* OEM_ALERT_DELIVERED */ state[1]=2; break;
    case 25u: /* OEM_WAIT_READBACK */ state[1]=3; break;
    case 26u: /* OEM_PENDING */ state[1]=1; break;
    case 32u: /* SEMANTIC_AND_OEM_BEGIN */ cache_ms=0; phase_ms=arg; state[0]=1; state[1]=1; alert=true; read=true; break;
    default: break; // Unknown event: no state mutation or TX.
  }
};

inline constexpr auto svc62_fault_text = core_helpers::svc62_fault_text;

} // namespace thermia_clean::initializers

#pragma once
#include <cstddef>
#include <cstdint>
// Compile-time profile, never a runtime TX grant.
namespace thermia_clean::native_build_policy {
// Existing retained/export and alarm transport route; all owner guards apply.
inline constexpr bool retained_export_transport = true;
// SOURCE candidate only. Enable routine targeted OEM maintenance after the
// explicitly initiated one-shot has been locally qualified. Default keeps
// all existing automatic requests/cadence unchanged.
inline constexpr bool experimental_oem_periodic_refresh = false;
// Keep locally qualified reference ordering until explicit qualification.
inline constexpr bool experimental_reference_oem_priority = false;
// Integrated cold completion, active by default after genuine admission.
// Explicit opt-out remains available for rollback and host comparison.
// Does not enable the private provider or change owner/authorization predicates.
#ifndef THERMIA_EXPERIMENT_OEM_COLD_COMPLETION
#define THERMIA_EXPERIMENT_OEM_COLD_COMPLETION 1
#endif
#if THERMIA_EXPERIMENT_OEM_COLD_COMPLETION != 0 && THERMIA_EXPERIMENT_OEM_COLD_COMPLETION != 1
#error "Thermia: invalid OEM cold completion candidate flag (expected 0 or 1)."
#endif
inline constexpr bool experimental_oem_cold_completion = THERMIA_EXPERIMENT_OEM_COLD_COMPLETION == 1;
// Candidate fallback after an unsuccessful retained recovery, only on an
// observed new approval request. Default off pending explicit bounded test.
// Does not enable or supply the private legitimate approval provider.
inline constexpr bool experimental_retained_cold_fallback = false;
// Historical build flag retained for old test/build command compatibility.
// The exact compiled XTR family now shares the model contract; this flag
// no longer determines model eligibility. Native session/owner guards remain.
#ifndef THERMIA_EXPERIMENT_XTR_FAMILY_NATIVE
#define THERMIA_EXPERIMENT_XTR_FAMILY_NATIVE 0
#endif
#if THERMIA_EXPERIMENT_XTR_FAMILY_NATIVE != 0 && THERMIA_EXPERIMENT_XTR_FAMILY_NATIVE != 1
#error "Thermia: invalid XTR family native candidate flag (expected 0 or 1)."
#endif
inline constexpr bool experimental_xtr_family_native = THERMIA_EXPERIMENT_XTR_FAMILY_NATIVE == 1;
// Exact unqualified XTR beta selection is the explicit experiment opt-in.
// No compile flag grants native permission; normal reference/disabled and
// automatically recovered selections do not activate the retained prelude.
// Source candidate for non-XTR ordinary scalar dispatch. No additional
// authorization: the existing Write User lease and controller receipts apply.
// Leave disabled until representative qualification. No Calendar/Service or
// automatic scalar retry expansion.
#ifndef THERMIA_EXPERIMENT_NON_XTR_SCALAR_ROUTINE
#define THERMIA_EXPERIMENT_NON_XTR_SCALAR_ROUTINE 0
#endif
#if THERMIA_EXPERIMENT_NON_XTR_SCALAR_ROUTINE != 0 && THERMIA_EXPERIMENT_NON_XTR_SCALAR_ROUTINE != 1
#error "Thermia: invalid non-XTR scalar routine candidate flag."
#endif
inline constexpr bool experimental_non_xtr_scalar_routine = THERMIA_EXPERIMENT_NON_XTR_SCALAR_ROUTINE == 1;
// The all-family build includes the existing XTR provider without extending
// its model scope to unqualified non-XTR controllers. Family-specific builds
// keep their previously configured provider eligibility.
#ifndef THERMIA_AUTO_XTR_PROVIDER_SCOPE
#define THERMIA_AUTO_XTR_PROVIDER_SCOPE 0
#endif
#if THERMIA_AUTO_XTR_PROVIDER_SCOPE != 0 && THERMIA_AUTO_XTR_PROVIDER_SCOPE != 1
#error "Thermia: invalid universal provider scope."
#endif
inline constexpr bool auto_xtr_provider_scope = THERMIA_AUTO_XTR_PROVIDER_SCOPE == 1;
// Existing validated User scope; all per-transaction guards apply.
#ifndef THERMIA_FIRMWARE_PROFILE
#error "Thermia: use a composed Core 0.6 profile (0=Passive,1=Read Only,2=Write User,3=Service)."
#endif
#if THERMIA_FIRMWARE_PROFILE < 0 || THERMIA_FIRMWARE_PROFILE > 3
#error "Thermia: invalid firmware profile."
#endif
inline constexpr unsigned profile = THERMIA_FIRMWARE_PROFILE;
inline constexpr bool native_transport = profile != 0u;
inline constexpr bool read_only = profile <= 1u;
inline constexpr bool user_parameter_control = profile >= 2u;
inline constexpr bool service_parameter_control = profile == 3u;
// Additional restriction AFTER existing owner admission. Never grants authority.
// A native read-only build can ACK and establish an already authorized session,
// request current data and (foreign model) return unchanged qualified config images.
inline bool read_only_wire_allowed(const uint8_t* request,size_t request_len,const uint8_t* reply,size_t len,bool foreign_config_read=false) {
 if(!request||!reply||request_len<5u||len<5u||request[0]!=0x0fu||reply[0]!=request[0]||reply[1]!=request[1])return false;
 if(reply[1]==0x10u)return len==8u; // existing FC16 ACK admission required
 if(reply[1]==0x17u)return true; // existing exact authorized approval admission required
 if(reply[1]!=0x03u||request_len!=8u)return false;
 const bool mailbox=request[2]==0x07u&&request[3]==0x08u&&request[4]==0u&&request[5]==6u;
 if(mailbox)return len==17u&&reply[2]==12u&&reply[3]==0u&&reply[4]==0u&&reply[5]==0u&&reply[6]==0u;
 return foreign_config_read; // existing unchanged-image admission required; NEVER desired page
}
// Retired W2R18 role exception: the active UART and lifecycle predicates
// no longer include it. Keep the permanently false compatibility symbol
// for historical consumers until full checkout qualification.
inline constexpr bool legacy_role_recovery_exception = false;
// Retained historical compatibility; no runtime or YAML enablement.
inline constexpr bool experimental_info_continuation = false;
}

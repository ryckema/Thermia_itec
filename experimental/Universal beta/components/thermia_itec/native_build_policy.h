#pragma once
#include <cstddef>
#include <cstdint>
// Compile-time profile, never a runtime TX grant.
namespace thermia_clean::native_build_policy {
// Existing retained/export and alarm transport route; all owner guards apply.
inline constexpr bool retained_export_transport = true;
// Existing validated User scope; all per-transaction guards apply.
#ifndef THERMIA_FIRMWARE_PROFILE
#error "Thermia: use a Core 1.0 PUBLIC profile (0=Passive,1=Read Only,2=Write User)."
#endif
#if THERMIA_FIRMWARE_PROFILE < 0 || THERMIA_FIRMWARE_PROFILE > 2
#error "Thermia: invalid firmware profile."
#endif
inline constexpr unsigned profile = THERMIA_FIRMWARE_PROFILE;
inline constexpr bool native_transport = profile != 0u;
inline constexpr bool read_only = profile <= 1u;
inline constexpr bool user_parameter_control = profile >= 2u;
inline constexpr bool service_parameter_control = false; // PUBLIC: no installer writes.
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
// Retired build-time experiments. No YAML override. Historic code retained
// for dependency/provenance review; neither exception can grant authority.
inline constexpr bool legacy_role_recovery_exception = false;
inline constexpr bool experimental_info_continuation = false;
}

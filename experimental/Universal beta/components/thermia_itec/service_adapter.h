#pragma once
// U06.2: shared Service transaction state and checks. No transport authority.
#include "parameter_registry.h"
#include "shared_core_helpers.h"
#include <array>
#include <cstdint>
#include <cstddef>
namespace thermia_clean {
struct ServiceState {
  uint32_t user_c8_compressor_sample_ms = 0;
  uint32_t user_c8_compressor_completed_count = 0;
  uint32_t user_c8_compressor_last_completed_s = 0;
  uint64_t user_c8_compressor_completed_total_s = 0;
  std::array<int32_t, 9> svc2_draft_values = std::array<int32_t, 9>{0};
  std::array<uint16_t, 9> svc2_draft_base = std::array<uint16_t, 9>{0};
  std::array<uint32_t, 9> svc2_draft_epoch = std::array<uint32_t, 9>{0};
  std::array<uint32_t, 9> svc2_draft_ms = std::array<uint32_t, 9>{0};
  std::array<uint8_t, 9> svc2_draft_valid = std::array<uint8_t, 9>{0};
  uint8_t svc13_state = 0;
  bool svc13_used = false;
  uint32_t svc13_epoch = 0;
  uint32_t svc13_arm_ms = 0;
  uint32_t svc13_stage_ms = 0;
  uint32_t svc13_selector_ms = 0;
  uint32_t svc13_tx_ms = 0;
  uint8_t svc13_tx_pages = 0;
  std::array<uint16_t,22> svc13_snapshot = std::array<uint16_t,22>{0};
  uint8_t svc36_offset = 13;
  uint32_t svc40_permission_ms = 0;
  uint32_t svc40_permission_epoch = 0;
  uint32_t svc40_used_edits = 0;
  uint32_t svc40_wait_ms = 0;
  bool svc40_replaying = false;
  uint32_t svc40_wait_epoch = 0;
  uint8_t svc40_wait_offset = 0;
  uint16_t svc40_wait_target = 0;
  std::array<uint16_t,22> svc40_wait_snapshot = std::array<uint16_t,22>{0};
  uint8_t svc46_count = 0;
  uint32_t svc46_epoch = 0;
  std::array<uint8_t,18> svc46_offsets = std::array<uint8_t,18>{0};
  std::array<uint16_t,18> svc46_targets = std::array<uint16_t,18>{0};
  std::array<uint32_t,18> svc46_times = std::array<uint32_t,18>{0};
  std::array<uint16_t,396> svc46_snapshots = std::array<uint16_t,396>{0};
  bool svc46_dispatching = false;
  uint32_t svc51_queue_rejected = 0;
  uint16_t svc51_last_rejected_reg = 0;
  uint32_t svc58_topology_epoch = 0;
  uint16_t svc15_target = 0;
  uint16_t svc15_original = 0;
  uint32_t svc15_last_start_ms = 0;
  bool svc15_fault_latched = false;
  uint32_t svc3_0449_arm_ms = 0;
  uint32_t svc3_0449_arm_epoch = 0;
  uint16_t svc3_0449_arm_baseline = 0;
  uint32_t svc3_0449_commit_ms = 0;
  uint32_t svc3_0449_commit_epoch = 0;
  bool svc3_0449_used = false;
};
namespace service_adapter {
// Equivalent to the RC14 request / scheduler / wire eligibility rule.
// Clock callback preserves the original two additional floor-check samples.
template<class Words,class Metadata,class Hydraulic,class Odu,class Clock>
inline bool applicable(unsigned d, uint16_t target, uint32_t e, uint32_t now,
                       bool topology, uint32_t topology_epoch,
                       const Words& words,const Metadata& metadata,
                       uint32_t h,uint32_t o,uint32_t floor,
                       const Hydraulic& hydraulic,const Odu& odu,Clock&& clock) {
  if(d>=121u && d<=136u && initializers::svc58_is_install(d))
    return e && topology && topology_epoch==e;
  if(d==103u || d==110u || d==111u || d==82u) {
    const unsigned k=(d==82u?0x0538u:d==111u?0x0536u:0x0541u)-0x03E8u;
    return e && words.size()>k && metadata[0].size()>k && metadata[1].size()>k &&
      metadata[1][k]==e && metadata[0][k] && uint32_t(now-metadata[0][k])<=300000u &&
      (d==82u?words[k]==1u:words[k]>0u);
  }
  if(d==91u && target==0u) {
    return e && h && o && core_helpers::native_stamp_since_floor(h,floor,clock()) &&
      core_helpers::native_stamp_since_floor(o,floor,clock()) && uint32_t(now-h)<=60000u &&
      uint32_t(now-o)<=60000u && int16_t(hydraulic[0u])>=10 &&
      int16_t(hydraulic[10u])>=5 && int16_t(odu[5u])>=50;
  }
  return true;
}
// Do not treat a transport ACK, requested value, or unqualified frame as acceptance.
// Call ONLY from the existing controller FC16 + successful physical ACK path.
enum class Receipt : uint8_t { InvalidGeometry, Mismatch, Exact, Coupled };
struct Readback {
  Receipt result=Receipt::InvalidGeometry;
  uint16_t actual=0;
  bool others=false;
  std::array<uint16_t,22> words{};
};
template<class Bytes,class Snapshot>
inline Readback classify(unsigned descriptor,uint16_t target,unsigned start,unsigned count,
                         const Bytes& bytes,const Snapshot& before) {
  Readback r;
  const auto g=parameter_registry::service_geometry(descriptor);
  if(!(descriptor==13u || initializers::svc38_is_trial(descriptor)) ||
     start!=g.page || count!=g.count || count>r.words.size() || g.word>=count ||
     before.size()<count || bytes.size()!=9u+2u*count ||
     bytes[0]!=0x0Fu || bytes[1]!=0x10u ||
     ((unsigned(bytes[2])<<8u)|bytes[3])!=start ||
     ((unsigned(bytes[4])<<8u)|bytes[5])!=count || bytes[6]!=2u*count) return r;
  for(unsigned i=0;i<count;++i)r.words[i]=(uint16_t(bytes[7u+2u*i])<<8u)|bytes[8u+2u*i];
  r.actual=r.words[g.word];r.others=true;
  for(unsigned i=0;i<count;++i)if(i!=g.word && r.words[i]!=before[i])r.others=false;
  const bool coupled=initializers::svc52_is_optimum(descriptor) &&
    initializers::svc53_receipt_match(g.word,target,before.data(),r.words.data(),count)==2u;
  r.result=r.actual==target && (r.others || coupled)?(coupled?Receipt::Coupled:Receipt::Exact):Receipt::Mismatch;
  return r;
}
} // namespace service_adapter
} // namespace thermia_clean

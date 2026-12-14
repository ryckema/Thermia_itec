#pragma once
#include "model_geometry.h"
#include <array>
#include <cstddef>
#include <cstdint>
namespace thermia_clean::ordered_startup {
// Existing XTR ordered export policy, NOT the non-XTR admission policy.
// This classifier has no wire effects. The original owner, admission,
// per-stage effects and failure callbacks remain authoritative.
enum class Decision : uint8_t { Refuse, Previous, Expected };
using Geometry = universal::ObservedGeometry;
constexpr uint16_t selected_count(const Geometry::Page& p, unsigned geometry) {
  return geometry == 1u && p.alt ? p.alt : p.count;
}
constexpr Decision classify(unsigned stage, unsigned geometry, uint16_t address,
    uint16_t count, unsigned byte_count, size_t length, uint32_t now,
    uint32_t first_tx, unsigned post_tx_challenges,
    const std::array<bool,32>& used, const std::array<uint32_t,32>& stamps) {
  if(stage < 3u || stage > 34u) return Decision::Refuse;
  const unsigned i=stage-3u;
  const auto& expected=Geometry::data[i];
  // Original stage 7 checks 0546, not the immediately preceding 042E.
  // Preserve this exception, including the original duplicate branch's
  // lack of a separate payload/age test; the enclosing RX guards remain.
  if(i) {
    const auto& previous=Geometry::data[stage==7u ? 16u : i-1u];
    if(address==previous.address && count==selected_count(previous,geometry))
      return Decision::Previous;
  }
  if(address!=expected.address || used[i]) return Decision::Refuse;
  if(i==0u) {
    if((count!=expected.count && count!=expected.alt) || post_tx_challenges!=0u ||
       uint32_t(now-first_tx)>5000u) return Decision::Refuse;
  } else {
    if(count!=selected_count(expected,geometry) || !stamps[i-1u] ||
       uint32_t(now-stamps[i-1u])>5000u) return Decision::Refuse;
  }
  if(byte_count!=unsigned(count)*2u || length!=size_t(9u+byte_count))
    return Decision::Refuse;
  return Decision::Expected;
}
// The watchdog's post-ACK wait is distinct from the shorter FC16
// receive admission window. Zero still denotes no preceding receipt.
constexpr bool post_ack_expired(unsigned stage,uint32_t now,
    const std::array<uint32_t,32>& stamps) noexcept {
  if(stage<4u||stage>34u)return false;
  const uint32_t stamp=stamps[stage-4u];
  return stamp!=0u&&uint32_t(now-stamp)>=15000u;
}
// Generate the original ordinary timeout messages from the same
// ordered page geometry. No second register table or runtime formatting.
inline constexpr char timeout_pattern[]="COMPLETE / NEGATIVE / no 0000 after 0000 ACK within 15 s";
constexpr auto make_timeout_statuses(){
  std::array<std::array<char,sizeof(timeout_pattern)>,29> messages{};
  constexpr char hex[]="0123456789ABCDEF";
  for(unsigned i=0;i<messages.size();++i){
    auto& message=messages[i];
    for(unsigned j=0;j<sizeof(timeout_pattern);++j)message[j]=timeout_pattern[j];
    const uint16_t previous=Geometry::data[i+2u].address;
    const uint16_t next=Geometry::data[i+3u].address;
    for(unsigned j=0;j<4u;++j){
      const unsigned shift=12u-4u*j;
      message[25u+j]=hex[(next>>shift)&15u];
      message[36u+j]=hex[(previous>>shift)&15u];
    }
  }
  return messages;
}
inline constexpr auto timeout_statuses=make_timeout_statuses();
constexpr const char* ordinary_timeout_status(unsigned stage) noexcept {
  return stage>=6u&&stage<=34u?timeout_statuses[stage-6u].data():nullptr;
}
// Preserve latch-before-clock ordering, and leave the final-stage special
// recovery/transition effects in the original callsite. No additional state.
template<class Clock> inline void consume(unsigned i, std::array<bool,32>& used,
    std::array<uint32_t,32>& stamps, Clock&& clock) {
  used[i]=true;
  stamps[i]=clock();
}
// Ordinary ordered stages retain their existing pre-send latch and stage
// advancement. The caller must still invoke its original guarded owner.
template<class Clock> inline void consume_and_advance(unsigned i, uint8_t& stage,
    std::array<bool,32>& used, std::array<uint32_t,32>& stamps, Clock&& clock) {
  consume(i,used,stamps,clock);
  stage=uint8_t(i+4u);
}
// Existing fixed owner-ACK images from the historical ordered XTR route.
// The four zero entries retain the original geometry-dependent ACK builder.
// This data supplies no admission, CRC bypass, session grant or new sender.
using StartupAck=std::array<uint8_t,8>;
inline constexpr std::array<StartupAck,32> fixed_acks{{
  {{0,0,0,0,0,0,0,0}}, // page 0
  {{0x0f,0x10,0x03,0xfc,0x00,0x0b,0x40,0x94}}, // page 1
  {{0,0,0,0,0,0,0,0}}, // page 2
  {{0x0f,0x10,0x04,0x2e,0x00,0x0f,0xe0,0x1a}}, // page 3
  {{0x0f,0x10,0x04,0x42,0x00,0x0d,0xa1,0xc6}}, // page 4
  {{0x0f,0x10,0x04,0x56,0x00,0x0c,0x20,0x02}}, // page 5
  {{0x0f,0x10,0x04,0x6a,0x00,0x12,0x60,0x06}}, // page 6
  {{0x0f,0x10,0x04,0x7e,0x00,0x13,0xe1,0xc2}}, // page 7
  {{0,0,0,0,0,0,0,0}}, // page 8
  {{0x0f,0x10,0x04,0xa6,0x00,0x0d,0xe1,0xf1}}, // page 9
  {{0x0f,0x10,0x04,0xba,0x00,0x16,0x60,0x3c}}, // page 10
  {{0x0f,0x10,0x04,0xd8,0x00,0x1b,0x00,0x27}}, // page 11
  {{0x0f,0x10,0x04,0xf6,0x00,0x0e,0xa1,0xe1}}, // page 12
  {{0x0f,0x10,0x05,0x0a,0x00,0x13,0xa0,0x24}}, // page 13
  {{0,0,0,0,0,0,0,0}}, // page 14
  {{0x0f,0x10,0x05,0x32,0x00,0x12,0xe0,0x29}}, // page 15
  {{0x0f,0x10,0x05,0x46,0x00,0x14,0x20,0x31}}, // page 16
  {{0x0f,0x10,0x05,0x5a,0x00,0x21,0x21,0xe0}}, // page 17
  {{0x0f,0x10,0x05,0x7b,0x00,0x21,0x71,0xea}}, // page 18
  {{0x0f,0x10,0x05,0x9c,0x00,0x21,0xc1,0xdd}}, // page 19
  {{0x0f,0x10,0x05,0xbd,0x00,0x21,0x91,0xd7}}, // page 20
  {{0x0f,0x10,0x05,0xde,0x00,0x21,0x61,0xc9}}, // page 21
  {{0x0f,0x10,0x05,0xff,0x00,0x21,0x31,0xc3}}, // page 22
  {{0x0f,0x10,0x06,0x20,0x00,0x21,0x00,0x7d}}, // page 23
  {{0x0f,0x10,0x06,0x41,0x00,0x21,0x51,0xa3}}, // page 24
  {{0x0f,0x10,0x06,0x62,0x00,0x21,0xa0,0x69}}, // page 25
  {{0x0f,0x10,0x06,0x83,0x00,0x21,0xf0,0x5f}}, // page 26
  {{0x0f,0x10,0x06,0xa4,0x00,0x21,0x40,0x54}}, // page 27
  {{0x0f,0x10,0x06,0xc5,0x00,0x21,0x11,0x8a}}, // page 28
  {{0x0f,0x10,0x06,0xea,0x00,0x07,0xa1,0x99}}, // page 29
  {{0x0f,0x10,0x06,0xf1,0x00,0x03,0xd0,0x5d}}, // page 30
  {{0x0f,0x10,0x06,0xf4,0x00,0x13,0xc1,0x90}}, // page 31
}};
constexpr const StartupAck* fixed_ack(unsigned index){
  return index<fixed_acks.size()&&fixed_acks[index][0]!=0u?&fixed_acks[index]:nullptr;
}
constexpr bool current_receipt(unsigned index){
  return index==0u||index==3u||index==4u||index==16u;
}
// Ordinary middle stages have identical execution; only UI text and the
// existing refusal diagnostic differ. First/early counters and final cold/
// retained/recovery transitions remain in their original special adapters.
struct MiddleStep {
  const char* status;const char* stage_text;const char* previous_reason;
  const char* refused_reason;const char* withheld;bool log_failure;
};
inline constexpr std::array<MiddleStep,26> middle_steps{{
  {"RUNNING / 0442 ACK sent / wait 0456-count12","stage 8 / 0442 ACK sent / wait 0456","COMPLETE / INCONCLUSIVE / 042E retry after ACK","COMPLETE / INCONCLUSIVE / expected exact 0442 not obtained","0442 ACK withheld",false},
  {"CAPTURE / 0456 ACK sent / wait next FC16-FC03","stage 9 / 0456 ACK sent / wait 046A","COMPLETE / INCONCLUSIVE / 0442 retry after ACK","COMPLETE / INCONCLUSIVE / expected exact 0456 not obtained","0456 ACK withheld",false},
  {"RUNNING / 046A ACK sent / wait 047E-count19","stage 10 / 046A ACK sent / wait 047E","COMPLETE / INCONCLUSIVE / 0456 retry after ACK","COMPLETE / INCONCLUSIVE / expected exact 046A not obtained","046A ACK withheld",false},
  {"RUNNING / 047E ACK sent / wait 0492-count11","stage 11 / 047E ACK sent / wait 0492","COMPLETE / INCONCLUSIVE / 046A retry after ACK","COMPLETE / INCONCLUSIVE / expected exact 047E not obtained","047E ACK withheld",false},
  {"RUNNING / 0492 ACK sent / wait exact 04A6-count13","stage 12 / 0492 ACK sent / wait 04A6","COMPLETE / INCONCLUSIVE / 047E retry after ACK","COMPLETE / INCONCLUSIVE / expected exact 0492 not obtained","0492 ACK withheld",false},
  {"RUNNING / 04A6 ACK sent / wait 04BA-count22","stage 13 / 04A6 ACK sent / wait 04BA","COMPLETE / INCONCLUSIVE / previous page retried after ACK","COMPLETE / INCONCLUSIVE / expected exact 04A6 not obtained","04A6 ACK withheld",false},
  {"RUNNING / 04BA ACK sent / wait 04D8-count27","stage 14 / 04BA ACK sent / wait 04D8","COMPLETE / INCONCLUSIVE / previous page retried after ACK","COMPLETE / INCONCLUSIVE / expected exact 04BA not obtained","04BA ACK withheld",false},
  {"RUNNING / 04D8 ACK sent / wait 04F6-count14","stage 15 / 04D8 ACK sent / wait 04F6","COMPLETE / INCONCLUSIVE / previous page retried after ACK","COMPLETE / INCONCLUSIVE / expected exact 04D8 not obtained","04D8 ACK withheld",false},
  {"RUNNING / 04F6 ACK sent / wait 050A-count19","stage 16 / 04F6 ACK sent / wait 050A","COMPLETE / INCONCLUSIVE / previous page retried after ACK","COMPLETE / INCONCLUSIVE / expected exact 04F6 not obtained","04F6 ACK withheld",false},
  {"RUNNING / 050A ACK sent / wait 051E-count10","stage 17 / 050A ACK sent / wait 051E","COMPLETE / INCONCLUSIVE / previous page retried after ACK","COMPLETE / INCONCLUSIVE / expected exact 050A not obtained","050A ACK withheld",false},
  {"RUNNING / 051E ACK sent / wait 0532-count18","stage 18 / 051E ACK sent / wait 0532","COMPLETE / INCONCLUSIVE / previous page retried after ACK","COMPLETE / INCONCLUSIVE / expected exact 051E not obtained","051E ACK withheld",false},
  {"RUNNING / 0532 ACK sent / wait 0546-count20","stage 19 / 0532 ACK sent / wait 0546","COMPLETE / INCONCLUSIVE / previous page retried after ACK","COMPLETE / INCONCLUSIVE / expected exact 0532 not obtained","0532 ACK withheld",false},
  {"RUNNING / 0546 ACK sent / wait 055A-count33","stage 20 / 0546 ACK sent / wait 055A","COMPLETE / INCONCLUSIVE / previous page retried after ACK","COMPLETE / INCONCLUSIVE / expected exact 0546 not obtained","0546 ACK withheld",false},
  {"RUNNING / 055A ACK sent / wait 057B-count33","stage 21 / 055A ACK sent / wait 057B","COMPLETE / INCONCLUSIVE / previous page retried after ACK","COMPLETE / INCONCLUSIVE / expected exact 055A not obtained","055A ACK withheld",true},
  {"RUNNING / 057B ACK sent / wait 059C-count33","stage 22 / 057B ACK sent / wait 059C","COMPLETE / INCONCLUSIVE / previous page retried after ACK","COMPLETE / INCONCLUSIVE / expected exact 057B not obtained","057B ACK withheld",true},
  {"RUNNING / 059C ACK sent / wait 05BD-count33","stage 23 / 059C ACK sent / wait 05BD","COMPLETE / INCONCLUSIVE / previous page retried after ACK","COMPLETE / INCONCLUSIVE / expected exact 059C not obtained","059C ACK withheld",true},
  {"RUNNING / 05BD ACK sent / wait 05DE-count33","stage 24 / 05BD ACK sent / wait 05DE","COMPLETE / INCONCLUSIVE / previous page retried after ACK","COMPLETE / INCONCLUSIVE / expected exact 05BD not obtained","05BD ACK withheld",true},
  {"RUNNING / 05DE ACK sent / wait 05FF-count33","stage 25 / 05DE ACK sent / wait 05FF","COMPLETE / INCONCLUSIVE / previous page retried after ACK","COMPLETE / INCONCLUSIVE / expected exact 05DE not obtained","05DE ACK withheld",true},
  {"RUNNING / 05FF ACK sent / wait 0620-count33","stage 26 / 05FF ACK sent / wait 0620","COMPLETE / INCONCLUSIVE / previous page retried after ACK","COMPLETE / INCONCLUSIVE / expected exact 05FF not obtained","05FF ACK withheld",true},
  {"RUNNING / 0620 ACK sent / wait 0641-count33","stage 27 / 0620 ACK sent / wait 0641","COMPLETE / INCONCLUSIVE / previous page retried after ACK","COMPLETE / INCONCLUSIVE / expected exact 0620 not obtained","0620 ACK withheld",true},
  {"RUNNING / 0641 ACK sent / wait 0662-count33","stage 28 / 0641 ACK sent / wait 0662","COMPLETE / INCONCLUSIVE / previous page retried after ACK","COMPLETE / INCONCLUSIVE / expected exact 0641 not obtained","0641 ACK withheld",true},
  {"RUNNING / 0662 ACK sent / wait 0683-count33","stage 29 / 0662 ACK sent / wait 0683","COMPLETE / INCONCLUSIVE / previous page retried after ACK","COMPLETE / INCONCLUSIVE / expected exact 0662 not obtained","0662 ACK withheld",true},
  {"RUNNING / 0683 ACK sent / wait 06A4-count33","stage 30 / 0683 ACK sent / wait 06A4","COMPLETE / INCONCLUSIVE / previous page retried after ACK","COMPLETE / INCONCLUSIVE / expected exact 0683 not obtained","0683 ACK withheld",true},
  {"RUNNING / 06A4 ACK sent / wait 06C5-count33","stage 31 / 06A4 ACK sent / wait 06C5","COMPLETE / INCONCLUSIVE / previous page retried after ACK","COMPLETE / INCONCLUSIVE / expected exact 06A4 not obtained","06A4 ACK withheld",true},
  {"RUNNING / 06C5 ACK sent / wait 06EA-count7","stage 32 / 06C5 ACK sent / wait 06EA","COMPLETE / INCONCLUSIVE / previous page retried after ACK","COMPLETE / INCONCLUSIVE / expected exact 06C5 not obtained","06C5 ACK withheld",true},
  {"RUNNING / 06EA ACK sent / wait exact 06F1-count3","stage 33 / 06EA ACK sent / wait 06F1","COMPLETE / INCONCLUSIVE / 06C5 retry after ACK","COMPLETE / INCONCLUSIVE / expected exact 06EA not obtained","06EA ACK withheld",false},
}};
constexpr const MiddleStep* middle_step(unsigned stage){
  return stage>=7u&&stage<=32u?&middle_steps[stage-7u]:nullptr;
}
// Keep the existing pre-send latch, stage advance and intent publication
// order. The provided owner adapter alone sends and commits a real ACK.
// No invocation for refused/previous frames or special stages.
template<class Clock,class Intent,class Send>
inline bool dispatch_middle(Decision decision,uint8_t& stage,
    std::array<bool,32>& used,std::array<uint32_t,32>& stamps,
    Clock&& clock,Intent&& intent,Send&& send){
  const auto* step=middle_step(stage);
  if(!step||decision!=Decision::Expected)return false;
  const unsigned index=unsigned(stage)-3u;
  consume_and_advance(index,stage,used,stamps,clock);
  intent(*step);
  return send(index);
}
}

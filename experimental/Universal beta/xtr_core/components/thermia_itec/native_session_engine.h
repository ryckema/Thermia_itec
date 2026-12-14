#pragma once
#include "frame_parser.h"
#include "legacy_session_observer.h"
namespace thermia_clean::native_engine {
// This is the shared receive owner, not a new TX permission or session admission policy.
// A policy selects the same existing branch per released frame. Integrity accounting is
// done for the entire batch before any policy is invoked, as in both original callbacks.
struct IntegrityRefs {
  uint32_t &resync, &drops, &pending, &peak, &ambiguous, &crc_checked, &crc_disagreements;
};
struct FrameContext {
  size_t batch_size, pending_size;
  uint32_t continuity;
};
// Route-independent audit of the existing V5 CRC-validated FC16 request.
 // Keep precisely the historical XTR shape-audit taxonomy. No session
 // state, register credit, peer latch, or transmit decision is changed.
inline void audit_fc16_shape(const ThermiaV5InlineCore::Frame& frame,
                             uint32_t& checked,uint32_t& other){
  if(frame.bytes.size()<9u||frame.slave()!=0x0fu||!frame.fc16_request())return;
  const uint16_t page=frame.start(),words=frame.count();
  const auto g=universal::ObservedGeometry::xtr_phase(page);
  if(!g.shape_audit)return;
  ++checked;
  if(g.expected!=0u&&(words==g.expected||(g.alt!=0u&&words==g.alt)))return;
  ++other;
  ESP_LOGW("thermia_v5_diag","\033[38;5;130m[S92-V5] FC16_SHAPE_OTHER page=%04X observed=%u expected=%u alt=%u / OBSERVE_ONLY\033[0m",
    unsigned(page),unsigned(words),unsigned(g.expected),unsigned(g.alt));
}
// Optional short metadata-only A/B capture, AFTER the normal response
// dispatch. Never prints payloads or approval/challenge frames. No new
// HA entity, no TX decision, no second reader. Disabled by default.
class RetainedABTrace {
  uint32_t arm_=0;
  bool alternate_=false;
  unsigned emitted_=0;
public:
  void record(const ThermiaV5InlineCore::Frame& f,const FrameContext& ctx,
      bool alternate,uint32_t arm,uint32_t now,uint32_t tx_delta,uint32_t dispatch_us){
    if(!arm||uint32_t(now-arm)>60000u||f.bytes.size()<5u||f.slave()!=0x0fu)return;
    const bool request=f.fc16_request()||f.fc03_poll();
    const bool response=f.fc16_ack()||f.fc03_six_reply();
    if(!request&&!response)return;
    if(arm_!=arm||alternate_!=alternate){arm_=arm;alternate_=alternate;emitted_=0;}
    if(emitted_>=80u)return;
    ++emitted_;
    ESP_LOGW("thermia_ab","route=%s t=%ums %s FC=%02X page=%04X words=%u batch=%u pending=%u physicalTX=%u dispatch_us=%u",
      alternate?"beta":"reference",unsigned(now-arm),request?"RX_REQ":"RX_REPLY",
      unsigned(f.function()),unsigned(f.fc03_six_reply()?0u:f.start()),
      unsigned(f.fc03_six_reply()?6u:f.count()),unsigned(ctx.batch_size),
      unsigned(ctx.pending_size),unsigned(tx_delta),unsigned(dispatch_us));
  }
};
class NativeSessionEngine {
  ThermiaV5InlineCore::StreamParser parser_;
  ThermiaV5InlineCore::FrameBatch frames_;
  uint32_t prev_resync_=0, prev_drops_=0;
public:
  template<class Policy>
  void receive(const uint8_t* bytes,size_t size,IntegrityRefs c,Policy&& policy) {
    parser_.feed_into(bytes,size,frames_);
    if(parser_.resync_steps!=prev_resync_) {
      c.resync+=parser_.resync_steps-prev_resync_; prev_resync_=parser_.resync_steps;
    }
    if(parser_.drops!=prev_drops_) {
      c.drops+=parser_.drops-prev_drops_; prev_drops_=parser_.drops;
    }
    c.pending=uint32_t(parser_.pending_size());
    c.peak=std::max(c.peak,c.pending);
    c.ambiguous=parser_.ambiguous;
    for(const auto& frame:frames_) {
      const auto& v=frame.bytes;
      if(v.size()>=5u) {
        uint16_t shadow=0xFFFFu;
        for(size_t k=0;k+2<v.size();++k) {
          shadow=uint16_t(shadow ^ v[k]);
          for(unsigned bit=0;bit<8;++bit) shadow=uint16_t((shadow>>1)^((shadow&1u)?0xA001u:0u));
        }
        ++c.crc_checked;
        if(uint8_t(shadow)!=v[v.size()-2] || uint8_t(shadow>>8)!=v.back()) {
          ++c.crc_disagreements;
          ESP_LOGE("thermia_v5_diag","\033[31m[S92-V5] CRC_SHADOW_DISAGREEMENT / passive observation / NO_NEW_TX\033[0m");
        }
      }
      policy(frame,FrameContext{frames_.size(),parser_.pending_size(),frame.continuity});
    }
  }
};
// Policy dispatch only; the original callback decides whether the alternate
// model route is active. Both routes still go through their existing admission.
// Deliberately reevaluate selection for each frame (not once for a batch).
template<class Select,class Legacy,class Alternate>
inline void dispatch(const ThermiaV5InlineCore::Frame& frame,const FrameContext& context,
                     Select&& select,Legacy&& legacy,Alternate&& alternate) {
  if(select()) alternate(frame,context);
  else legacy(frame,context);
}
}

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

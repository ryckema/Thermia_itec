#pragma once
// V5 stream parser: RC09 storage-only optimization, original selection policy retained.
#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <utility>
#include <vector>
namespace thermia_clean {
struct ThermiaV5InlineCore {


  static inline uint16_t crc16(const uint8_t *p, size_t n) {
    uint16_t crc=0xFFFF;
    for(size_t i=0;i<n;i++) {
      crc ^= p[i];
      for(unsigned b=0;b<8;b++) crc=(crc&1u)?uint16_t((crc>>1)^0xA001u):uint16_t(crc>>1);
    }
    return crc;
  }
  static inline uint16_t u16(const std::vector<uint8_t>& v,size_t i) {
    return uint16_t((uint16_t(v[i])<<8)|v[i+1]);
  }
  static inline bool known_slave(uint8_t x) {
    switch(x) {case 0x01:case 0x02:case 0x03:case 0x04:case 0x05:case 0x06:
      case 0x0A:case 0x0F:case 0x14:case 0x1E:case 0xA4:case 0xA5:case 0xC8:return true;
      default:return false;}
  }
  static inline bool known_function(uint8_t x) {
    if(x&0x80u)return true;
    switch(x) {case 0x01:case 0x02:case 0x03:case 0x04:case 0x05:case 0x06:
      case 0x08:case 0x0F:case 0x10:case 0x16:case 0x17:return true;
      default:return false;}
  }
  // E-C-G: both profiles are CAPTURE SHAPES, not certified model IDs.
  // 0=UNQUALIFIED, 1=local-raw short pages, 2=long reference/V4.1, 3=CONFLICT.
  // One source-of-truth for parser, transport ledger, census, H021 and witnesses.
  static inline bool geometry_discriminator(uint16_t a) {
    return a==0x03E8u || a==0x0410u || a==0x0492u || a==0x051Eu;
  }
  static inline uint8_t geometry_hint(uint16_t a,uint16_t n) {
    if(a==0x03E8u) return n==13u?1u:n==14u?2u:3u;
    if(a==0x0410u) return n==21u?1u:n==22u?2u:3u;
    if(a==0x0492u) return n==9u?1u:n==11u?2u:3u;
    if(a==0x051Eu) return n==9u?1u:n==10u?2u:3u;
    return 0u;
  }
  static inline uint16_t geometry(uint16_t start,uint8_t shape) {
    // Unknown/contradictory profiles must not accept a distinguishing page.
    if(geometry_discriminator(start)) {
      if(shape==1u){
        switch(start){
          case 0x03E8u:return 13u; case 0x0410u:return 21u;
          case 0x0492u:return 9u; case 0x051Eu:return 9u;
        }
      }
      if(shape!=2u)return 0u;
    }
    switch(start) {
      case 0x03E8:return 14;case 0x03FC:return 11;case 0x0410:return 22;
      case 0x042E:return 15;case 0x0442:return 13;case 0x0456:return 12;
      case 0x046A:return 18;case 0x047E:return 19;case 0x0492:return 11;
      case 0x04A6:return 13;case 0x04BA:return 22;case 0x04D8:return 27;
      case 0x04F6:return 14;case 0x050A:return 19;case 0x051E:return 10;
      case 0x0532:return 18;case 0x0546:return 20;case 0x055A:return 33;
      case 0x057B:return 33;case 0x059C:return 33;case 0x05BD:return 33;
      case 0x05DE:return 33;case 0x05FF:return 33;case 0x0620:return 33;
      case 0x0641:return 33;case 0x0662:return 33;case 0x0683:return 33;
      case 0x06A4:return 33;case 0x06C5:return 33;case 0x06EA:return 7;
      case 0x06F1:return 3;case 0x06F4:return 19;
      case 0x07D0:return 19;case 0x07E4:return 17;case 0x07F8:return 17;
      case 0x080C:return 18;case 0x0820:return 18;case 0x0834:return 18;
      case 0x0848:return 23;case 0x085F:return 5;case 0x0864:return 4;
      case 0x0870:return 17;case 0x0884:return 60;
      default:return 0;
    }
  }
  static inline int ring_index(uint16_t a) {
    constexpr std::array<uint16_t,9> ring{{0x07D0,0x07E4,0x07F8,0x080C,0x0820,0x0834,0x0848,0x0864,0x0870}};
    for(size_t i=0;i<ring.size();i++)if(ring[i]==a)return int(i);
    return -1;
  }

  struct Frame {
    std::vector<uint8_t> bytes;
    uint32_t continuity=0u; // RC3 generation at release, not final batch total
    uint8_t slave()const{return bytes[0];}
    uint8_t function()const{return bytes[1];}
    bool fc16_request()const{return function()==0x10 && bytes.size()>=9 && bytes[6]==2u*u16(bytes,4) && bytes.size()==size_t(9u+bytes[6]);}
    bool fc16_ack()const{return function()==0x10 && bytes.size()==8;}
    bool fc03_poll()const{return function()==0x03 && bytes.size()==8;}
    bool fc03_six_reply()const{return function()==0x03 && bytes.size()==17 && bytes[2]==12;}
    uint16_t start()const{return bytes.size()>=6?u16(bytes,2):0;}
    uint16_t count()const{return bytes.size()>=6?u16(bytes,4):0;}
    uint16_t word(size_t i)const{return u16(bytes,7+2*i);}
  };

  // Reusable batch preserves the existing parse-all-before-dispatch boundary.
  // Retain at most eight frame slots across calls; larger batches remain legal.
  // No references may outlive the next feed_into() on this batch.
  class FrameBatch {
    std::vector<Frame> frames_;
    size_t used_=0;
  public:
    void reset() {
      used_=0;
      if(frames_.capacity()>8u) {
        std::vector<Frame> kept;
        kept.reserve(8u);
        for(size_t i=0;i<std::min<size_t>(8u,frames_.size());++i)
          kept.push_back(std::move(frames_[i]));
        frames_.swap(kept);
      }
    }
    void append(const uint8_t* first,size_t n,uint32_t continuity) {
      if(used_==frames_.size()) frames_.emplace_back();
      auto& frame=frames_[used_++];
      frame.continuity=continuity;
      auto& v=frame.bytes;
      if(used_<=8u && v.capacity()<256u) v.reserve(256u);
      v.assign(first,first+n);
    }
    auto begin() const { return frames_.cbegin(); }
    auto end() const { return frames_.cbegin()+used_; }
    size_t size() const { return used_; }
  };

  // Split-chunk assembler; only releases full CRC-valid frames. Longest valid
  // candidate wins; a partial candidate is held rather than guessed invalid.
  class StreamParser {
    std::vector<uint8_t> pending_;
  public:
    uint32_t valid_frames=0,resync_steps=0,drops=0,ambiguous=0,continuity=0;
    bool has_pending() const { return !pending_.empty(); }
    size_t pending_size() const { return pending_.size(); }
  private:
    template<class Emit>
    void parse(const uint8_t *data,size_t n,Emit&& emit) {
      // Same overflow result as RC08, without first allocating oversized input.
      if(n>4096u-pending_.size()){++drops;++continuity;pending_.clear();return;}
      if(n) {
        if(pending_.capacity()==0u) pending_.reserve(512u);
        pending_.insert(pending_.end(),data,data+n);
      }
      while(pending_.size()>=5) {
        if(!known_slave(pending_[0])||!known_function(pending_[1])){pending_.erase(pending_.begin());++resync_steps;++continuity;continue;}
        const uint8_t fc=pending_[1];
        // Each existing FC branch contributes at most two lengths; branches are disjoint.
        std::array<size_t,2> lens{};
        size_t lens_count=0;
        auto add=[&](size_t m){if(m>=5&&m<=256&&std::find(lens.begin(),lens.begin()+lens_count,m)==lens.begin()+lens_count)lens[lens_count++]=m;};
        if(fc&0x80u)add(5);
        if(fc==1||fc==2||fc==3||fc==4) {add(8);if(pending_.size()>=3&&pending_[2]<=240)add(5u+pending_[2]);}
        if(fc==5||fc==6||fc==8)add(8);
        if(fc==0x0F){add(8);if(pending_.size()>=7&&pending_[6]<=240)add(9u+pending_[6]);}
        if(fc==0x10){add(8);if(pending_.size()>=7&&pending_[6]<=240)add(9u+pending_[6]);}
        if(fc==0x16)add(10);
        if(fc==0x17){if(pending_.size()>=3&&pending_[2]<=240)add(5u+pending_[2]);
          if(pending_.size()>=11&&pending_[10]<=240)add(13u+pending_[10]);}
        size_t chosen=0;unsigned matches=0;bool incomplete=false;
        for(size_t i=0;i<lens_count;++i){const auto len=lens[i];if(len>pending_.size()){incomplete=true;continue;}
          if(crc16(pending_.data(),len-2)==uint16_t(uint16_t(pending_[len-2])|(uint16_t(pending_[len-1])<<8))){++matches;chosen=std::max(chosen,len);}}
        if(chosen){if(matches>1){++ambiguous;++continuity;}
          emit(pending_.data(),chosen,continuity);
          pending_.erase(pending_.begin(),pending_.begin()+chosen);
          ++valid_frames;if(matches>1)++continuity;continue;
        }
        if(incomplete)break;
        pending_.erase(pending_.begin());++resync_steps;++continuity;
      }
    }
  public:
    void feed_into(const uint8_t *data,size_t n,FrameBatch& batch) {
      batch.reset();
      parse(data,n,[&](const uint8_t* p,size_t len,uint32_t generation){batch.append(p,len,generation);});
    }
    // Compatibility API for offline consumers; production uses feed_into().
    std::vector<Frame> feed(const uint8_t *data,size_t n) {
      std::vector<Frame> out;
      parse(data,n,[&](const uint8_t* p,size_t len,uint32_t generation){Frame f;f.continuity=generation;f.bytes.assign(p,p+len);out.push_back(std::move(f));});
      return out;
    }
  };

};
} // namespace thermia_clean

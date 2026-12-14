#pragma once
#include <cstddef>
#include <cstdint>

namespace thermia_clean::local_approval {
// This helper owns no UART, transport, or session state. The private XTR
// profile uses the already existing private legacy handshake implementation.
inline uint32_t load_le(const uint8_t *p) {
  return uint32_t(p[0]) | (uint32_t(p[1])<<8) |
         (uint32_t(p[2])<<16) | (uint32_t(p[3])<<24);
}
inline void store_le(uint8_t *p, uint32_t v) {
  for(unsigned i=0;i<4;++i) p[i]=uint8_t(v>>(8*i));
}
inline void clear(uint32_t *p, std::size_t n) {
  volatile uint32_t *v=p;
  while(n--) *v++=0;
}
inline bool encrypt(const uint32_t (&k)[4], const uint8_t *challenge, uint8_t *response) {
  if(!challenge || !response) return false;
  uint32_t v[4];
  for(unsigned i=0;i<4;++i) v[i]=load_le(challenge+4*i);
  constexpr uint32_t delta=0x9E3779B9u;
  uint32_t sum=0,z=v[3];
  for(unsigned round=0;round<19;++round) {
    sum+=delta;
    const unsigned e=(sum>>2)&3u;
    for(unsigned p=0;p<4;++p) {
      const uint32_t y=v[(p+1)&3u];
      const uint32_t mx=((z>>5 ^ y<<2)+(y>>3 ^ z<<4)) ^
                        ((sum^y)+(k[(p&3u)^e]^z));
      z=(v[p]+=mx);
    }
  }
  for(unsigned i=0;i<4;++i) store_le(response+4*i,v[i]);
  clear(v,4);
  return true;
}
} // namespace thermia_clean::local_approval

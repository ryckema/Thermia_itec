#pragma once
#include <cmath>
#include <cstdint>
namespace thermia_clean::universal {
// Universal RC3 PR #19: zero-extended signed byte, otherwise signed 16-bit.
inline float propagated_outdoor(int16_t value){
 const uint16_t raw=uint16_t(value);
 const int decoded=(raw>=0x0080u && raw<=0x00FFu)?int(raw)-256:int(value);
 return decoded>-50 && decoded<70 ? float(decoded) : NAN;
}
}

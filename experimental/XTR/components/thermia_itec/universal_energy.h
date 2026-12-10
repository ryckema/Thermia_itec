#pragma once
#include "energy_calibration.h"
namespace thermia_clean::universal {
// External measurement only. Independent of controller/model identity and TX.
// One paired source supplies both W values, on the same measurement boundary.
// Heating is the existing legacy API lane; DHW, cooling and defrost are separate.
struct MeteredHeat {
 energy_review::Pair pair; // retained heating lane and original public helper API
 std::array<energy_review::Pair,3> other{};
 // Separate measured bins; never mix the M reference's estimated-power observations.
 energy_review::PerformanceMap maps;
 energy_review::PerformanceMap::Coordinates coordinates{NAN,NAN,NAN,NAN};
 float electrical=NAN,thermal=NAN;
 uint32_t stamp=0,ttl=0;
 unsigned mode=0;
 bool valid=false;
 energy_review::Pair& lane(unsigned m){return m==1?pair:other[m-2];}
 const energy_review::Pair& lane(unsigned m)const{return m==1?pair:other[m-2];}
 bool fresh(uint32_t now) const {return valid&&uint32_t(now-stamp)<ttl;}
 void disconnect(){pair.disconnect();for(auto& p:other)p.disconnect();maps.disconnect();}
 void accept_mode(uint32_t now,float e,float h,bool ok,int age_seconds,unsigned m){
  const bool good=ok&&m>=1&&m<=4&&age_seconds>=0&&age_seconds<10&&energy_review::nonnegative(e)&&energy_review::nonnegative(h);
  // Expiry between callbacks or source mode changes cannot bridge an interval.
  if(!good||!fresh(now)||mode!=m)disconnect();
  // A delayed sample predating the last integrated endpoint is not a new endpoint.
  if(good&&lane(m).pending&&uint32_t(now-lane(m).last)<uint32_t(age_seconds)*1000u)disconnect();
  valid=good;mode=good?m:0;stamp=now;ttl=good?10000u-1000u*uint32_t(age_seconds):0u;electrical=e;thermal=h;
  coordinates.fill(NAN);
 }
 void accept(uint32_t now,float e,float h,bool ok,int age_seconds){accept_mode(now,e,h,ok,age_seconds,1);}
 // Optional independent measured axes, all from the same observation boundary.
 // No inferred mode, assumed M current scaling, or reused stale coordinate.
 void accept_with_coordinates(uint32_t now,float e,float h,bool ok,int age_seconds,unsigned m,
       const energy_review::PerformanceMap::Coordinates& values,unsigned axis_mask){
  accept_mode(now,e,h,ok&&e<=50000.f&&h<=100000.f,age_seconds,m);
  if(!valid)return;
  for(unsigned i=0;i<coordinates.size();++i)
   if((axis_mask&(1u<<i))&&(i!=3u||m==1u)&&energy_review::PerformanceMap::bin(i,values[i])>=0)
    coordinates[i]=values[i];
 }
 void tick(uint32_t now){
  if(!fresh(now)){valid=false;disconnect();return;}
  const uint32_t life=ttl-uint32_t(now-stamp);
  lane(mode).update(now,electrical,thermal,true,life,3600000000.0);
  energy_review::PerformanceMap::Ttls lives{};
  for(unsigned i=0;i<coordinates.size();++i)if(std::isfinite(coordinates[i]))lives[i]=life;
  maps.observe(now,mode,electrical,thermal,life,coordinates,lives);
 }
 float ratio(unsigned m)const{if(m<1||m>3)return NAN;const auto& p=lane(m);return p.coverage_ms&&p.measured>0?float(p.estimated/p.measured):NAN;}
 float cop()const{return ratio(1);}
 float electrical_at(uint32_t now)const{return fresh(now)?electrical:NAN;}
 float thermal_at(uint32_t now)const{return fresh(now)?thermal:NAN;}
};
// Independent external meter lanes. RC14's API shape is retained, but this
// model-neutral observer uses strict 10s input lifetime for all samples.
struct MeterSample {
 float value=NAN;uint32_t stamp=0,ttl=0;bool valid=false;
 bool fresh(uint32_t now)const{return valid&&uint32_t(now-stamp)<ttl;}
 float at(uint32_t now)const{return fresh(now)?value:NAN;}
 bool accept(uint32_t now,float v,bool ok,int age_seconds,float limit){
  valid=ok&&age_seconds>=0&&age_seconds<10&&energy_review::nonnegative(v)&&v<=limit;
  value=valid?v:NAN;stamp=now;ttl=valid?10000u-uint32_t(age_seconds)*1000u:0u;return valid;
 }
 void expire(uint32_t now){if(!fresh(now))valid=false;}
};
struct UniversalEnergy {
 MeteredHeat paired;
 MeterSample electric,flow;
 energy_review::Pair electrical_total; // measured lane only; second endpoint is identical
 energy_review::Price price;
 void accept_electrical(uint32_t now,float w,bool ok,int age){
  const bool previous=electric.fresh(now);
  if(!electric.accept(now,w,ok,age,50000.f)||!previous||
     (electrical_total.pending&&uint32_t(now-electrical_total.last)<uint32_t(age)*1000u))electrical_total.disconnect();
 }
 void accept_flow(uint32_t now,float lmin,bool ok,int age){flow.accept(now,lmin,ok,age,200.f);}
 void tick(uint32_t now){
  paired.tick(now);electric.expire(now);flow.expire(now);
  if(electric.valid)electrical_total.update(now,electric.value,electric.value,true,electric.ttl-uint32_t(now-electric.stamp),3600000000.0);
  else electrical_total.disconnect();
  if(!price.fresh(now))price.valid=false;
 }
 float cost_rate(uint32_t now)const{return price.rate(now,electric.at(now));}
};
inline UniversalEnergy& energy(){static UniversalEnergy value;return value;}
inline MeteredHeat& metered_heat(){return energy().paired;}
} // namespace thermia_clean::universal

namespace thermia_clean::universal::xtr_energy {
// IVAR/Thermia technical list 2025, pp.35-36, section 6.2.
// Entries are rated thermal and electrical W, not instantaneous part-load estimates.
struct Rated {float heat=NAN,electric=NAN;float cop()const{return electric>0?heat/electric:NAN;}};
inline constexpr float air_axis[]={-25,-20,-15,-10,-7,-2,2,7,12,15,20,25,30,35};
inline constexpr float water_axis[]={25,35,45,55,65};
inline constexpr uint16_t tables[4][14][10]={
 { // S, 5 kW
 {3850,1980,3540,1950,3390,2020,3310,2220,3190,2380},
 {4410,1930,4180,2100,4020,2160,3780,2290,3640,2480},
 {4900,1850,4730,2180,4520,2210,4300,2390,4140,2590},
 {5470,1680,5000,1850,5000,2210,5000,2500,4850,2800},
 {5710,1580,5000,1670,5000,2020,5000,2380,5000,2680},
 {5840,1340,5000,1280,5000,1700,5000,2070,5000,2360},
 {5900,1170,5000,1160,5000,1520,5000,1810,5000,2200},
 {6090,980,5000,980,5000,1320,5000,1610,5000,1890},
 {6400,920,6140,1110,6010,1340,5950,1730,5880,2070},
 {6890,900,6460,1080,6330,1360,6180,1710,6080,2010},
 {7490,850,6960,1080,6790,1400,6610,1670,6480,2020},
 {8020,810,7580,1070,7390,1410,7160,1690,6920,2070},
 {8510,770,8100,1030,7880,1400,7750,1700,7620,2120},
 {9080,730,8600,1010,8220,1360,8080,1660,7950,2050}
 },{ // M, 8 kW; identical to existing reference data
 {5700,3020,5250,2980,5020,3080,4900,3380,4720,3630},
 {6600,2970,6250,3230,6010,3320,5650,3530,5450,3820},
 {7400,2880,7140,3380,6820,3430,6490,3710,6250,4030},
 {8250,2610,8000,3080,7880,3580,7580,3910,7320,4360},
 {8620,2460,8000,2670,8000,3330,8000,3920,8000,4420},
 {8810,2080,8000,2110,8000,2810,8000,3400,8000,3880},
 {8910,1820,8000,1900,8000,2500,8000,2990,8000,3620},
 {9190,1520,8000,1630,8000,2160,8000,2670,8000,3110},
 {9850,1470,9450,1770,9250,2130,9150,2730,9050,3280},
 {10400,1390,9750,1680,9550,2110,9330,2670,9180,3120},
 {11300,1320,10510,1680,10250,2180,9980,2600,9780,3140},
 {12110,1270,11440,1660,11160,2190,10800,2620,10450,3210},
 {12850,1200,12220,1610,11900,2180,11700,2640,11500,3290},
 {13700,1140,12980,1570,12400,2110,12200,2580,12000,3190}
 },{ // L, 12 kW
 {9800,4830,9500,5160,9400,5840,9350,6440,9250,7400},
 {11000,4760,10800,5320,10650,5940,10350,6470,10150,7360},
 {11700,4460,11150,5180,11075,5620,11000,6220,10870,7200},
 {12890,3710,12000,4620,12000,5500,12000,6140,12000,7500},
 {12930,3360,12000,4000,12000,5010,12000,5860,12000,6770},
 {13220,3100,12000,3140,12000,4190,12000,5070,12000,5940},
 {13370,2660,12000,2790,12000,3640,12000,4490,12000,5540},
 {13790,2180,12000,2500,12000,3240,12000,4000,12000,4710},
 {14780,2190,14180,2660,13880,3260,13730,4090,13580,4880},
 {15600,2100,14630,2510,14330,3250,14000,3990,13770,4650},
 {16950,1990,15770,2510,15380,3300,14970,3870,14670,4720},
 {18170,1900,17160,2480,16740,3210,16200,3920,15680,4870},
 {19280,1790,18330,2400,17850,3230,17550,4000,17250,4920},
 {20550,1720,19470,2350,18600,3130,18300,3890,17950,4810}
 },{ // XL, 16 kW
 {9800,4830,11000,6570,11300,7480,11000,8270,10600,8880},
 {13300,6240,12970,6940,12400,7460,12100,7900,11500,8850},
 {14980,6350,13760,6950,13100,7020,12560,7550,11860,8140},
 {16200,5180,16000,6960,14390,6950,13320,6950,12250,7660},
 {16250,4690,16000,5710,15200,6740,13810,6950,13210,8010},
 {16300,4250,16000,4590,15600,5860,15400,6850,13450,6940},
 {16400,3480,16000,4100,16000,5330,16000,6300,14420,6940},
 {17500,3110,16000,3550,16000,4570,16000,5520,16000,6540},
 {18520,3050,17770,3580,17400,4390,17210,5340,17020,6370},
 {19970,2990,18600,3430,18400,4420,17920,5320,17600,6420},
 {20400,2660,19140,3280,18810,4340,18400,4960,18050,6220},
 {20830,2420,19680,3060,19220,3880,19050,4800,18600,5810},
 {22110,2280,21020,2960,20470,3990,20010,4750,19520,5660},
 {23560,2190,22330,2900,21330,3860,20750,4620,20260,5350}
 }};
inline constexpr int family(uint16_t v,uint16_t p){return (v!=242&&v!=243)||p<21||p>27?-1:p==21?0:p<=23?1:p<=25?2:3;}
inline Rated heating(uint16_t v,uint16_t p,float a,float w){
 const int m=family(v,p);
 if(m<0||!std::isfinite(a)||!std::isfinite(w)||a<air_axis[0]||a>air_axis[13]||w<water_axis[0]||w>water_axis[4])return {};
 unsigned i=0,j=0;while(i<12&&a>air_axis[i+1])++i;while(j<3&&w>water_axis[j+1])++j;
 const float x=(a-air_axis[i])/(air_axis[i+1]-air_axis[i]),y=(w-water_axis[j])/(water_axis[j+1]-water_axis[j]);
 auto interp=[&](unsigned k){const unsigned c=2*j+k;const auto& t=tables[m];return (1-x)*((1-y)*t[i][c]+y*t[i][c+2])+x*((1-y)*t[i+1][c]+y*t[i+1][c+2]);};
 return {interp(0),interp(1)};
}
inline Rated cooling(uint16_t v,uint16_t p,float a,float w){
 // The source only provides A35/W7 and A35/W18. No ambient extrapolation.
 const int m=family(v,p);if(m<0||a!=35||!std::isfinite(w)||w<7||w>18)return {};
 constexpr uint16_t t[4][4]={{3900,1280,5000,1280},{5700,1900,8000,2050},{9000,3100,12000,3000},{10400,3590,14000,3680}};
 const float x=(w-7)/11;return {(1-x)*t[m][0]+x*t[m][2],(1-x)*t[m][1]+x*t[m][3]};
}
// Alternate estimates need explicit installation assumptions, never M defaults.
struct Assumptions {
 unsigned product=0;float gain=0,base=0;std::array<float,4> flow{};
 bool matches(unsigned p)const{return p>=21&&p<=27&&p==product;}
 std::array<float,2> electrical(unsigned p)const{return matches(p)?std::array<float,2>{gain,base}:std::array<float,2>{0,0};}
 std::array<float,4> hydraulic(unsigned p)const{return matches(p)?flow:std::array<float,4>{};}
};
}

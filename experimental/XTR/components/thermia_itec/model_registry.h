#pragma once
// Descriptive model data/lookup from Universal 0.1.0-beta.1 RC3.
// Copyright (c) 2026 Thermia_itec contributors; MIT notice in LICENSE.Universal.txt.
// Private integration; inherited distribution clearance pending.
#include <cstddef>
#include <cstdint>
namespace thermia_clean::universal {
struct Registry {
struct Model { uint16_t code; const char *name; };
struct Profile { uint16_t lo,hi,product_register; const char *name; };
static const auto& profiles() { static constexpr Profile data[] = {
 {111,210,1337,"iTec Legacy"}, {220,221,1340,"Atec Legacy"},
 {230,243,1337,"iTec Modern"}, {300,311,1340,"Atec Modern"}
}; return data; }
static const auto& models_0() { static constexpr Model data[] = {{0,"iTec 5kW 1N"},{1,"iTec 9kW 1N"},{2,"iTec 9kW 3N"},{3,"iTec 16kW 1N"},{4,"iTec 16kW 3N"},{5,"iTec NO_OUTDOOR_UNIT"}}; return data; }
static const auto& models_1() { static constexpr Model data[] = {{0,"iTec 5kW 1N"},{1,"iTec E 5kW 1N"},{2,"iTec E 8kW 1N"},{3,"iTec E 8kW 3N"},{4,"iTec 9kW 1N"},{5,"iTec 9kW 3N"},{6,"iTec E 12kW 1N"},{7,"iTec E 12kW 3N"},{8,"iTec 16kW 1N"},{9,"iTec 16kW 3N"},{10,"iTec E 16kW 1N"},{11,"iTec E 16kW 3N"},{12,"iTec NO_OUTDOOR_UNIT"}}; return data; }
static const auto& models_2() { static constexpr Model data[] = {{0,"ATEC 6kW"},{1,"ATEC 9kW"},{2,"ATEC 11kW"},{3,"ATEC 13kW"},{4,"ATEC 16kW"},{5,"ATEC 18kW"}}; return data; }
// One authoritative modern product table; earlier shipped versions use
// exactly their original prefix and their own no-outdoor-unit code.
// Keep the original C-array return types and stable per-version storage.
inline static constexpr Model modern_models[] = {
  {0,"iTec 5kW 1N"},
  {1,"iTec E 5kW 1N"},
  {2,"iTec SPLIT 6kW 1N"},
  {3,"iTec E 8kW 1N"},
  {4,"iTec E 8kW 3N"},
  {5,"iTec 9kW 1N"},
  {6,"iTec 9kW 3N"},
  {7,"iTec SPLIT 9kW 1N"},
  {8,"iTec SPLIT 9kW 3N"},
  {9,"iTec E 12kW 1N"},
  {10,"iTec E 12kW 3N"},
  {11,"iTec 16kW 1N"},
  {12,"iTec 16kW 3N"},
  {13,"iTec E 16kW 1N"},
  {14,"iTec E 16kW 3N"},
  {15,"iTec XT 10kW 1N"},
  {16,"iTec XT 10kW 3N"},
  {17,"iTec XT 14kW 1N"},
  {18,"iTec XT 14kW 3N"},
  {19,"iTec XT 16kW 1N"},
  {20,"iTec XT 16kW 3N"},
  {21,"iTec XTR S 1N"},
  {22,"iTec XTR M 1N"},
  {23,"iTec XTR M 3N"},
  {24,"iTec XTR L 1N"},
  {25,"iTec XTR L 3N"},
  {26,"iTec XTR XL 1N"},
  {27,"iTec XTR XL 3N"},
  {254,"iTec NO_OUTDOOR_UNIT"},
};
static_assert(sizeof(modern_models)/sizeof(Model)==29);
static_assert(modern_models[28].code==254);
template<size_t Prefix, uint16_t NoOutdoorCode>
static constexpr auto modern_prefix() {
  static_assert(Prefix<28, "Prefix must exclude the full-table sentinel");
  struct Table { Model rows[Prefix+1]; };
  Table table{};
  for(size_t i=0;i<Prefix;++i) table.rows[i]=modern_models[i];
  table.rows[Prefix]={NoOutdoorCode,modern_models[28].name};
  return table;
}
static const auto& models_3() {
  static constexpr auto table=modern_prefix<15,15>();
  return table.rows;
}
static const auto& models_4() {
  static constexpr auto table=modern_prefix<21,254>();
  return table.rows;
}
static const auto& models_5() { return modern_models; }
struct Version {uint16_t number; const Model *models; size_t count;};
static const auto& versions() { static const Version data[] = {
 {111,models_0(),sizeof(models_0())/sizeof(Model)},
 {120,models_0(),sizeof(models_0())/sizeof(Model)},
 {122,models_0(),sizeof(models_0())/sizeof(Model)},
 {200,models_1(),sizeof(models_1())/sizeof(Model)},
 {210,models_1(),sizeof(models_1())/sizeof(Model)},
 {220,models_2(),sizeof(models_2())/sizeof(Model)},
 {221,models_2(),sizeof(models_2())/sizeof(Model)},
 {230,models_3(),sizeof(models_3())/sizeof(Model)},
 {232,models_3(),sizeof(models_3())/sizeof(Model)},
 {240,models_4(),sizeof(models_4())/sizeof(Model)},
 {241,models_4(),sizeof(models_4())/sizeof(Model)},
 {242,models_5(),sizeof(models_5())/sizeof(Model)},
 {243,models_5(),sizeof(models_5())/sizeof(Model)},
 {300,models_2(),sizeof(models_2())/sizeof(Model)},
 {302,models_2(),sizeof(models_2())/sizeof(Model)},
 {303,models_2(),sizeof(models_2())/sizeof(Model)},
 {310,models_2(),sizeof(models_2())/sizeof(Model)},
 {311,models_2(),sizeof(models_2())/sizeof(Model)},
}; return data; }
static const Profile *profile_for(uint16_t v) {
 for(const auto &p:profiles()) if(v>=p.lo && v<=p.hi) return &p;
 return nullptr;
}
// OEM info filename fallback: highest lower explicitly shipped version within selected range.
static const Version *map_for(uint16_t v) {
 const auto *p=profile_for(v); if(!p) return nullptr;
 const Version *best=nullptr;
 for(const auto &m:versions()) if(m.number>=p->lo && m.number<=v && (!best || m.number>best->number)) best=&m;
 return best;
}
static const char *model_for(const Version *m,uint16_t code) {
 if(m) for(size_t i=0;i<m->count;++i) if(m->models[i].code==code) return m->models[i].name;
 return nullptr;
}
  static bool exact(uint16_t v) { const auto *m=map_for(v); return m && m->number==v; }
 // Exact identity classification, independent of the compiled mask, session
 // admission and physical qualification. Codes are version-relative.
 enum class Family : uint8_t { unknown, itec, eco, split, xt, xtr, atec, no_outdoor };
 static constexpr Family family_for(uint16_t v,uint16_t m) {
  switch(v) {
   case 111u:case 120u:case 122u:
    return m<5u?Family::itec:m==5u?Family::no_outdoor:Family::unknown;
   case 200u:case 210u:
    if(m==12u)return Family::no_outdoor;
    if(m==1u||m==2u||m==3u||m==6u||m==7u||m==10u||m==11u)return Family::eco;
    return m<12u?Family::itec:Family::unknown;
   case 220u:case 221u:case 300u:case 302u:case 303u:case 310u:case 311u:
    return m<6u?Family::atec:Family::unknown;
   case 230u:case 232u:case 240u:case 241u:case 242u:case 243u:
    if(v<=232u&&m>=15u)return m==15u?Family::no_outdoor:Family::unknown;
    if(v>=240u&&m==254u)return Family::no_outdoor;
    if(m==1u||m==3u||m==4u||m==9u||m==10u||m==13u||m==14u)return Family::eco;
    if(m==2u||m==7u||m==8u)return Family::split;
    if(m<15u)return Family::itec;
    if(m<=20u)return Family::xt;
    if(v>=242u&&m<=27u)return Family::xtr;
    return Family::unknown;
   default:return Family::unknown;
  }
 }
 static constexpr bool xtr_model(uint16_t v,uint16_t m){return family_for(v,m)==Family::xtr;}
 // OEM current encoding: XTR 1N product codes are doubled, 3N unchanged.
 // Zero means no recognized XTR identity. This is observation only.
 static constexpr unsigned xtr_current_multiplier(uint16_t v,uint16_t m){
  return !xtr_model(v,m)?0u:(m==21u||m==22u||m==24u||m==26u)?2u:1u;
 }
 // Reference evidence is not permission; the native build still applies its
 // compiled model selection and experimental family policy.
 static constexpr bool xtr_reference_model(uint16_t v,uint16_t m){return xtr_model(v,m)&&v==242u&&m==23u;}
 static constexpr bool itec_outdoor(uint16_t v,uint16_t m){
  const auto family=family_for(v,m);
  return family>=Family::itec&&family<=Family::xtr;
 }
 static constexpr bool xt_model(uint16_t v,uint16_t m){return family_for(v,m)==Family::xt;}
 static constexpr bool eco_model(uint16_t v,uint16_t m){return family_for(v,m)==Family::eco;}
 // Exact captured variants, not inferred capability for the whole Eco family.
 static constexpr bool eco8_reference_model(uint16_t v,uint16_t m){return eco_model(v,m)&&v==230u&&m==4u;}
 static constexpr bool eco5_optimum_model(uint16_t v,uint16_t m){return eco_model(v,m)&&v==232u&&m==1u;}
 static constexpr bool legacy_itec_model(uint16_t v,uint16_t m){return v<230u&&itec_outdoor(v,m);}
};
} // namespace thermia_clean::universal

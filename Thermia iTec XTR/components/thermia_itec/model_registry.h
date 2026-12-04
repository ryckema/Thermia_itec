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
};
} // namespace thermia_clean::universal

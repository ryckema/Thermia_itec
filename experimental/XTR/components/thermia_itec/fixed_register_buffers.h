#pragma once
#include <array>
#include <cstddef>
#include <cstdint>
#include <type_traits>
#include "model_geometry.h"

namespace thermia_clean {
// One fixed geometry for raw observations, owned staging and confirmed CURRENT.
// Each page owns exactly its logical words; the view owns no register storage.
// A view is borrowed synchronously from its bank and never grants receipt credit.
template<class Word> class CurrentPageView {
 public:
  constexpr CurrentPageView() noexcept = default;
  constexpr CurrentPageView(Word* data, std::size_t count) noexcept : data_(data), count_(count) {}
  constexpr std::size_t size() const noexcept { return count_; }
  constexpr Word* data() const noexcept { return data_; }
  constexpr explicit operator bool() const noexcept { return data_!=nullptr; }
  constexpr Word& operator[](std::size_t i) const noexcept { return data_[i]; }
  // Former fixed-size images included a zero-filled unused tail. Preserve that
  // value semantics when taking a transaction snapshot or comparing a full image.
  template<size_t N> constexpr std::array<uint16_t,N> snapshot() const noexcept {
    std::array<uint16_t,N> out{};
    for(size_t i=0;i<count_&&i<N;++i)out[i]=data_[i];
    return out;
  }
  template<size_t N> constexpr bool operator==(const std::array<uint16_t,N>& other) const noexcept {
    if(count_>N)return false;
    for(size_t i=0;i<N;++i)if(other[i]!=(i<count_?data_[i]:0u))return false;
    return true;
  }
  template<size_t N> constexpr bool operator!=(const std::array<uint16_t,N>& other) const noexcept {
    return !(*this==other);
  }
 private:
  Word* data_=nullptr;
  std::size_t count_=0;
};
class CurrentBank {
 public:
  // The actual page arrays are shared by all consumers; no compatibility
  // storage or reference members are needed.
  std::array<uint16_t,14> observed_03e8_words{};
  std::array<uint16_t,15> observed_042e_words{};
  std::array<uint16_t,13> observed_0442_words{};
  std::array<uint16_t,20> observed_0546_words{};
  constexpr std::size_t size() const noexcept { return 4u; }
  constexpr CurrentPageView<uint16_t> operator[](std::size_t i) noexcept {
    switch(i) {
      case 0:return {observed_03e8_words.data(),observed_03e8_words.size()};
      case 1:return {observed_042e_words.data(),observed_042e_words.size()};
      case 2:return {observed_0442_words.data(),observed_0442_words.size()};
      case 3:return {observed_0546_words.data(),observed_0546_words.size()};
      default:return {};
    }
  }
  constexpr CurrentPageView<const uint16_t> operator[](std::size_t i) const noexcept {
    switch(i) {
      case 0:return {observed_03e8_words.data(),observed_03e8_words.size()};
      case 1:return {observed_042e_words.data(),observed_042e_words.size()};
      case 2:return {observed_0442_words.data(),observed_0442_words.size()};
      case 3:return {observed_0546_words.data(),observed_0546_words.size()};
      default:return {};
    }
  }
};
using CurrentBanks = std::array<CurrentBank,2>;
constexpr CurrentBank make_current_bank() noexcept { return {}; }
constexpr CurrentBanks make_current_banks() noexcept { return {}; }
// Compact configuration images: the same borrowed page view as CURRENT,
// one contiguous owned register bank, one receipt stamp and actual qty per
// model page. Maximum of primary/alternate geometry is allocated, not 33
// words for every page. Receipt authority remains with the existing policy.
// Common physical page layout: calculate packed offsets once from the geometry.
template<class Geometry,size_t Pages> class FixedRegisterPageLayout {
  static constexpr auto offsets() noexcept {
    std::array<size_t,Pages+1> out{};
    for(size_t i=0;i<Pages;++i){
      const auto& p=Geometry::pages()[i];
      out[i+1]=out[i]+(p.count>p.alt?p.count:p.alt);
    }
    return out;
  }
  inline static constexpr auto offset_=offsets();
 public:
  static constexpr size_t stored_words=offset_[Pages];
  static constexpr size_t offset(size_t i) noexcept {return offset_[i];}
  static constexpr size_t count(size_t i) noexcept {return offset_[i+1]-offset_[i];}
  using Words=std::array<uint16_t,stored_words>;
  // Callers retain the existing exact page/index admission. Borrow only;
  // the view neither owns values nor supplies an epoch/receipt.
  template<class Storage>
  static constexpr auto page(Storage& words,size_t i) noexcept {
    using Word=std::remove_pointer_t<decltype(words.data())>;
    return CurrentPageView<Word>{words.data()+offset(i),count(i)};
  }
};
// XTR owned Service images retain their historical order and primary geometry.
// In particular the 9-word alternate 0492 is NOT an owned 11-word XTR receipt.
struct ReferenceServiceGeometry {
  using Observed=universal::ObservedGeometry;
  struct Page {uint16_t address,count,alt;};
  inline static constexpr std::array<Page,5> data{{
    {0x0492u,Observed::primary_count(0x0492u),0u},
    {0x047Eu,Observed::primary_count(0x047Eu),0u},
    {0x0456u,Observed::primary_count(0x0456u),0u},
    {0x046Au,Observed::primary_count(0x046Au),0u},
    {0x0532u,Observed::primary_count(0x0532u),0u}
  }};
  static constexpr const auto& pages() noexcept {return data;}
};
using ReferenceServiceLayout=FixedRegisterPageLayout<ReferenceServiceGeometry,5>;
static_assert(ReferenceServiceLayout::stored_words==78u);
static_assert(ReferenceServiceLayout::offset(0)==0u && ReferenceServiceLayout::count(0)==11u &&
              ReferenceServiceLayout::offset(1)==11u && ReferenceServiceLayout::count(1)==19u &&
              ReferenceServiceLayout::offset(2)==30u && ReferenceServiceLayout::count(2)==12u &&
              ReferenceServiceLayout::offset(3)==42u && ReferenceServiceLayout::count(3)==18u &&
              ReferenceServiceLayout::offset(4)==60u && ReferenceServiceLayout::count(4)==18u);
// Reference owner images and their original receipt fields. Bank[1] remains
// a separately published complete CURRENT generation, never an overlay.
struct ReferenceOwnedStorage {
  ReferenceServiceLayout::Words native_service_owned_words{};
  std::array<std::array<uint32_t,5>,2> native_service_owned_metadata{};
  CurrentBanks native_current_register_bank{};
  std::array<uint32_t,4> native_current_page_rx_ms{};
  std::array<uint32_t,4> native_current_page_epoch{};
  constexpr void retire_owned_receipts() noexcept {
    native_service_owned_metadata={};
    native_current_page_rx_ms={};
    native_current_page_epoch={};
  }
};
struct ReferenceCurrentReceiptState {
  uint8_t m6s_stage_mask=0;
  uint32_t m6s_stage_epoch=0,m6s_epoch=0,m6s_oldest_ms=0,m6s_generation=0;
  constexpr void retire_current_receipts() noexcept {
    m6s_stage_mask=0;m6s_stage_epoch=0;m6s_epoch=0;m6s_oldest_ms=0;
  }
};

// The ordinary host/value-policy bank keeps its owning copy semantics.
template<class Geometry,size_t Pages,bool Shared> class ConfigurationWordStorage;
template<class Geometry,size_t Pages>
class ConfigurationWordStorage<Geometry,Pages,false> {
  using Layout=FixedRegisterPageLayout<Geometry,Pages>;
 public:
  static constexpr size_t local_words=Layout::stored_words;
  constexpr auto page(size_t i) noexcept {return Layout::page(words_,i);}
  constexpr auto page(size_t i) const noexcept {return Layout::page(words_,i);}
  constexpr void begin_alternate_route() noexcept {}
 private:
  typename Layout::Words words_{};
};

// Production: reuse exactly the nine overlapping reference owner pages.
// Other configuration pages retain compact, contiguous local storage.
// The receipt ledgers are NOT aliased; shared words never grant either route.
template<class Geometry,size_t Pages>
class ConfigurationWordStorage<Geometry,Pages,true> {
  using Layout=FixedRegisterPageLayout<Geometry,Pages>;
  static constexpr int reference_slot(size_t i) noexcept {
    const auto& p=Geometry::pages()[i];
    const unsigned n=unsigned(Layout::count(i));
    constexpr std::array<uint16_t,4> starts{{0x03E8u,0x042Eu,0x0442u,0x0546u}};
    for(unsigned k=0;k<starts.size();++k)
      if(p.address==starts[k]&&n==CurrentBank{}[k].size())return int(k);
    for(unsigned k=0;k<ReferenceServiceGeometry::pages().size();++k)
      if(p.address==ReferenceServiceGeometry::pages()[k].address&&n==ReferenceServiceLayout::count(k))return int(4u+k);
    return -1;
  }
  static constexpr auto make_slots() noexcept {
    std::array<int,Pages> out{};
    for(size_t i=0;i<Pages;++i)out[i]=reference_slot(i);
    return out;
  }
  inline static constexpr auto slots_=make_slots();
  static constexpr auto make_offsets() noexcept {
    std::array<size_t,Pages+1> out{};
    for(size_t i=0;i<Pages;++i)out[i+1]=out[i]+(slots_[i]<0?Layout::count(i):0u);
    return out;
  }
  inline static constexpr auto offsets_=make_offsets();
 public:
  static constexpr size_t local_words=offsets_[Pages];
  static constexpr size_t shared_words=Layout::stored_words-local_words;
  ConfigurationWordStorage()=default;
  // Borrowed pointers must never be copied into a different Runtime.
  ConfigurationWordStorage(const ConfigurationWordStorage&)=delete;
  ConfigurationWordStorage& operator=(const ConfigurationWordStorage& other) noexcept {
    // RuntimeState owns and copies the shared words. Policy reset (P{})
    // copies only its private remainder; it must not clear reference data.
    local_=other.local_;
    return *this;
  }
  constexpr void bind(ReferenceOwnedStorage& reference,ReferenceCurrentReceiptState& receipts) noexcept {
    reference_=&reference;receipts_=&receipts;
  }
  constexpr void begin_alternate_route() noexcept {
    // Called only after original alternate admission succeeds. Never during
    // passive observation or reference recovery. Revoke before reusing bytes.
    reference_->retire_owned_receipts();
    receipts_->retire_current_receipts();
    reference_->native_current_register_bank[0]=CurrentBank{};
    reference_->native_service_owned_words={};
    local_={};
  }
  constexpr CurrentPageView<uint16_t> page(size_t i) noexcept {
    const int slot=slots_[i];
    if(slot<0)return {local_.data()+offsets_[i],Layout::count(i)};
    if(slot<4)return reference_->native_current_register_bank[0][unsigned(slot)];
    return ReferenceServiceLayout::page(reference_->native_service_owned_words,unsigned(slot-4));
  }
  constexpr CurrentPageView<const uint16_t> page(size_t i) const noexcept {
    const int slot=slots_[i];
    if(slot<0)return {local_.data()+offsets_[i],Layout::count(i)};
    const auto& r=static_cast<const ReferenceOwnedStorage&>(*reference_);
    if(slot<4)return r.native_current_register_bank[0][unsigned(slot)];
    return ReferenceServiceLayout::page(r.native_service_owned_words,unsigned(slot-4));
  }
 private:
  std::array<uint16_t,local_words> local_{};
  ReferenceOwnedStorage* reference_=nullptr;
  ReferenceCurrentReceiptState* receipts_=nullptr;
};
template<class Geometry,size_t Pages,bool Shared=false> class ConfigurationRegisterBank {
  using Layout=FixedRegisterPageLayout<Geometry,Pages>;
 public:
  static constexpr size_t stored_words=Layout::stored_words;
  static constexpr size_t local_words=ConfigurationWordStorage<Geometry,Pages,Shared>::local_words;
  constexpr void bind_reference(ReferenceOwnedStorage& reference,ReferenceCurrentReceiptState& receipts) noexcept {
    if constexpr(Shared) words_.bind(reference,receipts);
  }
  constexpr void begin_alternate_route() noexcept {
    words_.begin_alternate_route();
    if constexpr(Shared){stamps_={};qty_={};}
  }
  struct Image {CurrentPageView<uint16_t> words;uint32_t& stamp;uint16_t& qty;};
  struct ConstImage {CurrentPageView<const uint16_t> words;const uint32_t& stamp;const uint16_t& qty;};
  constexpr size_t size() const noexcept {return Pages;}
  constexpr Image operator[](size_t i) noexcept {
    return {words_.page(i),stamps_[i],qty_[i]};
  }
  constexpr ConstImage operator[](size_t i) const noexcept {
    return {words_.page(i),stamps_[i],qty_[i]};
  }
 private:
  ConfigurationWordStorage<Geometry,Pages,Shared> words_{};
  std::array<uint32_t,Pages> stamps_{};
  std::array<uint16_t,Pages> qty_{};
};
// Calendar wire geometry is shared by the existing reference snapshots
// and Universal owner images. A borrowed view supplies words only;
// receipt authority, refresh and model-specific occupancy stay external.
struct CalendarRegisterLayout {
  static constexpr unsigned first=17u,pages=12u,page_words=33u;
  static constexpr unsigned functions=4u,block=98u,slots=8u,record_words=12u;
  static constexpr unsigned words=pages*page_words;
  // Project a single edited record onto the frozen original page. Never
  // synthesize validity/activity words or the opaque controller tail.
  static constexpr unsigned record_offset(unsigned f,unsigned slot) noexcept {
    return f*block+slot*record_words;
  }
  template<class Target>
  static constexpr uint16_t desired_record_word(uint16_t original,unsigned ix,
      unsigned record_base,const Target& target) noexcept {
    return ix>=record_base && ix-record_base<record_words ? target[ix-record_base] : original;
  }
  template<class PageAt> static constexpr uint16_t word(unsigned offset,PageAt&& page_at){
    if(offset>=words)return 0xffffu;
    return page_at(offset/page_words)[offset%page_words];
  }
};
struct ReferenceCalendarView {
  std::array<const uint16_t*,CalendarRegisterLayout::pages> pages;
  constexpr uint16_t operator()(unsigned offset)const{
    return CalendarRegisterLayout::word(offset,[&](unsigned page){return pages[page];});
  }
};
constexpr ReferenceCalendarView reference_calendar_view(
    const std::array<uint16_t,99>& f1,
    const std::array<uint16_t,33>& evu1,const std::array<uint16_t,33>& evu2,const std::array<uint16_t,33>& evu3,
    const std::array<uint16_t,33>& silent1,const std::array<uint16_t,33>& silent2,const std::array<uint16_t,33>& silent3,
    const std::array<uint16_t,33>& reduct1,const std::array<uint16_t,33>& reduct2,const std::array<uint16_t,33>& reduct3){
  return {{{f1.data(),f1.data()+33u,f1.data()+66u,evu1.data(),evu2.data(),evu3.data(),
    silent1.data(),silent2.data(),silent3.data(),reduct1.data(),reduct2.data(),reduct3.data()}}};
}
// Existing reference transaction baseline check, shared at both FC03
// preparation sites and the final physical owner. Keep its independent
// validity-bit policy, ignored activity changes, and reserved-empty rule.
// Never substitute Eco's content-derived bitmap here.
template<class Read,class Baseline>
constexpr bool reference_calendar_unchanged(const Read& raw,const Baseline& baseline,
    unsigned selected_function,unsigned selected_slot){
  using L=CalendarRegisterLayout;
  constexpr std::array<uint16_t,L::record_words> empty{{0,0,0,31,12,0,0,0,31,12,0,0}};
  for(unsigned g=0;g<L::functions;++g){
    for(unsigned k=0;k<L::slots*L::record_words;++k){
      const unsigned ix=L::block*g+k;
      if(raw(ix)!=baseline[ix])return false;
    }
    const unsigned mi=L::block*g+L::slots*L::record_words;
    if(raw(mi)>255u||raw(mi+1u)>255u)return false;
    for(unsigned k=0;k<L::slots;++k){
      if(g==selected_function&&k==selected_slot)continue;
      bool blank=true;
      for(unsigned w=0;w<L::record_words;++w)
        if(baseline[L::block*g+L::record_words*k+w]!=empty[w])blank=false;
      if((!blank||g!=selected_function)&&((raw(mi)^baseline[mi])&(1u<<k)))return false;
    }
  }
  return true;
}
using AppPageTimestamps = std::array<uint32_t,39>;
static_assert(sizeof(CurrentBank)==62u*sizeof(uint16_t));
static_assert(sizeof(CurrentBanks)==124u*sizeof(uint16_t));
static_assert(make_current_bank()[0].size()==14 && make_current_bank()[1].size()==15 &&
              make_current_bank()[2].size()==13 && make_current_bank()[3].size()==20);
} // namespace thermia_clean

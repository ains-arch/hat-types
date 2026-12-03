// hat-types.cpp
// Compile-time verification of every code slide in hat-types.md.
// Each slide lives in its own namespace so slides that redefine the
// same names (HatInt, HatOne, make_hat, five) don't collide.
//
// Build:  g++ -std=c++20 -Wall -Wextra hat-types.cpp -o hat-types
// Run:    ./hat-types [customerValue]
//
// Harness glue (not pictured on slides): #includes, namespaces, and one
// forward declaration where a slide uses a function that arrives on the
// NEXT slide (make_hat for the templated HatInt).

#include <cstdint>
#include <cstdlib>
#include <iostream>
#include <optional>
#include <stdexcept>
#include <string>
#include <tuple>
#include <type_traits>
#include <utility>

// ---- Slide: int five = 5; ----
namespace slide_int {
int five = 5;
}

// ---- Slide: uint8_t five = 5; ----
namespace slide_uint {
uint8_t five = 5;
}

// ---- Slide: auto five = 5; ----
namespace slide_auto {
auto five = 5;
}

// ---- Slide: Identifier Hat (same code: auto five = 5;) ----
namespace slide_identifier_hat {
auto five = 5;
}

// ---- Slide: struct HatInt with a constructor ----
// The slide leaves make_hat's definition to the reader's imagination;
// the harness supplies it (not pictured).
namespace slide_hatint {
int make_hat(int i) { return i; }
struct HatInt {
  int value;
  HatInt(int i) {
    value = make_hat(i);
  }
};
}

// ---- Slide: template <int HeadSize> struct HatInt ----
// make_hat<HeadSize> is defined on the NEXT slide; forward-declared here
// so this slide's code compiles on its own.
namespace slide_hatint_t {
template <int HeadSize>
int make_hat(int i);
template <int HeadSize>
struct HatInt {
  int value;
  HatInt(int i) {
    value = make_hat<HeadSize>(i);
  }
};
}

// ---- Slide: make_hat, throw version ----
namespace slide_make_hat_throw {
template <int HeadSize>
int make_hat(int i) {
  if (i <= HeadSize) {
    throw std::runtime_error("hat too small!");
  }
  return i;
}
}

// ---- Slide: make_hat, abort version ----
namespace slide_make_hat_abort {
template <int HeadSize>
int make_hat(int i) {
  if (i <= HeadSize) {
    std::abort();
  }
  return i;
}
}

// ---- Slide: make_hat, optional version ----
namespace slide_make_hat_optional {
template <int HeadSize>
std::optional<int> make_hat(int i) {
  if (i <= HeadSize) {
    return std::nullopt;
  }
  return i;
}
}

// ---- Slide: Constructor Hat reveal (make_hat + templated HatInt) ----
namespace slide_constructor_hat {
template <int HeadSize>
std::optional<int> make_hat(int i) {
  if (i <= HeadSize) {
    return std::nullopt;
  }
  return i;
}

template <int HeadSize>
struct HatInt {
  int value;
  HatInt(int i) {
    value = make_hat<HeadSize>(i);
  }
};
}

// ---- Slide: struct HatType ----
namespace slide_hat_type {
struct HatType {
  static constexpr int value = 5;
};
}

// ---- Slide (cut from the deck): struct HatOne (renamed, no value) ----
// Kept for post-talk explanation.
namespace slide_hat_one {
struct HatOne {
  int value;
};
}

// ---- Slides: HatOne/HatTwo/HatInventory, then CustomerHat/HatStore ----
// (the HatStore slide builds on the inventory slide, so they share a
// namespace)
namespace structs {
struct HatOne {
  static constexpr int value = 5;
};
struct HatTwo {
  static constexpr int value = 8;
};
struct HatInventory {
  HatOne hatOne;
  HatTwo hatTwo;
};

struct CustomerHat {
  int value;
};

template <HatInventory Inventory>
struct HatStore {
  HatOne hatOne = Inventory.hatOne;
  HatTwo hatTwo = Inventory.hatTwo;
  CustomerHat customerHat;
};
}

// ---- Slide: Hat templated on (tag, material) ----
namespace slide_hat_template {
template <typename Tag, typename Material>
struct Hat {
  Material value;
};
}

// ---- Slide: the hats become tags (a forward declaration is enough,
// because Hat never uses a tag's definition) ----
namespace slide_hat_one_tag {
struct HatOneTag;
struct HatTwoTag;
struct HatThreeTag;
struct HatFourTag;
}

// ---- Slide: another kind of hat: HatOne..HatFour as aliases ----
namespace slide_hat_one_alias {
using HatOne = slide_hat_template::Hat<slide_hat_one_tag::HatOneTag, int>;
using HatTwo = slide_hat_template::Hat<slide_hat_one_tag::HatTwoTag, int>;
using HatThree = slide_hat_template::Hat<slide_hat_one_tag::HatThreeTag, int>;
using HatFour = slide_hat_template::Hat<slide_hat_one_tag::HatFourTag, int>;
}

// ---- New section: inventory templated on the store's name + its hats,
// then grown with the types/materials tuples (shared namespace: the
// tuple slide builds on the name slide). The deck shows hat_material
// simplified to std::declval<Hat>().value; the real decay_t version is
// here. The usage slide was cut; &storeName[0] is the real form. ----
namespace slide_named_inventory {
// The store's name: a static char array, because a bare string literal
// is not a valid const char* template argument.
static const char storeName[] = "the hat store";

template <typename Hat>
using hat_material =
    std::decay_t<decltype(std::declval<Hat>().value)>;

template <const char* StoreName, typename... Hats>
struct HatInventory {
  using types_tuple = std::tuple<Hats...>;
  using materials_tuple = std::tuple<hat_material<Hats>...>;
  static constexpr const char* storeName = StoreName;
  static constexpr int hatCount = sizeof...(Hats);
};
}

// ---- Finale: a bunch of fun hats, each with a different integral
// material, inventoried by MyStore ----
namespace slide_finale {
struct TopHat { int value; };
struct CowboyHat { long value; };
struct BucketHat { short value; };
struct FedoraHat { unsigned value; };
struct BeretHat { long long value; };
struct BeanieHat { uint8_t value; };

// The slide shows HatInventory<"my store", ...>; a string literal is
// not a valid const char* template argument, so the real name gets a
// home in a static array first.
static const char myStoreName[] = "my store";
using MyStore = slide_named_inventory::HatInventory<&myStoreName[0],
    TopHat, CowboyHat, BucketHat, FedoraHat, BeretHat, BeanieHat>;
}

int main(int argc, char** argv) {
  using namespace structs;

  // The 5 and 8 are compile-time constants.
  static_assert(HatOne::value == 5);
  static_assert(HatTwo::value == 8);
  static_assert(slide_hat_type::HatType::value == 5);

  // make_hat, optional version: 4 is not > 5, 8 is.
  auto below = slide_make_hat_optional::make_hat<5>(4);
  auto above = slide_make_hat_optional::make_hat<5>(8);

  // make_hat, throw version: 4 throws, catch it.
  bool threw = false;
  try {
    slide_make_hat_throw::make_hat<5>(4);
  } catch (const std::runtime_error& e) {
    threw = true;
  }

  // make_hat, abort version: only call it with a value that passes.
  auto safe = slide_make_hat_abort::make_hat<5>(8);

  // HatInt built through its constructor.
  slide_hatint::HatInt hi(42);

  // A specific inventory, known at compile time...
  constexpr HatInventory theInventory{};
  HatStore<theInventory> store;
  // ...and a customer hat passed in at runtime.
  const int customerValue = argc > 1 ? std::atoi(argv[1]) : 42;
  store.customerHat = CustomerHat{customerValue};

  // The new HatOne: a Hat templated on its tag and material.
  // Still 5, still 8, or whatever shows up at runtime.
  slide_hat_one_alias::HatOne hatFive{5};
  slide_hat_one_alias::HatOne hatEight{8};
  slide_hat_one_alias::HatOne runtimeHat{customerValue};

  // New section: the inventory is templated on the store's name + its hats.
  // (HatOne here is the tag-based Hat from the previous section.)
  using NamedInventory =
      slide_named_inventory::HatInventory<&slide_named_inventory::storeName[0],
          slide_hat_one_alias::HatOne, structs::HatTwo>;
  // The tuples are known at compile time: all hat types, all materials.
  static_assert(std::is_same_v<NamedInventory::types_tuple,
      std::tuple<slide_hat_one_alias::HatOne, structs::HatTwo>>);
  static_assert(std::is_same_v<NamedInventory::materials_tuple,
      std::tuple<int, int>>);
  static_assert(NamedInventory::hatCount == 2);
  constexpr NamedInventory theNamedInventory;

  std::cout << "HatOne::value (compile-time): " << HatOne::value << "\n";
  std::cout << "HatTwo::value (compile-time): " << HatTwo::value << "\n";
  std::cout << "optional make_hat<5>(4): "
            << (below ? std::to_string(*below) : std::string("nullopt")) << "\n";
  std::cout << "optional make_hat<5>(8): "
            << (above ? std::to_string(*above) : std::string("nullopt")) << "\n";
  std::cout << "throw make_hat<5>(4) threw: " << threw << "\n";
  std::cout << "abort make_hat<5>(8): " << safe << " (no abort)\n";
  std::cout << "HatInt(42).value: " << hi.value << "\n";
  std::cout << "store.hatOne.value (compile-time): " << store.hatOne.value << "\n";
  std::cout << "store.hatTwo.value (compile-time): " << store.hatTwo.value << "\n";
  std::cout << "store.customerHat.value (runtime): " << store.customerHat.value << "\n";
  std::cout << "HatOne<HatOneTag, int>{5}: " << hatFive.value << "\n";
  std::cout << "HatOne<HatOneTag, int>{8}: " << hatEight.value << "\n";
  std::cout << "HatOne<HatOneTag, int>{runtime}: " << runtimeHat.value << "\n";
  std::cout << "named inventory storeName: " << theNamedInventory.storeName << "\n";
  std::cout << "named inventory hatCount: " << theNamedInventory.hatCount << "\n";

  // Finale: my store, with its tuples known at compile time.
  static_assert(std::is_same_v<slide_finale::MyStore::types_tuple,
      std::tuple<slide_finale::TopHat, slide_finale::CowboyHat,
                 slide_finale::BucketHat, slide_finale::FedoraHat,
                 slide_finale::BeretHat, slide_finale::BeanieHat>>);
  static_assert(std::is_same_v<slide_finale::MyStore::materials_tuple,
      std::tuple<int, long, short, unsigned, long long, uint8_t>>);
  static_assert(slide_finale::MyStore::hatCount == 6);
  std::cout << "my store: " << slide_finale::MyStore::storeName << "\n";
  return 0;
}

module;
#include <ostream>
#include <string>
#include <type_traits>

#include "j_arb.learn_cpp.solid_principle.export.h"


// clang-format off
export module j_arb.learn_cpp.solid_principle:core.effect.EType;
// clang-format on

export namespace j_arb::learn_cpp::solid_principle::core::
    effect {

  // REM: CAPACITY (64 + 1) 
  enum class EType : unsigned long long {
    NONE     = 0ull,
    MENTAL   = 1ull << 0,
    PHYSICAL = 1ull << 1,
  };

  using EType_ut = std::underlying_type_t<EType>;

  constexpr EType operator|(EType const& lhs,
                            EType const& rhs) noexcept {
    return static_cast<EType>(static_cast<EType_ut>(lhs) |
                              static_cast<EType_ut>(rhs));
  }

  constexpr EType operator&(EType const& lhs,
                            EType const& rhs) noexcept {
    return static_cast<EType>(static_cast<EType_ut>(lhs) &
                              static_cast<EType_ut>(rhs));
  }

  SOLID_PRINCIPLE_EXPORT char const* to_cstr(
      EType const& t);

  SOLID_PRINCIPLE_EXPORT std::string to_string(
      EType const& t);

  SOLID_PRINCIPLE_EXPORT EType
  to_etype(std::string_view name) noexcept;

  SOLID_PRINCIPLE_EXPORT std::ostream& operator<<(
      std::ostream& os,
      EType const& t);
}  // namespace
   // j_arb::learn_cpp::solid_principle::core::effect
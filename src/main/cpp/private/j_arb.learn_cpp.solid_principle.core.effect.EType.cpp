module;
#include <charconv>
#include <format>
#include <iostream>
#include <optional>
#include <string>
#include <unordered_map>

#include "j_arb.learn_cpp.solid_principle.export.h"

// clang-format off
module j_arb.learn_cpp.solid_principle;
// clang-format on

import :core.effect.EType;
import :core.internal.demangle;

namespace j_arb::learn_cpp::solid_principle::core::effect {

  namespace {
    SOLID_PRINCIPLE_NO_EXPORT constexpr char ascii_to_lower(
        char c) noexcept {
      return (c >= 'A' && c <= 'Z')
                 ? static_cast<char>(c + ('a' - 'A'))
                 : c;
    }

    SOLID_PRINCIPLE_NO_EXPORT constexpr bool iequals(
        std::string_view lhs,
        std::string_view rhs) noexcept {
      if (lhs.size() != rhs.size()) {
        return false;
      }
      for (std::string_view::size_type i = 0;
           i < lhs.size();
           ++i) {
        if (ascii_to_lower(lhs[i]) !=
            ascii_to_lower(rhs[i])) {
          return false;
        }
      }
      return true;
    }

    SOLID_PRINCIPLE_NO_EXPORT std::string_view
    extract_label(EType t) {
      std::string_view const sig = to_cstr(t);
      std::string_view::size_type const tilde_pos =
          sig.find('~');
      return (tilde_pos == std::string_view::npos)
                 ? sig
                 : sig.substr(0, tilde_pos);
    }

    SOLID_PRINCIPLE_NO_EXPORT std::optional<EType>
    try_parse_flat_etype(std::string_view label) {
      if (iequals(label, extract_label(EType::PHYSICAL))) {
        return EType::PHYSICAL;
      }
      if (iequals(label, extract_label(EType::MENTAL))) {
        return EType::MENTAL;
      }
      if (iequals(label, extract_label(EType::NONE))) {
        return EType::NONE;
      }

      return std::nullopt;
    }
  }  // namespace

  char const* to_cstr(EType const& t) {
    thread_local std::unordered_map<EType_ut, std::string>
        tl_caches;

    std::pair<
        std::unordered_map<EType_ut, std::string>::iterator,
        bool>
        cached =
            tl_caches.try_emplace(static_cast<EType_ut>(t));

    if (cached.second) {
      std::string n{};
      switch (t) {
        case EType::PHYSICAL:
          n = "PHYSICAL";
          break;
        case EType::MENTAL:
          n = "MENTAL";
          break;
        case EType::NONE:
          n = "NONE";
          break;
        default:
          n = "*";
      }
      n.append("~");
      n.append(std::to_string(cached.first->first));

      cached.first->second = std::move(n);
    }

    return cached.first->second.c_str();
  }

  std::string to_string(EType const& t) {
    return std::format(
        "{}@0x{:0{}x}[{}]",
        core::internal::demangle(typeid(t)),
        std::hash<EType>{}(t),
        (sizeof(EType_ut) * 2),
        to_cstr(t));
  }

  EType to_etype(std::string_view name) noexcept {
    if (name.empty())
      return EType::NONE;

    std::string_view::size_type const tilde_pos =
        name.find('~');

    if (tilde_pos == std::string_view::npos) {
      std::optional<EType> const parsed_flat_etype =
          try_parse_flat_etype(name);
      return parsed_flat_etype.value_or(EType::NONE);
    }

    std::string_view const label_part =
        name.substr(0, tilde_pos);
    std::string_view const num_part =
        name.substr(tilde_pos + 1);

    if (label_part.empty() || num_part.empty())
      return EType::NONE;

    EType_ut value                   = 0;
    char const* const num_part_begin = num_part.data();
    char const* const num_part_end =
        num_part.data() + num_part.size();

    std::from_chars_result const chars_result =
        std::from_chars(num_part_begin,
                        num_part_end,
                        value,
                        10);

    if (chars_result.ec != std::errc{} ||
        chars_result.ptr != num_part_end) {
      return EType::NONE;
    }

    EType const candidate = static_cast<EType>(value);

    if (label_part != extract_label(candidate))
      return EType::NONE;

    return candidate;
  }

  std::ostream& operator<<(std::ostream& os,
                           EType const& t) {
    return os << to_string(t);
  }
}  // namespace
   // j_arb::learn_cpp::solid_principle::core::effect
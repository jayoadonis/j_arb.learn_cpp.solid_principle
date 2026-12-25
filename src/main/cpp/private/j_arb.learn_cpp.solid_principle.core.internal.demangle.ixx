module;
#include <array>
#include <cstring>
#include <string>
#include <typeindex>
#include <unordered_map>

#include "j_arb.learn_cpp.solid_principle.export.h"

#if defined(__has_include)
#if __has_include(<cxxabi.h>)
#include <cxxabi.h>
#define HAS_CXXABI_H 1
#endif
#endif

// clang-format off
export module j_arb.learn_cpp.solid_principle:core.internal.demangle;
// clang-format on

export namespace j_arb::learn_cpp::solid_principle::core::
    internal {
  [[nodiscard]] SOLID_PRINCIPLE_NO_EXPORT std::string
      demangle(std::nullptr_t) = delete;
  [[nodiscard]] SOLID_PRINCIPLE_NO_EXPORT std::string
  demangle(std::string_view type_info_name);
  [[nodiscard]] SOLID_PRINCIPLE_NO_EXPORT std::string
  demangle(std::type_index type_index);

  std::string demangle(std::string_view type_info_name) {
    if (type_info_name.empty())
      return {};

#if defined(HAS_CXXABI_H)
    const std::size_t stack_buff_size = 512;
    std::array<char, stack_buff_size> stack_buff;
    std::string heap_buff;
    char const* c_str = nullptr;

    if (type_info_name.size() < stack_buff_size) {
      std::memcpy(stack_buff.data(),
                  type_info_name.data(),
                  type_info_name.size());
      stack_buff[type_info_name.size()] = '\0';
      c_str                             = stack_buff.data();
    } else {
      heap_buff.assign(type_info_name);
      c_str = heap_buff.c_str();
    }

    struct ThreadBuffer {
      char* ptr            = nullptr;
      std::size_t capacity = 0;
      ~ThreadBuffer() {
        std::free(ptr);
      }
    };

    thread_local ThreadBuffer tl_buff;

    int status      = -1;
    char* demangled = abi::__cxa_demangle(c_str,
                                          tl_buff.ptr,
                                          &tl_buff.capacity,
                                          &status);

    if (demangled != nullptr) {
      tl_buff.ptr = demangled;
    }

    if (status == 0 && tl_buff.ptr != nullptr) {
      return std::string{tl_buff.ptr};
    }
#endif

    return std::string{type_info_name};
  }

  std::string demangle(std::type_index type_index) {
    thread_local std::unordered_map<std::type_index,
                                    std::string>
        tl_cache_map;

    std::pair<std::unordered_map<std::type_index,
                                 std::string>::iterator,
              bool>
        p = tl_cache_map.try_emplace(type_index);

    if (p.second) {
      try {
        p.first->second =
            demangle(std::string_view{type_index.name()});
      } catch (...) {
        tl_cache_map.erase(p.first);
        throw;
      }
    }

    return p.first->second;
  }
}  // namespace
   // j_arb::learn_cpp::solid_principle::core::internal
module;
#include <cstdio>
#include <format>
#include <functional>
#include <string>
#include <typeinfo>

module j_arb.learn_cpp.solid_principle;

import :core.IObject;
import :core.Object;
import :core.internal.demangle;

namespace j_arb::learn_cpp::solid_principle::core {

  Object::Object() noexcept = default;
  Object::~Object()         = default;

  Object::Object(Object const&) noexcept = default;
  Object::Object(Object&&) noexcept      = default;
  Object& Object::operator=(Object const&) noexcept =
      default;
  Object& Object::operator=(Object&&) noexcept = default;

  std::size_t Object::hashCode() const noexcept {
    return std::hash<void const*>{}(this);
  };

  bool Object::equals(IObject const& other) const noexcept {
    return this == &other;
  }

  std::string Object::toString() const {
    return std::format(
        "{}@0x{:0{}x}",
        internal::demangle(typeid(*this)),
        this->hashCode(),
        (sizeof(void*) * 2));
  }
}  // namespace j_arb::learn_cpp::solid_principle::core
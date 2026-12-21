module;
#include <format>
#include <string>
#include <typeinfo>

module j_arb.learn_cpp.solid_principle;

import :core.health.Metadata;

namespace j_arb::learn_cpp::solid_principle::core::health {
  Metadata::Metadata(std::string name)
      : m_name(std::move(name)) {}

  Metadata::~Metadata() = default;

  Metadata::Metadata(Metadata const&)            = default;
  Metadata::Metadata(Metadata&&) noexcept        = default;
  Metadata& Metadata::operator=(Metadata const&) = default;
  Metadata& Metadata::operator=(Metadata&&) noexcept =
      default;

  std::string Metadata::getName() const {
    return this->m_name;
  }

  std::string Metadata::toString() const {
    return std::format("{}[m_name='{}']",
                       this->Object::toString(),
                       this->m_name);
  }

  std::size_t Metadata::hashCode() const noexcept {
    std::size_t seed = 1;
    seed =
        31 * seed + std::hash<std::string>{}(this->m_name);
    return seed;
  }

  bool Metadata::equals(
      IObject const& other) const noexcept {
    if (this->Object::equals(other))
      return true;
    // if (this == &other)
    //   return true;

    Metadata const* m =
        dynamic_cast<Metadata const*>(&other);

    return m != nullptr && this->m_name == m->m_name;
  }
}  // namespace
   // j_arb::learn_cpp::solid_principle::core::health


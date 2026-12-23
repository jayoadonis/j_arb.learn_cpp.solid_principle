module;
#include <format>
#include <functional>
#include <string>
#include <typeinfo>

module j_arb.learn_cpp.solid_principle;

import :core.health.Metadata;
import :core.internal.demangle;

namespace j_arb::learn_cpp::solid_principle::core::health {
  Metadata::Metadata(std::string name, effect::EType type)
      : mName(std::move(name)), mType(type) {}

  Metadata::~Metadata() = default;

  Metadata::Metadata(Metadata const&)            = default;
  Metadata::Metadata(Metadata&&) noexcept        = default;
  Metadata& Metadata::operator=(Metadata const&) = default;
  Metadata& Metadata::operator=(Metadata&&) noexcept =
      default;

  std::string Metadata::getName() const {
    return this->mName;
  }

  effect::EType Metadata::getType() const {
    return this->mType;
  }

  std::string Metadata::toString() const {
    return std::format("{}[mName='{}', mType='{}']",
                       this->Object::toString(),
                       this->mName,
                       effect::to_string(this->mType));
  }

  std::size_t Metadata::hashCode() const noexcept {
    std::size_t seed = 1;
    seed =
        31 * seed + std::hash<std::string>{}(this->mName);
    seed =
        31 * seed + std::hash<effect::EType>{}(this->mType);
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

    return m != nullptr && this->mName == m->mName &&
           this->mType == m->mType;
  }
}  // namespace
   // j_arb::learn_cpp::solid_principle::core::health

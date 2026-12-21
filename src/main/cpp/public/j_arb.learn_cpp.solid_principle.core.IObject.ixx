module;
#include <cstdio>
#include <format>
#include <ostream>
#include <string>
#include <typeinfo>

#include "j_arb.learn_cpp.solid_principle.export.h"

export module j_arb.learn_cpp.solid_principle:core.IObject;

export namespace j_arb::learn_cpp::solid_principle::core {
  class SOLID_PRINCIPLE_EXPORT IObject {
   public:
    explicit IObject() noexcept = default;
    virtual ~IObject()          = default;

    IObject(IObject const& other) noexcept = default;
    IObject(IObject&& other) noexcept      = default;
    IObject& operator=(IObject const& other) noexcept =
        default;
    IObject& operator=(IObject&& other) noexcept = default;

    [[nodiscard]] virtual std::size_t hashCode()
        const noexcept = 0;
    [[nodiscard]] virtual bool equals(
        IObject const& other) const noexcept           = 0;
    [[nodiscard]] virtual std::string toString() const = 0;

    friend inline std::ostream& operator<<(
        std::ostream& os,
        IObject const& obj) {
      return os << obj.toString();
    }

    friend inline bool operator==(
        IObject const& lhs,
        IObject const& rhs) noexcept {
      return lhs.equals(rhs);
    }
  };
}  // namespace j_arb::learn_cpp::solid_principle::core
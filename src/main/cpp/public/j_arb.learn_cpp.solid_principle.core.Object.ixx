module;
#include <cstdio>
#include <string>

#include "j_arb.learn_cpp.solid_principle.export.h"


export module j_arb.learn_cpp.solid_principle:core.Object;

import :core.IObject;

export namespace j_arb::learn_cpp::solid_principle::core {
  class SOLID_PRINCIPLE_EXPORT Object
      : public virtual IObject {
   public:
    explicit Object() noexcept;
    ~Object() override;

    Object(Object const& other) noexcept;
    Object(Object&& other) noexcept;
    Object& operator=(Object const& other) noexcept;
    Object& operator=(Object&& other) noexcept;

    [[nodiscard]] std::size_t hashCode()
        const noexcept override;

    [[nodiscard]] bool equals(
        IObject const& other) const noexcept override;

    [[nodiscard]] std::string toString() const override;
  };
}  // namespace j_arb::learn_cpp::solid_principle::core
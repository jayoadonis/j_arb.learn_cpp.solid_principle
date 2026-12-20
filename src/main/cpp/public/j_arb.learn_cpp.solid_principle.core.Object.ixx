module;
#include <cstdio>
#include <string>

export module j_arb.learn_cpp.solid_principle:core.Object;

import :core.IObject;

export namespace j_arb::learn_cpp::solid_principle::core {
  class Object : public virtual IObject {
   public:
    explicit Object() noexcept;
    virtual ~Object();

    Object(Object const& other) noexcept;
    Object(Object&& other) noexcept;
    Object& operator=(Object const& other) noexcept;
    Object& operator=(Object&& other) noexcept;

    [[nodiscard]] virtual std::size_t hashCode() const noexcept override;

    [[nodiscard]] virtual bool equals(IObject const& other) const noexcept override;

    [[nodiscard]] virtual std::string toString() const noexcept override;
  };
}  // namespace j_arb::learn_cpp::solid_principle::core
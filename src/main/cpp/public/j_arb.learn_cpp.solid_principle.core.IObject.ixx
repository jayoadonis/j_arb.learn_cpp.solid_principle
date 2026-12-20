module;
#include <cstdio>
#include <string>

export module j_arb.learn_cpp.solid_principle:core.IObject;

export namespace j_arb::learn_cpp::solid_principle::core {
  class IObject {
   public:
    explicit IObject() = default;
    virtual ~IObject() = default;

    IObject(IObject const& other) noexcept = default;
    IObject(IObject&& other) noexcept = default;
    IObject& operator=(IObject const& other) noexcept = default;
    IObject& operator=(IObject&& other) noexcept = default;

    [[nodiscard]] virtual std::size_t hashCode() const noexcept = 0;
    [[nodiscard]] virtual bool equals(IObject const& other) const noexcept = 0;
    [[nodiscard]] virtual std::string toString() const noexcept = 0;
  };
}  // namespace j_arb::learn_cpp::solid_principle::core
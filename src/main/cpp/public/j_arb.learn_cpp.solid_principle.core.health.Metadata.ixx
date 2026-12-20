module;
#include <string>

export module j_arb.learn_cpp.solid_principle:core.health.Metadata;

import :core.Object;

export namespace j_arb::learn_cpp::solid_principle::core::health {
  class Metadata : public Object {
   private:
    std::string m_name;

   public:
    explicit Metadata(std::string name);

    [[nodiscard]] virtual std::string getName() const;
    [[nodiscard]] virtual std::string toString() const override;
    [[nodiscard]] virtual std::size_t hashCode() const noexcept override;
    [[nodiscard]] virtual bool equals(
        IObject const& other) const noexcept override;
  };
}  // namespace j_arb::learn_cpp::solid_principle::core::health
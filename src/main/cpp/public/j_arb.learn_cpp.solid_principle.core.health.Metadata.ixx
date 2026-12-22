module;
#include <string>

#include "j_arb.learn_cpp.solid_principle.export.h"

// clang-format off
export module j_arb.learn_cpp.solid_principle:core.health.Metadata;
// clang-format on

import :core.Object;
import :core.effect.EType;

export namespace j_arb::learn_cpp::solid_principle::core::
    health {
  class SOLID_PRINCIPLE_EXPORT Metadata : public Object {
   private:
    std::string mName;
    effect::EType mType;

   public:
    explicit Metadata(
        std::string name,
        effect::EType mType = effect::EType::NONE);
    ~Metadata() override;

    Metadata(Metadata const&);
    Metadata(Metadata&&) noexcept;
    Metadata& operator=(Metadata const&);
    Metadata& operator=(Metadata&&) noexcept;

    [[nodiscard]] virtual std::string getName() const;
    [[nodiscard]] virtual effect::EType getType() const;
    [[nodiscard]] std::string toString() const override;
    [[nodiscard]] std::size_t hashCode()
        const noexcept override;
    [[nodiscard]] bool equals(
        IObject const& other) const noexcept override;
  };
}  // namespace
   // j_arb::learn_cpp::solid_principle::core::health
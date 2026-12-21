module;
#include <string>

#include "j_arb.learn_cpp.solid_principle.export.h"

// clang-format off
export module j_arb.learn_cpp.solid_principle:core.health.Metadata;
// clang-format on

import :core.Object;

export namespace j_arb::learn_cpp::solid_principle::core::
    health {
  class SOLID_PRINCIPLE_EXPORT Metadata : public Object {
   private:
    SOLID_PRINCIPLE_NO_EXPORT std::string m_name;

   public:
    explicit Metadata(std::string name);
    ~Metadata() override;

    Metadata(Metadata const&);
    Metadata(Metadata&&) noexcept;
    Metadata& operator=(Metadata const&);
    Metadata& operator=(Metadata&&) noexcept;

    [[nodiscard]] virtual std::string getName() const;
    [[nodiscard]] std::string toString() const override;
    [[nodiscard]] std::size_t hashCode()
        const noexcept override;
    [[nodiscard]] bool equals(
        IObject const& other) const noexcept override;
  };
}  // namespace
   // j_arb::learn_cpp::solid_principle::core::health
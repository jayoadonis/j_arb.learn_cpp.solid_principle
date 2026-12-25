module;
#include <catch2/catch_test_macros.hpp>

module j_arb.learn_cpp.solid_principle;

import :core.health.Metadata;
import :core.effect.EType;

using namespace j_arb::learn_cpp::solid_principle::core;

TEST_CASE("core.health.metadata", "[unit]") {
  health::Metadata health_md{"heal"};
  CHECK(health_md.getName() == "heal");
  CHECK(health_md.getType() == effect::EType::NONE);
  CHECK(health_md.equals(health_md) == true);

  health::Metadata health_md1{"heal1"};
  CHECK(health_md1.getName() == "heal1");
  CHECK(health_md1.getType() == effect::EType::NONE);
  CHECK(health_md.equals(health_md1) == false);

  health::Metadata health_md2{"heal1"};
  CHECK(health_md1.equals(health_md2) == true);

  health::Metadata health_md3{"heal2",
                              effect::EType::PHYSICAL};
  CHECK(health_md3.getType() == effect::EType::PHYSICAL);
  CHECK((health_md3.getType() & effect::EType::PHYSICAL) ==
        effect::EType::PHYSICAL);

  health::Metadata health_md4{
      "heal3",
      effect::EType::PHYSICAL | effect::EType::MENTAL};
  CHECK(health_md4.getType() ==
        (effect::EType::PHYSICAL | effect::EType::MENTAL));
}
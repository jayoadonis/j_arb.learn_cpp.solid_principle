module;
#include <catch2/catch_test_macros.hpp>

module j_arb.learn_cpp.solid_principle;

import :core.health.Metadata;

using namespace j_arb::learn_cpp::solid_principle::core::health; 

TEST_CASE("core.health.metadata", "[unit]")
{
  Metadata health_md{"heal"};

  CHECK(health_md.getName() == "heal"); 
}
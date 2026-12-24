module;
#include <cstdio>
#include <string>
#include <typeinfo>
#include <catch2/catch_test_macros.hpp>

module j_arb.learn_cpp.solid_principle;

import :core.internal.demangle;

using namespace j_arb::learn_cpp::solid_principle;

extern "C++" int main(int arg_c, char** arg_v) {
  core::health::Metadata md1{"heal101"};

  std::string x = core::internal::demangle(typeid(md1));

  std::fprintf(stdout, ":::1 %s\n", x.c_str());

  std::fprintf(stdout, "::: %s\n", md1.toString().c_str());
  std::fprintf(stdout, ">>> %s\n", "Hi THERE!!!");
  return 0;
}
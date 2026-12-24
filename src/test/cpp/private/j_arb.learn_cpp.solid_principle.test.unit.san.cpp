module;
#include <cstdio>
#include <string>
#include <typeinfo>
#include <catch2/catch_test_macros.hpp>

module j_arb.learn_cpp.solid_principle;

import :core.internal.demangle;

using namespace j_arb::learn_cpp::solid_principle;

TEST_CASE("test san", "[.unit]") {
  core::health::Metadata md1{"heal101"};
  std::string str1 = core::internal::demangle(typeid(md1));

  std::fprintf(stdout, ":::1 %s\n", str1.c_str());
  std::fprintf(stdout, ":::2 %s\n", md1.toString().c_str());

  int* x = new int[3]{1, 2, 3};
  volatile int bad_read = x[3]; //REM: buffer overflow
  (void)bad_read;
  delete[] x;

  volatile int read_after_free = x[0]; //REM: use after free

  (void)read_after_free;

  x = nullptr;
  volatile int null_pointer_deref = x[0]; //REM: null pointer dereference

  (void)null_pointer_deref;
}

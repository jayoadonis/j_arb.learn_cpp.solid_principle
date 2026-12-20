#include <cstdio>
// #include "j_arb.learn_cpp.solid_principle.export.h"

import j_arb.learn_cpp.solid_principle;

using namespace j_arb::learn_cpp::solid_principle;

inline void func_i(float x) {
  std::fprintf(stdout, "::: %.2f\n", static_cast<double>(x));
  return;
}

int main(int arg_c, char* arg_v[]) {
  (void)arg_c;
  (void)arg_v;

  func_ii(1.096);
  func_i(1.949f);

  core::Object obj1{};
  core::Object obj2{};
  core::IObject& objRef1 = obj2;

  std::fprintf(stdout, ":::1 %s\n", obj1.toString().c_str());
  std::fprintf(stdout, ":::1 %s\n", obj2.toString().c_str());
  std::fprintf(stdout, ":::1 %s\n", objRef1.toString().c_str());

  core::Object const* objPtr1 = new core::Object();
  core::Object const* objPtr2 = new core::Object();
  core::IObject const* iObjPtr1 = new core::Object();
  core::IObject const* const iObjPtr2 = iObjPtr1;
  core::IObject& iObjRef1 = *const_cast<core::Object*>(objPtr1);

  std::fprintf(stdout, ":::2 %s\n", objPtr1->toString().c_str());
  std::fprintf(stdout, ":::2 %s\n", objPtr2->toString().c_str());
  std::fprintf(stdout, ":::2 %s\n", iObjPtr1->toString().c_str());
  std::fprintf(stdout, ":::2 %s\n", iObjPtr2->toString().c_str());
  std::fprintf(stdout, ":::3 %s\n", iObjRef1.toString().c_str());

  delete objPtr1;
  delete objPtr2;
  delete iObjPtr1;
  iObjPtr1 = nullptr;
  objPtr2 = nullptr;
  objPtr1 = nullptr;

  std::fprintf(stdout, "::: %s\n", "Hi there.");
  return 0;
}
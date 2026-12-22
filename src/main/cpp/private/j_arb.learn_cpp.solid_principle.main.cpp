#include <cstdio>
#include <iostream>

#include "j_arb.learn_cpp.solid_principle.export.h"

import j_arb.learn_cpp.solid_principle;

using namespace j_arb::learn_cpp::solid_principle;

SOLID_PRINCIPLE_NO_EXPORT inline void func_i(float x) {
  std::fprintf(stdout,
               "::: %.2f\n",
               static_cast<double>(x));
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

  std::fprintf(stdout,
               ":::1 %s\n",
               obj1.toString().c_str());
  std::fprintf(stdout,
               ":::1 %s\n",
               obj2.toString().c_str());
  std::fprintf(stdout,
               ":::1 %s\n",
               objRef1.toString().c_str());

  core::Object const* objPtr1         = new core::Object();
  core::Object const* objPtr2         = new core::Object();
  core::IObject const* iObjPtr1       = new core::Object();
  core::IObject const* const iObjPtr2 = iObjPtr1;
  core::IObject& iObjRef1 =
      *const_cast<core::Object*>(objPtr1);

  std::fprintf(stdout,
               ":::2 %s\n",
               objPtr1->toString().c_str());
  std::fprintf(stdout,
               ":::2 %s\n",
               objPtr2->toString().c_str());
  std::fprintf(stdout,
               ":::2 %s\n",
               iObjPtr1->toString().c_str());
  std::fprintf(stdout,
               ":::2 %s\n",
               iObjPtr2->toString().c_str());
  std::fprintf(stdout,
               ":::3 %s\n",
               iObjRef1.toString().c_str());

  core::health::Metadata metadata1{"heal"};
  core::health::Metadata metadata2{"heal"};

  std::fprintf(
      stdout,
      ":::4 %s\n",
      metadata1.equals(metadata2) ? "true" : "false");
  std::fprintf(stdout,
               ":::4 %s\n",
               metadata1.toString().c_str());
  std::fprintf(stdout,
               ":::4 %s\n",
               metadata2.toString().c_str());

  core::health::Metadata metadata3{"heal3"};
  core::health::Metadata metadata4{"heal4"};

  std::fprintf(
      stdout,
      ":::4 %s\n",
      metadata3.equals(metadata4) ? "true" : "false");
  std::fprintf(stdout,
               ":::4 %s\n",
               metadata3.toString().c_str());
  std::fprintf(stdout,
               ":::4 %s\n",
               metadata4.toString().c_str());

  std::cout << ":::5 " << metadata3 << "\n";
  std::cout << ":::5 " << metadata4 << "\n";

  std::cout << ":::5.1 '" << metadata3.getType() << "'\n";
  std::cout << ":::5.2 '" << metadata4.getType() << "'\n";

  delete objPtr1;
  delete objPtr2;
  delete iObjPtr1;
  iObjPtr1 = nullptr;
  objPtr2  = nullptr;
  objPtr1  = nullptr;

  core::health::Metadata metadata5{"heal"};
  core::health::Metadata metadata6{
      "heal",
      core::effect::EType::MENTAL};
  core::health::Metadata metadata7{
      "heal",
      core::effect::EType::MENTAL |
          core::effect::EType::PHYSICAL};

  std::fprintf(
      stdout,
      ":::6 %s\n",
      metadata5.equals(metadata6) ? "true" : "false");
  std::fprintf(stdout,
               ":::6 %s\n",
               metadata5.toString().c_str());
  std::fprintf(stdout,
               ":::6 %s\n",
               metadata6.toString().c_str());
  std::fprintf(stdout,
               ":::6 %s\n",
               metadata7.toString().c_str());

  std::cout << ":::7 '" << core::effect::to_etype("MENTAL")
            << "'\n";
  std::cout << ":::7.1 '"
            << core::effect::to_cstr(
                   core::effect::to_etype("MENTAL"))
            << "'\n";
  std::cout << ":::7.2 '"
            << core::effect::to_etype(core::effect::to_cstr(
                   core::effect::EType::MENTAL))
            << "'\n";
  std::cout << ":::7.3 '"
            << core::effect::to_cstr(
                   core::effect::EType::MENTAL)
            << "'\n";
  std::cout << ":::8 '"
            << core::effect::to_etype(core::effect::to_cstr(
                   core::effect::EType::MENTAL |
                   core::effect::EType::PHYSICAL))
            << "'\n";
  std::cout << ":::8 '"
            << core::effect::to_cstr(
                   core::effect::EType::MENTAL |
                   core::effect::EType::PHYSICAL)
            << "'\n";

  std::fprintf(stdout, "::: %s\n", "Hi there.");
  return 0;
}
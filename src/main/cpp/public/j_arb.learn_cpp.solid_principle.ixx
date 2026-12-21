module;
#include <cstdio>
#include "j_arb.learn_cpp.solid_principle.export.h"

export module j_arb.learn_cpp.solid_principle;

export import :core.IObject;
export import :core.Object;
export import :core.health.Metadata;

export namespace j_arb::learn_cpp::solid_principle {
  //REM: Why does this not error at SHARED type where EXPORT and inline is conflicting? But we know if interface or static is ok, or this is because it is a free function not a class member function?
  SOLID_PRINCIPLE_EXPORT inline void func_ii(double y) {
    std::fprintf(stdout, "::: func_ii(%.3f)\n", y);
    return;
  }
}  // namespace j_arb::learn_cpp::solid_principles
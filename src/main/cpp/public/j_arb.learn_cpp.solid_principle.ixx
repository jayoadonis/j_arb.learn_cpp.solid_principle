// SPDX-License-Identifier: MIT
// SPDX-FileCopyrightText: 2026 j_arb.learn_cpp <jayo.adonisraphael@gmail.com>

module;
#include <cstdio>

export module j_arb.learn_cpp.solid_principle;

export import :core.IObject;
export import :core.Object;
export import :core.health.Metadata;
export import :core.effect.EType;

export namespace j_arb::learn_cpp::solid_principle {
  inline void func_ii(double y) {
    std::fprintf(stdout, "::: func_ii(%.3f)\n", y);
    return;
  }
}  // namespace j_arb::learn_cpp::solid_principles
#pragma once

#include <cmath>
#include <cstdlib>

#include "vertebra/defs.hpp"
#include "vertebra/overridable.hpp"

#ifdef PI
#undef PI
#endif
#ifdef EPSILON
#undef EPSILON
#endif

namespace vtb
{

constexpr float PI = 3.14159265358979323846f;
constexpr float EPSILON = 1e-9f;

#ifndef VTB_MATH_ACC

template <typename T>
T clamp(T val, T lo, T hi)
{
  return std::max(lo, std::min(val, hi));
}

#define VTB_MAKE_BASIC_OPT_V(target_name, impl_func) \
  VTB_MAKE_BASIC(target_name, impl_func, (typename T), (T), T, (T val), (val))

VTB_MAKE_BASIC_OPT_V(sqrt, std::sqrt)
VTB_MAKE_BASIC_OPT_V(abs, std::abs)
VTB_MAKE_BASIC_OPT_V(max, std::max)
VTB_MAKE_BASIC_OPT_V(min, std::min)

#endif

float angular_normalize(float angle);

}  // namespace vtb

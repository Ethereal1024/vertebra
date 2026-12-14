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
VTB_MAKE_BASIC_OPT_V(sin, std::sin)
VTB_MAKE_BASIC_OPT_V(cos, std::cos)
VTB_MAKE_BASIC_OPT_V(tan, std::tan)
VTB_MAKE_BASIC_OPT_V(asin, std::asin)
VTB_MAKE_BASIC_OPT_V(acos, std::acos)
VTB_MAKE_BASIC_OPT_V(atan, std::atan)
VTB_MAKE_BASIC_OPT_V(atan2, std::atan2)

#undef VTB_MAKE_BASIC_OPT_V

#define VTB_MAKE_BASIC_OPT_AB(target_name, impl_func) \
  VTB_MAKE_BASIC(target_name, impl_func, (typename T), (T), T, (T a, T b), (a, b))

VTB_MAKE_BASIC_OPT_AB(max, std::max)
VTB_MAKE_BASIC_OPT_AB(min, std::min)

#undef VTB_MAKE_BASIC_OPT_AB

#endif

float angular_normalize(float angle);

}  // namespace vtb

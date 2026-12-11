#pragma once

#include <cmath>
#include <cstdlib>
#include "vertebra/defs.hpp"

#ifdef PI
#undef PI
#endif
#ifdef EPSILON
#undef EPSILON
#endif

namespace vtb {

constexpr float PI = 3.14159265358979323846f;
constexpr float EPSILON = 1e-9f;

#ifndef VTB_MATH_ACC

template <class T>
VTB_WEAK T clamp(T val, T lo, T hi)
{
  return std::max(lo, std::min(val, hi));
}

template <class T>
T abs(T val)
{
  return std::abs(val);
}

template <class T>
T sqrt(T val)
{
  return std::sqrt(val);
}

#endif

float angular_normalize(float angle);

}

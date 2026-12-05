#pragma once

#include <cmath>

#ifdef PI
#undef PI
#endif
#ifdef EPSILON
#undef EPSILON
#endif

namespace vtb {

constexpr float PI = 3.14159265358979323846f;
constexpr float EPSILON = 1e-9f;

template <class T>
T clamp(const T & val, const T & lo, const T & hi)
{
  return std::max(lo, std::min(val, hi));
}

template <class T>
T abs(const T & val)
{
  using std::abs;
  return abs(val);
}

float angular_normalize(float angle);

}

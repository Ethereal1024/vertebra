#pragma once

#include <cmath>
#include <cstdlib>
#include <string>

#include "vertebra/defs.hpp"
#include "vertebra/overridable.hpp"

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

template <typename T>
T clamp_basic(T val, T lo, T hi) {
    return std::max(lo, std::min(val, hi));
}

VTB_MAKE_BASIC(clamp, clamp_basic, (typename T), (T), T, (T val, T lo, T hi),
               (val, lo, hi))

template <typename T>
std::string to_string_basic(T val) {
    return std::to_string(val);
}

VTB_MAKE_BASIC(to_string, to_string_basic, (typename T), (T), std::string, (T val), (val))

#define VTB_BASIC_MATH_WRAP_V(func_name)                               \
    template <typename T>                                              \
    T func_name##_basic(T val) {                                       \
        return std::func_name(val);                                    \
    }                                                                  \
    VTB_MAKE_BASIC(func_name, func_name##_basic, (typename T), (T), T, \
                   (T val), (val))

VTB_BASIC_MATH_WRAP_V(sqrt)
VTB_BASIC_MATH_WRAP_V(abs)
VTB_BASIC_MATH_WRAP_V(sin)
VTB_BASIC_MATH_WRAP_V(cos)
VTB_BASIC_MATH_WRAP_V(tan)
VTB_BASIC_MATH_WRAP_V(asin)
VTB_BASIC_MATH_WRAP_V(acos)
VTB_BASIC_MATH_WRAP_V(atan)

#undef VTB_BASIC_MATH_WRAP_AB

#define VTB_BASIC_MATH_WRAP_AB(func_name)                              \
    template <typename T>                                              \
    T func_name##_basic(T a, T b) {                                    \
        return std::func_name(a, b);                                   \
    }                                                                  \
    VTB_MAKE_BASIC(func_name, func_name##_basic, (typename T), (T), T, \
                   (T a, T b), (a, b))

VTB_BASIC_MATH_WRAP_AB(max)
VTB_BASIC_MATH_WRAP_AB(min)
VTB_BASIC_MATH_WRAP_AB(atan2)

#undef VTB_BASIC_MATH_WRAP_AB

#endif

float angular_normalize(float angle);

}  // namespace vtb

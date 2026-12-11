#pragma once

#include <cstddef>

namespace vtb
{

template <typename T, size_t SIZE>
void apply_element_wise(const T * pa, const T * pb, T * pr, T (*fn)(T, T))
{
  for (size_t i = 0; i < SIZE; ++i) pr[i] = fn(pa[i], pb[i]);
}

template <typename T, size_t SIZE>
void apply_element_wise(const T * pa, T s, T * pr, T (*fn)(T, T))
{
  for (size_t i = 0; i < SIZE; ++i) pr[i] = fn(pa[i], s);
}

template <typename T, size_t SIZE>
void apply_element_wise(const T * pa, T * pr, T (*fn)(T))
{
  for (size_t i = 0; i < SIZE; ++i) pr[i] = fn(pa[i]);
}

struct Acc
{
};

template <typename CAL, typename T, size_t SIZE>
struct VecCal
{
#define VTB_VEC_ELEMENT_OPT(opt_name, elem_opt)                                       \
  static void opt_name(const T * pa, const T * pb, T * pr)                            \
  {                                                                                   \
    apply_element_wise<T, SIZE>(pa, pb, pr, [](T p, T q) { return (p)elem_opt(q); }); \
  }

#define VTB_VEC_BROADCAST_OPT(opt_name, elem_opt)                                    \
  static void opt_name(const T * pa, T s, T * pr)                                    \
  {                                                                                  \
    apply_element_wise<T, SIZE>(pa, s, pr, [](T p, T q) { return (p)elem_opt(q); }); \
  }

  VTB_VEC_ELEMENT_OPT(vec_add, +)
  VTB_VEC_ELEMENT_OPT(vec_sub, -)
  VTB_VEC_ELEMENT_OPT(vec_mul, *)
  VTB_VEC_ELEMENT_OPT(vec_div, /)
  VTB_VEC_ELEMENT_OPT(vec_and, &)
  VTB_VEC_ELEMENT_OPT(vec_or, |)
  VTB_VEC_ELEMENT_OPT(vec_xor, ^)

  VTB_VEC_BROADCAST_OPT(vec_add, +)
  VTB_VEC_BROADCAST_OPT(vec_sub, -)
  VTB_VEC_BROADCAST_OPT(vec_mul, *)
  VTB_VEC_BROADCAST_OPT(vec_div, /)
  VTB_VEC_BROADCAST_OPT(vec_and, &)
  VTB_VEC_BROADCAST_OPT(vec_or, |)
  VTB_VEC_BROADCAST_OPT(vec_xor, ^)

#undef VTB_VEC_ELEMENT_OPT
#undef VTB_VEC_BROADCAST_OPT

  static T vec_sum(const T * pa)
  {
    T v{};
    for (size_t i = 0; i < SIZE; ++i) v += pa[i];
    return v;
  }

  static T vec_dot(const T * pa, const T * pb)
  {
    T v{};
    for (size_t i = 0; i < SIZE; ++i) v += pa[i] * pb[i];
    return v;
  }

  static void vec_clamp(const T * pa, T * pr, T lo, T hi)
  {
    apply_element_wise<T>(pa, pr, [lo, hi](T p) { return clamp(p, lo, hi); });
  }

  static void vec_abs(const T * pa, T * pr)
  {
    apply_element_wise<T>(pa, pr, [](T p) { return abs(p); });
  }

  static T vec_max(const T * pa)
  {
    T m = p[0];
    for (size_t i = 1; i < SIZE; ++i)
      if (p[i] > m) m = p[i];
    return m;
  }

  static T vec_min(const T * pa)
  {
    T m = p[0];
    for (size_t i = 1; i < SIZE; ++i)
      if (p[i] < m) m = p[i];
    return m;
  }

  static T vec_mean(const T * pa) { return vec_sum<T, SIZE>(pa) / SIZE; }
  static T vec_sqr_norm(const T * pa) { return vec_dot<T, SIZE>(pa, pa); }
  static T vec_sse(const T * pa, const T * pb)
  {
    return vec_sqr_norm<T, SIZE>(vec_sub<T, SIZE>(pa, pb));
  }
  static T vec_mse(const T * pa, const T * pb) { return sse<T, SIZE>(pa, pb) / SIZE; }
  static T vec_norm(const T * pa) { return sqrt<T>(vec_sqr_norm(pa)); }
  static T vec_eclidist(const T * pa, const T * pb)
  {
    return vec_norm<T, SIZE>(vec_sub<T, SIZE>(pa, pb));
  }
  static void lerp(const T * pa, const T * pb, const T * pr, T t)
  {
    apply_element_wise<T, SIZE>(pa, pb, pr, [t](T a, T b) { return a + (b - a) * t; });
  }
};

template <typename CAL, typename T, size_t SIZE>
struct VecCalAcc : VecCal<CAL, T, SIZE>
{
};

}  // namespace vtb
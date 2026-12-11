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

template <size_t SIZE, typename T, typename CAL>
struct VecCal
{
#define VTB_VEC_ELEMENT_OPT(opt_name, elem_opt)                                       \
  static void opt_name(const T * pa, const T * pb, T * pr)                            \
  {                                                                                   \
    apply_element_wise<T, SIZE>(pa, pb, pr, [](T p, T q) { return (p)elem_opt(q); }); \
  }

  VTB_VEC_ELEMENT_OPT(vec_add, +)
  VTB_VEC_ELEMENT_OPT(vec_sub, -)
  VTB_VEC_ELEMENT_OPT(vec_mul, *)
  VTB_VEC_ELEMENT_OPT(vec_div, /)
  VTB_VEC_ELEMENT_OPT(vec_and, &)
  VTB_VEC_ELEMENT_OPT(vec_or, |)
  VTB_VEC_ELEMENT_OPT(vec_xor, ^)

#undef VTB_VEC_ELEMENT_OPT

#define VTB_VEC_BROADCAST_OPT(opt_name, elem_opt)                                    \
  static void opt_name(const T * pa, T s, T * pr)                                    \
  {                                                                                  \
    apply_element_wise<T, SIZE>(pa, s, pr, [](T p, T q) { return (p)elem_opt(q); }); \
  }

  VTB_VEC_BROADCAST_OPT(vec_add, +)
  VTB_VEC_BROADCAST_OPT(vec_sub, -)
  VTB_VEC_BROADCAST_OPT(vec_mul, *)
  VTB_VEC_BROADCAST_OPT(vec_div, /)
  VTB_VEC_BROADCAST_OPT(vec_and, &)
  VTB_VEC_BROADCAST_OPT(vec_or, |)
  VTB_VEC_BROADCAST_OPT(vec_xor, ^)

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

template <size_t SIZE, typename T, typename CAL>
struct VecCalAcc : VecCal<CAL, T, SIZE>
{
};

#define VTB_VEC_OPT_WRAP_ABR(name)                                        \
  template <size_t SIZE, typename T, typename CAL>                        \
  void name##_select(const CAL & cal, const T * pa, const T * pb, T * pr) \
  {                                                                       \
    VecCalAcc<SIZE, T, CAL>::name(pa, pb, pr);                            \
  }                                                                       \
                                                                          \
  template <size_t SIZE, typename T>                                      \
  void name(const T * pa, const T * pb, T * pr)                           \
  {                                                                       \
    name##_select<SIZE>(Acc{}, pa, pb, pr);                               \
  }

VTB_VEC_OPT_WRAP_ABR(vec_add)
VTB_VEC_OPT_WRAP_ABR(vec_sub)
VTB_VEC_OPT_WRAP_ABR(vec_mul)
VTB_VEC_OPT_WRAP_ABR(vec_div)
VTB_VEC_OPT_WRAP_ABR(vec_and)
VTB_VEC_OPT_WRAP_ABR(vec_or)
VTB_VEC_OPT_WRAP_ABR(vec_xor)

#undef VTB_VEC_OPT_WRAP_ABR

#define VTB_VEC_OPT_WRAP_ASR(name)                               \
  template <size_t SIZE, typename T, typename CAL>               \
  void name##_select(const CAL & cal, const T * pa, T s, T * pr) \
  {                                                              \
    VecCalAcc<CAL, T, SIZE>::name(pa, s, pr);                    \
  }                                                              \
                                                                 \
  template <size_t SIZE, typename T>                             \
  void name(const T * pa, T s, T * pr)                           \
  {                                                              \
    name##_select<SIZE>(Acc{}, pa, s, pr);                       \
  }

VTB_VEC_OPT_WRAP_ASR(vec_add)
VTB_VEC_OPT_WRAP_ASR(vec_sub)
VTB_VEC_OPT_WRAP_ASR(vec_mul)
VTB_VEC_OPT_WRAP_ASR(vec_div)
VTB_VEC_OPT_WRAP_ASR(vec_and)
VTB_VEC_OPT_WRAP_ASR(vec_or)
VTB_VEC_OPT_WRAP_ASR(vec_xor)

#undef VTB_VEC_OPT_WRAP_ASR

#define VTB_VEC_OPT_WRAP_AB(name)                              \
  template <size_t SIZE, typename T, typename CAL>             \
  T name##_select(const CAL & cal, const T * pa, const T * pb) \
  {                                                            \
    VecCalAcc<CAL, T, SIZE>::##name##(pa, pb);                 \
  }                                                            \
                                                               \
  template <size_t SIZE, typename T>                           \
  T name(const T * pa, const T * pb)                           \
  {                                                            \
    name##_select<SIZE>(Acc{}, pa, pb);                        \
  }

#define VTB_VEC_OPT_WRAP_AB(name)                              \
  template <size_t SIZE, typename T, typename CAL>             \
  T name##_select(const CAL & cal, const T * pa, const T * pb) \
  {                                                            \
    VecCalAcc<CAL, T, SIZE>::##name##(pa, pb);                 \
  }                                                            \
                                                               \
  template <size_t SIZE, typename T>                           \
  T name(const T * pa, const T * pb)                           \
  {                                                            \
    name##_select<SIZE>(Acc{}, pa, pb);                        \
  }

}  // namespace vtb
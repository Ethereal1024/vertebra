#pragma once

#include <cstddef>

#include "vertebra/math.hpp"
#include "vertebra/overridable.hpp"

namespace vtb
{

template <size_t SIZE, typename T>
void apply_element_wise(const T * pa, const T * pb, T * pr, T (*fn)(T, T))
{
  for (size_t i = 0; i < SIZE; ++i) pr[i] = fn(pa[i], pb[i]);
}

template <size_t SIZE, typename T>
void apply_element_wise(const T * pa, T s, T * pr, T (*fn)(T, T))
{
  for (size_t i = 0; i < SIZE; ++i) pr[i] = fn(pa[i], s);
}

template <size_t SIZE, typename T>
void apply_element_wise(const T * pa, T * pr, T (*fn)(T))
{
  for (size_t i = 0; i < SIZE; ++i) pr[i] = fn(pa[i]);
}

#define VTB_VEC_ELEMENT_OPT(opt_name, elem_opt)                                       \
  template <size_t SIZE, typename T>                                                  \
  void opt_name(const T * pa, const T * pb, T * pr)                                   \
  {                                                                                   \
    apply_element_wise<SIZE, T>(pa, pb, pr, [](T p, T q) { return (p)elem_opt(q); }); \
  }

VTB_VEC_ELEMENT_OPT(vec_add_basic, +)
VTB_VEC_ELEMENT_OPT(vec_sub_basic, -)
VTB_VEC_ELEMENT_OPT(vec_mul_basic, *)
VTB_VEC_ELEMENT_OPT(vec_div_basic, /)
VTB_VEC_ELEMENT_OPT(vec_and_basic, &)
VTB_VEC_ELEMENT_OPT(vec_or_basic, |)
VTB_VEC_ELEMENT_OPT(vec_xor_basic, ^)

#undef VTB_VEC_ELEMENT_OPT

#define VTB_VEC_BROADCAST_OPT(opt_name, elem_opt)                                    \
  template <size_t SIZE, typename T>                                                 \
  void opt_name(const T * pa, T s, T * pr)                                           \
  {                                                                                  \
    apply_element_wise<SIZE, T>(pa, s, pr, [](T p, T q) { return (p)elem_opt(q); }); \
  }

VTB_VEC_BROADCAST_OPT(vec_add_basic, +)
VTB_VEC_BROADCAST_OPT(vec_sub_basic, -)
VTB_VEC_BROADCAST_OPT(vec_mul_basic, *)
VTB_VEC_BROADCAST_OPT(vec_div_basic, /)
VTB_VEC_BROADCAST_OPT(vec_and_basic, &)
VTB_VEC_BROADCAST_OPT(vec_or_basic, |)
VTB_VEC_BROADCAST_OPT(vec_xor_basic, ^)

#undef VTB_VEC_BROADCAST_OPT

template <size_t SIZE, typename T>
T vec_sum_basic(const T * pa)
{
  T v{};
  for (size_t i = 0; i < SIZE; ++i) v += pa[i];
  return v;
}

template <size_t SIZE, typename T>
T vec_dot_basic(const T * pa, const T * pb)
{
  T v{};
  for (size_t i = 0; i < SIZE; ++i) v += pa[i] * pb[i];
  return v;
}

template <size_t SIZE, typename T>
void vec_clamp_basic(const T * pa, T * pr, T lo, T hi)
{
  for (size_t i = 0; i < SIZE; ++i) pr[i] = clamp(pa[i], lo, hi);
}

template <size_t SIZE, typename T>
void vec_abs_basic(const T * pa, T * pr)
{
  apply_element_wise<SIZE, T>(pa, pr, [](T p) { return abs(p); });
}

template <size_t SIZE, typename T>
void vec_max_basic(const T * pa, const T * pb, T * pr)
{
  apply_element_wise<SIZE>(pa, pb, pr, [](T p, T q) { return max(p, q); });
}

template <size_t SIZE, typename T>
void vec_min_basic(const T * pa, const T * pb, T * pr)
{
  apply_element_wise<SIZE>(pa, pb, pr, [](T p, T q) { return min(p, q); });
}

template <size_t SIZE, typename T>
void vec_max_basic(const T * pa, T s, T * pr)
{
  apply_element_wise<SIZE>(pa, s, pr, [](T p, T q) { return max(p, q); });
}

template <size_t SIZE, typename T>
void vec_min_basic(const T * pa, T s, T * pr)
{
  apply_element_wise<SIZE>(pa, s, pr, [](T p, T q) { return min(p, q); });
}

template <size_t SIZE, typename T>
T vec_max_elem_basic(const T * pa)
{
  T m = pa[0];
  for (size_t i = 1; i < SIZE; ++i)
    if (pa[i] > m) m = pa[i];
  return m;
}

template <size_t SIZE, typename T>
T vec_min_elem_basic(const T * pa)
{
  T m = pa[0];
  for (size_t i = 1; i < SIZE; ++i)
    if (pa[i] < m) m = pa[i];
  return m;
}

template <size_t SIZE, typename T>
T vec_sum(const T * pa);

template <size_t SIZE, typename T>
T vec_dot(const T * pa);

template <size_t SIZE, typename T>
T vec_sub(const T * pa);

template <size_t SIZE, typename T>
T vec_sqr_norm(const T * pa);

template <size_t SIZE, typename T>
T vec_norm(const T * pa);

template <size_t SIZE, typename T>
T vec_mean_basic(const T * pa)
{
  return vec_sum<SIZE>(pa) / SIZE;
}
template <size_t SIZE, typename T>
T vec_sqr_norm_basic(const T * pa)
{
  return vec_dot<SIZE>(pa, pa);
}
template <size_t SIZE, typename T>
T vec_sse_basic(const T * pa, const T * pb)
{
  T tmp[SIZE];
  vec_sub<SIZE>(pa, pb, tmp);
  return vec_sqr_norm<SIZE>(tmp);
}
template <size_t SIZE, typename T>
T vec_mse_basic(const T * pa, const T * pb)
{
  return vec_sse_basic<SIZE>(pa, pb) / SIZE;
}
template <size_t SIZE, typename T>
T vec_norm_basic(const T * pa)
{
  return sqrt<T>(vec_sqr_norm<SIZE>(pa));
}
template <size_t SIZE, typename T>
T vec_eclidist_basic(const T * pa, const T * pb)
{
  T tmp[SIZE];
  vec_sub<SIZE>(pa, pb, tmp);
  return vec_norm<SIZE>(tmp);
}
template <size_t SIZE, typename T>
void vec_lerp_basic(const T * pa, const T * pb, const T * pr, T t)
{
  for (size_t i = 0; i < SIZE; ++i) pr[i] = pa[i] + (pb[i] - pa[i]) * t;
}

template <size_t SIZE, typename T>
bool vec_equal_basic(const T * pa, const T * pb)
{
  bool result = true;
  for (size_t i = 0; i < SIZE; ++i) result &= (pa[i] == pb[i]);
  return result;
}

#define VTB_MAKE_BASIC_VEC_ABR(target_name, impl_func)                  \
  VTB_MAKE_BASIC(                                                       \
    target_name, impl_func, (size_t SIZE, typename T), (SIZE, T), void, \
    (const T * pa, const T * pb, T * pr), (pa, pb, pr), ELEMENT)

VTB_MAKE_BASIC_VEC_ABR(vec_add, vec_add_basic)
VTB_MAKE_BASIC_VEC_ABR(vec_sub, vec_sub_basic)
VTB_MAKE_BASIC_VEC_ABR(vec_mul, vec_mul_basic)
VTB_MAKE_BASIC_VEC_ABR(vec_div, vec_div_basic)
VTB_MAKE_BASIC_VEC_ABR(vec_and, vec_and_basic)
VTB_MAKE_BASIC_VEC_ABR(vec_or, vec_or_basic)
VTB_MAKE_BASIC_VEC_ABR(vec_xor, vec_xor_basic)
VTB_MAKE_BASIC_VEC_ABR(vec_max, vec_max_basic)
VTB_MAKE_BASIC_VEC_ABR(vec_min, vec_min_basic)

#undef VTB_MAKE_BASIC_VEC_ABR

#define VTB_MAKE_BASIC_VEC_ASR(target_name, impl_func)                  \
  VTB_MAKE_BASIC(                                                       \
    target_name, impl_func, (size_t SIZE, typename T), (SIZE, T), void, \
    (const T * pa, T s, T * pr), (pa, s, pr), BROADCAST)

VTB_MAKE_BASIC_VEC_ASR(vec_add, vec_add_basic)
VTB_MAKE_BASIC_VEC_ASR(vec_sub, vec_sub_basic)
VTB_MAKE_BASIC_VEC_ASR(vec_mul, vec_mul_basic)
VTB_MAKE_BASIC_VEC_ASR(vec_div, vec_div_basic)
VTB_MAKE_BASIC_VEC_ASR(vec_and, vec_and_basic)
VTB_MAKE_BASIC_VEC_ASR(vec_or, vec_or_basic)
VTB_MAKE_BASIC_VEC_ASR(vec_xor, vec_xor_basic)
VTB_MAKE_BASIC_VEC_ASR(vec_max, vec_max_basic)
VTB_MAKE_BASIC_VEC_ASR(vec_min, vec_min_basic)

#undef VTB_MAKE_BASIC_VEC_ASR

#define VTB_MAKE_BASIC_VEC_AB(target_name, impl_func)                                              \
  VTB_MAKE_BASIC(                                                                                  \
    target_name, impl_func, (size_t SIZE, typename T), (SIZE, T), T, (const T * pa, const T * pb), \
    (pa, pb))

VTB_MAKE_BASIC_VEC_AB(vec_dot, vec_dot_basic)
VTB_MAKE_BASIC_VEC_AB(vec_sse, vec_sse_basic)
VTB_MAKE_BASIC_VEC_AB(vec_mse, vec_mse_basic)
VTB_MAKE_BASIC_VEC_AB(vec_eclidist, vec_eclidist_basic)
VTB_MAKE_BASIC_VEC_AB(vec_equal, vec_equal_basic)

#undef VTB_MAKE_BASIC_VEC_AB

#define VTB_MAKE_BASIC_VEC_A(target_name, impl_func) \
  VTB_MAKE_BASIC(                                    \
    target_name, impl_func, (size_t SIZE, typename T), (SIZE, T), T, (const T * pa), (pa))

VTB_MAKE_BASIC_VEC_A(vec_sum, vec_sum_basic)
VTB_MAKE_BASIC_VEC_A(vec_max_elem, vec_max_elem_basic)
VTB_MAKE_BASIC_VEC_A(vec_min_elem, vec_min_elem_basic)
VTB_MAKE_BASIC_VEC_A(vec_mean, vec_mean_basic)
VTB_MAKE_BASIC_VEC_A(vec_sqr_norm, vec_sqr_norm_basic)
VTB_MAKE_BASIC_VEC_A(vec_norm, vec_norm_basic)

VTB_MAKE_BASIC(
  vec_abs, vec_abs_basic, (size_t SIZE, typename T), (SIZE, T), void, (const T * pa, T * pr),
  (pa, pr))

VTB_MAKE_BASIC(
  vec_clamp, vec_clamp_basic, (size_t SIZE, typename T), (SIZE, T), void,
  (const T * pa, T * pr, T lo, T hi), (pa, pr, lo, hi))

VTB_MAKE_BASIC(
  vec_lerp, vec_lerp_basic, (size_t SIZE, typename T), (SIZE, T), void,
  (const T * pa, const T * pb, const T * pr, T t), (pa, pb, pr, t))

}  // namespace vtb
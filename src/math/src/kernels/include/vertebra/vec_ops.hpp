#pragma once

#include <algorithm>
#include <cstddef>

#include "vertebra/overridable.hpp"
#include "vertebra/scalar_ops.hpp"

namespace vtb
{

template <size_t SIZE, typename T, typename F>
void apply_element_wise(const T * pa, const T * pb, T * pr, F fn)
{
  for (size_t i = 0; i < SIZE; ++i) pr[i] = fn(pa[i], pb[i]);
}

template <size_t SIZE, typename T, typename F>
void apply_element_wise(const T * pa, T s, T * pr, F fn)
{
  for (size_t i = 0; i < SIZE; ++i) pr[i] = fn(pa[i], s);
}

template <size_t SIZE, typename T, typename F>
void apply_element_wise(const T * pa, T * pr, F fn)
{
  for (size_t i = 0; i < SIZE; ++i) pr[i] = fn(pa[i]);
}

template <size_t SIZE, typename T>
T vec_sum(const T * pa);

template <size_t SIZE, typename T>
T vec_dot(const T * pa, const T * pb);

template <size_t SIZE, typename T>
void vec_sub(const T * pa, const T * pb, T * pr);

template <size_t SIZE, typename T>
T vec_sqr_norm(const T * pa);

template <size_t SIZE, typename T>
T vec_norm(const T * pa);

template <size_t SIZE, typename T>
T vec_sse(const T * pa, const T * pb);

namespace basic
{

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
void vec_negate_basic(const T * pa, T * pr)
{
  apply_element_wise<SIZE, T>(pa, pr, [](T p) { return -p; });
}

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
void vec_madd_basic(const T * pa, const T * pb, T * pr)
{
  for (size_t i = 0; i < SIZE; ++i) pr[i] += pa[i] * pb[i];
}

template <size_t SIZE, typename T>
void vec_madd_basic(const T * pa, T s, T * pr)
{
  for (size_t i = 0; i < SIZE; ++i) pr[i] += pa[i] * s;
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
  return vec_sse<SIZE>(pa, pb) / SIZE;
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

template <size_t SIZE, typename T>
void vec_copy_basic(const T * pa, T * pr)
{
  std::copy_n(pa, SIZE, pr);
}

template <size_t SIZE, typename T>
void vec_fill_basic(T * pa, T s)
{
  std::fill_n(pa, SIZE, s);
}

template <typename T>
void vec_cross_basic(const T * pa, const T * pb, T * pr)
{
  const T x = pa[1] * pb[2] - pa[2] * pb[1];
  const T y = pa[2] * pb[0] - pa[0] * pb[2];
  const T z = pa[0] * pb[1] - pa[1] * pb[0];

  pr[0] = x;
  pr[1] = y;
  pr[2] = z;
}

template <typename T>
T vec_cross_2d_basic(const T * pa, const T * pb)
{
  return pa[0] * pb[1] - pa[1] * pb[0];
}

template <typename T>
void vec_rotate_2d_basic(const T * pa, T angle, T * pr)
{
  const T c = vtb::cos(angle);
  const T s = vtb::sin(angle);

  const T x = c * pa[0] - s * pa[1];
  const T y = s * pa[0] + c * pa[1];

  pr[0] = x;
  pr[1] = y;
}

}  // namespace basic

#define VTB_MAKE_BASIC_VEC_ABR(target_name, impl_func)                  \
  VTB_MAKE_BASIC(                                                       \
    target_name, impl_func, (size_t SIZE, typename T), (SIZE, T), void, \
    (const T * pa, const T * pb, T * pr), (pa, pb, pr), ELEMENT)

VTB_MAKE_BASIC_VEC_ABR(vec_add, basic::vec_add_basic)
VTB_MAKE_BASIC_VEC_ABR(vec_sub, basic::vec_sub_basic)
VTB_MAKE_BASIC_VEC_ABR(vec_mul, basic::vec_mul_basic)
VTB_MAKE_BASIC_VEC_ABR(vec_div, basic::vec_div_basic)
VTB_MAKE_BASIC_VEC_ABR(vec_and, basic::vec_and_basic)
VTB_MAKE_BASIC_VEC_ABR(vec_or, basic::vec_or_basic)
VTB_MAKE_BASIC_VEC_ABR(vec_xor, basic::vec_xor_basic)
VTB_MAKE_BASIC_VEC_ABR(vec_max, basic::vec_max_basic)
VTB_MAKE_BASIC_VEC_ABR(vec_min, basic::vec_min_basic)
VTB_MAKE_BASIC_VEC_ABR(vec_madd, basic::vec_madd_basic)

#undef VTB_MAKE_BASIC_VEC_ABR

#define VTB_MAKE_BASIC_VEC_ASR(target_name, impl_func)                  \
  VTB_MAKE_BASIC(                                                       \
    target_name, impl_func, (size_t SIZE, typename T), (SIZE, T), void, \
    (const T * pa, T s, T * pr), (pa, s, pr), BROADCAST)

VTB_MAKE_BASIC_VEC_ASR(vec_add, basic::vec_add_basic)
VTB_MAKE_BASIC_VEC_ASR(vec_sub, basic::vec_sub_basic)
VTB_MAKE_BASIC_VEC_ASR(vec_mul, basic::vec_mul_basic)
VTB_MAKE_BASIC_VEC_ASR(vec_div, basic::vec_div_basic)
VTB_MAKE_BASIC_VEC_ASR(vec_and, basic::vec_and_basic)
VTB_MAKE_BASIC_VEC_ASR(vec_or, basic::vec_or_basic)
VTB_MAKE_BASIC_VEC_ASR(vec_xor, basic::vec_xor_basic)
VTB_MAKE_BASIC_VEC_ASR(vec_max, basic::vec_max_basic)
VTB_MAKE_BASIC_VEC_ASR(vec_min, basic::vec_min_basic)
VTB_MAKE_BASIC_VEC_ASR(vec_madd, basic::vec_madd_basic)

#undef VTB_MAKE_BASIC_VEC_ASR

#define VTB_MAKE_BASIC_VEC_AB(target_name, impl_func)                                              \
  VTB_MAKE_BASIC(                                                                                  \
    target_name, impl_func, (size_t SIZE, typename T), (SIZE, T), T, (const T * pa, const T * pb), \
    (pa, pb))

VTB_MAKE_BASIC_VEC_AB(vec_dot, basic::vec_dot_basic)
VTB_MAKE_BASIC_VEC_AB(vec_sse, basic::vec_sse_basic)
VTB_MAKE_BASIC_VEC_AB(vec_mse, basic::vec_mse_basic)
VTB_MAKE_BASIC_VEC_AB(vec_eclidist, basic::vec_eclidist_basic)

#undef VTB_MAKE_BASIC_VEC_AB

#define VTB_MAKE_BASIC_VEC_A(target_name, impl_func) \
  VTB_MAKE_BASIC(                                    \
    target_name, impl_func, (size_t SIZE, typename T), (SIZE, T), T, (const T * pa), (pa))

VTB_MAKE_BASIC_VEC_A(vec_sum, basic::vec_sum_basic)
VTB_MAKE_BASIC_VEC_A(vec_max_elem, basic::vec_max_elem_basic)
VTB_MAKE_BASIC_VEC_A(vec_min_elem, basic::vec_min_elem_basic)
VTB_MAKE_BASIC_VEC_A(vec_mean, basic::vec_mean_basic)
VTB_MAKE_BASIC_VEC_A(vec_sqr_norm, basic::vec_sqr_norm_basic)
VTB_MAKE_BASIC_VEC_A(vec_norm, basic::vec_norm_basic)

VTB_MAKE_BASIC(
  vec_abs, basic::vec_abs_basic, (size_t SIZE, typename T), (SIZE, T), void, (const T * pa, T * pr),
  (pa, pr))

VTB_MAKE_BASIC(
  vec_negate, basic::vec_negate_basic, (size_t SIZE, typename T), (SIZE, T), void,
  (const T * pa, T * pr), (pa, pr))

VTB_MAKE_BASIC(
  vec_clamp, basic::vec_clamp_basic, (size_t SIZE, typename T), (SIZE, T), void,
  (const T * pa, T * pr, T lo, T hi), (pa, pr, lo, hi))

VTB_MAKE_BASIC(
  vec_lerp, basic::vec_lerp_basic, (size_t SIZE, typename T), (SIZE, T), void,
  (const T * pa, const T * pb, const T * pr, T t), (pa, pb, pr, t))

VTB_MAKE_BASIC(
  vec_fill, basic::vec_fill_basic, (size_t SIZE, typename T), (SIZE, T), void, (T * pa, T s),
  (pa, s))

VTB_MAKE_BASIC(
  vec_cross, basic::vec_cross_basic, (typename T), (T), void, (const T * pa, const T * pb, T * pr),
  (pa, pb, pr))

VTB_MAKE_BASIC(
  vec_cross_2d, basic::vec_cross_2d_basic, (typename T), (T), T, (const T * pa, const T * pb),
  (pa, pb))

VTB_MAKE_BASIC(
  vec_rotate_2d, basic::vec_rotate_2d_basic, (typename T), (T), void,
  (const T * pa, T angle, T * pr), (pa, angle, pr))

VTB_MAKE_BASIC(
  vec_equal, basic::vec_equal_basic, (size_t SIZE, typename T), (SIZE, T), bool,
  (const T * pa, const T * pb), (pa, pb))

VTB_MAKE_BASIC(
  vec_copy, basic::vec_copy_basic, (size_t SIZE, typename T), (SIZE, T), void,
  (const T * pa, T * pr), (pa, pr))

}  // namespace vtb
#pragma once

#include <cstddef>

#include "vertebra/vec_ops.hpp"

namespace vtb
{

template <size_t M, size_t K, size_t N, typename T>
void mat_mul_rr(const T * pa, const T * pb, T * __restrict__ pr);

template <size_t M, size_t K, size_t N, typename T>
void mat_mul_cr(const T * pa, const T * pb, T * __restrict__ pr);

template <size_t M, size_t K, size_t N, typename T>
void mat_mul_rc(const T * pa, const T * pb, T * __restrict__ pr);

namespace basic
{

#define VTB_MAT_OPT_FROM_VEC_ABR(mat_opt, vec_opt) \
  template <size_t M, size_t N, typename T>        \
  void mat_opt(const T * pa, const T * pb, T * pr) \
  {                                                \
    vec_opt<M * N>(pa, pb, pr);                    \
  }

VTB_MAT_OPT_FROM_VEC_ABR(mat_add_basic, vec_add)
VTB_MAT_OPT_FROM_VEC_ABR(mat_sub_basic, vec_sub)
VTB_MAT_OPT_FROM_VEC_ABR(mat_hadamard_basic, vec_mul)
VTB_MAT_OPT_FROM_VEC_ABR(mat_div_basic, vec_div)
VTB_MAT_OPT_FROM_VEC_ABR(mat_and_basic, vec_and)
VTB_MAT_OPT_FROM_VEC_ABR(mat_or_basic, vec_or)
VTB_MAT_OPT_FROM_VEC_ABR(mat_xor_basic, vec_xor)
VTB_MAT_OPT_FROM_VEC_ABR(mat_max_basic, vec_max)
VTB_MAT_OPT_FROM_VEC_ABR(mat_min_basic, vec_min)

#undef VTB_MAT_OPT_FROM_VEC_ABR

#define VTB_MAT_OPT_FROM_VEC_ABS(mat_opt, vec_opt) \
  template <size_t M, size_t N, typename T>        \
  void mat_opt(const T * pa, T s, T * pr)          \
  {                                                \
    vec_opt<M * N>(pa, s, pr);                     \
  }

VTB_MAT_OPT_FROM_VEC_ABS(mat_add_basic, vec_add)
VTB_MAT_OPT_FROM_VEC_ABS(mat_sub_basic, vec_sub)
VTB_MAT_OPT_FROM_VEC_ABS(mat_scale_basic, vec_mul)
VTB_MAT_OPT_FROM_VEC_ABS(mat_div_basic, vec_div)
VTB_MAT_OPT_FROM_VEC_ABS(mat_and_basic, vec_and)
VTB_MAT_OPT_FROM_VEC_ABS(mat_or_basic, vec_or)
VTB_MAT_OPT_FROM_VEC_ABS(mat_xor_basic, vec_xor)
VTB_MAT_OPT_FROM_VEC_ABS(mat_max_basic, vec_max)
VTB_MAT_OPT_FROM_VEC_ABS(mat_min_basic, vec_min)

#undef VTB_MAT_OPT_FROM_VEC_ABS

#define VTB_MAT_OPT_FROM_VEC_AR(mat_opt, vec_opt) \
  template <size_t M, size_t N, typename T>       \
  void mat_opt(const T * pa, T * pr)              \
  {                                               \
    vec_opt<M * N>(pa, pr);                       \
  }

VTB_MAT_OPT_FROM_VEC_AR(mat_abs_basic, vec_abs)
VTB_MAT_OPT_FROM_VEC_AR(mat_copy_basic, vec_copy)

#undef VTB_MAT_OPT_FROM_VEC_AR

#define VTB_MAT_OPT_FROM_VEC_A(mat_opt, vec_opt) \
  template <size_t M, size_t N, typename T>      \
  T mat_opt(const T * pa)                        \
  {                                              \
    return vec_opt<M * N>(pa);                   \
  }

VTB_MAT_OPT_FROM_VEC_A(mat_sum_basic, vec_sum)
VTB_MAT_OPT_FROM_VEC_A(mat_max_elem_basic, vec_max_elem)
VTB_MAT_OPT_FROM_VEC_A(mat_min_elem_basic, vec_min_elem)
VTB_MAT_OPT_FROM_VEC_A(mat_mean_basic, vec_mean)
VTB_MAT_OPT_FROM_VEC_A(mat_sqr_norm_basic, vec_sqr_norm)
VTB_MAT_OPT_FROM_VEC_A(mat_norm_basic, vec_norm)

#undef VTB_MAT_OPT_FROM_VEC_A

template <size_t ROWS, size_t COLS, typename T, typename F>
void apply_element_wise_t(const T * pa, const T * pb, T * pr, F fn)
{
  for (size_t i = 0; i < ROWS; ++i)
    for (size_t j = 0; j < COLS; ++j) pr[i * COLS + j] = fn(pa[i * COLS + j], pb[j * ROWS + i]);
}

#define VTB_MAT_ELEMENT_OPT_T(opt_name, elem_opt)                                       \
  template <size_t M, size_t N, typename T>                                             \
  void opt_name(const T * pa, const T * pb, T * pr)                                     \
  {                                                                                     \
    apply_element_wise_t<M, N, T>(pa, pb, pr, [](T p, T q) { return (p)elem_opt(q); }); \
  }

VTB_MAT_ELEMENT_OPT_T(mat_add_t_basic, +)
VTB_MAT_ELEMENT_OPT_T(mat_sub_t_basic, -)
VTB_MAT_ELEMENT_OPT_T(mat_hadmard_t_basic, *)
VTB_MAT_ELEMENT_OPT_T(mat_and_t_basic, &)
VTB_MAT_ELEMENT_OPT_T(mat_or_t_basic, |)
VTB_MAT_ELEMENT_OPT_T(mat_xor_t_basic, ^)

#undef VTB_VEC_ELEMENT_OPT_T

template <size_t M, size_t N, typename T>
void mat_fill_basic(T * pa, T s)
{
  vec_fill<M * N>(pa, s);
}

template <size_t M, size_t N, typename T>
bool mat_equal_basic(const T * pa, const T * pb)
{
  return vec_equal<M * N>(pa, pb);
}

template <size_t M, size_t N, typename T>
bool mat_equal_t_basic(const T * pa, const T * pb)
{
  for (size_t i = 0; i < M; ++i)
    for (size_t j = 0; j < N; ++j)
      if (pa[i * N + j] != pb[j * M + i]) return false;

  return true;
}

template <size_t M, size_t N, typename T>
void mat_clamp_basic(const T * pa, T * pr, T lo, T hi)
{
  vec_clamp<M * N>(pa, pr, lo, hi);
}

template <size_t N, typename T>
void mat_identity_basic(T * pr)
{
  vec_fill<N * N>(pr, T{});
  for (size_t i = 0; i < N; ++i) pr[i * (N + 1)] = T(1);
}

template <size_t N, typename T>
T mat_trace_basic(const T * pa)
{
  T result{};
  for (size_t i = 0; i < N; ++i) result += pa[i * (N + 1)];
  return result;
}

template <size_t M, size_t N, typename T>
void mat_max_t_basic(const T * pa, const T * pb, T * pr)
{
  apply_element_wise_t<M, N, T>(pa, pb, pr, [](T p, T q) { return max(p, q); });
}

template <size_t M, size_t N, typename T>
void mat_min_t_basic(const T * pa, const T * pb, T * pr)
{
  apply_element_wise_t<M, N, T>(pa, pb, pr, [](T p, T q) { return min(p, q); });
}

template <size_t M, size_t K, size_t N, typename T>
void mat_mul_rr_basic(const T * pa, const T * pb, T * __restrict__ pr)
{
  for (size_t i = 0; i < M; ++i) {
    T * r = pr + i * N;
    vec_mul<N>(pb, pa[i * K], r);
    for (size_t k = 1; k < K; ++k) vec_madd<N>(pb + k * N, pa[i * K + k], r);
  }
}

template <size_t M, size_t K, size_t N, typename T>
void mat_mul_rc_basic(const T * pa, const T * pb, T * __restrict__ pr)
{
  for (size_t i = 0; i < M; ++i) {
    for (size_t j = 0; j < N; ++j) {
      pr[i * N + j] = vec_dot<K>(pa + i * K, pb + j * K);
    }
  }
}

template <size_t M, size_t K, size_t N, typename T>
void mat_mul_cr_basic(const T * pa, const T * pb, T * __restrict__ pr)
{
  for (size_t i = 0; i < M; ++i) {
    T * r = pr + i * N;
    vec_mul<N>(pb, pa[i], r);
    for (size_t k = 1; k < K; ++k) vec_madd<N>(pb + k * N, pa[i + k * M], r);
  }
}

template <size_t M, size_t K, typename T>
void mat_vec_mul_basic(const T * pa, const T * px, T * __restrict__ pr)
{
  mat_mul_rc<M, K, 1>(pa, px, pr);
}

template <size_t M, size_t K, typename T>
void mat_vec_mul_t_basic(const T * pa, const T * px, T * __restrict__ pr)
{
  mat_mul_cr<M, K, 1>(pa, px, pr);
}

template <size_t M, size_t N, typename T>
void mat_transpose_basic(const T * pa, T * __restrict__ pr)
{
  if (M == 1 || N == 1) {
    vec_copy<M * N>(pa, pr);
    return;
  }
  for (size_t j = 0; j < N; ++j) {
    for (size_t i = 0; i < M; ++i) {
      pr[j * M + i] = pa[i * N + j];
    }
  }
}

template <size_t M, size_t N, typename T>
void mat_outer_basic(const T * pa, const T * pb, T * __restrict__ pr)
{
  mat_mul_rr<M, 1, N>(pa, pb, pr);
}

}  // namespace basic

VTB_MAKE_BASIC(
  mat_copy, basic::mat_copy_basic, (size_t M, size_t N, typename T), (M, N, T), void,
  (const T * pa, T * pr), (pa, pr))

}  // namespace vtb
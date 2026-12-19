#pragma once

#include <cstddef>

#include "vertebra/vec_ops.hpp"

namespace vtb
{
namespace basic
{

#define VTB_MAT_OPT_FROM_VEC_ABR(mat_opt, vec_opt) \
  template <size_t SIZE, typename T>               \
  void mat_opt(const T * pa, const T * pb, T * pr) \
  {                                                \
    vec_opt(pa, pb, pr);                           \
  }

VTB_MAT_OPT_FROM_VEC_ABR(mat_add_basic, vec_add)
VTB_MAT_OPT_FROM_VEC_ABR(mat_sub_basic, vec_sub)
VTB_MAT_OPT_FROM_VEC_ABR(mat_hadmard_basic, vec_mul)
VTB_MAT_OPT_FROM_VEC_ABR(mat_div_basic, vec_div)
VTB_MAT_OPT_FROM_VEC_ABR(mat_and_basic, vec_and)
VTB_MAT_OPT_FROM_VEC_ABR(mat_or_basic, vec_or)
VTB_MAT_OPT_FROM_VEC_ABR(mat_xor_basic, vec_xor)
VTB_MAT_OPT_FROM_VEC_ABR(mat_max_basic, vec_max)
VTB_MAT_OPT_FROM_VEC_ABR(mat_min_basic, vec_min)

#undef VTB_MAT_OPT_FROM_VEC_ABR

#define VTB_MAT_OPT_FROM_VEC_ABS(mat_opt, vec_opt) \
  template <size_t SIZE, typename T>               \
  void mat_opt(const T * pa, T s, T * pr)          \
  {                                                \
    vec_opt(pa, s, pr);                            \
  }

VTB_MAT_OPT_FROM_VEC_ABS(mat_add_basic, vec_add)
VTB_MAT_OPT_FROM_VEC_ABS(mat_sub_basic, vec_sub)
VTB_MAT_OPT_FROM_VEC_ABS(mat_hadmard_basic, vec_mul)
VTB_MAT_OPT_FROM_VEC_ABS(mat_div_basic, vec_div)
VTB_MAT_OPT_FROM_VEC_ABS(mat_and_basic, vec_and)
VTB_MAT_OPT_FROM_VEC_ABS(mat_or_basic, vec_or)
VTB_MAT_OPT_FROM_VEC_ABS(mat_xor_basic, vec_xor)
VTB_MAT_OPT_FROM_VEC_ABS(mat_max_basic, vec_max)
VTB_MAT_OPT_FROM_VEC_ABS(mat_min_basic, vec_min)

#undef VTB_MAT_OPT_FROM_VEC_ABS

#define VTB_MAT_OPT_FROM_VEC_AR(mat_opt, vec_opt) \
  template <size_t SIZE, typename T>              \
  void mat_opt(const T * pa, T * pr)              \
  {                                               \
    vec_opt(pa, pr);                              \
  }

VTB_MAT_OPT_FROM_VEC_AR(mat_abs_basic, vec_abs)
VTB_MAT_OPT_FROM_VEC_AR(mat_copy_basic, vec_copy)

#undef VTB_MAT_OPT_FROM_VEC_AR

#define VTB_MAT_OPT_FROM_VEC_A(mat_opt, vec_opt) \
  template <size_t SIZE, typename T>             \
  T mat_opt(const T * pa)                        \
  {                                              \
    return vec_opt(pa, pr);                      \
  }

VTB_MAT_OPT_FROM_VEC_A(mat_sum_basic, vec_sum)
VTB_MAT_OPT_FROM_VEC_A(mat_max_elem_basic, vec_max_elem)
VTB_MAT_OPT_FROM_VEC_A(mat_min_elem_basic, vec_min_elem)
VTB_MAT_OPT_FROM_VEC_A(mat_mean_basic, vec_mean)
VTB_MAT_OPT_FROM_VEC_A(mat_sqr_norm_basic, vec_sqr_norm)
VTB_MAT_OPT_FROM_VEC_A(mat_norm_basic, vec_norm)

#undef VTB_MAT_OPT_FROM_VEC_A

}  // namespace basic
}  // namespace vtb
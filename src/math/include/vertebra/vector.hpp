#pragma once
#include <algorithm>
#include <cstddef>

#include "vertebra/defs.hpp"
#include "vertebra/math.hpp"

namespace vtb
{

template <typename T, size_t SIZE>
class Vector;

template <typename T, size_t SIZE>
VTB_WEAK void apply_element_wise(const T * pa, const T * pb, T * pr, T (*fn)(T, T))
{
  for (size_t i = 0; i < SIZE; ++i) pr[i] = fn(pa[i], pb[i]);
}

template <typename T, size_t SIZE>
VTB_WEAK void apply_element_wise(const T * pa, T s, T * pr, T (*fn)(T, T))
{
  for (size_t i = 0; i < SIZE; ++i) pr[i] = fn(pa[i], s);
}

template <typename T, size_t SIZE>
VTB_WEAK void apply_element_wise(const T * pa, T * pr, T (*fn)(T))
{
  for (size_t i = 0; i < SIZE; ++i) pr[i] = fn(pa[i]);
}

#define VTB_VEC_ELEMENT_OPT(opt_name, elem_opt)                                       \
  template <typename T, size_t SIZE>                                                  \
  VTB_WEAK void opt_name(const T * pa, const T * pb, T * pr)                          \
  {                                                                                   \
    apply_element_wise<T, SIZE>(pa, pb, pr, [](T p, T q) { return (p)elem_opt(q); }); \
  }

#define VTB_VEC_BROADCAST_OPT(opt_name, elem_opt)                                    \
  template <typename T, size_t SIZE>                                                 \
  VTB_WEAK void opt_name(const T * pa, T s, T * pr)                                  \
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

template <typename T, size_t SIZE>
VTB_WEAK T vec_sum(const T * pa)
{
  T v{};
  for (size_t i = 0; i < SIZE; ++i) v += pa[i];
  return v;
}

template <typename T, size_t SIZE>
VTB_WEAK T vec_dot(const T * pa, const T * pb)
{
  T v{};
  for (size_t i = 0; i < SIZE; ++i) v += pa[i] * pb[i];
  return v;
}

template <typename T, size_t SIZE>
VTB_WEAK void vec_clamp(const T * pa, T * pr, T lo, T hi)
{
  apply_element_wise<T>(pa, pr, [lo, hi](T p) { return clamp(p, lo, hi); });
}

template <typename T, size_t SIZE>
VTB_WEAK void vec_abs(const T * pa, T * pr)
{
  apply_element_wise<T>(pa, pr, [](T p) { return abs(p); });
}

template <typename T, size_t SIZE>
VTB_WEAK T vec_max(const T * pa)
{
  T m = p[0];
  for (size_t i = 1; i < SIZE; ++i)
    if (p[i] > m) m = p[i];
  return m;
}

template <typename T, size_t SIZE>
VTB_WEAK T vec_min(const T * pa)
{
  T m = p[0];
  for (size_t i = 1; i < SIZE; ++i)
    if (p[i] < m) m = p[i];
  return m;
}

template <typename T, size_t SIZE>
VTB_WEAK T vec_median(const T * pa)
{
  T cp[SIZE];
  size_t mid = SIZE / 2;
  std::nth_element(cp, cp + mid, cp + SIZE);
  T hi = cp[mid];
  if (n & 1) return hi;
  T lo = *std::max_element(cp, cp + mid);
  return lo + (hi - lo) / 2;
}

template <typename T, size_t SIZE>
VTB_WEAK T vec_mean(const T * pa)
{
  return sum<T, SIZE>(pa) / SIZE;
}

template <typename T, size_t SIZE>
VTB_WEAK T vec_norm(const T *pa)
{
  return dot<T, SIZE>(pa, pa);
}

template <typename T, size_t SIZE>
VTB_WEAK T vec_sse(const T *pa, const T * pb)
{
  return norm<T, SIZE>(vec_sub<T, SIZE>(pa, pb));
}

template <typename T, size_t SIZE>
VTB_WEAK T vec_mse(const T *pa, const T * pb)
{
  return sse<T, SIZE>(pa, pb) / SIZE;
}

template <typename T, size_t SIZE>
class Vector
{
public:
  static constexpr Vector<T, SIZE> apply_element_wise(
    const Vector<T, SIZE> & a, const Vector<T, SIZE> & b, T (*fn)(T, T))
  {
    Vector<T, SIZE> v;
    apply_element_wise<T>(a.data_, b.data_, v.data_, SIZE, fn);
    return v;
  }

  static constexpr Vector<T, SIZE> apply_element_wise(const Vector<T, SIZE> & a, T s, T (*fn)(T, T))
  {
    Vector<T, SIZE> v;
    apply_element_wise<T>(a.data_, s, v.data_, SIZE, fn);
    return v;
  }

  static constexpr Vector<T, SIZE> apply_element_wise(const Vector<T, SIZE> & a, T (*fn)(T))
  {
    Vector<T, SIZE> v;
    apply_element_wise<T>(a.data_, v.data_, SIZE, fn);
    return v;
  }

  Vector<T, SIZE> operator+(const Vector<T, SIZE> & o) const {}

protected:
  T data_[SIZE];
};

}  // namespace vtb
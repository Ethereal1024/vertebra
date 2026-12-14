#pragma once
#include <algorithm>
#include <cstddef>

#include "vertebra/defs.hpp"
#include "vertebra/vec_cal.hpp"
#include "vertebra/math.hpp"

namespace vtb
{

template <typename T, size_t SIZE>
class Vector
{
public:
  static constexpr Vector<T, SIZE> apply_element_wise(
    const Vector<T, SIZE> & a, const Vector<T, SIZE> & b, T (*fn)(T, T))
  {
    Vector<T, SIZE> v;
    apply_element_wise<SIZE>(a.data_, b.data_, v.data_, SIZE, fn);
    return v;
  }

  static constexpr Vector<T, SIZE> apply_element_wise(const Vector<T, SIZE> & a, T s, T (*fn)(T, T))
  {
    Vector<T, SIZE> v;
    apply_element_wise<SIZE>(a.data_, s, v.data_, SIZE, fn);
    return v;
  }

  static constexpr Vector<T, SIZE> apply_element_wise(const Vector<T, SIZE> & a, T (*fn)(T))
  {
    Vector<T, SIZE> v;
    apply_element_wise<SIZE>(a.data_, v.data_, SIZE, fn);
    return v;
  }

  Vector<T, SIZE> operator+(const Vector<T, SIZE> & o) const {}

protected:
  T data_[SIZE];
};

}  // namespace vtb
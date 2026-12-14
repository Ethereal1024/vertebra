#pragma once
#include <algorithm>
#include <cstddef>

#include "vertebra/defs.hpp"
#include "vertebra/math.hpp"
#include "vertebra/vec_cal.hpp"

namespace vtb
{

template <size_t SIZE, typename T>
class Vector
{
public:
  T * data() { return data_; }

  static constexpr Vector<SIZE, T> apply_element_wise(
    const Vector<SIZE, T> & a, const Vector<SIZE, T> & b, T (*fn)(T, T))
  {
    Vector<SIZE, T> v;
    apply_element_wise<SIZE>(a.data_, b.data_, v.data_, SIZE, fn);
    return v;
  }

  static constexpr Vector<SIZE, T> apply_element_wise(const Vector<SIZE, T> & a, T s, T (*fn)(T, T))
  {
    Vector<SIZE, T> v;
    apply_element_wise<SIZE>(a.data_, s, v.data_, SIZE, fn);
    return v;
  }

  static constexpr Vector<SIZE, T> apply_element_wise(const Vector<SIZE, T> & a, T (*fn)(T))
  {
    Vector<SIZE, T> v;
    apply_element_wise<SIZE>(a.data_, v.data_, SIZE, fn);
    return v;
  }

  Vector<SIZE, T> operator+(const Vector<SIZE, T> & o) const {
    Vector<SIZE, T> v;
    vec_add<SIZE>(data_, o.data_, v.data_);
    return v;
  }

protected:
  T data_[SIZE];
};

}  // namespace vtb
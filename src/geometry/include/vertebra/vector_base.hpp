#pragma once
#include <cstddef>

#include "vertebra/singleton.hpp"

namespace vtb
{

template <typename T, size_t SIZE>
class Vector;

class VectorCalculator : Singleton<VectorCalculator>
{
public:
  template <typename T, size_t SIZE>
  Vector<T, SIZE> add(const Vector<T, SIZE> & a, const Vector<T, SIZE> & b);

  template <typename T, size_t SIZE>
  Vector<T, SIZE> sub(const Vector<T, SIZE> & a, const Vector<T, SIZE> & b);

  template <typename T, size_t SIZE>
  Vector<T, SIZE> mul(const Vector<T, SIZE> & a, const Vector<T, SIZE> & b);

  template <typename T, size_t SIZE>
  Vector<T, SIZE> mul(const Vector<T, SIZE> & a, T b);

  template <typename T, size_t SIZE>
  Vector<T, SIZE> mul(const Vector<T, SIZE> & a, T b);

  template <typename T, size_t SIZE>
  Vector<T, SIZE> dot(const Vector<T, SIZE> & a, const Vector<T, SIZE> & b);

private:
  friend class Singleton<VectorCalculator>;
  VectorCalculator() = default;
  ~VectorCalculator() = default;
};

template <typename T, size_t SIZE>
class Vector
{
public:
  static constexpr Vector<T, SIZE> apply_element_wise(
    const Vector<T, SIZE> & a, const Vector<T, SIZE> & b, T (*fn)(T, T))
  {
    Vector<T, SIZE> v;
    for (size_t i = 0; i < SIZE; ++i) v.data_[i] = fn(a.data_[i], b.data_[i]);
    return v;
  }

  static constexpr Vector<T, SIZE> apply_element_wise(const Vector<T, SIZE> & a, T (*fn)(T))
  {
    Vector<T, SIZE> v;
    for (size_t i = 0; i < SIZE; ++i) v.data_[i] = fn(a.data_[i]);
    return v;
  }

  static constexpr Vector<T, SIZE> apply_element_wise(T s, const Vector<T, SIZE> & a, T (*fn)(T, T))
  {
    Vector<T, SIZE> v;
    for (size_t i = 0; i < SIZE; ++i) v.data_[i] = fn(s, a.data_[i]);
    return v;
  }

protected:
  T data_[SIZE];
};

}  // namespace vtb
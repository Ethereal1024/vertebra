#pragma once
#include <cstddef>

#include "vertebra/singleton.hpp"

namespace vtb
{

template <typename T, size_t SIZE>
class Vector;

template <typename T, size_t SIZE>
class VectorCalculator;

template <typename T, size_t SIZE>
class VectorCalculate : public Singleton<VectorCalculate<T, SIZE>>
{
public:
  template <typename CAL>
  static void set_calculator()
  {
    static_assert(
      std::is_base_of_v<VectorCalculator<T, SIZE>, CAL>,
      "CAL must derive from VectorCalculator<T, SIZE>");
    auto* fresh = new CAL();
    delete instance().calculator_;
    instance().calculator_ = fresh;
  }

  static Vector<T, SIZE> add(const Vector<T, SIZE> & a, const Vector<T, SIZE> & b)
  {
    return instance().calculator_->add(a, b);
  }

private:
  friend class Singleton<VectorCalculate<T, SIZE>>;
  VectorCalculate() { calculator_ = new VectorCalculator<T, SIZE>(); }
  ~VectorCalculate() { delete calculator_; }

  VectorCalculator<T, SIZE> * calculator_;
};

template <typename T, size_t SIZE>
class VectorCalculator
{
public:
  virtual Vector<T, SIZE> add(const Vector<T, SIZE> & a, const Vector<T, SIZE> & b) const;
  virtual Vector<T, SIZE> sub(const Vector<T, SIZE> & a, const Vector<T, SIZE> & b) const;
  virtual Vector<T, SIZE> mul(const Vector<T, SIZE> & a, const Vector<T, SIZE> & b) const;
  virtual Vector<T, SIZE> mul(const Vector<T, SIZE> & a, T b) const;
  virtual Vector<T, SIZE> div(const Vector<T, SIZE> & a, T b) const;
  virtual Vector<T, SIZE> dot(const Vector<T, SIZE> & a, const Vector<T, SIZE> & b) const;

protected:
  friend class VectorCalculate<T, SIZE>;
  VectorCalculator() = default;
  virtual ~VectorCalculator() = default;
};

template <typename T, size_t SIZE>
class Vector
{
public:
  static Vector<T, SIZE> apply_element_wise(
    const Vector<T, SIZE> & a, const Vector<T, SIZE> & b, T (*fn)(T, T))
  {
    Vector<T, SIZE> v;
    for (size_t i = 0; i < SIZE; ++i) v.data_[i] = fn(a.data_[i], b.data_[i]);
    return v;
  }

  static Vector<T, SIZE> apply_element_wise(const Vector<T, SIZE> & a, T (*fn)(T))
  {
    Vector<T, SIZE> v;
    for (size_t i = 0; i < SIZE; ++i) v.data_[i] = fn(a.data_[i]);
    return v;
  }

  static Vector<T, SIZE> apply_element_wise(T s, const Vector<T, SIZE> & a, T (*fn)(T, T))
  {
    Vector<T, SIZE> v;
    for (size_t i = 0; i < SIZE; ++i) v.data_[i] = fn(s, a.data_[i]);
    return v;
  }

  Vector<T, SIZE> operator+(const Vector<T, SIZE> & o) const
  {
    return VectorCalculate<T, SIZE>::add(*this, o);
  }

protected:
  T data_[SIZE];
};

}  // namespace vtb
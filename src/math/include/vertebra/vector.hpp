#pragma once
#include <algorithm>
#include <array>
#include <cstddef>
#include <initializer_list>
#include <string>

#include "vertebra/defs.hpp"
#include "vertebra/math.hpp"
#include "vertebra/vec_cal.hpp"

namespace vtb
{

template <size_t SIZE, typename T>
class VectorView;

template <size_t SIZE, typename T>
class Vector;

template <size_t SIZE, typename T>
class VectorView
{
public:
  explicit VectorView(const T & value) { std::fill(data_, data_ + SIZE, value); }
  explicit VectorView(T * data_ptr) : data_(data_ptr) {}

  T * data() { return data_; }
  T & operator[](size_t index) { return data_[index]; }
  const T & operator[](size_t index) const { return data_[index]; }

  static Vector<SIZE, T> apply_element_wise(
    const VectorView<SIZE, T> & a, const VectorView<SIZE, T> & b, T (*fn)(T, T))
  {
    Vector<SIZE, T> v;
    apply_element_wise<SIZE>(a.data_, b.data_, v.data_, SIZE, fn);
    return v;
  }

  static Vector<SIZE, T> apply_element_wise(const VectorView<SIZE, T> & a, T s, T (*fn)(T, T))
  {
    Vector<SIZE, T> v;
    apply_element_wise<SIZE>(a.data_, s, v.data_, SIZE, fn);
    return v;
  }

  static Vector<SIZE, T> apply_element_wise(const VectorView<SIZE, T> & a, T (*fn)(T))
  {
    Vector<SIZE, T> v;
    apply_element_wise<SIZE>(a.data_, v.data_, SIZE, fn);
    return v;
  }

  Vector<SIZE, T> operator+(const VectorView<SIZE, T> & o) const
  {
    Vector<SIZE, T> v;
    vec_add<SIZE>(data_, o.data_, v.data_);
    return v;
  }

  Vector<SIZE, T> operator-(const VectorView<SIZE, T> & o) const
  {
    Vector<SIZE, T> v;
    vec_sub<SIZE>(data_, o.data_, v.data_);
    return v;
  }

  Vector<SIZE, T> operator*(const VectorView<SIZE, T> & o) const
  {
    Vector<SIZE, T> v;
    vec_mul<SIZE>(data_, o.data_, v.data_);
    return v;
  }

  Vector<SIZE, T> operator/(const VectorView<SIZE, T> & o) const
  {
    Vector<SIZE, T> v;
    vec_div<SIZE>(data_, o.data_, v.data_);
    return v;
  }

  Vector<SIZE, T> operator&(const VectorView<SIZE, T> & o) const
  {
    Vector<SIZE, T> v;
    vec_and<SIZE>(data_, o.data_, v.data_);
    return v;
  }

  Vector<SIZE, T> operator|(const VectorView<SIZE, T> & o) const
  {
    Vector<SIZE, T> v;
    vec_or<SIZE>(data_, o.data_, v.data_);
    return v;
  }

  Vector<SIZE, T> operator^(const VectorView<SIZE, T> & o) const
  {
    Vector<SIZE, T> v;
    vec_xor<SIZE>(data_, o.data_, v.data_);
    return v;
  }

  Vector<SIZE, T> operator+(T s) const
  {
    Vector<SIZE, T> v;
    vec_add<SIZE>(data_, s, v.data_);
    return v;
  }

  Vector<SIZE, T> operator-(T s) const
  {
    Vector<SIZE, T> v;
    vec_sub<SIZE>(data_, s, v.data_);
    return v;
  }

  Vector<SIZE, T> operator*(T s) const
  {
    Vector<SIZE, T> v;
    vec_mul<SIZE>(data_, s, v.data_);
    return v;
  }

  Vector<SIZE, T> operator/(T s) const
  {
    Vector<SIZE, T> v;
    vec_div<SIZE>(data_, s, v.data_);
    return v;
  }

  Vector<SIZE, T> operator&(T s) const
  {
    Vector<SIZE, T> v;
    vec_and<SIZE>(data_, s, v.data_);
    return v;
  }

  Vector<SIZE, T> operator|(T s) const
  {
    Vector<SIZE, T> v;
    vec_or<SIZE>(data_, s, v.data_);
    return v;
  }

  Vector<SIZE, T> operator^(T s) const
  {
    Vector<SIZE, T> v;
    vec_xor<SIZE>(data_, s, v.data_);
    return v;
  }

  Vector<SIZE, T> abs() const
  {
    Vector<SIZE, T> v;
    vec_abs(data_, v.data_);
    return v;
  }

  Vector<SIZE, T> clamped(T lo, T hi) const
  {
    Vector<SIZE, T> v;
    vec_clamp(data_, v.data_, lo, hi);
    return v;
  }

  Vector<SIZE, T> lerped_with(const VectorView<SIZE, T> & o, T t) const
  {
    Vector<SIZE, T> v;
    vec_lerp(data_, o.data_, v.data_, t);
    return v;
  }

  Vector<SIZE, T> normalized() const { return (*this / this->norm()); }

  Vector<SIZE, T> max_limited(T hi)
  {
    Vector<SIZE, T> v;
    vec_max(data_, hi, v.data_);
    return v;
  }

  Vector<SIZE, T> min_limited(T lo)
  {
    Vector<SIZE, T> v;
    vec_min(data_, lo, v.data_);
    return v;
  }

  Vector<SIZE, T> & operator+=(const VectorView<SIZE, T> & o)
  {
    vec_add<SIZE>(data_, o.data_, data_);
    return *this;
  }

  Vector<SIZE, T> & operator-=(const VectorView<SIZE, T> & o)
  {
    vec_sub<SIZE>(data_, o.data_, data_);
    return *this;
  }

  Vector<SIZE, T> & operator*=(const VectorView<SIZE, T> & o)
  {
    vec_mul<SIZE>(data_, o.data_, data_);
    return *this;
  }

  Vector<SIZE, T> & operator/=(const VectorView<SIZE, T> & o)
  {
    vec_div<SIZE>(data_, o.data_, data_);
    return *this;
  }

  Vector<SIZE, T> & operator&=(const VectorView<SIZE, T> & o)
  {
    vec_and<SIZE>(data_, o.data_, data_);
    return *this;
  }

  Vector<SIZE, T> & operator|=(const VectorView<SIZE, T> & o)
  {
    vec_or<SIZE>(data_, o.data_, data_);
    return *this;
  }

  Vector<SIZE, T> & operator^=(const VectorView<SIZE, T> & o)
  {
    vec_xor<SIZE>(data_, o.data_, data_);
    return *this;
  }

  Vector<SIZE, T> & operator+=(T s)
  {
    vec_add<SIZE>(data_, s, data_);
    return *this;
  }

  Vector<SIZE, T> & operator-=(T s)
  {
    vec_sub<SIZE>(data_, s, data_);
    return *this;
  }

  Vector<SIZE, T> & operator*=(T s)
  {
    vec_mul<SIZE>(data_, s, data_);
    return *this;
  }

  Vector<SIZE, T> & operator/=(T s)
  {
    vec_div<SIZE>(data_, s, data_);
    return *this;
  }

  Vector<SIZE, T> & operator&=(T s)
  {
    vec_and<SIZE>(data_, s, data_);
    return *this;
  }

  Vector<SIZE, T> & operator|=(T s)
  {
    vec_or<SIZE>(data_, s, data_);
    return *this;
  }

  Vector<SIZE, T> & operator^=(T s)
  {
    vec_xor<SIZE>(data_, s, data_);
    return *this;
  }

  Vector<SIZE, T> & clamp(T lo, T hi)
  {
    vec_clamp(data_, data_, lo, hi);
    return *this;
  }

  Vector<SIZE, T> & lerp_with(const VectorView<SIZE, T> & o, T t)
  {
    vec_lerp(data_, o.data_, data_, t);
    return *this;
  }

  Vector<SIZE, T> & abs_inplace()
  {
    vec_abs(data_, data_);
    return *this;
  }

  Vector<SIZE, T> & normalize()
  {
    this /= this->norm();
    return *this;
  }

  Vector<SIZE, T> & max_limit(T hi)
  {
    vec_max(data_, hi, data_);
    return *this;
  }

  Vector<SIZE, T> & min_limit(T lo)
  {
    vec_min(data_, lo, data_);
    return *this;
  }

  T sum() const { return vec_sum(data_); }
  T max_element() const { return vec_max_elem(data_); }
  T min_element() const { return vec_min_elem(data_); }
  T mean() const { return vec_mean(data_); }
  T sqared_norm() const { return vec_sqr_norm(data_); }
  T norm() const { return vec_norm(data_); }

  static T dot(const VectorView<SIZE, T> & a, const VectorView<SIZE, T> & b)
  {
    return vec_dot(a.data_, b.data_);
  }

  static T distance(const VectorView<SIZE, T> & a, const VectorView<SIZE, T> & b)
  {
    return vec_eclidist(a.data_, b.data_);
  }

  static T angle(const VectorView<SIZE, T> & a, const VectorView<SIZE, T> & b)
  {
    return acos(dot(a, b) / (a.norm() * b.norm()));
  }

  static bool equal(const VectorView<SIZE, T> & a, const VectorView<SIZE, T> & b)
  {
    return vec_equal(a.data_, b.data_);
  }

  static Vector<SIZE, T> lerp(const VectorView<SIZE, T> & a, const VectorView<SIZE, T> & b, T t)
  {
    return a.lerped_with(b, t);
  }

  static Vector<SIZE, T> project(const VectorView<SIZE, T> & a, const VectorView<SIZE, T> & b)
  {
    return b * (a.dot(b) / b.dot(b));
  }

  T dot(const VectorView<SIZE, T> & o) const { return dot(*this, o); }
  T distance_to(const VectorView<SIZE, T> & o) const { return distance(*this, o); }
  T angle_with(const VectorView<SIZE, T> & o) const { return angle(*this, o); }
  Vector<SIZE, T> project_to(const VectorView<SIZE, T> & o) const { return project(*this, o); }

  bool equal_to(const VectorView<SIZE, T> & o) const { return equal(*this, o); }
  bool operator==(const VectorView<SIZE, T> & o) const { return equal(*this, o); }

  static std::string to_string(const VectorView<SIZE, T> & a)
  {
    std::string str;
    str += "(";
    for (size_t i = 0; i < SIZE; ++i) {
      if (i != 0) str += ", ";
      str += to_string(a.data_[i]);
    }
    str += ")";
    return str;
  }

  std::string to_string() { return to_string(*this); }

protected:
  T * data_;
};

template <size_t SIZE, typename T>
class Vector : public VectorView
{
protected:
  T data_mem_[SIZE];
};

}  // namespace vtb
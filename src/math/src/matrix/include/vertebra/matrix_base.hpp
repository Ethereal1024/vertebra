#pragma once

#include <cstddef>

#include "vertebra/data_access.hpp"

namespace vtb
{

template <size_t M, size_t N, typename T, typename Derived>
class MatrixBase : public DataAccess<T, Derived>
{
public:
  using DataAccess::data;
  using DataAccess::derived;

  static constexpr size_t ROWS = M;
  static constexpr size_t COLS = N;

  template <typename Lhs, typename Rhs, typename F>
  static Matrix<M, N, T> apply_element_wise(
    const VectorBase<SIZE, T, Lhs> & a, const VectorBase<SIZE, T, Rhs> & b, F fn);
  template <typename F>
  static Matrix<M, N, T> apply_element_wise(const VectorBase & a, T s, F fn);
  template <typename F>
  static Matrix<M, N, T> apply_element_wise(const VectorBase & a, F fn);

  template <typename Other>
  Matrix<M, N, T> operator+(const VectorBase<SIZE, T, Other> & o) const;
  template <typename Other>
  Matrix<M, N, T> operator-(const VectorBase<SIZE, T, Other> & o) const;
  template <typename Other>
  Matrix<M, N, T> operator*(const VectorBase<SIZE, T, Other> & o) const;
  template <typename Other>
  Matrix<M, N, T> operator/(const VectorBase<SIZE, T, Other> & o) const;
  template <typename Other>
  Matrix<M, N, T> operator&(const VectorBase<SIZE, T, Other> & o) const;
  template <typename Other>
  Matrix<M, N, T> operator|(const VectorBase<SIZE, T, Other> & o) const;
  template <typename Other>
  Matrix<M, N, T> operator^(const VectorBase<SIZE, T, Other> & o) const;

  Matrix<M, N, T> operator+(T s) const;
  Matrix<M, N, T> operator-(T s) const;
  Matrix<M, N, T> operator*(T s) const;
  Matrix<M, N, T> operator/(T s) const;
  Matrix<M, N, T> operator&(T s) const;
  Matrix<M, N, T> operator|(T s) const;
  Matrix<M, N, T> operator^(T s) const;

  Matrix<M, N, T> abs() const;
  Matrix<M, N, T> clamped(T lo, T hi) const;
  Matrix<M, N, T> normalized() const;
  Matrix<M, N, T> max_limited(T hi) const;
  Matrix<M, N, T> min_limited(T lo) const;

  template <typename Other>
  Matrix<M, N, T> lerped_with(const VectorBase<SIZE, T, Other> & o, T t) const;

  T sum() const;
  T max_element() const;
  T min_element() const;
  T mean() const;
  T squared_norm() const;
  T norm() const;

  template <typename Lhs, typename Rhs>
  static T dot(const VectorBase<SIZE, T, Lhs> & a, const VectorBase<SIZE, T, Rhs> & b);
  template <typename Lhs, typename Rhs>
  static T distance(const VectorBase<SIZE, T, Lhs> & a, const VectorBase<SIZE, T, Rhs> & b);
  template <typename Lhs, typename Rhs>
  static T angle(const VectorBase<SIZE, T, Lhs> & a, const VectorBase<SIZE, T, Rhs> & b);
  template <typename Lhs, typename Rhs>
  static bool equal(const VectorBase<SIZE, T, Lhs> & a, const VectorBase<SIZE, T, Rhs> & b);
  template <typename Lhs, typename Rhs>
  static Matrix<M, N, T> lerp(
    const VectorBase<SIZE, T, Lhs> & a, const VectorBase<SIZE, T, Rhs> & b, T t);
  template <typename Lhs, typename Rhs>
  static Matrix<M, N, T> project(
    const VectorBase<SIZE, T, Lhs> & a, const VectorBase<SIZE, T, Rhs> & b);
  template <typename Lhs, typename Rhs>
  static void copy(const VectorBase<SIZE, T, Lhs> & a, VectorBase<SIZE, T, Rhs> & b);
  template <typename Other>
  static Matrix<M, N, T> copy_from(const VectorBase<SIZE, T, Other> & o);

  template <typename Other>
  T dot(const VectorBase<SIZE, T, Other> & o) const;
  template <typename Other>
  T distance_to(const VectorBase<SIZE, T, Other> & o) const;
  template <typename Other>
  T angle_with(const VectorBase<SIZE, T, Other> & o) const;
  template <typename Other>
  Matrix<M, N, T> lerp_with(const VectorBase<SIZE, T, Other> & o, T t) const;
  template <typename Other>
  Matrix<M, N, T> project_to(const VectorBase<SIZE, T, Other> & o) const;

  template <typename Other>
  bool equal_to(const VectorBase<SIZE, T, Other> & o) const;
  template <typename Other>
  bool operator==(const VectorBase<SIZE, T, Other> & o) const;

  std::string to_string(int precision = 6) const;

  template <typename Other>
  VectorBase & operator+=(const VectorBase<SIZE, T, Other> & o);
  template <typename Other>
  VectorBase & operator-=(const VectorBase<SIZE, T, Other> & o);
  template <typename Other>
  VectorBase & operator*=(const VectorBase<SIZE, T, Other> & o);
  template <typename Other>
  VectorBase & operator/=(const VectorBase<SIZE, T, Other> & o);
  template <typename Other>
  VectorBase & operator&=(const VectorBase<SIZE, T, Other> & o);
  template <typename Other>
  VectorBase & operator|=(const VectorBase<SIZE, T, Other> & o);
  template <typename Other>
  VectorBase & operator^=(const VectorBase<SIZE, T, Other> & o);

  VectorBase & operator+=(T s);
  VectorBase & operator-=(T s);
  VectorBase & operator*=(T s);
  VectorBase & operator/=(T s);
  VectorBase & operator&=(T s);
  VectorBase & operator|=(T s);
  VectorBase & operator^=(T s);

  template <typename Other>
  VectorBase & copy_from(const VectorBase<SIZE, T, Other> & o);

  VectorBase & clamp(T lo, T hi);
  VectorBase & abs_inplace();
  VectorBase & normalize();
  VectorBase & max_limit(T hi);
  VectorBase & min_limit(T lo);

  template <typename Other>
  VectorBase & mix_with(const VectorBase<SIZE, T, Other> & o, T t);

protected:
  bool row_major_ = true;
};

}  // namespace vtb
#pragma once

#include <cstddef>
#include <string>

#include "vertebra/data_access.hpp"

namespace vtb
{
template <size_t M, size_t N, typename T>
class Matrix;

template <size_t M, size_t N, typename T, typename Derived>
class MatrixBase : public DataAccess<T, Derived>
{
  using Access = DataAccess<T, Derived>;

public:
  using Access::data;
  using Access::derived;

  static constexpr size_t ROWS = M;
  static constexpr size_t COLS = N;

  template <typename Lhs, typename Rhs, typename F>
  static Matrix<M, N, T> apply_element_wise(
    const MatrixBase<M, N, T, Lhs> & a, const MatrixBase<M, N, T, Rhs> & b, F fn);
  template <typename F>
  static Matrix<M, N, T> apply_element_wise(const MatrixBase & a, T s, F fn);
  template <typename F>
  static Matrix<M, N, T> apply_element_wise(const MatrixBase & a, F fn);

  template <typename Other>
  Matrix<M, N, T> operator+(const MatrixBase<M, N, T, Other> & o) const;
  template <typename Other>
  Matrix<M, N, T> operator-(const MatrixBase<M, N, T, Other> & o) const;
  template <typename Other>
  Matrix<M, N, T> operator*(const MatrixBase<M, N, T, Other> & o) const;
  template <typename Other>
  Matrix<M, N, T> operator/(const MatrixBase<M, N, T, Other> & o) const;
  template <typename Other>
  Matrix<M, N, T> operator&(const MatrixBase<M, N, T, Other> & o) const;
  template <typename Other>
  Matrix<M, N, T> operator|(const MatrixBase<M, N, T, Other> & o) const;
  template <typename Other>
  Matrix<M, N, T> operator^(const MatrixBase<M, N, T, Other> & o) const;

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
  Matrix<M, N, T> lerped_with(const MatrixBase<M, N, T, Other> & o, T t) const;

  T sum() const;
  T max_element() const;
  T min_element() const;
  T mean() const;
  T squared_norm() const;
  T norm() const;

  template <typename Lhs, typename Rhs>
  static T dot(const MatrixBase<M, N, T, Lhs> & a, const MatrixBase<M, N, T, Rhs> & b);
  template <typename Lhs, typename Rhs>
  static T distance(const MatrixBase<M, N, T, Lhs> & a, const MatrixBase<M, N, T, Rhs> & b);
  template <typename Lhs, typename Rhs>
  static T angle(const MatrixBase<M, N, T, Lhs> & a, const MatrixBase<M, N, T, Rhs> & b);
  template <typename Lhs, typename Rhs>
  static bool equal(const MatrixBase<M, N, T, Lhs> & a, const MatrixBase<M, N, T, Rhs> & b);
  template <typename Lhs, typename Rhs>
  static Matrix<M, N, T> lerp(
    const MatrixBase<M, N, T, Lhs> & a, const MatrixBase<M, N, T, Rhs> & b, T t);
  template <typename Lhs, typename Rhs>
  static Matrix<M, N, T> project(
    const MatrixBase<M, N, T, Lhs> & a, const MatrixBase<M, N, T, Rhs> & b);
  template <typename Lhs, typename Rhs>
  static void copy(const MatrixBase<M, N, T, Lhs> & a, MatrixBase<M, N, T, Rhs> & b);
  template <typename Other>
  static Matrix<M, N, T> copy_from(const MatrixBase<M, N, T, Other> & o);

  template <typename Other>
  T dot(const MatrixBase<M, N, T, Other> & o) const;
  template <typename Other>
  T distance_to(const MatrixBase<M, N, T, Other> & o) const;
  template <typename Other>
  T angle_with(const MatrixBase<M, N, T, Other> & o) const;
  template <typename Other>
  Matrix<M, N, T> lerp_with(const MatrixBase<M, N, T, Other> & o, T t) const;
  template <typename Other>
  Matrix<M, N, T> project_to(const MatrixBase<M, N, T, Other> & o) const;

  template <typename Other>
  bool equal_to(const MatrixBase<M, N, T, Other> & o) const;
  template <typename Other>
  bool operator==(const MatrixBase<M, N, T, Other> & o) const;

  std::string to_string(int precision = 6) const;

  template <typename Other>
  Derived & operator+=(const MatrixBase<M, N, T, Other> & o);
  template <typename Other>
  Derived & operator-=(const MatrixBase<M, N, T, Other> & o);
  template <typename Other>
  Derived & operator*=(const MatrixBase<M, N, T, Other> & o);
  template <typename Other>
  Derived & operator/=(const MatrixBase<M, N, T, Other> & o);
  template <typename Other>
  Derived & operator&=(const MatrixBase<M, N, T, Other> & o);
  template <typename Other>
  Derived & operator|=(const MatrixBase<M, N, T, Other> & o);
  template <typename Other>
  Derived & operator^=(const MatrixBase<M, N, T, Other> & o);

  Derived & operator+=(T s);
  Derived & operator-=(T s);
  Derived & operator*=(T s);
  Derived & operator/=(T s);
  Derived & operator&=(T s);
  Derived & operator|=(T s);
  Derived & operator^=(T s);

  template <typename Other>
  Derived & copy_from(const MatrixBase<M, N, T, Other> & o);

  Derived & clamp(T lo, T hi);
  Derived & abs_inplace();
  Derived & normalize();
  Derived & max_limit(T hi);
  Derived & min_limit(T lo);

  template <typename Other>
  Derived & mix_with(const MatrixBase<M, N, T, Other> & o, T t);

protected:
  bool row_major_ = true;
};

}  // namespace vtb
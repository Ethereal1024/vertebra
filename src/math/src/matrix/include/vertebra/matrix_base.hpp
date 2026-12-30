#pragma once

#include <cstddef>
#include <string>

#include "vertebra/data_access.hpp"
#include "vertebra/mat_expr_base.hpp"

namespace vtb
{
template <size_t M, size_t N, typename T>
class Matrix;

template <size_t M, size_t N, typename T, typename Derived, bool RowMajor>
class MatrixBase : public MatExprBase<Derived>, DataAccess<T, Derived>
{
  using Access = DataAccess<T, Derived>;

public:
  using Access::data;
  using Access::derived;

  static constexpr size_t ROWS = M;
  static constexpr size_t COLS = N;
  static constexpr bool ROW_MAJOR = RowMajor;

  template <typename Lhs, typename Rhs, bool Lrm, bool Rrm, typename F>
  static Matrix<M, N, T> apply_element_wise(
    const MatrixBase<M, N, T, Lhs, Lrm> & a, const MatrixBase<M, N, T, Rhs, Rrm> & b, F fn);
  template <typename F>
  static Matrix<M, N, T> apply_element_wise(const MatrixBase & a, T s, F fn);
  template <typename F>
  static Matrix<M, N, T> apply_element_wise(const MatrixBase & a, F fn);

  template <typename Other, bool Orm>
  Matrix<M, N, T> operator+(const MatrixBase<M, N, T, Other, Orm> & o) const;
  template <typename Other, bool Orm>
  Matrix<M, N, T> operator-(const MatrixBase<M, N, T, Other, Orm> & o) const;
  template <typename Other, bool Orm>
  Matrix<M, N, T> operator*(const MatrixBase<M, N, T, Other, Orm> & o) const;
  template <typename Other, bool Orm>
  Matrix<M, N, T> operator/(const MatrixBase<M, N, T, Other, Orm> & o) const;
  template <typename Other, bool Orm>
  Matrix<M, N, T> operator&(const MatrixBase<M, N, T, Other, Orm> & o) const;
  template <typename Other, bool Orm>
  Matrix<M, N, T> operator|(const MatrixBase<M, N, T, Other, Orm> & o) const;
  template <typename Other, bool Orm>
  Matrix<M, N, T> operator^(const MatrixBase<M, N, T, Other, Orm> & o) const;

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

  template <typename Other, bool Orm>
  Matrix<M, N, T> lerped_with(const MatrixBase<M, N, T, Other, Orm> & o, T t) const;

  T sum() const;
  T max_element() const;
  T min_element() const;
  T mean() const;
  T squared_norm() const;
  T norm() const;

  template <typename Lhs, typename Rhs, bool Lrm, bool Rrm>
  static T dot(const MatrixBase<M, N, T, Lhs, Lrm> & a, const MatrixBase<M, N, T, Rhs, Rrm> & b);
  template <typename Lhs, typename Rhs, bool Lrm, bool Rrm>
  static T distance(const MatrixBase<M, N, T, Lhs, Lrm> & a, const MatrixBase<M, N, T, Rhs, Rrm> & b);
  template <typename Lhs, typename Rhs, bool Lrm, bool Rrm>
  static T angle(const MatrixBase<M, N, T, Lhs, Lrm> & a, const MatrixBase<M, N, T, Rhs, Rrm> & b);
  template <typename Lhs, typename Rhs, bool Lrm, bool Rrm>
  static bool equal(const MatrixBase<M, N, T, Lhs, Lrm> & a, const MatrixBase<M, N, T, Rhs, Rrm> & b);
  template <typename Lhs, typename Rhs, bool Lrm, bool Rrm>
  static Matrix<M, N, T> lerp(
    const MatrixBase<M, N, T, Lhs, Lrm> & a, const MatrixBase<M, N, T, Rhs, Rrm> & b, T t);
  template <typename Lhs, typename Rhs, bool Lrm, bool Rrm>
  static Matrix<M, N, T> project(
    const MatrixBase<M, N, T, Lhs, Lrm> & a, const MatrixBase<M, N, T, Rhs, Rrm> & b);
  template <typename Lhs, typename Rhs, bool Lrm, bool Rrm>
  static void copy(const MatrixBase<M, N, T, Lhs, Lrm> & a, MatrixBase<M, N, T, Rhs, Rrm> & b);
  template <typename Other, bool Orm>
  static Matrix<M, N, T> copy_from(const MatrixBase<M, N, T, Other, Orm> & o);

  template <typename Other, bool Orm>
  T dot(const MatrixBase<M, N, T, Other, Orm> & o) const;
  template <typename Other, bool Orm>
  T distance_to(const MatrixBase<M, N, T, Other, Orm> & o) const;
  template <typename Other, bool Orm>
  T angle_with(const MatrixBase<M, N, T, Other, Orm> & o) const;
  template <typename Other, bool Orm>
  Matrix<M, N, T> lerp_with(const MatrixBase<M, N, T, Other, Orm> & o, T t) const;
  template <typename Other, bool Orm>
  Matrix<M, N, T> project_to(const MatrixBase<M, N, T, Other, Orm> & o) const;

  template <typename Other, bool Orm>
  bool equal_to(const MatrixBase<M, N, T, Other, Orm> & o) const;
  template <typename Other, bool Orm>
  bool operator==(const MatrixBase<M, N, T, Other, Orm> & o) const;

  std::string to_string(int precision = 6) const;

  template <typename Other, bool Orm>
  Derived & operator+=(const MatrixBase<M, N, T, Other, Orm> & o);
  template <typename Other, bool Orm>
  Derived & operator-=(const MatrixBase<M, N, T, Other, Orm> & o);
  template <typename Other, bool Orm>
  Derived & operator*=(const MatrixBase<M, N, T, Other, Orm> & o);
  template <typename Other, bool Orm>
  Derived & operator/=(const MatrixBase<M, N, T, Other, Orm> & o);
  template <typename Other, bool Orm>
  Derived & operator&=(const MatrixBase<M, N, T, Other, Orm> & o);
  template <typename Other, bool Orm>
  Derived & operator|=(const MatrixBase<M, N, T, Other, Orm> & o);
  template <typename Other, bool Orm>
  Derived & operator^=(const MatrixBase<M, N, T, Other, Orm> & o);

  Derived & operator+=(T s);
  Derived & operator-=(T s);
  Derived & operator*=(T s);
  Derived & operator/=(T s);
  Derived & operator&=(T s);
  Derived & operator|=(T s);
  Derived & operator^=(T s);

  template <typename Other, bool Orm>
  Derived & copy_from(const MatrixBase<M, N, T, Other, Orm> & o);

  Derived & clamp(T lo, T hi);
  Derived & abs_inplace();
  Derived & normalize();
  Derived & max_limit(T hi);
  Derived & min_limit(T lo);

  template <typename Other, bool Orm>
  Derived & mix_with(const MatrixBase<M, N, T, Other, Orm> & o, T t);

  MatrixView<N, M, T, !RowMajor> transpose() &;
  MatrixView<N, M, const T, !RowMajor> transpose() const &;
};

}  // namespace vtb
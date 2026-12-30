#pragma once

#include <type_traits>
#include <cstddef>

namespace vtb
{

class Empty
{};

template <size_t M, size_t N, typename T, bool RowMajor>
class MatrixView;

template <size_t M, size_t N, typename T>
class Matrix;

template <typename A, typename B = Empty, typename C = Empty>
class Gemm
{
  static constexpr bool HAS_A = !std::is_same<A, Empty>::value;
  static constexpr bool HAS_B = !std::is_same<B, Empty>::value;
  static constexpr bool HAS_C = !std::is_same<C, Empty>::value;

  static_assert(HAS_A == HAS_B, "A and B must coexist");
  static_assert(HAS_A || HAS_C, "Gemm cannot be empty");

public:
  using RowSource = typename std::conditional<HAS_A, A, C>::type;
  using ColSource = typename std::conditional<HAS_B, B, C>::type;

  static constexpr size_t ROWS = RowSource::ROWS;
  static constexpr size_t COLS = ColSource::COLS;
  using ValueType = typename RowSource::ValueType;

  Gemm operator+(const Gemm & other);
  Gemm operator-(const Gemm & other);
  Gemm operator*(const Gemm & other);

  Gemm operator+(ValueType s);
  Gemm operator-(ValueType s);
  Gemm operator*(ValueType s);

private:
  template <typename, typename, typename>
  friend class Gemm;

  // template <size_t M, size_t N>
  // void eval_load(const Empty &, MatrixView<M, N, ValueType> &);

  // template <size_t M, size_t N>
  // static void eval_load(
  //   const MatrixView<M, N, ValueType> & c, MatrixView<M, N, ValueType> & target);

  // template <size_t M, size_t N, typename CA, typename CB, typename CC>
  // void eval_load(const Gemm<CA, CB, CC> & c, MatrixView<M, N, ValueType> & target);

  // template <bool ALLOW_C_ALIAS = true, size_t M, size_t N>
  // bool conflicts_with(const MatrixView<M, N, ValueType> & target) const;

  // template <bool ALLOW_C_ALIAS, size_t M, size_t N>
  // static bool conflicts_with(const Empty &, const MatrixView<M, N, ValueType> & target);

  // template <bool ALLOW_C_ALIAS, size_t M, size_t N, size_t R, size_t S>
  // static bool conflicts_with(
  //   const MatrixView<R, S, ValueType> & mat, const MatrixView<M, N, ValueType> & target);

  // template <bool ALLOW_C_ALIAS, size_t M, size_t N, typename CA, typename CB, typename CC>
  // static bool conflicts_with(
  //   const Gemm<CA, CB, CC> & expr, const MatrixView<M, N, ValueType> & target);

  // template <size_t M, size_t N, typename AA, typename BB>
  // void eval_compute(const AA & a, const BB & b, MatrixView<M, N, ValueType> & target) const;

  void eval_to(ValueType * target);

  A a_;
  B b_;
  C c_;
  ValueType alpha_;
  ValueType beta_;
};

// template <typename Expr>
// class GemmCptOpr;

// template <size_t M, size_t N, typename T>
// class GemmCptOpr<MatrixView<M, N, T>>
// {
//   using Expr = MatrixView<M, N, T>;
//   static constexpr size_t ROWS = Expr::ROWS;
//   static constexpr size_t COLS = Expr::COLS;

// public:
//   explicit GemmCptOpr(const Expr & expr) : view_(expr) {}
//   const T * data() const { return view_.data(); }
//   bool is_row_major() const { return view_.is_row_major(); }

// private:
//   MatrixView<M, N, T> view_;
// };

// template <typename A, typename B, typename C>
// class GemmCptOpr<Gemm<A, B, C>>
// {
//   using Expr = Gemm<A, B, C>;
//   using T = typename Expr::ValueType;
//   static constexpr size_t ROWS = Expr::ROWS;
//   static constexpr size_t COLS = Expr::COLS;

// public:
//   explicit GemmCptOpr(const Expr & expr) { expr.eval_to(buffer_mat_); }
//   const T * data() const { return buffer_mat_.data(); }
//   bool is_row_major() const { return buffer_mat_.is_row_major(); }

// private:
//   Matrix<Expr::ROWS, Expr::COLS, T> buffer_mat_;
// };

}  // namespace vtb

#include "vertebra/gemm.tpp"

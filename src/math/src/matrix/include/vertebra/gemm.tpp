#include "vertebra/gemm.hpp"
#include "vertebra/mat_ops.hpp"

namespace vtb
{

// template <typename A, typename B, typename C>
// template <bool ALLOW_C_ALIAS, size_t M, size_t N>
// bool Gemm<A, B, C>::conflicts_with(const MatrixView<M, N, ValueType> & target) const
// {
//   return conflicts_with<false>(a_, target) || conflicts_with<false>(b_, target) ||
//          conflicts_with<ALLOW_C_ALIAS>(c_, target);
// }

// template <typename A, typename B, typename C>
// template <bool ALLOW_C_ALIAS, size_t M, size_t N>
// bool Gemm<A, B, C>::conflicts_with(const Empty &, const MatrixView<M, N, ValueType> &)
// {
//   return false;
// }

// template <typename A, typename B, typename C>
// template <bool ALLOW_C_ALIAS, size_t M, size_t N, typename CA, typename CB, typename CC>
// bool Gemm<A, B, C>::conflicts_with(
//   const Gemm<CA, CB, CC> & expr, const MatrixView<M, N, ValueType> & target)
// {
//   return expr.template conflicts_with<ALLOW_C_ALIAS>(target);
// }

// template <typename A, typename B, typename C>
// template <bool ALLOW_C_ALIAS, size_t M, size_t N, size_t R, size_t S>
// bool Gemm<A, B, C>::conflicts_with(
//   const MatrixView<R, S, ValueType> & mat, const MatrixView<M, N, ValueType> & target)
// {
//   return !ALLOW_C_ALIAS && mat == target;
// }

// template <typename A, typename B, typename C>
// template <size_t M, size_t N>
// void Gemm<A, B, C>::eval_load(const Empty &, MatrixView<M, N, ValueType> & target)
// {
// }

// template <typename A, typename B, typename C>
// template <size_t M, size_t N>
// void Gemm<A, B, C>::eval_load(
//   const MatrixView<M, N, ValueType> & c, MatrixView<M, N, ValueType> & target)
// {
//   if (c != target) {
//     if (c.same_mem_with(target))
//       target = c;
//     else
//       *target = c;
//   }
// }

// template <typename A, typename B, typename C>
// template <size_t M, size_t N, typename CA, typename CB, typename CC>
// void Gemm<A, B, C>::eval_load(const Gemm<CA, CB, CC> & c, MatrixView<M, N, ValueType> & target)
// {
//   c.eval_to(target);
// }

// template <typename A, typename B, typename C>
// template <size_t M, size_t N, typename AA, typename BB>
// void Gemm<A, B, C>::eval_compute(
//   const AA & a, const BB & b, MatrixView<M, N, ValueType> & target) const
// {
//   GemmCptOpr<BB> opr_b(b);
//   GemmCptOpr<AA> opr_a(a);

//   // mat_gemm<ROWS, COLS, AA::COLS, ValueType>(
//   //   opr_a.data(), opr_b.data(), target.data(), alpha_, HAS_C ? beta_ : ValueType(0),
//   //   opr_a.is_row_major(), opr_b.is_row_major());
// }

// template <typename A, typename B, typename C>
// void Gemm<A, B, C>::eval_to(ValueType * target)
// {
//   eval_load(target);
//   eval_compute(target);
// }

}  // namespace vtb
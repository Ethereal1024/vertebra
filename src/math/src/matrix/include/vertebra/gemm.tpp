#include "vertebra/gemm.hpp"
#include "vertebra/mat_ops.hpp"

namespace vtb
{

template <typename A, typename B, typename C>
template <size_t M, size_t N>
void Gemm<A, B, C>::eval_load(const Empty &, MatrixView<M, N, ValueType> & target)
{
}

template <typename A, typename B, typename C>
template <size_t M, size_t N>
void Gemm<A, B, C>::eval_load(
  const MatrixView<M, N, ValueType> & c, MatrixView<M, N, ValueType> & target)
{
  if (c != target) mat_copy<M * N>(c.data(), target.data());
}

template <typename A, typename B, typename C>
template <size_t M, size_t N, typename CA, typename CB, typename CC>
void Gemm<A, B, C>::eval_load(const Gemm<CA, CB, CC> & c, MatrixView<M, N, ValueType> & target)
{
  c.eval_to(target);
}

template <typename A, typename B, typename C>
template <size_t M, size_t N, typename AA, typename BB>
void Gemm<A, B, C>::eval_compute(
  const AA & a, const BB & b, MatrixView<M, N, ValueType> & target) const
{
  GemmCptOpr<BB> opr_b(b);
  GemmCptOpr<AA> opr_a(a);

  mat_gemm<ROWS, COLS, AA::COLS, ValueType>(
    opr_a.data(), opr_b.data(), target.data(), alpha_, HAS_C ? beta_ : ValueType(0),
    opr_a.is_row_major(), opr_b.is_row_major());
}

template <typename A, typename B, typename C>
void Gemm<A, B, C>::eval_to(ValueType * target)
{
  eval_load(target);
  eval_compute(target);
}

}  // namespace vtb
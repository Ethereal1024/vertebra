#pragma once

#include <type_traits>
#include <utility>

#include "vertebra/mat_binary_op.hpp"
#include "vertebra/mat_expr_base.hpp"

namespace vtb
{

template <typename Op, typename L, typename R>
class MatBinaryExpr : public MatExprBase<MatBinaryExpr<Op, L, R>>
{
public:
  using ValueType = typename L::ValueType;
  using LeftType = L;
  using RightType = R;
  using opType = Op;

  static_assert(
    std::is_same<ValueType, typename R::ValueType>::value, "Matrix value types must match");

  MatBinaryExpr(L lhs, R rhs) : lhs_(std::move(lhs)), rhs_(std::move(rhs)) {}

  const L & lhs() const { return lhs_; }
  const R & rhs() const { return rhs_; }

private:
  L lhs_;
  R rhs_;
};

}  // namespace vtb
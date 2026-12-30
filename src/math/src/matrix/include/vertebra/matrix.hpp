#pragma once

#include <cstddef>

#include "vertebra/data_access.hpp"

namespace vtb
{

template <size_t M, size_t N, typename T>
class Matrix : public MatrixBase<M, N, T, Matrix<M, N, T>, true>
{
  friend class DataAccess<T, Matrix<M, N, T>>;

private:
  T * data_impl() { return data_; }
  const T * data_impl() const { return data_; }

  T data_[M * N];
};

}  // namespace vtb
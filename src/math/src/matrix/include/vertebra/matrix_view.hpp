#pragma once

#include <cstddef>

#include "vertebra/matrix_base.hpp"

namespace vtb
{

template <size_t M, size_t N, typename T, bool RowMajor = true>
class MatrixView : public MatrixBase<M, N, T, MatrixView<M, N, T, RowMajor>, RowMajor>
{
  friend class DataAccess<T, MatrixView<M, N, T, RowMajor>>;

public:
  explicit MatrixView(T * ptr) : data_(ptr) {}

private:
  T * data_impl() { return data_; }
  const T * data_impl() const { return data_; }

  T * data_;
};

}  // namespace vtb
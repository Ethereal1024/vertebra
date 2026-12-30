#pragma once

#include "vertebra/vector_base.hpp"
#include "vertebra/vector_view.hpp"

namespace vtb
{

template <size_t SIZE, typename T>
class VectorRef : public VectorBase<SIZE, T, VectorRef<SIZE, T>>
{
  using Base = VectorBase<SIZE, T, VectorRef<SIZE, T>>;

public:
  using Base::operator=;

  explicit VectorRef(T * data) : data_(data) {}

  VectorRef & operator=(const VectorRef & other)
  {
    return Base::template operator= <VectorRef>(other);
  }

  T * data_impl() { return data_; }
  const T * data_impl() const { return data_; }

private:
  T * data_;
};

}  // namespace vtb
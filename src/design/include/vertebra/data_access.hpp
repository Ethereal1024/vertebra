#pragma once

#include "crtp.hpp"

namespace vtb
{
template <typename T, typename Derived>
class DataAccess : public CrtpBase<Derived, DataAccess<T, Derived>>
{
  using Base = CrtpBase<Derived>;

public:
  using Base::derived;
  using ValueType = T;

  T * data() { return derived().data_impl(); }
  const T * data() const { return derived().data_impl(); }
};
}  // namespace vtb
#pragma once

#include <cstddef>

#include "vertebra/vector.hpp"
#include "vertebra/vector_base.hpp"
#include "vertebra/vector_ref.hpp"
#include "vertebra/vector_view_access.hpp"

namespace vtb
{
template <size_t SIZE, typename T>
class VectorView : public VectorBase<SIZE, T, VectorView<SIZE, T>>, public VectorViewAccess<SIZE, T>
{
  friend class DataAccess<T, VectorView>;

  using Base = VectorBase<SIZE, T, VectorView>;

public:
  using Base::data;

  VectorView(const VectorView &) = default;
  VectorView & operator=(const VectorView &) = default;

  explicit VectorView(T * ptr) : data_ptr_(ptr) {}
  VectorView(Vector<SIZE, T> & vec) : data_ptr_(vec.data()) {}
  VectorRef<SIZE, T> operator*() { return VectorRef<SIZE, T>(data_ptr_); }

protected:
  T * data_impl() { return data_ptr_; }
  const T * data_impl() const { return data_ptr_; }

  T * data_ptr_;
};

template <typename T>
using Vector2View = VectorView<2, T>;

template <typename T>
using Vector3View = VectorView<3, T>;

template <typename T>
using Vector4View = VectorView<4, T>;

using Vector2fView = Vector2View<float>;
using Vector3fView = Vector3View<float>;
using Vector4fView = Vector4View<float>;

using Vector2dView = Vector2View<double>;
using Vector3dView = Vector3View<double>;
using Vector4dView = Vector4View<double>;

using Vector2iView = Vector2View<int>;
using Vector3iView = Vector3View<int>;
using Vector4iView = Vector4View<int>;

}  // namespace vtb
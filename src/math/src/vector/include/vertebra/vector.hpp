#pragma once

#include "vector_base.hpp"
#include "vector_storage.hpp"
#include "vertebra/vector_view.hpp"

namespace vtb {

template <size_t SIZE, typename T>
class Vector : public VectorBase<SIZE, T, Vector<SIZE, T>>,
               public VectorStorage<SIZE, T> {
    using Base = VectorBase<SIZE, T, Vector>;
    using Storage = VectorStorage<SIZE, T>;

public:
    using Base::data;

    T* data_impl();
    const T* data_impl() const;

    Vector() = default;
    Vector(const T* data_ptr);

    template <typename... Args>
    Vector(T first, Args... rest);

    template <typename Other>
    Vector(const VectorBase<SIZE, T, Other>& other);

    template <typename Other>
    Vector& operator=(const VectorBase<SIZE, T, Other>& other);

    static Vector constant(T value);
    static Vector zeros();
    static Vector ones();
    static VectorView<SIZE, T> map(T* ptr);

    template <size_t INDEX>
    static Vector unit();

protected:
    using Storage::data_mem_;
};

template <typename T = float>
using Vector2 = Vector<2, T>;

template <typename T = float>
using Vector3 = Vector<3, T>;

template <typename T = float>
using Vector4 = Vector<4, T>;

using Vector2f = Vector2<float>;
using Vector3f = Vector3<float>;
using Vector4f = Vector4<float>;

using Vector2d = Vector2<double>;
using Vector3d = Vector3<double>;
using Vector4d = Vector4<double>;

using Vector2i = Vector2<int>;
using Vector3i = Vector3<int>;
using Vector4i = Vector4<int>;

}  // namespace vtb

#include "vector.tpp"
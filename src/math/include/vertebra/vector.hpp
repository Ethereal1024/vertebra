#pragma once

#include "vector_base.hpp"
#include "vector_storage.hpp"

namespace vtb {

template <size_t SIZE, typename T>
class Vector : public VectorBase<SIZE, T, Vector<SIZE, T>>, public VectorStorage<SIZE, T> {
    using Base = VectorBase<SIZE, T, Vector>;
    using Storage = VectorStorage<SIZE, T>;

public:
    using Base::data;

    T* data_impl();
    const T* data_impl() const;

    Vector() = default;
    Vector(const T* data_ptr);

    template<typename... Args>
    Vector(T first, Args... rest);
    
    template <typename Other>
    Vector(const VectorBase<SIZE, T, Other>& other);

    template <typename Other>
    Vector& operator=(const VectorBase<SIZE, T, Other>& other);

    static Vector constant(T value);
    static Vector zeros();
    static Vector ones();

    template <size_t INDEX>
    static Vector unit();

protected:
    using Storage::data_mem_;
};

}  // namespace vtb
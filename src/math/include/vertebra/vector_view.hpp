#pragma once

#include <cstddef>

template <size_t SIZE, typename T>
class VectorView : public VectorBase<SIZE, T, VectorView<SIZE, T>> {
    using Base = VectorBase<SIZE, T, VectorView>;

public:
    using Base::data;

    explicit VectorView(T* ptr) : data_ptr_(ptr) {}
    T* data_impl() { return data_ptr_; }
    const T* data_impl() const { return data_ptr_; }

protected:
    T* data_ptr_;
};

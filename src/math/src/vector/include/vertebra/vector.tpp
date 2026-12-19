#include <algorithm>

#include "vertebra/vector.hpp"

namespace vtb {

template <size_t SIZE, typename T>
T* Vector<SIZE, T>::data_impl() {
    return data_mem_;
}

template <size_t SIZE, typename T>
const T* Vector<SIZE, T>::data_impl() const {
    return data_mem_;
}

template <size_t SIZE, typename T>
Vector<SIZE, T>::Vector(const T* data_ptr) {
    vec_copy<SIZE>(data_ptr, data());
}

template <size_t SIZE, typename T>
template <typename Other>
Vector<SIZE, T>::Vector(const VectorBase<SIZE, T, Other>& other) {
    vec_copy<SIZE>(other.data(), data());
}

template <size_t SIZE, typename T>
template <typename Other>
Vector<SIZE, T>& Vector<SIZE, T>::operator=(
    const VectorBase<SIZE, T, Other>& other) {
    vec_copy<SIZE>(other.data(), data());
}

template <size_t SIZE, typename T>
template <typename... Args>
Vector<SIZE, T>::Vector(T first, Args... rest)
    : Storage(first, rest...) {
    static_assert(sizeof...(Args) + 1 == SIZE,
                  "Wrong number of vector elements");
}

template <size_t SIZE, typename T>
Vector<SIZE, T> Vector<SIZE, T>::constant(T value) {
    Vector<SIZE, T> result;
    vec_fill<SIZE>(result.data(), value);
    return result;
}

template <size_t SIZE, typename T>
Vector<SIZE, T> Vector<SIZE, T>::zeros() {
    return constant(0);
}

template <size_t SIZE, typename T>
Vector<SIZE, T> Vector<SIZE, T>::ones() {
    return constant(1);
}

template <size_t SIZE, typename T>
VectorView<SIZE, T> Vector<SIZE, T>::map(T* ptr) {
    return VectorView<SIZE, T>(ptr);
}

template <size_t SIZE, typename T>
template <size_t INDEX>
Vector<SIZE, T> Vector<SIZE, T>::unit() {
    Vector<SIZE, T> z = zeros();
    z.data()[INDEX] = 1;
    return z;
}

}  // namespace vtb

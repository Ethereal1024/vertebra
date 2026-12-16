#include <algorithm>

#include "vertebra/vector.hpp"

namespace vtb {

template <size_t SIZE, typename T>
Vector<SIZE, T>::Vector(const T* data_ptr) {
    std::copy(data_ptr, SIZE, data());
}

template <size_t SIZE, typename T>
template <typename Other>
Vector<SIZE, T>::Vector(const VectorBase<SIZE, T, Other>& other) {
    std::copy(other.data(), SIZE, data());
}

template <size_t SIZE, typename T>
template <typename... Args>
Vector<SIZE, T>::Vector(T first, Args... rest)
    : data_mem_{first, static_cast<T>(rest)...} {
    static_assert(sizeof...(Args) + 1 == SIZE,
                  "Wrong number of vector elements");
}

template <size_t SIZE, typename T>
T* Vector<SIZE, T>::data_impl() {
    return data_mem_;
}

template <size_t SIZE, typename T>
const T* Vector<SIZE, T>::data_impl() const {
    return data_mem_;
}
}  // namespace vtb

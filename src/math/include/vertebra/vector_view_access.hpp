#pragma once

#include <cstddef>

namespace vtb {

template <typename T>
struct Coordinates2 {
    T& x;
    T& y;

    const Coordinates2* operator->() const { return this; }
};

template <typename T>
struct Coordinates3 {
    T& x;
    T& y;
    T& z;

    const Coordinates3* operator->() const { return this; }
};

template <typename T>
struct Coordinates4 {
    T& x;
    T& y;
    T& z;
    T& w;

    const Coordinates4* operator->() const { return this; }
};

template <size_t SIZE, typename T>
class VectorView;

template <size_t SIZE, typename T>
class VectorViewAccess {};

template <typename T>
class VectorViewAccess<2, T> {
public:
    Coordinates3<T> operator->() {
        T* ptr = static_cast<VectorView<2, T>&>(*this).data();
        return {ptr[0], ptr[1]};
    }

    Coordinates3<const T> operator->() const {
        const T* ptr = static_cast<const VectorView<2, T>&>(*this).data();
        return {ptr[0], ptr[1]};
    }
};

template <typename T>
class VectorViewAccess<3, T> {
public:
    Coordinates3<T> operator->() {
        T* ptr = static_cast<VectorView<3, T>&>(*this).data();
        return {ptr[0], ptr[1], ptr[2]};
    }

    Coordinates3<const T> operator->() const {
        const T* ptr = static_cast<const VectorView<3, T>&>(*this).data();
        return {ptr[0], ptr[1], ptr[2]};
    }
};

template <typename T>
class VectorViewAccess<4, T> {
public:
    Coordinates3<T> operator->() {
        T* ptr = static_cast<VectorView<4, T>&>(*this).data();
        return {ptr[0], ptr[1], ptr[2], ptr[3]};
    }

    Coordinates3<const T> operator->() const {
        const T* ptr = static_cast<const VectorView<4, T>&>(*this).data();
        return {ptr[0], ptr[1], ptr[2], ptr[3]};
    }
};

}  // namespace vtb

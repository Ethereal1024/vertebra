#pragma once

#include <cstddef>

#include "vertebra/data_access.hpp"
#include "vertebra/vec_ops.hpp"

namespace vtb {

template <size_t SIZE, typename T>
class Vector;

template <size_t SIZE, typename T, typename Derived>
class VectorBase;

template <size_t SIZE, typename T, typename Derived>
class VectorGeometry : public DataAccess<T, Derived> {};

template <typename T, typename Derived>
class VectorGeometry<2, T, Derived> : public DataAccess<T, Derived> {
    using Access = DataAccess<T, Derived>;

public:
    using Access::data;
    using Access::derived;

    template <typename Lhs, typename Rhs>
    static T cross(const VectorBase<2, T, Lhs>& a,
                   const VectorBase<2, T, Rhs>& b) {
        return vec_cross_2d(a.data(), b.data());
    }

    template <typename Other>
    T cross(const VectorBase<2, T, Other>& o) const {
        return vec_cross_2d(data(), o.data());
    }

    static Vector<2, T> rotate(const VectorBase<2, T, Derived>& a, T angle) {
        Vector<2, T> v;
        vec_rotate_2d(a.data(), angle, v.data());
        return v;
    }

    Vector<2, T> rotate(T angle) {
        Vector<2, T> v;
        vec_rotate_2d(data(), angle, v.data());
        return v;
    }

    T& coord_x() { return data()[0]; }
    T& coord_y() { return data()[1]; }
};

template <typename T, typename Derived>
class VectorGeometry<3, T, Derived> : public DataAccess<T, Derived> {
    using Access = DataAccess<T, Derived>;

public:
    using Access::data;
    using Access::derived;

    template <typename Lhs, typename Rhs>
    static Vector<3, T> cross(const VectorBase<3, T, Lhs>& a,
                              const VectorBase<3, T, Rhs>& b) {
        Vector<3, T> v;
        vec_cross(a.data(), b.data(), v.data());
        return v;
    }

    template <typename Other>
    Vector<3, T> cross(const VectorBase<3, T, Other>& o) const {
        Vector<3, T> v;
        vec_cross(data(), o.data(), v.data());
        return v;
    }

    T& coord_x() { return data()[0]; }
    T& coord_y() { return data()[1]; }
    T& coord_z() { return data()[2]; }
};

template <typename T, typename Derived>
class VectorGeometry<4, T, Derived> : public DataAccess<T, Derived> {
    using Access = DataAccess<T, Derived>;

public:
    using Access::data;
    using Access::derived;

    T& coord_x() { return data()[0]; }
    T& coord_y() { return data()[1]; }
    T& coord_z() { return data()[2]; }
    T& coord_w() { return data()[3]; }
};


}  // namespace vtb
#pragma once

#include <cstddef>

#include "vertebra/data_access.hpp"
#include "vertebra/vec_cal.hpp"

namespace vtb {

template <size_t SIZE, typename T>
class Vector;

template <size_t SIZE, typename T, typename Derived>
class VectorBase;

template <size_t SIZE, typename T, typename Derived>
class VectorGeometry : public DataAccess<T, Derived> {};

template <typename T, typename Derived>
class VectorGeometry<3, T, Derived> : public DataAccess<T, Derived> {
    using Access = DataAccess<T, Derived>;

public:
    using Access::data;
    using Access::derived;

    template <typename Lhs, typename Rhs>
    Vector<3, T> cross(const VectorBase<3, T, Lhs>& a,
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
};

}  // namespace vtb
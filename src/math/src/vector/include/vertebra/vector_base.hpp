#pragma once

#include <algorithm>
#include <array>
#include <cstddef>
#include <initializer_list>
#include <string>

#include "vertebra/defs.hpp"
#include "vertebra/scalar_ops.hpp"
#include "vertebra/vector_geometry.hpp"

namespace vtb {

template <size_t SIZE, typename T, typename Derived>
class VectorBase : public VectorGeometry<SIZE, T, Derived> {
    using VecGeo = VectorGeometry<SIZE, T, Derived>;

public:
    using VecGeo::data;
    using VecGeo::derived;

    T& operator[](size_t index);
    const T& operator[](size_t index) const;

    template <typename Lhs, typename Rhs, typename F>
    static Vector<SIZE, T> apply_element_wise(const VectorBase<SIZE, T, Lhs>& a,
                                              const VectorBase<SIZE, T, Rhs>& b,
                                              F fn);
    template <typename F>
    static Vector<SIZE, T> apply_element_wise(const VectorBase& a, T s, F fn);
    template <typename F>
    static Vector<SIZE, T> apply_element_wise(const VectorBase& a, F fn);

    template <typename Other>
    Vector<SIZE, T> operator+(const VectorBase<SIZE, T, Other>& o) const;
    template <typename Other>
    Vector<SIZE, T> operator-(const VectorBase<SIZE, T, Other>& o) const;
    template <typename Other>
    Vector<SIZE, T> operator*(const VectorBase<SIZE, T, Other>& o) const;
    template <typename Other>
    Vector<SIZE, T> operator/(const VectorBase<SIZE, T, Other>& o) const;
    template <typename Other>
    Vector<SIZE, T> operator&(const VectorBase<SIZE, T, Other>& o) const;
    template <typename Other>
    Vector<SIZE, T> operator|(const VectorBase<SIZE, T, Other>& o) const;
    template <typename Other>
    Vector<SIZE, T> operator^(const VectorBase<SIZE, T, Other>& o) const;

    Vector<SIZE, T> operator+(T s) const;
    Vector<SIZE, T> operator-(T s) const;
    Vector<SIZE, T> operator*(T s) const;
    Vector<SIZE, T> operator/(T s) const;
    Vector<SIZE, T> operator&(T s) const;
    Vector<SIZE, T> operator|(T s) const;
    Vector<SIZE, T> operator^(T s) const;

    Vector<SIZE, T> abs() const;
    Vector<SIZE, T> clamped(T lo, T hi) const;
    Vector<SIZE, T> normalized() const;
    Vector<SIZE, T> max_limited(T hi) const;
    Vector<SIZE, T> min_limited(T lo) const;

    template <typename Other>
    Vector<SIZE, T> lerped_with(const VectorBase<SIZE, T, Other>& o, T t) const;

    T sum() const;
    T max_element() const;
    T min_element() const;
    T mean() const;
    T squared_norm() const;
    T norm() const;

    template <typename Lhs, typename Rhs>
    static T dot(const VectorBase<SIZE, T, Lhs>& a,
                 const VectorBase<SIZE, T, Rhs>& b);
    template <typename Lhs, typename Rhs>
    static T distance(const VectorBase<SIZE, T, Lhs>& a,
                      const VectorBase<SIZE, T, Rhs>& b);
    template <typename Lhs, typename Rhs>
    static T angle(const VectorBase<SIZE, T, Lhs>& a,
                   const VectorBase<SIZE, T, Rhs>& b);
    template <typename Lhs, typename Rhs>
    static bool equal(const VectorBase<SIZE, T, Lhs>& a,
                      const VectorBase<SIZE, T, Rhs>& b);
    template <typename Lhs, typename Rhs>
    static Vector<SIZE, T> lerp(const VectorBase<SIZE, T, Lhs>& a,
                                const VectorBase<SIZE, T, Rhs>& b, T t);
    template <typename Lhs, typename Rhs>
    static Vector<SIZE, T> project(const VectorBase<SIZE, T, Lhs>& a,
                                   const VectorBase<SIZE, T, Rhs>& b);
    template <typename Lhs, typename Rhs>
    static void copy(const VectorBase<SIZE, T, Lhs>& a,
                     VectorBase<SIZE, T, Rhs>& b);
    template <typename Other>
    static Vector<SIZE, T> copy_from(const VectorBase<SIZE, T, Other>& o);

    template <typename Other>
    T dot(const VectorBase<SIZE, T, Other>& o) const;
    template <typename Other>
    T distance_to(const VectorBase<SIZE, T, Other>& o) const;
    template <typename Other>
    T angle_with(const VectorBase<SIZE, T, Other>& o) const;
    template <typename Other>
    Vector<SIZE, T> lerp_with(const VectorBase<SIZE, T, Other>& o, T t) const;
    template <typename Other>
    Vector<SIZE, T> project_to(const VectorBase<SIZE, T, Other>& o) const;

    template <typename Other>
    bool equal_to(const VectorBase<SIZE, T, Other>& o) const;
    template <typename Other>
    bool operator==(const VectorBase<SIZE, T, Other>& o) const;

    std::string to_string(int precision = 6) const;

    template <typename Other>
    VectorBase& operator+=(const VectorBase<SIZE, T, Other>& o);
    template <typename Other>
    VectorBase& operator-=(const VectorBase<SIZE, T, Other>& o);
    template <typename Other>
    VectorBase& operator*=(const VectorBase<SIZE, T, Other>& o);
    template <typename Other>
    VectorBase& operator/=(const VectorBase<SIZE, T, Other>& o);
    template <typename Other>
    VectorBase& operator&=(const VectorBase<SIZE, T, Other>& o);
    template <typename Other>
    VectorBase& operator|=(const VectorBase<SIZE, T, Other>& o);
    template <typename Other>
    VectorBase& operator^=(const VectorBase<SIZE, T, Other>& o);

    VectorBase& operator+=(T s);
    VectorBase& operator-=(T s);
    VectorBase& operator*=(T s);
    VectorBase& operator/=(T s);
    VectorBase& operator&=(T s);
    VectorBase& operator|=(T s);
    VectorBase& operator^=(T s);

    template <typename Other>
    VectorBase& copy_from(const VectorBase<SIZE, T, Other>& o);

    VectorBase& clamp(T lo, T hi);
    VectorBase& abs_inplace();
    VectorBase& normalize();
    VectorBase& max_limit(T hi);
    VectorBase& min_limit(T lo);

    template <typename Other>
    VectorBase& mix_with(const VectorBase<SIZE, T, Other>& o, T t);

protected:
    VectorBase() = default;
    VectorBase(const VectorBase&) = default;
    VectorBase(VectorBase&&) = default;

    VectorBase& operator=(const VectorBase&) = default;
    VectorBase& operator=(VectorBase&&) = default;

    ~VectorBase() = default;
};

template <size_t SIZE, typename T, typename Derived>
std::string to_string(const VectorBase<SIZE, T, Derived>& a, int precision = 6);

template <size_t SIZE, typename T, typename Derived>
Vector<SIZE, T> operator*(T s, const VectorBase<SIZE, T, Derived>& a);

template <size_t SIZE, typename T, typename Derived>
std::ostream& operator<<(std::ostream& os,
                         const VectorBase<SIZE, T, Derived>& v);

}  // namespace vtb

#include "vertebra/vector_base.tpp"
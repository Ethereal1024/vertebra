#pragma once

#include <algorithm>
#include <array>
#include <cstddef>
#include <initializer_list>
#include <string>

#include "vertebra/defs.hpp"
#include "vertebra/math.hpp"

namespace vtb {

template <size_t SIZE, typename T>
class VectorView;

template <size_t SIZE, typename T>
class Vector;

template <size_t SIZE, typename T>
class VectorView {
public:
    explicit VectorView(const T& value);
    explicit VectorView(T* data_ptr);

    T* data();
    T& operator[](size_t index);
    const T& operator[](size_t index) const;

    static Vector<SIZE, T> apply_element_wise(const VectorView<SIZE, T>& a,
                                              const VectorView<SIZE, T>& b,
                                              T (*fn)(T, T));
    static Vector<SIZE, T> apply_element_wise(const VectorView<SIZE, T>& a, T s,
                                              T (*fn)(T, T));
    static Vector<SIZE, T> apply_element_wise(const VectorView<SIZE, T>& a,
                                              T (*fn)(T));

    Vector<SIZE, T> operator+(const VectorView<SIZE, T>& o) const;
    Vector<SIZE, T> operator-(const VectorView<SIZE, T>& o) const;
    Vector<SIZE, T> operator*(const VectorView<SIZE, T>& o) const;
    Vector<SIZE, T> operator/(const VectorView<SIZE, T>& o) const;
    Vector<SIZE, T> operator&(const VectorView<SIZE, T>& o) const;
    Vector<SIZE, T> operator|(const VectorView<SIZE, T>& o) const;
    Vector<SIZE, T> operator^(const VectorView<SIZE, T>& o) const;

    Vector<SIZE, T> operator+(T s) const;
    Vector<SIZE, T> operator-(T s) const;
    Vector<SIZE, T> operator*(T s) const;
    Vector<SIZE, T> operator/(T s) const;
    Vector<SIZE, T> operator&(T s) const;
    Vector<SIZE, T> operator|(T s) const;
    Vector<SIZE, T> operator^(T s) const;

    Vector<SIZE, T> abs() const;
    Vector<SIZE, T> clamped(T lo, T hi) const;
    Vector<SIZE, T> lerped_with(const VectorView<SIZE, T>& o, T t) const;
    Vector<SIZE, T> normalized() const;
    Vector<SIZE, T> max_limited(T hi) const;
    Vector<SIZE, T> min_limited(T lo) const;

    T sum() const;
    T max_element() const;
    T min_element() const;
    T mean() const;
    T sqared_norm() const;
    T norm() const;

    static T dot(const VectorView<SIZE, T>& a, const VectorView<SIZE, T>& b);
    static T distance(const VectorView<SIZE, T>& a,
                      const VectorView<SIZE, T>& b);
    static T angle(const VectorView<SIZE, T>& a, const VectorView<SIZE, T>& b);
    static bool equal(const VectorView<SIZE, T>& a,
                      const VectorView<SIZE, T>& b);
    static Vector<SIZE, T> lerp(const VectorView<SIZE, T>& a,
                                const VectorView<SIZE, T>& b, T t);
    static Vector<SIZE, T> project(const VectorView<SIZE, T>& a,
                                   const VectorView<SIZE, T>& b);

    T dot(const VectorView<SIZE, T>& o) const;
    T distance_to(const VectorView<SIZE, T>& o) const;
    T angle_with(const VectorView<SIZE, T>& o) const;
    Vector<SIZE, T> lerp_with(const VectorView<SIZE, T>& o, T t) const;
    Vector<SIZE, T> project_to(const VectorView<SIZE, T>& o) const;

    bool equal_to(const VectorView<SIZE, T>& o) const;
    bool operator==(const VectorView<SIZE, T>& o) const;

    static std::string to_string(const VectorView<SIZE, T>& a);
    std::string to_string() const;

protected:
    T* data_;
};

template <size_t SIZE, typename T>
class Vector : public VectorView<SIZE, T> {
public:
    Vector() = default;
    Vector(const T* data_ptr);
    Vector(const Vector& other);
    Vector(const VectorView<SIZE, T>& view);

    Vector<SIZE, T>& operator=(const Vector& other);
    Vector<SIZE, T>& operator=(const VectorView<SIZE, T>& view);

    static Vector<SIZE, T> zero();
    static Vector<SIZE, T> ones();
    static Vector<SIZE, T> constant(T value);

    template<size_t INDEX>
    static Vector<SIZE, T> unit();
    
    Vector<SIZE, T>& operator+=(const VectorView<SIZE, T>& o);
    Vector<SIZE, T>& operator-=(const VectorView<SIZE, T>& o);
    Vector<SIZE, T>& operator*=(const VectorView<SIZE, T>& o);
    Vector<SIZE, T>& operator/=(const VectorView<SIZE, T>& o);
    Vector<SIZE, T>& operator&=(const VectorView<SIZE, T>& o);
    Vector<SIZE, T>& operator|=(const VectorView<SIZE, T>& o);
    Vector<SIZE, T>& operator^=(const VectorView<SIZE, T>& o);

    Vector<SIZE, T>& operator+=(T s);
    Vector<SIZE, T>& operator-=(T s);
    Vector<SIZE, T>& operator*=(T s);
    Vector<SIZE, T>& operator/=(T s);
    Vector<SIZE, T>& operator&=(T s);
    Vector<SIZE, T>& operator|=(T s);
    Vector<SIZE, T>& operator^=(T s);

    Vector<SIZE, T>& clamp(T lo, T hi);
    Vector<SIZE, T>& mix_with(const VectorView<SIZE, T>& o, T t);
    Vector<SIZE, T>& abs_inplace();
    Vector<SIZE, T>& normalize();
    Vector<SIZE, T>& max_limit(T hi);
    Vector<SIZE, T>& min_limit(T lo);

protected:
    T data_mem_[SIZE];
};

}  // namespace vtb

#include "vertebra/vector.tpp"
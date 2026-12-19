#include <iomanip>
#include <sstream>

#include "vertebra/vec_ops.hpp"
#include "vertebra/vector_base.hpp"

namespace vtb {

template <size_t SIZE, typename T, typename Derived>
T& VectorBase<SIZE, T, Derived>::operator[](size_t index) {
    return data()[index];
}

template <size_t SIZE, typename T, typename Derived>
const T& VectorBase<SIZE, T, Derived>::operator[](size_t index) const {
    return data()[index];
}

template <size_t SIZE, typename T, typename Derived>
template <typename Lhs, typename Rhs, typename F>
Vector<SIZE, T> VectorBase<SIZE, T, Derived>::apply_element_wise(
    const VectorBase<SIZE, T, Lhs>& a, const VectorBase<SIZE, T, Rhs>& b,
    F fn) {
    Vector<SIZE, T> v;
    vtb::apply_element_wise<SIZE>(a.data(), b.data(), v.data(), SIZE, fn);
    return v;
}

template <size_t SIZE, typename T, typename Derived>
template <typename F>
Vector<SIZE, T> VectorBase<SIZE, T, Derived>::apply_element_wise(
    const VectorBase& a, T s, F fn) {
    Vector<SIZE, T> v;
    vtb::apply_element_wise<SIZE>(a.data(), s, v.data(), SIZE, fn);
    return v;
}

template <size_t SIZE, typename T, typename Derived>
template <typename F>
Vector<SIZE, T> VectorBase<SIZE, T, Derived>::apply_element_wise(
    const VectorBase<SIZE, T, Derived>& a, F fn) {
    Vector<SIZE, T> v;
    vtb::apply_element_wise<SIZE>(a.data(), v.data(), SIZE, fn);
    return v;
}

template <size_t SIZE, typename T, typename Derived>
template <typename Other>
Vector<SIZE, T> VectorBase<SIZE, T, Derived>::operator+(
    const VectorBase<SIZE, T, Other>& o) const {
    Vector<SIZE, T> v;
    vec_add<SIZE>(data(), o.data(), v.data());
    return v;
}

template <size_t SIZE, typename T, typename Derived>
template <typename Other>
Vector<SIZE, T> VectorBase<SIZE, T, Derived>::operator-(
    const VectorBase<SIZE, T, Other>& o) const {
    Vector<SIZE, T> v;
    vec_sub<SIZE>(data(), o.data(), v.data());
    return v;
}

template <size_t SIZE, typename T, typename Derived>
template <typename Other>
Vector<SIZE, T> VectorBase<SIZE, T, Derived>::operator*(
    const VectorBase<SIZE, T, Other>& o) const {
    Vector<SIZE, T> v;
    vec_mul<SIZE>(data(), o.data(), v.data());
    return v;
}

template <size_t SIZE, typename T, typename Derived>
template <typename Other>
Vector<SIZE, T> VectorBase<SIZE, T, Derived>::operator/(
    const VectorBase<SIZE, T, Other>& o) const {
    Vector<SIZE, T> v;
    vec_div<SIZE>(data(), o.data(), v.data());
    return v;
}

template <size_t SIZE, typename T, typename Derived>
template <typename Other>
Vector<SIZE, T> VectorBase<SIZE, T, Derived>::operator&(
    const VectorBase<SIZE, T, Other>& o) const {
    Vector<SIZE, T> v;
    vec_and<SIZE>(data(), o.data(), v.data());
    return v;
}

template <size_t SIZE, typename T, typename Derived>
template <typename Other>
Vector<SIZE, T> VectorBase<SIZE, T, Derived>::operator|(
    const VectorBase<SIZE, T, Other>& o) const {
    Vector<SIZE, T> v;
    vec_or<SIZE>(data(), o.data(), v.data());
    return v;
}

template <size_t SIZE, typename T, typename Derived>
template <typename Other>
Vector<SIZE, T> VectorBase<SIZE, T, Derived>::operator^(
    const VectorBase<SIZE, T, Other>& o) const {
    Vector<SIZE, T> v;
    vec_xor<SIZE>(data(), o.data(), v.data());
    return v;
}

template <size_t SIZE, typename T, typename Derived>
Vector<SIZE, T> VectorBase<SIZE, T, Derived>::operator+(T s) const {
    Vector<SIZE, T> v;
    vec_add<SIZE>(data(), s, v.data());
    return v;
}

template <size_t SIZE, typename T, typename Derived>
Vector<SIZE, T> VectorBase<SIZE, T, Derived>::operator-(T s) const {
    Vector<SIZE, T> v;
    vec_sub<SIZE>(data(), s, v.data());
    return v;
}

template <size_t SIZE, typename T, typename Derived>
Vector<SIZE, T> VectorBase<SIZE, T, Derived>::operator*(T s) const {
    Vector<SIZE, T> v;
    vec_mul<SIZE>(data(), s, v.data());
    return v;
}

template <size_t SIZE, typename T, typename Derived>
Vector<SIZE, T> VectorBase<SIZE, T, Derived>::operator/(T s) const {
    Vector<SIZE, T> v;
    vec_div<SIZE>(data(), s, v.data());
    return v;
}

template <size_t SIZE, typename T, typename Derived>
Vector<SIZE, T> VectorBase<SIZE, T, Derived>::operator&(T s) const {
    Vector<SIZE, T> v;
    vec_and<SIZE>(data(), s, v.data());
    return v;
}

template <size_t SIZE, typename T, typename Derived>
Vector<SIZE, T> VectorBase<SIZE, T, Derived>::operator|(T s) const {
    Vector<SIZE, T> v;
    vec_or<SIZE>(data(), s, v.data());
    return v;
}

template <size_t SIZE, typename T, typename Derived>
Vector<SIZE, T> VectorBase<SIZE, T, Derived>::operator^(T s) const {
    Vector<SIZE, T> v;
    vec_xor<SIZE>(data(), s, v.data());
    return v;
}

template <size_t SIZE, typename T, typename Derived>
Vector<SIZE, T> VectorBase<SIZE, T, Derived>::abs() const {
    Vector<SIZE, T> v;
    vec_abs<SIZE>(data(), v.data());
    return v;
}

template <size_t SIZE, typename T, typename Derived>
Vector<SIZE, T> VectorBase<SIZE, T, Derived>::clamped(T lo, T hi) const {
    Vector<SIZE, T> v;
    vec_clamp<SIZE>(data(), v.data(), lo, hi);
    return v;
}

template <size_t SIZE, typename T, typename Derived>
template <typename Other>
Vector<SIZE, T> VectorBase<SIZE, T, Derived>::lerped_with(
    const VectorBase<SIZE, T, Other>& o, T t) const {
    Vector<SIZE, T> v;
    vec_lerp<SIZE>(data(), o.data(), v.data(), t);
    return v;
}

template <size_t SIZE, typename T, typename Derived>
Vector<SIZE, T> VectorBase<SIZE, T, Derived>::normalized() const {
    return (*this / this->norm());
}

template <size_t SIZE, typename T, typename Derived>
Vector<SIZE, T> VectorBase<SIZE, T, Derived>::max_limited(T hi) const {
    Vector<SIZE, T> v;
    vec_max<SIZE>(data(), hi, v.data());
    return v;
}

template <size_t SIZE, typename T, typename Derived>
Vector<SIZE, T> VectorBase<SIZE, T, Derived>::min_limited(T lo) const {
    Vector<SIZE, T> v;
    vec_min<SIZE>(data(), lo, v.data());
    return v;
}

template <size_t SIZE, typename T, typename Derived>
T VectorBase<SIZE, T, Derived>::sum() const {
    return vec_sum<SIZE>(data());
}

template <size_t SIZE, typename T, typename Derived>
T VectorBase<SIZE, T, Derived>::max_element() const {
    return vec_max_elem<SIZE>(data());
}

template <size_t SIZE, typename T, typename Derived>
T VectorBase<SIZE, T, Derived>::min_element() const {
    return vec_min_elem<SIZE>(data());
}

template <size_t SIZE, typename T, typename Derived>
T VectorBase<SIZE, T, Derived>::mean() const {
    return vec_mean<SIZE>(data());
}

template <size_t SIZE, typename T, typename Derived>
T VectorBase<SIZE, T, Derived>::squared_norm() const {
    return vec_sqr_norm<SIZE>(data());
}

template <size_t SIZE, typename T, typename Derived>
T VectorBase<SIZE, T, Derived>::norm() const {
    return vec_norm<SIZE>(data());
}

template <size_t SIZE, typename T, typename Derived>
template <typename Lhs, typename Rhs>
T VectorBase<SIZE, T, Derived>::dot(const VectorBase<SIZE, T, Lhs>& a,
                                    const VectorBase<SIZE, T, Rhs>& b) {
    return vec_dot<SIZE>(a.data(), b.data());
}

template <size_t SIZE, typename T, typename Derived>
template <typename Lhs, typename Rhs>
T VectorBase<SIZE, T, Derived>::distance(const VectorBase<SIZE, T, Lhs>& a,
                                         const VectorBase<SIZE, T, Rhs>& b) {
    return vec_eclidist<SIZE>(a.data(), b.data());
}

template <size_t SIZE, typename T, typename Derived>
template <typename Lhs, typename Rhs>
T VectorBase<SIZE, T, Derived>::angle(const VectorBase<SIZE, T, Lhs>& a,
                                      const VectorBase<SIZE, T, Rhs>& b) {
    return acos(dot(a, b) / (a.norm() * b.norm()));
}

template <size_t SIZE, typename T, typename Derived>
template <typename Lhs, typename Rhs>
bool VectorBase<SIZE, T, Derived>::equal(const VectorBase<SIZE, T, Lhs>& a,
                                         const VectorBase<SIZE, T, Rhs>& b) {
    return vec_equal<SIZE>(a.data(), b.data());
}

template <size_t SIZE, typename T, typename Derived>
template <typename Lhs, typename Rhs>
Vector<SIZE, T> VectorBase<SIZE, T, Derived>::lerp(
    const VectorBase<SIZE, T, Lhs>& a, const VectorBase<SIZE, T, Rhs>& b, T t) {
    return a.lerped_with(b, t);
}

template <size_t SIZE, typename T, typename Derived>
template <typename Lhs, typename Rhs>
Vector<SIZE, T> VectorBase<SIZE, T, Derived>::project(
    const VectorBase<SIZE, T, Lhs>& a, const VectorBase<SIZE, T, Rhs>& b) {
    return b * (a.dot(b) / b.dot(b));
}

template <size_t SIZE, typename T, typename Derived>
template <typename Lhs, typename Rhs>
void VectorBase<SIZE, T, Derived>::copy(const VectorBase<SIZE, T, Lhs>& a,
                                        VectorBase<SIZE, T, Rhs>& b) {
    vec_copy<SIZE>(a.data(), b.data());
}

template <size_t SIZE, typename T, typename Derived>
template <typename Other>
Vector<SIZE, T> VectorBase<SIZE, T, Derived>::copy_from(
    const VectorBase<SIZE, T, Other>& o) {
    Vector<SIZE, T> v;
    vec_copy<SIZE>(o.data(), v.data());
    return v;
}

template <size_t SIZE, typename T, typename Derived>
template <typename Other>
T VectorBase<SIZE, T, Derived>::dot(const VectorBase<SIZE, T, Other>& o) const {
    return dot(*this, o);
}

template <size_t SIZE, typename T, typename Derived>
template <typename Other>
T VectorBase<SIZE, T, Derived>::distance_to(
    const VectorBase<SIZE, T, Other>& o) const {
    return distance(*this, o);
}

template <size_t SIZE, typename T, typename Derived>
template <typename Other>
T VectorBase<SIZE, T, Derived>::angle_with(
    const VectorBase<SIZE, T, Other>& o) const {
    return angle(*this, o);
}

template <size_t SIZE, typename T, typename Derived>
template <typename Other>
Vector<SIZE, T> VectorBase<SIZE, T, Derived>::lerp_with(
    const VectorBase<SIZE, T, Other>& o, T t) const {
    return lerp(*this, o);
}

template <size_t SIZE, typename T, typename Derived>
template <typename Other>
Vector<SIZE, T> VectorBase<SIZE, T, Derived>::project_to(
    const VectorBase<SIZE, T, Other>& o) const {
    return project(*this, o);
}

template <size_t SIZE, typename T, typename Derived>
template <typename Other>
bool VectorBase<SIZE, T, Derived>::equal_to(
    const VectorBase<SIZE, T, Other>& o) const {
    return equal(*this, o);
}

template <size_t SIZE, typename T, typename Derived>
template <typename Other>
bool VectorBase<SIZE, T, Derived>::operator==(
    const VectorBase<SIZE, T, Other>& o) const {
    return equal(*this, o);
}

template <size_t SIZE, typename T, typename Derived>
std::string to_string(const VectorBase<SIZE, T, Derived>& a, int precision) {
    std::ostringstream oss;
    oss << std::fixed << std::setprecision(precision);
    oss << a;
    return oss.str();
}

template <size_t SIZE, typename T, typename Derived>
std::string VectorBase<SIZE, T, Derived>::to_string(int precision) const {
    return vtb::to_string<SIZE>(*this, precision);
}

template <size_t SIZE, typename T, typename Derived>
template <typename Other>
VectorBase<SIZE, T, Derived>& VectorBase<SIZE, T, Derived>::operator+=(
    const VectorBase<SIZE, T, Other>& o) {
    vec_add<SIZE>(data(), o.data(), data());
    return *this;
}

template <size_t SIZE, typename T, typename Derived>
template <typename Other>
VectorBase<SIZE, T, Derived>& VectorBase<SIZE, T, Derived>::operator-=(
    const VectorBase<SIZE, T, Other>& o) {
    vec_sub<SIZE>(data(), o.data(), data());
    return *this;
}

template <size_t SIZE, typename T, typename Derived>
template <typename Other>
VectorBase<SIZE, T, Derived>& VectorBase<SIZE, T, Derived>::operator*=(
    const VectorBase<SIZE, T, Other>& o) {
    vec_mul<SIZE>(data(), o.data(), data());
    return *this;
}

template <size_t SIZE, typename T, typename Derived>
template <typename Other>
VectorBase<SIZE, T, Derived>& VectorBase<SIZE, T, Derived>::operator/=(
    const VectorBase<SIZE, T, Other>& o) {
    vec_div<SIZE>(data(), o.data(), data());
    return *this;
}

template <size_t SIZE, typename T, typename Derived>
template <typename Other>
VectorBase<SIZE, T, Derived>& VectorBase<SIZE, T, Derived>::operator&=(
    const VectorBase<SIZE, T, Other>& o) {
    vec_and<SIZE>(data(), o.data(), data());
    return *this;
}

template <size_t SIZE, typename T, typename Derived>
template <typename Other>
VectorBase<SIZE, T, Derived>& VectorBase<SIZE, T, Derived>::operator|=(
    const VectorBase<SIZE, T, Other>& o) {
    vec_or<SIZE>(data(), o.data(), data());
    return *this;
}

template <size_t SIZE, typename T, typename Derived>
template <typename Other>
VectorBase<SIZE, T, Derived>& VectorBase<SIZE, T, Derived>::operator^=(
    const VectorBase<SIZE, T, Other>& o) {
    vec_xor<SIZE>(data(), o.data(), data());
    return *this;
}

template <size_t SIZE, typename T, typename Derived>
VectorBase<SIZE, T, Derived>& VectorBase<SIZE, T, Derived>::operator+=(T s) {
    vec_add<SIZE>(data(), s, data());
    return *this;
}

template <size_t SIZE, typename T, typename Derived>
VectorBase<SIZE, T, Derived>& VectorBase<SIZE, T, Derived>::operator-=(T s) {
    vec_sub<SIZE>(data(), s, data());
    return *this;
}

template <size_t SIZE, typename T, typename Derived>
VectorBase<SIZE, T, Derived>& VectorBase<SIZE, T, Derived>::operator*=(T s) {
    vec_mul<SIZE>(data(), s, data());
    return *this;
}

template <size_t SIZE, typename T, typename Derived>
VectorBase<SIZE, T, Derived>& VectorBase<SIZE, T, Derived>::operator/=(T s) {
    vec_div<SIZE>(data(), s, data());
    return *this;
}

template <size_t SIZE, typename T, typename Derived>
VectorBase<SIZE, T, Derived>& VectorBase<SIZE, T, Derived>::operator&=(T s) {
    vec_and<SIZE>(data(), s, data());
    return *this;
}

template <size_t SIZE, typename T, typename Derived>
VectorBase<SIZE, T, Derived>& VectorBase<SIZE, T, Derived>::operator|=(T s) {
    vec_or<SIZE>(data(), s, data());
    return *this;
}

template <size_t SIZE, typename T, typename Derived>
VectorBase<SIZE, T, Derived>& VectorBase<SIZE, T, Derived>::operator^=(T s) {
    vec_xor<SIZE>(data(), s, data());
    return *this;
}

template <size_t SIZE, typename T, typename Derived>
template <typename Other>
VectorBase<SIZE, T, Derived>& VectorBase<SIZE, T, Derived>::copy_from(
    const VectorBase<SIZE, T, Other>& o) {
    copy(o.data(), data());
    return *this;
}

template <size_t SIZE, typename T, typename Derived>
VectorBase<SIZE, T, Derived>& VectorBase<SIZE, T, Derived>::clamp(T lo, T hi) {
    vec_clamp<SIZE>(data(), data(), lo, hi);
    return *this;
}

template <size_t SIZE, typename T, typename Derived>
VectorBase<SIZE, T, Derived>& VectorBase<SIZE, T, Derived>::abs_inplace() {
    vec_abs<SIZE>(data(), data());
    return *this;
}

template <size_t SIZE, typename T, typename Derived>
VectorBase<SIZE, T, Derived>& VectorBase<SIZE, T, Derived>::normalize() {
    *this /= this->norm();
    return *this;
}

template <size_t SIZE, typename T, typename Derived>
VectorBase<SIZE, T, Derived>& VectorBase<SIZE, T, Derived>::max_limit(T hi) {
    vec_max<SIZE>(data(), hi, data());
    return *this;
}

template <size_t SIZE, typename T, typename Derived>
VectorBase<SIZE, T, Derived>& VectorBase<SIZE, T, Derived>::min_limit(T lo) {
    vec_min<SIZE>(data(), lo, data());
    return *this;
}

template <size_t SIZE, typename T, typename Derived>
template <typename Other>
VectorBase<SIZE, T, Derived>& VectorBase<SIZE, T, Derived>::mix_with(
    const VectorBase<SIZE, T, Other>& o, T t) {
    vec_lerp<SIZE>(data(), o.data(), data(), t);
    return *this;
}

template <size_t SIZE, typename T, typename Derived>
Vector<SIZE, T> operator*(T s, const VectorBase<SIZE, T, Derived>& a) {
    return a * s;
}

template <size_t SIZE, typename T, typename Derived>
std::ostream& operator<<(std::ostream& os,
                         const VectorBase<SIZE, T, Derived>& v) {
    os << '(';
    for (size_t i = 0; i < SIZE; ++i) {
        if (i != 0) os << ", ";
        os << v[i];
    }
    return os << ')';
}

}  // namespace vtb
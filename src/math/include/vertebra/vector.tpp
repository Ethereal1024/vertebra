#include "vertebra/vec_cal.hpp"
#include "vertebra/vector.hpp"

namespace vtb {

template <size_t SIZE, typename T>
VectorView<SIZE, T>::VectorView(const T& value) {
    std::fill(data_, data_ + SIZE, value);
}

template <size_t SIZE, typename T>
VectorView<SIZE, T>::VectorView(T* data_ptr) : data_(data_ptr) {}

template <size_t SIZE, typename T>
T* VectorView<SIZE, T>::data() {
    return data_;
}

template <size_t SIZE, typename T>
T& VectorView<SIZE, T>::operator[](size_t index) {
    return data_[index];
}

template <size_t SIZE, typename T>
const T& VectorView<SIZE, T>::operator[](size_t index) const {
    return data_[index];
}

template <size_t SIZE, typename T>
Vector<SIZE, T> VectorView<SIZE, T>::apply_element_wise(
    const VectorView<SIZE, T>& a, const VectorView<SIZE, T>& b, T (*fn)(T, T)) {
    Vector<SIZE, T> v;
    apply_element_wise<SIZE>(a.data_, b.data_, v.data_, SIZE, fn);
    return v;
}

template <size_t SIZE, typename T>
Vector<SIZE, T> VectorView<SIZE, T>::apply_element_wise(
    const VectorView<SIZE, T>& a, T s, T (*fn)(T, T)) {
    Vector<SIZE, T> v;
    apply_element_wise<SIZE>(a.data_, s, v.data_, SIZE, fn);
    return v;
}

template <size_t SIZE, typename T>
Vector<SIZE, T> VectorView<SIZE, T>::apply_element_wise(
    const VectorView<SIZE, T>& a, T (*fn)(T)) {
    Vector<SIZE, T> v;
    apply_element_wise<SIZE>(a.data_, v.data_, SIZE, fn);
    return v;
}

template <size_t SIZE, typename T>
Vector<SIZE, T> VectorView<SIZE, T>::operator+(
    const VectorView<SIZE, T>& o) const {
    Vector<SIZE, T> v;
    vec_add<SIZE>(data_, o.data_, v.data_);
    return v;
}

template <size_t SIZE, typename T>
Vector<SIZE, T> VectorView<SIZE, T>::operator-(
    const VectorView<SIZE, T>& o) const {
    Vector<SIZE, T> v;
    vec_sub<SIZE>(data_, o.data_, v.data_);
    return v;
}

template <size_t SIZE, typename T>
Vector<SIZE, T> VectorView<SIZE, T>::operator*(
    const VectorView<SIZE, T>& o) const {
    Vector<SIZE, T> v;
    vec_mul<SIZE>(data_, o.data_, v.data_);
    return v;
}

template <size_t SIZE, typename T>
Vector<SIZE, T> VectorView<SIZE, T>::operator/(
    const VectorView<SIZE, T>& o) const {
    Vector<SIZE, T> v;
    vec_div<SIZE>(data_, o.data_, v.data_);
    return v;
}

template <size_t SIZE, typename T>
Vector<SIZE, T> VectorView<SIZE, T>::operator&(
    const VectorView<SIZE, T>& o) const {
    Vector<SIZE, T> v;
    vec_and<SIZE>(data_, o.data_, v.data_);
    return v;
}

template <size_t SIZE, typename T>
Vector<SIZE, T> VectorView<SIZE, T>::operator|(
    const VectorView<SIZE, T>& o) const {
    Vector<SIZE, T> v;
    vec_or<SIZE>(data_, o.data_, v.data_);
    return v;
}

template <size_t SIZE, typename T>
Vector<SIZE, T> VectorView<SIZE, T>::operator^(
    const VectorView<SIZE, T>& o) const {
    Vector<SIZE, T> v;
    vec_xor<SIZE>(data_, o.data_, v.data_);
    return v;
}

template <size_t SIZE, typename T>
Vector<SIZE, T> VectorView<SIZE, T>::operator+(T s) const {
    Vector<SIZE, T> v;
    vec_add<SIZE>(data_, s, v.data_);
    return v;
}

template <size_t SIZE, typename T>
Vector<SIZE, T> VectorView<SIZE, T>::operator-(T s) const {
    Vector<SIZE, T> v;
    vec_sub<SIZE>(data_, s, v.data_);
    return v;
}

template <size_t SIZE, typename T>
Vector<SIZE, T> VectorView<SIZE, T>::operator*(T s) const {
    Vector<SIZE, T> v;
    vec_mul<SIZE>(data_, s, v.data_);
    return v;
}

template <size_t SIZE, typename T>
Vector<SIZE, T> VectorView<SIZE, T>::operator/(T s) const {
    Vector<SIZE, T> v;
    vec_div<SIZE>(data_, s, v.data_);
    return v;
}

template <size_t SIZE, typename T>
Vector<SIZE, T> VectorView<SIZE, T>::operator&(T s) const {
    Vector<SIZE, T> v;
    vec_and<SIZE>(data_, s, v.data_);
    return v;
}

template <size_t SIZE, typename T>
Vector<SIZE, T> VectorView<SIZE, T>::operator|(T s) const {
    Vector<SIZE, T> v;
    vec_or<SIZE>(data_, s, v.data_);
    return v;
}

template <size_t SIZE, typename T>
Vector<SIZE, T> VectorView<SIZE, T>::operator^(T s) const {
    Vector<SIZE, T> v;
    vec_xor<SIZE>(data_, s, v.data_);
    return v;
}

template <size_t SIZE, typename T>
Vector<SIZE, T> VectorView<SIZE, T>::abs() const {
    Vector<SIZE, T> v;
    vec_abs(data_, v.data_);
    return v;
}

template <size_t SIZE, typename T>
Vector<SIZE, T> VectorView<SIZE, T>::clamped(T lo, T hi) const {
    Vector<SIZE, T> v;
    vec_clamp(data_, v.data_, lo, hi);
    return v;
}

template <size_t SIZE, typename T>
Vector<SIZE, T> VectorView<SIZE, T>::lerped_with(const VectorView<SIZE, T>& o,
                                                 T t) const {
    Vector<SIZE, T> v;
    vec_lerp(data_, o.data_, v.data_, t);
    return v;
}

template <size_t SIZE, typename T>
Vector<SIZE, T> VectorView<SIZE, T>::normalized() const {
    return (*this / this->norm());
}

template <size_t SIZE, typename T>
Vector<SIZE, T> VectorView<SIZE, T>::max_limited(T hi) const {
    Vector<SIZE, T> v;
    vec_max(data_, hi, v.data_);
    return v;
}

template <size_t SIZE, typename T>
Vector<SIZE, T> VectorView<SIZE, T>::min_limited(T lo) const {
    Vector<SIZE, T> v;
    vec_min(data_, lo, v.data_);
    return v;
}

template <size_t SIZE, typename T>
T VectorView<SIZE, T>::sum() const {
    return vec_sum(data_);
}

template <size_t SIZE, typename T>
T VectorView<SIZE, T>::max_element() const {
    return vec_max_elem(data_);
}

template <size_t SIZE, typename T>
T VectorView<SIZE, T>::min_element() const {
    return vec_min_elem(data_);
}

template <size_t SIZE, typename T>
T VectorView<SIZE, T>::mean() const {
    return vec_mean(data_);
}

template <size_t SIZE, typename T>
T VectorView<SIZE, T>::sqared_norm() const {
    return vec_sqr_norm(data_);
}

template <size_t SIZE, typename T>
T VectorView<SIZE, T>::norm() const {
    return vec_norm(data_);
}

template <size_t SIZE, typename T>
T VectorView<SIZE, T>::dot(const VectorView<SIZE, T>& a,
                           const VectorView<SIZE, T>& b) {
    return vec_dot(a.data_, b.data_);
}

template <size_t SIZE, typename T>
T VectorView<SIZE, T>::distance(const VectorView<SIZE, T>& a,
                                const VectorView<SIZE, T>& b) {
    return vec_eclidist(a.data_, b.data_);
}

template <size_t SIZE, typename T>
T VectorView<SIZE, T>::angle(const VectorView<SIZE, T>& a,
                             const VectorView<SIZE, T>& b) {
    return acos(dot(a, b) / (a.norm() * b.norm()));
}

template <size_t SIZE, typename T>
bool VectorView<SIZE, T>::equal(const VectorView<SIZE, T>& a,
                                const VectorView<SIZE, T>& b) {
    return vec_equal(a.data_, b.data_);
}

template <size_t SIZE, typename T>
Vector<SIZE, T> VectorView<SIZE, T>::lerp(const VectorView<SIZE, T>& a,
                                          const VectorView<SIZE, T>& b, T t) {
    return a.lerped_with(b, t);
}

template <size_t SIZE, typename T>
Vector<SIZE, T> VectorView<SIZE, T>::project(const VectorView<SIZE, T>& a,
                                             const VectorView<SIZE, T>& b) {
    return b * (a.dot(b) / b.dot(b));
}

template <size_t SIZE, typename T>
T VectorView<SIZE, T>::dot(const VectorView<SIZE, T>& o) const {
    return dot(*this, o);
}

template <size_t SIZE, typename T>
T VectorView<SIZE, T>::distance_to(const VectorView<SIZE, T>& o) const {
    return distance(*this, o);
}

template <size_t SIZE, typename T>
T VectorView<SIZE, T>::angle_with(const VectorView<SIZE, T>& o) const {
    return angle(*this, o);
}

template <size_t SIZE, typename T>
Vector<SIZE, T> VectorView<SIZE, T>::lerp_with(const VectorView<SIZE, T>& o,
                                               T t) const {
    return lerp(*this, o);
}

template <size_t SIZE, typename T>
Vector<SIZE, T> VectorView<SIZE, T>::project_to(
    const VectorView<SIZE, T>& o) const {
    return project(*this, o);
}

template <size_t SIZE, typename T>
bool VectorView<SIZE, T>::equal_to(const VectorView<SIZE, T>& o) const {
    return equal(*this, o);
}

template <size_t SIZE, typename T>
bool VectorView<SIZE, T>::operator==(const VectorView<SIZE, T>& o) const {
    return equal(*this, o);
}

template <size_t SIZE, typename T>
std::string VectorView<SIZE, T>::to_string(const VectorView<SIZE, T>& a) {
    std::string str;
    str += "(";
    for (size_t i = 0; i < SIZE; ++i) {
        if (i != 0) str += ", ";
        str += to_string(a.data_[i]);
    }
    str += ")";
    return str;
}

template <size_t SIZE, typename T>
std::string VectorView<SIZE, T>::to_string() const {
    return to_string(*this);
}

template <size_t SIZE, typename T>
Vector<SIZE, T>& Vector<SIZE, T>::operator+=(const VectorView<SIZE, T>& o) {
    vec_add<SIZE>(data_, o.data_, data_);
    return *this;
}

template <size_t SIZE, typename T>
Vector<SIZE, T>& Vector<SIZE, T>::operator-=(const VectorView<SIZE, T>& o) {
    vec_sub<SIZE>(data_, o.data_, data_);
    return *this;
}

template <size_t SIZE, typename T>
Vector<SIZE, T>& Vector<SIZE, T>::operator*=(const VectorView<SIZE, T>& o) {
    vec_mul<SIZE>(data_, o.data_, data_);
    return *this;
}

template <size_t SIZE, typename T>
Vector<SIZE, T>& Vector<SIZE, T>::operator/=(const VectorView<SIZE, T>& o) {
    vec_div<SIZE>(data_, o.data_, data_);
    return *this;
}

template <size_t SIZE, typename T>
Vector<SIZE, T>& Vector<SIZE, T>::operator&=(const VectorView<SIZE, T>& o) {
    vec_and<SIZE>(data_, o.data_, data_);
    return *this;
}

template <size_t SIZE, typename T>
Vector<SIZE, T>& Vector<SIZE, T>::operator|=(const VectorView<SIZE, T>& o) {
    vec_or<SIZE>(data_, o.data_, data_);
    return *this;
}

template <size_t SIZE, typename T>
Vector<SIZE, T>& Vector<SIZE, T>::operator^=(const VectorView<SIZE, T>& o) {
    vec_xor<SIZE>(data_, o.data_, data_);
    return *this;
}

template <size_t SIZE, typename T>
Vector<SIZE, T>& Vector<SIZE, T>::operator+=(T s) {
    vec_add<SIZE>(data_, s, data_);
    return *this;
}

template <size_t SIZE, typename T>
Vector<SIZE, T>& Vector<SIZE, T>::operator-=(T s) {
    vec_sub<SIZE>(data_, s, data_);
    return *this;
}

template <size_t SIZE, typename T>
Vector<SIZE, T>& Vector<SIZE, T>::operator*=(T s) {
    vec_mul<SIZE>(data_, s, data_);
    return *this;
}

template <size_t SIZE, typename T>
Vector<SIZE, T>& Vector<SIZE, T>::operator/=(T s) {
    vec_div<SIZE>(data_, s, data_);
    return *this;
}

template <size_t SIZE, typename T>
Vector<SIZE, T>& Vector<SIZE, T>::operator&=(T s) {
    vec_and<SIZE>(data_, s, data_);
    return *this;
}

template <size_t SIZE, typename T>
Vector<SIZE, T>& Vector<SIZE, T>::operator|=(T s) {
    vec_or<SIZE>(data_, s, data_);
    return *this;
}

template <size_t SIZE, typename T>
Vector<SIZE, T>& Vector<SIZE, T>::operator^=(T s) {
    vec_xor<SIZE>(data_, s, data_);
    return *this;
}

template <size_t SIZE, typename T>
Vector<SIZE, T>& Vector<SIZE, T>::clamp(T lo, T hi) {
    vec_clamp(data_, data_, lo, hi);
    return *this;
}

template <size_t SIZE, typename T>
Vector<SIZE, T>& Vector<SIZE, T>::mix_with(const VectorView<SIZE, T>& o, T t) {
    vec_lerp(data_, o.data_, data_, t);
    return *this;
}

template <size_t SIZE, typename T>
Vector<SIZE, T>& Vector<SIZE, T>::abs_inplace() {
    vec_abs(data_, data_);
    return *this;
}

template <size_t SIZE, typename T>
Vector<SIZE, T>& Vector<SIZE, T>::normalize() {
    this /= this->norm();
    return *this;
}

template <size_t SIZE, typename T>
Vector<SIZE, T>& Vector<SIZE, T>::max_limit(T hi) {
    vec_max(data_, hi, data_);
    return *this;
}

template <size_t SIZE, typename T>
Vector<SIZE, T>& Vector<SIZE, T>::min_limit(T lo) {
    vec_min(data_, lo, data_);
    return *this;
}

}  // namespace vtb
#pragma once

#include <cmath>
#include "vertebra/math.hpp"

namespace vtb
{
struct Vector3
{
  float x, y, z;

  constexpr Vector3() : x(0.0f), y(0.0f), z(0.0f) {}
  constexpr Vector3(float x_, float y_, float z_) : x(x_), y(y_), z(z_) {}
  constexpr explicit Vector3(float s) : x(s), y(s), z(s) {}

  constexpr Vector3 operator+(Vector3 o) const { return Vector3(x + o.x, y + o.y, z + o.z); }
  constexpr Vector3 operator-(Vector3 o) const { return Vector3(x - o.x, y - o.y, z - o.z); }
  constexpr Vector3 operator*(float s) const { return Vector3(x * s, y * s, z * s); }
  constexpr Vector3 operator/(float s) const { return Vector3(x / s, y / s, z / s); }
  constexpr Vector3 operator-() const { return Vector3(-x, -y, -z); }

  inline Vector3 & operator+=(Vector3 o)
  {
    x += o.x;
    y += o.y;
    z += o.z;
    return *this;
  }

  inline Vector3 & operator-=(Vector3 o)
  {
    x -= o.x;
    y -= o.y;
    z -= o.z;
    return *this;
  }

  inline Vector3 & operator*=(float s)
  {
    x *= s;
    y *= s;
    z *= s;
    return *this;
  }
  
  inline Vector3 & operator/=(float s)
  {
    x /= s;
    y /= s;
    z /= s;
    return *this;
  }

  constexpr float dot(Vector3 o) const { return x * o.x + y * o.y + z * o.z; }

  constexpr Vector3 cross(Vector3 o) const
  {
    return Vector3(y * o.z - z * o.y, z * o.x - x * o.z, x * o.y - y * o.x);
  }

  constexpr float sqr_norm() const { return dot(*this); }

  inline float norm() const { return std::sqrt(sqr_norm()); }

  inline Vector3 normalized() const
  {
    float l = norm();
    return l > EPSILON ? *this / l : Vector3();
  }

  constexpr bool operator==(Vector3 o) const { return x == o.x && y == o.y && z == o.z; }
  constexpr bool operator!=(Vector3 o) const { return !(*this == o); }
};

constexpr Vector3 operator*(float s, Vector3 v) { return v * s; }

}  // namespace vtb
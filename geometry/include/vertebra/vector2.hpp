#pragma once

#include <cmath>
#include "vertebra/math.hpp"

namespace vtb
{

struct Vector2
{
  float x, y;

  constexpr Vector2() : x(0.0f), y(0.0f) {}
  constexpr Vector2(float x_, float y_) : x(x_), y(y_) {}
  constexpr explicit Vector2(float s) : x(s), y(s) {}

  constexpr Vector2 operator+(Vector2 o) const { return Vector2(x + o.x, y + o.y); }
  constexpr Vector2 operator-(Vector2 o) const { return Vector2(x - o.x, y - o.y); }
  constexpr Vector2 operator*(float s) const { return Vector2(x * s, y * s); }
  constexpr Vector2 operator/(float s) const { return Vector2(x / s, y / s); }
  constexpr Vector2 operator-() const { return Vector2(-x, -y); }

  inline Vector2 & operator+=(Vector2 o)
  {
    x += o.x;
    y += o.y;
    return *this;
  }

  inline Vector2 & operator-=(Vector2 o)
  {
    x -= o.x;
    y -= o.y;
    return *this;
  }

  inline Vector2 & operator*=(float s)
  {
    x *= s;
    y *= s;
    return *this;
  }

  inline Vector2 & operator/=(float s)
  {
    x /= s;
    y /= s;
    return *this;
  }

  constexpr float dot(Vector2 o) const { return x * o.x + y * o.y; }
  constexpr float sqr_norm() const { return dot(*this); }

  inline float norm() const { return std::sqrt(sqr_norm()); }

  inline Vector2 normalized() const
  {
    float l = norm();
    return l > EPSILON ? *this / l : Vector2();
  }

  constexpr bool operator==(Vector2 o) const { return x == o.x && y == o.y; }
  constexpr bool operator!=(Vector2 o) const { return !(*this == o); }
};

constexpr Vector2 operator*(float s, Vector2 v) { return v * s; }

}  // namespace vtb
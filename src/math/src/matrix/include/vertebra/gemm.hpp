#pragma once

namespace vtb
{

struct Empty
{};

template <typename T>
class Gemm
{
public:
  Gemm operator+(const Gemm & other);
  Gemm operator-(const Gemm & other);
  Gemm operator*(const Gemm & other);

  Gemm operator+(T s);
  Gemm operator-(T s);
  Gemm operator*(T s);

private:
  void eval_to();

  size_t m_ = 0;
  size_t k_ = 0;
  size_t n_ = 0;

  Gemm * a_ = nullptr;
  Gemm * b_ = nullptr;
  Gemm * c_ = nullptr;
  T alpha_ = 0;
  T beta_ = 0;

  T * target_ = nullptr;
};

}  // namespace vtb


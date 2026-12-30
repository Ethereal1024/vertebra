#pragma once

#include <cstddef>

namespace vtb
{

struct CwiseOp
{
  template <typename L, typename R>
  struct Traits
  {
    static_assert(L::ROWS == R::ROWS && L::COLS == R::COLS, "Matrix dimensions must match");
    static constexpr size_t ROWS = L::ROWS;
    static constexpr size_t COLS = L::COLS;
  };
};

struct AddOp : CwiseOp
{};
struct SubOp : CwiseOp
{};

struct MulOp
{
  template <typename L, typename R>
  struct Traits
  {
    static_assert(L::COLS == R::ROWS, "Invalid multiplication dimensions");

    static constexpr size_t ROWS = L::ROWS;
    static constexpr size_t COLS = R::COLS;
  };
};

}  // namespace vtb

#pragma once

#include "vertebra/crtp.hpp"

namespace vtb
{

template <typename Derived>
class MatExprBase : public CrtpBase<Derived, MatExprBase<Derived>>
{};

}  // namespace vtb
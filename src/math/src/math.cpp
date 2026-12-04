#include "vertebra/math.hpp"
#include <cmath>

namespace vtb
{
float angular_normalize(float angle) { return std::remainder(angle, 2 * vtb::PI); }
}  // namespace vtb
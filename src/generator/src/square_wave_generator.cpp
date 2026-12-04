#include "vertebra/square_wave_generator.hpp"

namespace vtb
{
float SquareWaveGenerator::period(float ratio)
{
  if (ratio < 0.5)
    return 1;
  else
    return -1;
}
}  // namespace vtb
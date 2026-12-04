#include "vertebra/cycle_generator.hpp"

namespace vtb
{
CycleGenerator::CycleGenerator(size_t cycle, float scale, float offset)
: cycle_(cycle), scale_(scale), offset_(offset)
{
}

float CycleGenerator::gen(size_t count)
{
  if (count >= cycle_) set_counter(0);
  return scale_ * period((float)count / cycle_) + offset_;
}

CycleGenerator & CycleGenerator::set_cycle(size_t cycle)
{
  cycle_ = cycle;
  return *this;
}

CycleGenerator & CycleGenerator::set_scale(float scale)
{
  scale_ = scale;
  return *this;
}

CycleGenerator & CycleGenerator::set_offset(float offset)
{
  offset_ = offset;
  return *this;
}
}  // namespace vtb
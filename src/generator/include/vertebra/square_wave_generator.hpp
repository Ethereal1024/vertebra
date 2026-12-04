#ifndef VTB_SQUARE_WAVE_GENERATOR
#define VTB_SQUARE_WAVE_GENERATOR

#include "cycle_generator.hpp"

namespace vtb
{

class SquareWaveGenerator : public CycleGenerator
{
public:
  using CycleGenerator::CycleGenerator;
  float period(float ratio) override;
};

}  // namespace vtb

#endif
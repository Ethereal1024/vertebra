#ifndef VTB_CYCLE_GENERATOR
#define VTB_CYCLE_GENERATOR

#include "generator.hpp"

namespace vtb
{

class CycleGenerator : public Generator
{
public:
  explicit CycleGenerator(size_t cycle, float scale = 1, float offset = 0);
  float gen(size_t count) override;
  virtual float period(float ratio) = 0;

  CycleGenerator & set_cycle(size_t cycle);
  CycleGenerator & set_scale(float scale);
  CycleGenerator & set_offset(float offset);

private:
  size_t cycle_;
  float scale_;
  float offset_;
};

}  // namespace vtb

#endif
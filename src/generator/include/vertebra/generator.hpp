#ifndef VTB_HEADER
#define VTB_HEADER

#include <cstring>

namespace vtb
{

class Generator
{
public:
  float next();

protected:
  size_t get_counter();
  void set_counter(size_t n);
  virtual float gen(size_t count) = 0;

private:
  size_t counter_ = 0;
};
}  // namespace vtb

#endif
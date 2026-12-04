#include "vertebra/generator.hpp"

namespace vtb
{
float Generator::next() { return gen(counter_++); }

size_t Generator::get_counter() { return counter_; }

void Generator::set_counter(size_t n) { counter_ = n; }
}  // namespace vtb
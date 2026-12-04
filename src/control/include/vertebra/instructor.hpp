#ifndef VTB_CONTROLLER
#define VTB_CONTROLLER

#include <utility>
#include <vector>

#include "vertebra/math.hpp"

namespace vtb
{

class Instructor
{
public:
  Instructor() = default;

  virtual float instruct(float actual, float logical, float dt) = 0;

  float get_diff(float actual, float logical) { return diff_fn_(actual, logical); }

  static float linear_diff(float actual, float logical) { return logical - actual; }

  static float angular_diff(float actual, float logical)
  {
    float raw = logical - actual;
    return angular_normalize(raw);
  }

protected:
  virtual void update_state(float actual, float logical, float dt) = 0;
  float (*diff_fn_)(float actual, float logical) = linear_diff;
};

template <typename T, typename StateType>
class InstructorType : public Instructor
{
public:
  float instruct(float actual, float logical, float dt)
  {
    update_state(actual, logical, dt);
    if (pre_ != nullptr) pre_(state_);
    float result = 0;
    for (auto [k, fn] : terms_) {
      result += k * fn(state_);
    }
    if (post_ != nullptr) result = post_(result);
    return result;
  }

  void reset() { state_ = StateType(); }

  StateType & get_state() { return state_; }

  T & set_pre(void (*pre)(StateType &))
  {
    pre_ = pre;
    return static_cast<T &>(*this);
  }
  T & set_post(float (*post)(float))
  {
    post_ = post;
    return static_cast<T &>(*this);
  }

  T & set_diff_fn(float (*diff_fn)(float actual, float logical))
  {
    diff_fn_ = diff_fn;
    return static_cast<T &>(*this);
  }

  T & set_k(float k, size_t idx)
  {
    if (idx < terms_.size()) terms_[idx].first = k;
    return static_cast<T &>(*this);
  }

  T & set_term(float (*term)(const StateType &), size_t idx)
  {
    if (idx < terms_.size()) terms_[idx].second = term;
    return static_cast<T &>(*this);
  }

  T & add_term(float k, float (*term)(const StateType &))
  {
    terms_.emplace_back(k, term);
    return static_cast<T &>(*this);
  }

private:
  StateType state_;
  void (*pre_)(StateType &) = nullptr;
  float (*post_)(float) = nullptr;
  std::vector<std::pair<float, float (*)(const StateType &)>> terms_;
};

}  // namespace vtb

#define VTB_DIFF_LINEAR vtb::Instructor::linear_diff
#define VTB_DIFF_ANGULAR vtb::Instructor::angular_diff

#endif
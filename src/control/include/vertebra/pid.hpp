#ifndef VTB_PID
#define VTB_PID

#include <cmath>
#include <utility>
#include <vector>

#include "instructor.hpp"
#include "vertebra/math.hpp"

namespace vtb
{

struct PidState
{
  float real = 0;
  float target = 0;
  float err = 0;
  float prev_real = 0;
  float prev_err = 0;
  float itg_err = 0;
  float itg_delta = 0;
  float dt = 0;
};

class PidController : public InstructorType<PidController, PidState>
{
public:
  explicit PidController(float kp, float ki, float kd);

  PidController & set_kp(float kp);
  PidController & set_ki(float ki);
  PidController & set_kd(float kd);

  PidController & set_integral_fn(float (*integral)(const PidState & state));

  PidController & set_term_p(float (*term_p)(const PidState &));
  PidController & set_term_i(float (*term_i)(const PidState &));
  PidController & set_term_d(float (*term_d)(const PidState &));

  static float integral_rect(const PidState & state);

  static float _integral_detach(const PidState & state, float threshold);
  static float _integral_vary(const PidState & state, float begin, float end);
  static float _integral_trapezoid(const PidState & state);

  static float term_p_plain(const PidState & state);
  static float term_i_plain(const PidState & state);
  static float term_d_plain(const PidState & state);

  static float term_d_measure(const PidState & state);

  static void _deadzone_detach(PidState & state, float deadzone);
  static void _integral_limit(PidState & state, float limit);
  static void _angular_fix(PidState & state);

private:
  void update_state(float real, float target, float dt) override;
  float (*integral_fn_)(const PidState &) = integral_rect;
};
}  // namespace vtb

#define VTB_PID_PRE_DEADZONE_DETACH(deadzone)            \
  [](vtb::PidState & s) -> void {         \
    vtb::PidController::_deadzone_detach(s, (deadzone)); \
  }

#define VTB_PID_PRE_INTEGRAL_LIMIT(lim) \
  [](vtb::PidState & s) -> void { vtb::PidController::_integral_limit(s, (lim)); }

#define VTB_PID_INTEGRAL_DETACH(threshold)                       \
  [](const vtb::PidState & s) -> float {          \
    return vtb::PidController::_integral_detach(s, (threshold)); \
  }

#define VTB_PID_INTEGRAL_VARY(begin, end)                         \
  [](const vtb::PidState & s) -> float {           \
    return vtb::PidController::_integral_vary(s, (begin), (end)); \
  }

#define VTB_PID_INTEGRAL_TRAPEZOID                      \
  [](const vtb::PidState & s) -> float { \
    return vtb::PidController::_integral_trapezoid(s);  \
  }

#define VTB_PID_P_PLAIN vtb::PidController::term_p_plain
#define VTB_PID_I_PLAIN vtb::PidController::term_i_plain
#define VTB_PID_D_PLAIN vtb::PidController::term_d_plain

#define VTB_PID_D_MEASURE vtb::PidController::term_d_measure

#define VTB_PID_POST_LIMIT(lim) \
  [](float var) -> float { return vtb::clamp(var, -std::abs(lim), std::abs(lim)); }

#endif
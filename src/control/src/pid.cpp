#include "vertebra/pid.hpp"

namespace vtb
{

PidController::PidController(float kp, float ki, float kd)
{
  add_term(kp, term_p_plain);
  add_term(ki, term_i_plain);
  add_term(kd, term_d_plain);
}

PidController & PidController::set_kp(float kp)
{
  set_k(kp, 0);
  return *this;
}
PidController & PidController::set_ki(float ki)
{
  set_k(ki, 1);
  return *this;
}
PidController & PidController::set_kd(float kd)
{
  set_k(kd, 2);
  return *this;
}

PidController & PidController::set_integral_fn(float (*integral)(const PidState & state))
{
  integral_fn_ = integral;
  return *this;
}

PidController & PidController::set_term_p(float (*term_p)(const PidState &))
{
  set_term(term_p, 0);
  return *this;
}
PidController & PidController::set_term_i(float (*term_i)(const PidState &))
{
  set_term(term_i, 1);
  return *this;
}
PidController & PidController::set_term_d(float (*term_d)(const PidState &))
{
  set_term(term_d, 2);
  return *this;
}

float PidController::integral_rect(const PidState & state)
{
  return state.err * state.dt;
}

float PidController::term_p_plain(const PidState & state) { return state.err; }

float PidController::term_i_plain(const PidState & state) { return state.itg_err + state.itg_delta; }

float PidController::term_d_plain(const PidState & state)
{
  if (state.dt == 0) return 0;
  return (state.err - state.prev_err) / state.dt;
}

float PidController::term_d_measure(const PidState & state)
{
  if (state.dt == 0) return 0;
  return (state.prev_real - state.real) / state.dt;
}

void PidController::_deadzone_detach(PidState & state, float deadzone)
{
  if (std::abs(state.err) < deadzone) {
    state.itg_delta = 0.0f;
    state.target = state.real;
    state.prev_err = 0.0f;
  }
}

void PidController::_integral_limit(PidState & state, float limit)
{
  state.itg_delta =
    vtb::clamp(state.itg_err + state.itg_delta, -std::abs(limit), std::abs(limit)) - state.itg_err;
}

void PidController::_angular_fix(PidState & state)
{
  if (state.target - state.real > vtb::PI) state.target -= 2 * vtb::PI;
}

float PidController::_integral_detach(const PidState & state, float threshold)
{
  if (std::abs(state.err) > threshold) return 0.0f;
  return state.err * state.dt;
}

float PidController::_integral_vary(const PidState & state, float begin, float end)
{
  if (end <= begin) return _integral_detach(state, begin);
  float err_abs = std::abs(state.err);
  if (err_abs < begin) return state.err * state.dt;
  if (err_abs > end) return 0.0f;
  return state.err * state.dt * (end - err_abs) / (end - begin);
}

float PidController::_integral_trapezoid(const PidState & state)
{
  return (state.prev_err + state.err) * state.dt * 0.5;
}

void PidController::update_state(float real, float target, float dt)
{
  PidState & state = get_state();
  state.prev_real = state.real;
  state.prev_err = state.err;

  state.real = real;
  state.target = target;
  state.err = get_diff(real, target);
  state.dt = dt;

  state.itg_err += state.itg_delta;
  state.itg_delta = integral_fn_(state);
}

}  // namespace vtb
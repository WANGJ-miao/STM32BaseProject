//
// Created by markw on 2026/3/30.
//

#include "pid.hpp"
#include "math_tools.hpp"
#include "pid_types.hpp"

PID::PID(const PidGains &gains, const PidLimits &limits, float dt)
    : dt_(dt)
    , gains_(gains)
    , limits_(limits) {}

float PID::update(float target, float measurement) {//目前什么滤波算法都没有, 后面都可以改进
    if (!enabled_) {
        return 0.0f;
    }
    state_.error = target - measurement;
    float p_out = gains_.kp * state_.error;

    state_.integral += state_.error * dt_;
    state_.integral =
        clampf(state_.integral, limits_.integral_min, limits_.integral_max);
	float i_out = state_.integral * gains_.ki;

	state_.derivative = -(measurement - state_.prev_measurement) / dt_;
	float d_out = state_.derivative * gains_.kd;

	float output = p_out + i_out + d_out;
	state_.output = clampf(output, limits_.output_min, limits_.output_max);
	state_.prev_error = state_.error;
	state_.prev_measurement = measurement;

	return state_.output;
}

void PID::reset() {}

void PID::enable() { enabled_ = true; }

void PID::disable() { enabled_ = false; }

void PID::setGains(const PidGains &gains) { gains_ = gains; }

void PID::setLimits(const PidLimits &limits) { limits_ = limits; }

void PID::setDt(const float dt) { dt_ = dt; }

bool PID::isEnabled() {
	return enabled_;
}

const PidGains& PID::getGains() const {
	return gains_;
}

const PidLimits& PID::getLimits() const {
	return limits_;
}

const PidState& PID::getState() const {
	return state_;
}

float PID::getDt() {
	return dt_;
}

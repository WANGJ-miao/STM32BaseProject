//
// Created by markw on 2026/3/30.
//
#pragma once

#include "pid_types.hpp"
class PID {
public:
	PID(const PidGains& gains, const PidLimits& limits, float dt);
	float update(float target, float measurement);
	void reset();
	void enable();
	void disable();

	void setGains(const PidGains& gains);
	void setLimits(const PidLimits& limits);
	void setDt(const float dt);

	bool isEnabled();
	const PidGains& getGains() const;
	const PidLimits& getLimits() const;
	const PidState& getState() const;
	float getDt();
	

private:
	float dt_{0.01};
	PidGains gains_;
	PidLimits limits_;
	PidState state_;

	bool enabled_{true};

};

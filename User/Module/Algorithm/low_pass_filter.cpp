#include "low_pass_filter.hpp"
#include "math_tools.hpp"

LowPassFilter::LowPassFilter(float alpha) {
	alpha_ = clampf(alpha, 0.0f, 1.0f);
}

float LowPassFilter::update(float new_value) {
	if (!initialized_) {
		value_ = new_value;
		initialized_ = true;
	} else {
		value_ = value_ + alpha_ * (new_value - value_);
	}
	return value_;
}

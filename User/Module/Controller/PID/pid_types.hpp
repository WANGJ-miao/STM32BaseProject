#pragma once

struct PidGains {
	float kp{0.0f};
	float ki{0.0f};
	float kd{0.0f};
};

struct PidState {
	float error{0.0f};
	float prev_error{0.0f};
	float integral{0.0f};
	float derivative{0.0f};
	float output{0.0f};
	float prev_measurement{0.0f};
};

struct PidLimits {
	float output_max{0.0f};
	float output_min{0.0f};
	float integral_max{0.0f};
	float integral_min{0.0f};
};

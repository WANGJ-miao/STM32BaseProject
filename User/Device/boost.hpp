//
// Created by markw on 2026/3/30.
//

#pragma once

#include "adc_driver.hpp"
#include "pid.hpp"
#include "pid_types.hpp"
#include "pwm_driver.hpp"
#include "low_pass_filter.hpp"
// Boost电路组成:1.pwm生成, 2.adc读取输出电压, 3.pid控制器改变pwm占空比
class Boost {
  public:
    struct Config {
        // pwm
        TIM_HandleTypeDef *htim;
        uint32_t pwm_channel;
        float duty_min;
        float duty_max;
        // adc
        ADC_HandleTypeDef *hadc;
        float adc_vref;
        uint32_t adc_max;
        float scale = 1.0f;
        float offset = 0.0f;
		//测量电压的低通滤波alpha
		float alpha;
        // pid
        PidGains pidgains;
        PidLimits pidlimits;
		float dt;
		//目标电压
        float v_target;
    };
    explicit Boost(Config& config);

    void start();
    void stop();

    void controlLoop();

  private:
    PwmDriver pwm_driver_;
    AdcDriver adc_driver_;
    PID pid_;
	float v_target_;
	float v_meas_;
	float duty_;
	bool enabled_;
	bool fault_;//保护
	float over_voltage_limit_;
	LowPassFilter v_meas_lpf_;
	
};

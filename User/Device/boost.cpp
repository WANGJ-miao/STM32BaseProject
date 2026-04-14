//
// Created by markw on 2026/3/30.
//

#include "boost.hpp"
#include "adc_driver.hpp"
#include "pid.hpp"
#include "pwm_driver.hpp"

Boost::Boost(Boost::Config &config)
    : pwm_driver_(config.htim, config.pwm_channel, config.duty_min,
                  config.duty_max)
    , adc_driver_(config.hadc, config.adc_vref, config.adc_max, config.scale,
                  config.offset)
    , pid_(config.pidgains, config.pidlimits, config.dt)
    , v_target_(config.v_target)
    , v_meas_lpf_(config.alpha) {}

void Boost::start() { pwm_driver_.start(); }

void Boost::stop() { pwm_driver_.stop(); }

void Boost::controlLoop() {
    if (!enabled_) {
        pwm_driver_.setDuty(0.0f);
        return;
    }

    float v_raw = adc_driver_.readPhysical();

    v_meas_ = v_meas_lpf_.update(v_raw);

    if (v_meas_ > over_voltage_limit_) {
        fault_ = false;
        pwm_driver_.setDuty(0.0f);
        return;
    }

    float duty = pid_.update(v_target_, v_meas_);

    pwm_driver_.setDuty(duty);
}

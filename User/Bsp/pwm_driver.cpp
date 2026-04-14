//
// Created by markw on 2026/3/29.
//

#include "math_tools.hpp"
#include "pwm_driver.hpp"
#include <cstdint>

PwmDriver::PwmDriver(TIM_HandleTypeDef *htim, uint32_t channel, float duty_min,
                     float duty_max)
    : htim_(htim)
    , tim_clock_(72e6)
    , channel_(channel)
    , duty_min_(duty_min)
    , duty_max_(duty_max) {}

void PwmDriver::start() { HAL_TIM_PWM_Start(htim_, channel_); }

void PwmDriver::stop() { HAL_TIM_PWM_Stop(htim_, channel_); }

void PwmDriver::setDuty(float duty) {
    duty = clampf(duty, duty_min_, duty_max_);
    uint32_t arr = getArr();
    uint32_t crr = static_cast<uint32_t>(duty * (arr + 1));
    duty_ = static_cast<float>(crr) / (arr + 1);
    __HAL_TIM_SET_COMPARE(htim_, channel_, crr);
}

void PwmDriver::setFreq(uint32_t freq) {
    if (freq <= 0)
        return;

    uint32_t psc = getPsc();
    float old_duty = duty_;

    uint32_t arr = tim_clock_ / ((psc + 1) * static_cast<uint32_t>(freq)) - 1;
    if (arr > 0xFFFF) {
        // 对16位定时器来说超范围
        return;
    }
    __HAL_TIM_SET_AUTORELOAD(htim_, arr);

    uint32_t crr = static_cast<uint32_t>((arr + 1) * old_duty);
    __HAL_TIM_SET_COMPARE(htim_, channel_, crr);

    duty_ = static_cast<float>(crr) / (arr + 1);
    freq_ = static_cast<uint32_t>(tim_clock_ / ((psc + 1) * (arr + 1)));
}

uint32_t PwmDriver::getArr() const { return __HAL_TIM_GET_AUTORELOAD(htim_); }

uint32_t PwmDriver::getPsc() const { return htim_->Instance->PSC; }

uint32_t PwmDriver::getCompare() const {
    return __HAL_TIM_GET_COMPARE(htim_, channel_);
}

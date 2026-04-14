//
// Created by markw on 2026/3/29.
//

#ifndef __READ_VOLTAGE_PWM_HPP__
#define __READ_VOLTAGE_PWM_HPP__
#include "main.h"
#include <cstdint>

class PwmDriver {
  public:
    PwmDriver(TIM_HandleTypeDef *htim, uint32_t channel, float duty_min = 0.0f,
              float duty_max = 1.0f);

    void start();
    void stop();

    void setDuty(float duty);
    float getDuty() const { return duty_; };

    void setFreq(uint32_t freq);
    uint32_t getFreq() const { return freq_; };

    uint32_t getArr() const;
    uint32_t getPsc() const;
    uint32_t getCompare() const;

  private:
    TIM_HandleTypeDef *htim_;
    uint32_t tim_clock_;
    uint32_t channel_;
    float duty_min_;
    float duty_max_;
    float duty_;
    uint32_t freq_;
};

#endif // READ_VOLTAGE_PWM_HPP

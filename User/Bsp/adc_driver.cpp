//
// Created by markw on 2026/3/29
//

#include "adc_driver.hpp"

AdcDriver::AdcDriver(ADC_HandleTypeDef *hadc, float vref, uint32_t adc_max,
                     float scale, float offset)
    : hadc_(hadc)
    , vref_(vref)
    , adc_max_(adc_max)
    , scale_(scale)
    , offset_(offset) {}

uint32_t AdcDriver::readRaw() {
    HAL_ADC_Start(hadc_);
    HAL_ADC_PollForConversion(hadc_, 10);
    uint32_t raw = HAL_ADC_GetValue(hadc_);
    HAL_ADC_Stop(hadc_);
    return raw;
}

float AdcDriver::readVoltage() {
    return static_cast<float>(readRaw()) * vref_ / static_cast<float>(adc_max_);
}

float AdcDriver::readPhysical() { return readVoltage() * scale_ + offset_; }

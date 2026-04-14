//
// Created by markw on 2026/3/29.
//

#pragma once

#include "main.h"

class AdcDriver {
public:
	AdcDriver(ADC_HandleTypeDef* hadc, float vref, uint32_t adc_max, float scale = 1.0f, float offset = 0.0f);
	
	uint32_t readRaw();
	float readVoltage();//返回adc实际独到的电压
	float readPhysical();//得到分压之前的实际目标测量电压

private:
	ADC_HandleTypeDef* hadc_;
	float vref_;
	uint32_t adc_max_;
	float scale_;
	float offset_;
};

//
// Created by markw on 2026/3/29.
//
#include "logger.hpp"
#include "pwm_driver.hpp"
#include <cstdio>
#include <cstring>

extern "C" {
/* #include "adc.h" */
#include "main.h"
#include "tim.h"
}
/* #include "boost.hpp" */

/* Boost::Config boost_config { */
/* 	.htim = &htim1, */
/* 	.pwm_channel = TIM_CHANNEL_1, */
/* 	.duty_min = 0, */
/* 	.duty_max = 0.6, */
/* 	.hadc = &hadc1, */
/* 	.adc_vref = 3.3, */
/* 	.adc_max = 4095, */
/* 	.scale = 2, */
/* 	.offset = 0.0f, */
/* 	.alpha = 0.2, */
/* 	.pidgains = { */
/* 		.kp = 0.1, */
/* 		.ki = 0.001, */
/* 		.kd = 0 */
/* 	}, */
/* 	.pidlimits = { */
/* 		.output_max = 0.6f, */
/* 		.output_min = 0.0f, */
/* 		.integral_max = 0.7f, */
/* 		.integral_min = -0.2f, */
/* 	}, */
/* 	.dt = 1e-4, */
/* 	.v_target = 12, */
/* }; */

int main() {
    MX_Main_Init();
    HAL_TIM_Base_Start_IT(&htim2);
	PwmDriver pwm_driver(&htim1, TIM_CHANNEL_1, 0.0f, 1.0f);
	pwm_driver.setDuty(1.0f);
	pwm_driver.start();
    while (1) {
    }
}
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim) {
    if (htim->Instance == TIM2) {
		logger.printf("hi this is stm32G474\r\n");
    }
}

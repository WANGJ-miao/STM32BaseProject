#pragma once

#include "usart.h"
#include <cstdarg>

class Logger {
  public:
    explicit Logger(UART_HandleTypeDef *huart)
        : huart_(huart) {}

    void printf(const char *fmt, ...);

  private:
    UART_HandleTypeDef *huart_;
};

extern Logger logger;

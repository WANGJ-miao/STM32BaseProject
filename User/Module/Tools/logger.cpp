#include "logger.hpp"
#include <cstdio>

// 决定只用全局变量, 我觉得后面可以考虑做成全局单例
Logger logger(&huart1);

void Logger::printf(const char *fmt, ...) {
    char buf[256];
    va_list args;
    va_start(args, fmt);
    int len = std::vsnprintf(buf, sizeof(buf), fmt, args);
    va_end(args);

    if (len <= 0)
        return;
    if (len > static_cast<int>(sizeof(buf) - 1))
        len = static_cast<int>(sizeof(buf) - 1);

    HAL_UART_Transmit(&huart1, (uint8_t *)buf, len, HAL_MAX_DELAY);
}

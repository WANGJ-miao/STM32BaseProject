#pragma once
inline float clampf(float raw, float min, float max) {
    if (raw < min)
        return min;
    if (raw > max)
        return max;
    return raw;
}

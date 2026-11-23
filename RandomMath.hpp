#pragma once

#include <cmath> // Make sure you have this included for sin and cos
float pi = std::acos(-1.0f);

// Function to convert degrees to radians
float degreesToRadians(float degrees) {
    return degrees * (pi / 180.0f);
}

// stole this again:
float lerp(float start, float end, float t) {
    return start + t * (end - start);
}

float MapRange(float InStart, float InEnd, float OutStart, float OutEnd, float value)
{
    float normalized = (value - InStart) / (InEnd - InStart);
    return lerp(OutStart, OutEnd, normalized);
}

#pragma once

#include <cmath>
#include "vector3.hpp"

struct ray
{
    vector3 pos = vector3(0.f, 0.f, 0.f);
    vector3 dir = vector3(0.f, 0.f, 0.f);

    ray()
    {
        // do nothing lol
    }

    ray(vector3 position, vector3 direction)
    {
        this->pos = position;
        this->dir = direction;
    }
};
#pragma once
#include "vector3.hpp"

struct shape
{
    vector3 pos;
    vector3 rot;
    vector3 scale;

    shape()
    {
        this->pos = vector3(0.f, 0.f, 0.f);
        this->rot = vector3(0.f, 0.f, 0.f);
        this->scale = vector3(1.f, 1.f, 1.f);
    }

    // simple basic constructor:
    shape(vector3 position, vector3 rotation, vector3 scale)
    {
        this->pos = position;
        this->rot = rotation;
        this->scale = scale;
    }


    // the core function of the shape:
    float SDF(vector3 point)
    {
        return 20.f - this->pos.dist(point);
    }
};
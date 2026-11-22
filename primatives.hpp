#pragma once
#include "vector3.hpp"

struct shape
{
    vector3 pos;
    vector3 rot;
    vector3 scale;


    // the core function of the shape:
    virtual float SDF(vector3 point)
    {
        return this->pos.dist(point) - 20.f;
    }
};


struct sphere: shape
{
    float radius = 10.f;

    sphere()
    {
        this->pos = vector3(0.f, 0.f, 0.f);
        this->rot = vector3(0.f, 0.f, 0.f);
        this->scale = vector3(1.f, 1.f, 1.f);
    }

    // simple basic constructor:
    sphere(vector3 position, vector3 rotation, vector3 scale)
    {
        this->pos = position;
        this->rot = rotation;
        this->scale = scale;
    }
    
    sphere(float radius)
    {
        this->radius = radius;
    }

    sphere(vector3 position, vector3 rotation, vector3 scale, float radius)
    {
        this->pos = position;
        this->rot = rotation;
        this->scale = scale;
    }

    float SDF(vector3 point)
    {
        return this->pos.dist(point) - radius;
    }
};
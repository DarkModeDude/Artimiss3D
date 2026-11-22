#pragma once

#include "vector3.hpp"
#include <cmath>
#include "ray.hpp"

struct camera
{
    vector3 pos = vector3(0.f, 0.f, 0.f);
    vector3 rot = vector3(0.f, 0.f, 0.f);
    float fov = 110;
    uint width = 500;
    uint hight = 500;


    camera()
    {
        // nothing lol
    }

    camera(vector3 position, vector3 rotation, float fov)
    {
        this->pos = position;
        this->rot = rotation;
        this->fov = fov;
    }

    camera(vector3 position, vector3 rotation, float fov, uint width, uint hight)
    {
        this->pos = position;
        this->rot = rotation;
        this->fov = fov;
        this->width = width;
        this->hight = hight;
    }

    camera(uint width, uint hight, float fov)
    {
        this->fov = fov;
        this->width = width;
        this->hight = hight;
    }

    ray GetRay(uint x, uint y)
    {
        // calculate the direction and position of the ray for the rendering engine to shoot it off and do the rest
        // same as already, ortho for placeholder and testing:

        
        return ray(vector3((float)x, (float)y, 0.f) + vector3(0.f, 0.f, 100.f), vector3(0.f, 0.f, -1.f));
    }
};
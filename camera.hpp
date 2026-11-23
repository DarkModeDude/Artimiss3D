#pragma once

#include "vector3.hpp"
#include "RandomMath.hpp"
#include "ray.hpp"
#include <iostream>

struct camera
{
    vector3 pos = vector3(0.f, 0.f, 10.f);
    vector3 rot = vector3(0.f, 0.f, -1.f);
    float fov = 90;
    uint width = 300;
    uint hight = 300;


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
        // return ray(this->pos, this->rot.rotated(vector3(((float)x/width)*(this->fov*(pi/180)), ((float)y/hight)*(this->fov*(pi/180)), 0.f)));
        ray result = ray(this->pos, this->rot.rotated(vector3(degreesToRadians(MapRange(0.f, (float)this->width, -(fov*0.5), (fov*0.5), (float)x)), degreesToRadians(MapRange(0.f, (float)this->hight, -(fov*0.5), (fov*0.5), (float)y)), 0.f)));
        // result.pos.log();
        // result.dir.log();
        // std::cout << "------" << std::endl;
        return result;
    }
};
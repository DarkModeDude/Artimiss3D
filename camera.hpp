#pragma once

#include "vector3.hpp"
#include "RandomMath.hpp"
#include "ray.hpp"
#include <iostream>

struct camera
{
    vector3 pos = vector3();
    vector3 rot = vector3();
    float fov = 90;
    float Xfov;
    float Yfov;
    uint width = 300;
    uint hight = 300;

    void CalculateFov()
    {
        if (this->width > this->hight)
        {
            this->Xfov = this->fov;
            this->Yfov = (this->fov/this->width) * this->hight;
        }
        else if (this->hight > this->width)
        {
            this->Yfov = this->fov;
            this->Xfov = (this->fov/this->hight) * this->width;
        }
        else // they are the same
        {
            this->Xfov = this->fov;
            this->Yfov = this->fov;
        }
    }

    camera()
    {
        CalculateFov();
    }

    camera(vector3 position, vector3 rotation, float fov)
    {
        this->pos = position;
        this->rot = rotation;
        this->fov = fov;
        CalculateFov();
    }

    camera(vector3 position, vector3 rotation, float fov, uint width, uint hight)
    {
        this->pos = position;
        this->rot = rotation;
        this->fov = fov;
        this->width = width;
        this->hight = hight;
        CalculateFov();
    }

    camera(uint width, uint hight, float fov)
    {
        this->fov = fov;
        this->width = width;
        this->hight = hight;
        CalculateFov();
    }

    ray GetRay(uint x, uint y)
    {
        vector3 CamRight = this->rot.Crossproduct(vector3(0.f, 0.f, 1.f)).normalized();
        vector3 CamUp = this->rot.Crossproduct(CamRight).normalized();
        
        vector3 raydir = this->rot;
        raydir = raydir.RodrigRotated(degreesToRadians(MapRange(0.f, (float)this->width, -(this->Xfov*0.5), (this->Xfov*0.5), (float)x)), CamUp);
        raydir = raydir.RodrigRotated(degreesToRadians(MapRange(0.f, (float)this->hight, -(this->Yfov*0.5), (this->Yfov*0.5), (float)y)), CamRight);

        // calculate the direction and position of the ray for the rendering engine to shoot it off and do the rest
        ray result = ray(this->pos, raydir);
        return result;
    }
};
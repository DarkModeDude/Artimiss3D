#pragma once

#include "vector3.hpp"
#include "RandomMath.hpp"
#include "ray.hpp"
#include <iostream>

struct camera
{
private:
    float Xfov;
    float Yfov;

    // allows for non square image ratios without distortion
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

public:
    vector3 pos = vector3();
    vector3 dir = vector3();
    float fov = 90;
    uint width = 300;
    uint hight = 300;
    float roll = 0.f;

    // default constructor
    camera()
    {
        CalculateFov();
    }

    // simple constructor
    camera(vector3 position, vector3 direction, float fov)
    {
        this->pos = position;
        this->dir = direction.normalized();
        this->fov = fov;
        CalculateFov();
    }

    // full constructor
    camera(vector3 position, vector3 direction, float fov, uint width, uint hight, float roll)
    {
        this->pos = position;
        this->dir = direction.normalized();
        this->fov = fov;
        this->width = width;
        this->hight = hight;
        CalculateFov();
        this->roll = roll;
    }

    // set the render output ratio (since it also requires a function call to correctly calculate the vertical and horizontal fov-es separately)
    void SetRes(uint width, uint hight)
    {
        this->width = width;
        this->hight = hight;
        CalculateFov();
    }

    // calculate the direction and position of the ray based on the direction of the camera and the pixel cords for the rendering engine to shoot it off and do the rest
    ray GetRay(uint x, uint y)
    {
        vector3 CamRight = this->dir.Crossproduct(vector3(0.f, 0.f, 1.f)).normalized();
        if (CamRight.GetMag() < 1e-6f || std::isnan(CamRight.GetMag()) == 1) // in case the dir and the world up vectors are orthogonal
        {
            CamRight = vector3(1.f, 0.f, 0.f);
        }

        vector3 CamUp = this->dir.Crossproduct(CamRight).normalized();
        
        vector3 raydir = this->dir;
        raydir = raydir.RodrigRotated(degreesToRadians(MapRange(0.f, (float)this->width, -(this->Xfov*0.5), (this->Xfov*0.5), (float)x)), CamUp); // horizontal rotation
        raydir = raydir.RodrigRotated(degreesToRadians(MapRange(0.f, (float)this->hight, -(this->Yfov*0.5), (this->Yfov*0.5), (float)y)), CamRight); // vertical rotation
        raydir = raydir.RodrigRotated(degreesToRadians(this->roll), this->dir); // another for camera roll
        return ray(this->pos, raydir);
    }

    // point the camera at a specific vector
    void LookAt(vector3 Point)
    {
        this->dir = (Point - this->pos).normalized();
    }
}; // wow, exactly 100 lines, thats pretty crazy cool!
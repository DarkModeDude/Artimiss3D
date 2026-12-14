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
        return this->pos.dist(point) - 200.f;
    }

    virtual vector3 GetNormal(vector3 point, float precision=0.0001f)
    {
        float BaseValue = this->SDF(point);
        float Xvalue = this->SDF(point + vector3(precision, 0.f, 0.f));
        float Yvalue = this->SDF(point + vector3(0.f, precision, 0.f));
        float Zvalue = this->SDF(point + vector3(0.f, 0.f, precision));
        return vector3(Xvalue - BaseValue, Yvalue - BaseValue, Zvalue - BaseValue).normalized();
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
        this->radius = radius;
    }

    float SDF(vector3 point)
    {
        return this->pos.dist(point) - radius;
    }
};

struct cube: shape
{
    float size = 10.f;

    cube()
    {
        this->pos = vector3(0.f, 0.f, 0.f);
        this->rot = vector3(0.f, 0.f, 0.f);
        this->scale = vector3(1.f, 1.f, 1.f);
    }

    // simple basic constructor:
    cube(vector3 position, vector3 rotation, vector3 scale)
    {
        this->pos = position;
        this->rot = rotation;
        this->scale = scale;
    }
    
    cube(float size)
    {
        this->size = size/2;
    }

    cube(vector3 position, vector3 rotation, vector3 scale, float size)
    {
        this->pos = position;
        this->rot = rotation;
        this->scale = scale;
        this->size = size;
    }

    float SDF(vector3 point) // i... kinda understand? ill figure it out fully when i sleep again...
    {
        float distX = std::abs(point.x - this->pos.x) - size;
        float distY = std::abs(point.y - this->pos.y) - size;
        float distZ = std::abs(point.z - this->pos.z) - size;

        float outside = std::sqrt(std::max(distX, 0.0f) * std::max(distX, 0.0f) + std::max(distY, 0.0f) * std::max(distY, 0.0f) + std::max(distZ, 0.0f) * std::max(distZ, 0.0f));
        float inside = std::min(std::max(distX, std::max(distY, distZ)), 0.0f);
        return outside + inside;
    }
};
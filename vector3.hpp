#pragma once

#include "RandomMath.hpp"
#include <iostream>

struct vector3
{
    
    float x = 0.f;
    float y = 0.f;
    float z = 0.f;

    // default constructor
    vector3 ()
    {
        // its litterly already set up lol
    }

    // standard constructor
    vector3 (float x, float y, float z)
    {
        this->x = x;
        this->y = y;
        this->z = z;
    }

    // operators:

    // vector to vector:
    vector3 operator+ (vector3 other)
    {
        vector3 result = *this;
        result.x += other.x;
        result.y += other.y;
        result.z += other.z;
        return result;
    }

    vector3 operator- (vector3 other)
    {
        vector3 result = *this;
        result.x -= other.x;
        result.y -= other.y;
        result.z -= other.z;
        return result;
    }

    vector3 operator* (vector3 other)
    {
        vector3 result = *this;
        result.x *= other.x;
        result.y *= other.y;
        result.z *= other.z;
        return result;
    }

    vector3 operator/ (vector3 other)
    {
        vector3 result = *this;
        result.x /= other.x;
        result.y /= other.y;
        result.z /= other.z;
        return result;
    }

    // vector to float:
    vector3 operator* (float scalar)
    {
        vector3 result = *this;
        result.x *= scalar;
        result.y *= scalar;
        result.z *= scalar;
        return result;
    }

    vector3 operator/ (float scalar)
    {
        vector3 result = *this;
        result.x /= scalar;
        result.y /= scalar;
        result.z /= scalar;
        return result;
    }

    // self operation equivelents:

    // vector to vector versions:
    void operator*= (vector3 other)
    {
        *this = *this * other;
    }

    void operator/= (vector3 other)
    {
        *this = *this / other;
    }

    void operator+= (vector3 other)
    {
        *this = *this + other;
    }

    void operator-= (vector3 other)
    {
        *this = *this - other;
    }

    // vector to float versions:

    void operator*= (float scalar)
    {
        *this = *this * scalar;
    }

    void operator/= (float scalar)
    {
        *this = *this / scalar;
    }

    // actual functions and such:

    float dist(vector3 other)
    {
        return std::sqrt(((this->x - other.x) * (this->x - other.x)) + ((this->y - other.y) * (this->y - other.y)) + ((this->z - other.z) * (this->z - other.z)));
    }


    // ah finally, this took so long to understand!
    vector3 RodrigRotate(vector3 axis, float theta)
    {
        vector3 vOrth = axis * (this->dot(axis));
        vector3 vPurp = *this - vOrth;
        return (vOrth + ((vPurp * std::cos(theta)) + (axis.Crossproduct(vPurp) * std::sin(theta))));
    }

    vector3 rotatedZ(float RotationAmount, vector3 PivotPoint=vector3(0.f, 0.f, 0.f))
    {
        vector3 ihat(1.f, 0.f, 0.f);
        vector3 jhat(0.f, 1.f, 0.f);
        vector3 khat(0.f, 0.f, 1.f);

        vector3 RelitivePoint = *this - PivotPoint;


        ihat = vector3(std::cos(RotationAmount), std::sin(RotationAmount), 0.f);
        jhat = vector3(std::cos(RotationAmount + pi/2), std::sin(RotationAmount + pi/2), 0.f);
        khat = vector3(0.f, 0.f, 1.f);

        return (ihat * RelitivePoint.x) + (jhat * RelitivePoint.y) + (khat * RelitivePoint.z) + PivotPoint;
    }


    vector3 rotatedX(float RotationAmount, vector3 PivotPoint=vector3(0.f, 0.f, 0.f))
    {
        vector3 ihat(1.f, 0.f, 0.f);
        vector3 jhat(0.f, 1.f, 0.f);
        vector3 khat(0.f, 0.f, 1.f);

        vector3 RelitivePoint = *this - PivotPoint;


        ihat = vector3(1.f, 0.f, 0.f);
        jhat = vector3(0.f, std::cos(RotationAmount), std::sin(RotationAmount));
        khat = vector3(0.f, std::cos(RotationAmount + pi/2), std::sin(RotationAmount + pi/2));

        return (ihat * RelitivePoint.x) + (jhat * RelitivePoint.y) + (khat * RelitivePoint.z) + PivotPoint;
    }


    vector3 rotatedY(float RotationAmount, vector3 PivotPoint=vector3(0.f, 0.f, 0.f))
    {
        vector3 ihat(1.f, 0.f, 0.f);
        vector3 jhat(0.f, 1.f, 0.f);
        vector3 khat(0.f, 0.f, 1.f);

        vector3 RelitivePoint = *this - PivotPoint;


        ihat = vector3(std::sin(RotationAmount + pi/2), 0.f, std::cos(RotationAmount + pi/2));
        jhat = vector3(0.f, 1.f, 0.f);
        khat = vector3(std::sin(RotationAmount), 0.f, std::cos(RotationAmount));

        return (ihat * RelitivePoint.x) + (jhat * RelitivePoint.y) + (khat * RelitivePoint.z) + PivotPoint;
    }

    void rotate(vector3 RotationVector, vector3 PivotPoint=vector3(0.f, 0.f, 0.f))
    {
        *this = this->rotatedX(RotationVector.x, PivotPoint).rotatedY(RotationVector.y, PivotPoint).rotatedZ(RotationVector.z, PivotPoint);
    }

    vector3 rotated(vector3 RotationVector, vector3 PivotPoint=vector3(0.f, 0.f, 0.f))
    {
        vector3 result = *this;
        result.rotate(RotationVector, PivotPoint);
        return result;
    }

    float dot(vector3 other)
    {
        return (this->x * other.x) + (this->y * other.y) + (this->z * other.z);
    }

    // i dont fully understand this yet, i must learn it later, i need to have a full and complete understanding of every component in artimiss
    vector3 Crossproduct(vector3 other)
    {
        return vector3(
            this->y * other.z - this->z * other.y,
            this->z * other.x - this->x * other.z,
            this->x * other.y - this->y * other.x
        );
    }

    float GetMag()
    {
        return this->dist(vector3(0.f, 0.f, 0.f));
    }

    void normalize()
    {
        *this /= this->GetMag();
    }

    vector3 normalized()
    {
        vector3 result = *this;
        result.normalize();
        return result;
    }

    void log()
    {
        std::cout << "vector3 at: x: " << this->x << ", y: " << this->y << ", z: " << this->z << std::endl;
    }
};
#pragma once

#include <iostream>
#include <cstdlib>

#include "color.hpp"
#include "image.hpp"
#include "pickcells/pickcells.hpp"
#include "vector3.hpp"

#include <cmath>



// structure for storeing the code for the rendering engine basically:
struct Engine
{
    float g = 0.f;
    // engine variables
    uint16_t width = 500; uint16_t hight = 500;
    image OutputRender;

    // default constructor
    Engine ()
    {
        OutputRender = image(this->width, this->hight, 3); // set the image to a blank image lol
    };

    // width and hight constructor:
    Engine (uint16_t width, uint16_t hight)
    {
        this->width = width; this->hight = hight; // set the variables
        OutputRender = image(this->width, this->hight, 3); // set the image to a blank image
    };

    // basically a fragment shader:
    color ComputePixel(uint x, uint y)
    {
        vector3 center(((float)this->width) / 2, ((float)this->hight) / 2, 0.f);
        vector3 current((float)x, (float)y, 0.f);
        
        vector3 point = center + vector3(0.f, 0.f, 60.f);
        // point.rotate(vector3(g, g/12, g/3), center); // these are both the same, i just wanted to test both
        point = point.rotated(vector3(g, g/12, g/3), center);

        uint8_t value = (uint8_t)(current.dist(point));
        uint8_t ValueAndDot = point.dot(vector3(0.f, 0.f, 1.f))*value;
        return color(ValueAndDot, ValueAndDot, ValueAndDot);
    }

    // function to compute the render and then return the rendered image:
    image ComputeRender()
    {
        for (uint x = 0; x < this->width; x++)
        {
            for (uint y = 0; y < this->hight; y++)
            {
                this->OutputRender.SetPixel(x, y, ComputePixel(x, y));
            }
        }
        g += 0.5f;
        return OutputRender;
    };
};
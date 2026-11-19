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

        float dist = std::sqrt(((current.x - center.x) * (current.x - center.x)) + ((current.y - center.y) * (current.y - center.y)));
        uint8_t value = static_cast<uint8_t>(dist);
        return color(value, value, value);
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
        return OutputRender;
    };
};
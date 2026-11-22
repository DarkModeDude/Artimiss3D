#pragma once

#include <iostream>
#include <cstdlib>
#include <vector>

#include "color.hpp"
#include "image.hpp"
#include "pickcells/pickcells.hpp"
#include "vector3.hpp"
#include "primatives.hpp"

#include <cmath>



// structure for storeing the code for the rendering engine basically:
struct Engine
{
    float g = -100.f;
    // engine variables
    uint16_t width = 500; uint16_t hight = 500;
    image OutputRender;
    std::vector<shape*> SceneData;

    // testing and temp variables:
    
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
    
    void send(std::vector<shape*> data)
    {
        this->SceneData = data;
    }

    // basically a fragment shader:
    color ComputePixel(uint x, uint y)
    {
        vector3 CurrentPosition((float)x, (float)y, g);

        uint8_t value = 0.f;
        for (int i = 0; i < SceneData.size(); i++)
        {
            if (SceneData[i]->SDF(CurrentPosition) <= 0.f)
            {
                value = 255;
            }
        }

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
        g += 0.3f;
        return OutputRender;
    };
};
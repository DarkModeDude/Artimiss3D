#pragma once

#include <iostream>
#include <cstdlib>
#include <vector>

#include "color.hpp"
#include "image.hpp"
#include "pickcells/pickcells.hpp"
#include "vector3.hpp"
#include "primatives.hpp"
#include "ray.hpp"
#include "camera.hpp"

#include <cmath>



// structure for storeing the code for the rendering engine basically:
struct Engine
{
    // engine variables
    uint16_t width = 300; uint16_t hight = 300;
    image OutputRender;
    std::vector<shape*> SceneData;
    camera ActiveCamera = camera();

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
        ray RayCast = ActiveCamera.GetRay(x, y);
        vector3 CurrentPosition = RayCast.pos;
        uint8_t value = 0.f;
        for (int g = 0; g <= 100; g++)
        {
            float MinDist = 4096.f;
            // for (int i = 0; i < SceneData.size(); i++)
            // {
                MinDist = std::min(std::max(SceneData[0]->SDF(CurrentPosition), SceneData[1]->SDF(CurrentPosition)), MinDist);
                if (MinDist <= 0.0001f)
                {
                    return color(255, 255, 255);
                }
            // }
            CurrentPosition += (RayCast.dir * MinDist);
        }
        return color(0, 0, 0);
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
        ActiveCamera.rot.rotate(vector3(0.01f, 0.f, 0.f));
        ActiveCamera.rot.log();
        return OutputRender;
    };
};
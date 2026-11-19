#pragma once

#include <iostream>
#include <cstdlib>

#include "color.hpp"
#include "image.hpp"
#include "pickcells/pickcells.hpp"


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

    // function to compute the render and then return the rendered image:
    image ComputeRender()
    {
        OutputRender.SetPixel(10, 15, color(255, 255, 255)); // this is example code for "computing the render"
        return OutputRender;
    };
};
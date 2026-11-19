#pragma once

#include <iostream>
#include <cstdlib>

#include "color.hpp"
#include "image.hpp"
#include "pickcells/pickcells.hpp"

struct Engine
{
    uint16_t width = 500; uint16_t hight = 500;
    image OutputRender;

    Engine ()
    {
        OutputRender = image(this->width, this->hight, 3);
    };

    Engine (uint16_t width, uint16_t hight)
    {
        this->width = width; this->hight = hight;
        OutputRender = image(this->width, this->hight, 3);
    };

    image ComputeRender()
    {
        OutputRender.SetPixel(10, 15, color(255, 255, 255));
        return OutputRender;
    };
};
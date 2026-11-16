#pragma once

#include <cstdlib>

#include "color.hpp"

struct image
{
    uint width; uint hight; uint ChannelNum;
    
    uint* data = nullptr;

    image (uint width, uint hight, uint ChannelNum)
    {
        this->width = width; this->hight = hight; this->ChannelNum = ChannelNum;
        data = (uint*)malloc(width * hight * ChannelNum);
    }

    void setPixel (uint x, uint y, color SetColor)
    {
        // make some checks, set the color
    }
};
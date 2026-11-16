#pragma once

#include <cstdlib>

#include "color.hpp"

struct image
{
    uint width; uint hight; uint ChannelsNum;
    
    uint* data = nullptr;

    image (uint width, uint hight, uint ChannelsNum)
    {
        this->width = width; this->hight = hight; this->ChannelsNum = ChannelsNum;
        data = (uint*)malloc(width * hight * ChannelsNum);
    }

    void SetPixel (uint x, uint y, color SetColor)
    {
        // make some checks, set the color
        if (SetColor.ChannelsNum == this->ChannelsNum)
        {
            for (uint i = 0; i <= this->ChannelsNum; i++)
            {
                this->data[this->ChannelsNum * (x + (y * this->width)) + i] = *(SetColor.data + i);
            }
        }
        else
        {
            throw std::invalid_argument("set pixel to color with differnt number of color channels");
        }
    }

    color GetPixel(uint x, uint y)
    {
        return color(this->data[this->ChannelsNum * (x + (y * this->width))], this->data[this->ChannelsNum * (x + (y * this->width)) + 1], this->data[this->ChannelsNum * (x + (y * this->width))] + 2);
    }

};
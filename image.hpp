#pragma once

#include <cstdlib>

#include "color.hpp"

struct image
{
    uint width; uint hight; uint8_t ChannelsNum;
    
    uint8_t* data = nullptr;

    image ()
    {
        this->width = 500 ; this->hight = 500; this->ChannelsNum = 3;
    }

    image (uint width, uint hight, uint8_t ChannelsNum)
    {
        this->width = width; this->hight = hight; this->ChannelsNum = ChannelsNum;
        data = static_cast<uint8_t*>(std::calloc(width * hight * ChannelsNum, sizeof(uint8_t)));
    }

    void SetPixel (uint x, uint y, color SetColor)
    {
        // make some checks, set the color
        if (SetColor.ChannelsNum == this->ChannelsNum)
        {
            for (uint i = 0; i < this->ChannelsNum; i++)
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
        return color(this->data[this->ChannelsNum * (x + (y * this->width))], this->data[this->ChannelsNum * (x + (y * this->width)) + 1], this->data[this->ChannelsNum * (x + (y * this->width)) + 2]);
    }
};
#pragma once

#include <cstdlib>
#include "color.hpp"


// image structure for efficiently storing moving and managing images in memory:
struct image
{
    // the data that the image stores
    uint width; uint hight; uint8_t ChannelsNum;
    uint8_t* data = nullptr;

    // default constructor:
    image ()
    {
        this->width = 500 ; this->hight = 500; this->ChannelsNum = 3; // basic sRGB 500 x 500 image (for basic renders)
    }

    // width hight and channel setting constructor:
    image (uint width, uint hight, uint8_t ChannelsNum)
    {
        this->width = width; this->hight = hight; this->ChannelsNum = ChannelsNum; // set the variables
        data = static_cast<uint8_t*>(std::calloc(width * hight * ChannelsNum, sizeof(uint8_t))); // allocate the correct size of memory needed to store that image
    }

    // function for setting a pixel of the image to a specific color from the color struct:
    void SetPixel (uint x, uint y, color SetColor)
    {
        if (SetColor.ChannelsNum == this->ChannelsNum) // check to make sure the channels count is the same
        {
            for (uint i = 0; i < this->ChannelsNum; i++)
            {
                this->data[this->ChannelsNum * (x + (y * this->width)) + i] = *(SetColor.data + i); // grab the channel from the color's memory chunk and set our memory in that pixel's memory position to it... jargon i know
            }
        }
        else // if its not the same number of channels, throw an error lol
        {
            throw std::invalid_argument("set pixel to color with different number of color channels");
        }
    }

    // a function for reading the pixel information from the image data structure:
    color GetPixel(uint x, uint y)
    {
        return color(this->data[this->ChannelsNum * (x + (y * this->width))], this->data[this->ChannelsNum * (x + (y * this->width)) + 1], this->data[this->ChannelsNum * (x + (y * this->width)) + 2]);
    }
};
#pragma once

struct color
{
    uint ChannelsNum;
    uint8_t* data;

    color (uint ChannelsNum)
    {
        this->ChannelsNum = ChannelsNum;
        this->data = static_cast<uint8_t*>(std::calloc(ChannelsNum, sizeof(uint8_t)));
    }
    
    color (uint8_t r, uint8_t g, uint8_t b)
    {
        this->ChannelsNum = 3;
        this->data = static_cast<uint8_t*>(std::calloc(ChannelsNum, sizeof(uint8_t)));
        this->data[0] = r;
        this->data[1] = g;
        this->data[2] = b;
    }
};
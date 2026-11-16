struct color
{
    uint ChannelsNum;
    uint* data;

    color (uint ChannelsNum)
    {
        this->ChannelsNum = ChannelsNum;
        this->data = (uint*)malloc(ChannelsNum);
    }
    
    color (uint8_t r, uint8_t g, uint8_t b)
    {
        this->ChannelsNum = 3;
        this->data = (uint*)malloc(ChannelsNum);
        this->data[0] = r;
        this->data[1] = g;
        this->data[2] = b;
    }
};
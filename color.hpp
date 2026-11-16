struct color
{
    uint ChannelsNum;
    uint* data;

    color (uint ChannelsNum)
    {
        this->ChannelsNum = ChannelsNum;
        data = (uint*)malloc(ChannelsNum);
    }
};
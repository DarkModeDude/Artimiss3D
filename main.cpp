// main file

#include <iostream>

#include "pickcells/pickcells.hpp"
#include "image.hpp"

#include "EngineDummy.hpp"

int main()
{
    uint width = 100; uint hight = 100;
    
    Engine RenderEngine(static_cast<uint16_t>(width), static_cast<uint16_t>(hight));

    start(width, hight);

    while (true)
    {
        for (uint x = 0; x < width; x++)
        {
            for (uint y = 0; y < hight; y++)
            {
                // color PixelColor = CoolImage.GetPixel(x, y);
                // SetPixel({x, y}, PixelColor);
            }
        }
        DisplayFrame();
    }
    return 0;
}
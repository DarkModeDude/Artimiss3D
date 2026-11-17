// main file

#include <iostream>

#include "pickcells/pickcells.hpp"
#include "image.hpp"


int main()
{
    uint width = 100; uint hight = 100;
    image CoolImage(width, hight, 3);
    color testcolor(253, 255, 255);

    CoolImage.SetPixel(15, 25, testcolor);
    std::cout << CoolImage.GetPixel(0, 0).data[0] << std::endl;

    start(width, hight);

    while (true)
    {
        
        for (uint x = 0; x < width; x++)
        {
            for (uint y = 0; y < hight; y++)
            {
                color PixelColor = CoolImage.GetPixel(x, y);
                SetPixel({x, y}, {PixelColor.data[0], PixelColor.data[1], PixelColor.data[2]});
            }
        }
        DisplayFrame();
    }
    return 0;
}
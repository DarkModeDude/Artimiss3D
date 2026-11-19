#include <iostream>

#include "pickcells/pickcells.hpp"
#include "image.hpp"

#include "RenderEngine.hpp"

int main()
{
    uint width = 1000; uint hight = 1000; // "get" the width and hight
    
    Engine RenderEngine(static_cast<uint16_t>(width), static_cast<uint16_t>(hight)); // initialize the render engine

    start(width, hight); // start the pickcells system and initialize the graphical window to write the render too

    // frame loop:
    while (true)
    {
        image output = RenderEngine.ComputeRender(); // compute the render from the rendering engine

        // loop over each pixel on the window set up by pickcells
        for (uint x = 0; x < width; x++)
        {
            for (uint y = 0; y < hight; y++)
            {
                SetPixel({x, y}, output.GetPixel(x, y)); // and set the pixel to the color of that pixel on the render image from the rendering engine
            }
        }
        DisplayFrame(); // display that frame on the window
    }
    return 0; // end lol
}
#include <iostream>
#include <vector>

#include "pickcells/pickcells.hpp"
#include "image.hpp"
#include "RenderEngine.hpp"
#include "primatives.hpp"
#include "camera.hpp"
#include "RandomMath.hpp"


int main()
{
    uint width = 300; uint hight = 300; // "get" the width and hight
    
    // create the scene data and add objects to it:
    std::vector<shape*> objects;
    objects.push_back(new sphere(vector3(0.f, 0.f, 4.f), vector3(), vector3(), 1.f));
    objects.push_back(new sphere(vector3(0.f, 4.f, 0.f), vector3(), vector3(), 1.f));
    objects.push_back(new cube(vector3(0.f, 0.f, 0.f), vector3(), vector3(), 2.f));

    // create and set up camera and render engine objects:
    camera ActiveCamera = camera(vector3(10.f, 1.f, 0.f), vector3(0.f, 0.f, 0.f), 120.f, width, hight);
    Engine RenderEngine(static_cast<uint16_t>(width), static_cast<uint16_t>(hight)); // initialize the render engine

    start(width, hight); // start the pickcells system and initialize the graphical window to write the render too

    // frame loop:
    while (true)
    {
        // move the camera around the world origin
        ActiveCamera.pos.rotate(vector3(0.f, 0.1f, 0.f), vector3(0.f, 0.f, 0.f));
        // ActiveCamera.pos.rotate(vector3(0.14f, 0.f, 0.f), vector3(0.f, 0.f, 0.f));
        ActiveCamera.LookAt(vector3()); // and make it look at the center of the world.... lol

        RenderEngine.send(objects, ActiveCamera);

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
// main file

#include <iostream>
#include "pickcells/pickcells.hpp"


int main()
{
    start();
    std::cout << "testing testing, lets do this for one.. last.. time" << std::endl;
    SetPixel({250, 250}, {255, 255, 255});
    while (true)
    {
        DisplayFrame();
    };
    return 0;
}
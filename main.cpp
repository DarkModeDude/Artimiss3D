// main file

#include <iostream>

#include "pickcells/pickcells.hpp"
#include "image.hpp"


int main()
{
    image CoolImage(10, 10, 3);
    color testcolor(3);

    CoolImage.setPixel(0, 0, testcolor);

    return 0;
}
// main file

#include <iostream>

#include "pickcells/pickcells.hpp"
#include "image.hpp"


int main()
{
    image CoolImage(10, 10, 3);
    color testcolor(3);

    CoolImage.SetPixel(0, 0, testcolor);
    std::cout << CoolImage.GetPixel(0, 0).data[0] << std::endl;

    return 0;
}
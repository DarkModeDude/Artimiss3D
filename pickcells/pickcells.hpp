#pragma once

#include <SFML/Window.hpp>
#include <SFML/System.hpp>
#include <SFML/Graphics.hpp>

#include "../color.hpp"


enum FrameStat
{
    ok, quit, key
};

void start(uint WindowWidthC=500, uint WindowHightC=500);

FrameStat DisplayFrame();

void SetPixel(std::array<uint, 2> position, color NewPixelColor);

void WipeCanvas(color WipeColor);
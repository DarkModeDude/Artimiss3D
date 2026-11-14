#pragma once

#include <SFML/Window.hpp>
#include <SFML/System.hpp>
#include <SFML/Graphics.hpp>

enum FrameStat
{
    ok, quit, key
};

void start(uint WindowWidthC=500, uint WindowHightC=500);

FrameStat DisplayFrame();

void SetPixel(std::array<uint, 2> position, std::array<uint, 3> color);

void WipeCanvas(std::array<uint, 3> color={0, 0, 0});
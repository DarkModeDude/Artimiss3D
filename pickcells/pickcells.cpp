#include <iostream>
#include <SFML/Window.hpp>
#include <SFML/System.hpp>
#include <SFML/Graphics.hpp>

#include "../color.hpp"

enum FrameStat
{
    ok, quit, key
};


// global const variables:
uint WindowWidth = 500;
uint WindowHight = 500;
sf::RenderWindow window;
sf::Image Icanvas;

void start(uint WindowWidthC=500, uint WindowHightC=500)
{
    WindowHight = WindowHightC;
    WindowWidth = WindowWidthC;
    
    // canvas setup:
    sf::Image NewCanvas({WindowWidth, WindowHight}, sf::Color::Black);
    Icanvas = NewCanvas;
    
    // setup render window:
    window.create(sf::VideoMode({WindowWidth, WindowHight}), "test window");
}

FrameStat DisplayFrame()
{
    // handle inputs and events:
    while (const std::optional WindowEvent = window.pollEvent())
    {
        if (WindowEvent->is<sf::Event::Closed>())
        {
            window.close();
            return quit;
        }
        else
        {
            return ok;
        }
    }

    // convert the canvas into a sprite that can be renderd to the screen:
    sf::Texture Tcanvas;
    uint8_t JustaVariableToGetRidOfWarning = Tcanvas.loadFromImage(Icanvas); // it only has the variable to get rid of the warning, im so tired of the warning lol
    sf::Sprite Scanvas(Tcanvas);

    // send it to the window:
    window.clear();
    window.draw(Scanvas);
    window.display();

    return ok;
}

void SetPixel(std::array<uint, 2> position, color NewPixelColor)
{
    Icanvas.setPixel({position[0], position[1]}, sf::Color(NewPixelColor.data[0], NewPixelColor.data[1], NewPixelColor.data[2]));
}

void WipeCanvas(color WipeColor)
{
    sf::Image NewCanvas({WindowWidth, WindowHight}, sf::Color(WipeColor.data[0], WipeColor.data[1], WipeColor.data[2]));
    Icanvas = NewCanvas;
}
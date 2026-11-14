#include <iostream>
#include <SFML/Window.hpp>
#include <SFML/System.hpp>
#include <SFML/Graphics.hpp>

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
    Tcanvas.loadFromImage(Icanvas);
    sf::Sprite Scanvas(Tcanvas);

    // send it to the window:
    window.clear();
    window.draw(Scanvas);
    window.display();
}

void SetPixel(std::array<uint, 2> position, std::array<uint, 3> color)
{
    Icanvas.setPixel({position[0], position[1]}, sf::Color(color[0], color[1], color[2]));
}

void WipeCanvas(std::array<uint, 3> color={0, 0, 0})
{
    sf::Image NewCanvas({WindowWidth, WindowHight}, sf::Color(color[0], color[1], color[2]));
    Icanvas = NewCanvas;
}
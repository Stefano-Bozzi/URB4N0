#include <iostream>
#include "map.h"
#include <SFML/Graphics.hpp>
using namespace std;

int main(int argc, char *argv[])
{
    if (argc < 2)
    {
        cerr << "\033[1;31m\n\n"
             << "ERROR: no map image specified.\n"
             << "Please provide a PNG map file as a command-line argument.\n\n"
             << "\033[0m";
        return -1;
    }
    // load background image for window size
    string map_image_path = argv[1];
    sf::Image background_map;
    if (!background_map.loadFromFile(map_image_path))
    {
        cerr << "\033[1;31m\n\n"
             << "ERROR: Unable to load the map image.\n\n"
             << "\033[0m";
        return -1;
    }

    // create a window with width = 800, and height proportional to map image 800:1 = x:2
    sf::Vector2u img_size = background_map.getSize();
    uint w_w = 800;
    sf::Vector2u w_size = {w_w, static_cast<unsigned int>((w_w * img_size.y) / img_size.x)};
    sf::RenderWindow window(
        sf::VideoMode(w_size),
        "URB4N0" // window title
    );

    // run the program as long as the window is open
    while (window.isOpen())
    {
        // check all the window's events that were triggered since the last iteration of the loop
        while (const std::optional event = window.pollEvent())
        {
            // "close requested" event: we close the window
            if (event->is<sf::Event::Closed>())
                window.close();
        }

        // clear previous screen
        window.clear();

        // load an image for map - sf::Image is only for manipulations, texture and sprite for visualizing the image
        sf::Texture texture;
        if (!texture.loadFromFile(map_image_path))
        {
            cerr << "\033[1;31m\n\n"
                 << "ERROR: Unable to load the map image.\n\n"
                 << "\033[0m";
            return -1;
        }

        sf::Sprite sprite(texture);

        // resize the image
        float scale = static_cast<float>(w_w) / texture.getSize().x;
        sprite.setScale({scale, scale});

        window.draw(sprite);

        // display new screen
        window.display();
    }

    return 0;
}
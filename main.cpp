#include <iostream>
#include "map.h"
#include <SFML/Graphics.hpp>
using namespace std;

int main(int argc, char *argv[])
{
    if (argc < 3)
    {
        cerr << "\033[1;31m\n\n"
             << "[ERROR] Invalid arguments provided.\n"
             << "Please provide a PNG map image and a .pycgr/.pycgrc map data file.\n\n"
             << "Usage: ./build/urb4n0 <map_image.png> <map_data.pycgr>\n\n"
             << "\033[0m";
        return -1;
    }
    // Map setup -------------------------------------------------
    Map map(argv[2]);
    // graphic setup ---------------------------------------------
    // load background image for window size
    string map_image_path = argv[1];
    sf::Image background_map;
    if (!background_map.loadFromFile(map_image_path))
    {
        cerr << "\033[1;31m\n\n"
             << "[ERROR] Failed to load the background map image.\n"
             << "Please check the file path and ensure it is a valid image format.\n\n"
             << "\033[0m";
        return -1;
    }

    // create a window with width = 800, and height proportional to map image.
    sf::Vector2u img_size = background_map.getSize();
    uint w_w = 800;
    sf::Vector2u w_size = {w_w, static_cast<unsigned int>((w_w * img_size.y) / img_size.x)};
    sf::RenderWindow window(
        sf::VideoMode(w_size),
        "URB4N0" // window title
    );

    // load an image for map - sf::Image is only for manipulations, texture and sprite for visualizing the image
    sf::Texture texture;
    if (!texture.loadFromFile(map_image_path))
    {
        cerr << "\033[1;31m\n\n"
             << "[ERROR] Failed to load the map texture.\n"
             << "Please check the file path and ensure it is a valid image format.\n\n"
             << "\033[0m";
        return -1;
    }

    sf::Sprite sprite(texture);

    /// Scale the sprite to fit the window width
    float scale = static_cast<float>(w_w) / texture.getSize().x;
    sprite.setScale({scale, scale});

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
        window.draw(sprite);

        for (int i=0; i < map.get_node_n(); i++){
            sf::CircleShape shape(2.f);
            shape.setPosition({map.get_x(i), map.get_y(i)});
            // set the shape color to green
            shape.setFillColor(sf::Color(125, 125, 125,150));

            window.draw(shape);
        }

        /// Display the new frame
        window.display();
    }

    return 0;
}
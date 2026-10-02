#include <iostream>
#include "map.h"
#include <SFML/Graphics.hpp>
#include <optional>
#include <cmath>

using namespace std;

int main(int argc, char *argv[])
{
    if (argc < 3)
    {
        cerr << "\033[1;31m\n\n"
             << "[ERROR] Invalid arguments provided.\n"
             << "Please provide a PNG map image and a .pycgr/.pycgrc map data file.\n\n"
             << "Usage: ./build/urb4n0 <map_image.png> <map_data.pycgr> [img_min_long img_min_lat img_max_long img_max_lat]\n\n"
             << "\033[0m";
        return -1;
    }

    float min_x, min_y, max_x, max_y;

    // Map setup -------------------------------------------------

    std::optional<Map> map;
    try
    {
        map.emplace(argv[2]);
    }
    catch (const std::exception &e)
    {
        std::cerr << e.what() << '\n';
        return -1;
    }

    // try read borders
    if (argc >= 7)
    {
        try
        {
            min_x = stof(argv[3]);
            min_y = stof(argv[4]);
            max_x = stof(argv[5]);
            max_y = stof(argv[6]);
        }
        catch (const exception &e)
        {
            cerr << "\033[1;31m[ERROR] Invalid coordinate format. Please provide numeric values.\033[0m\n";
            return -1;
        }
    }
    else
    {
        // Using map borders
        min_x = map->get_min_x();
        min_y = map->get_min_y();
        max_x = map->get_max_x();
        max_y = map->get_max_y();
    }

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

    // variables for selecting nodes and mouse click
    int start_node_id = -1;
    int end_node_id = -1;

    // run the program as long as the window is open
    while (window.isOpen())
    {
        // flag for click
        bool click_flag = false;

        // check all the window's events that were triggered since the last iteration of the loop
        while (const std::optional event = window.pollEvent())
        {
            // "close requested" event: we close the window
            if (event->is<sf::Event::Closed>())
                window.close();

            // register click event
            // if (sf::Mouse::isButtonPressed(sf::Mouse::Button::Left)) documentation example
            if (event->is<sf::Event::MouseButtonPressed>()) // is pressed
            {
                if (event->getIf<sf::Event::MouseButtonPressed>()->button == sf::Mouse::Button::Left) // the object button from the event-getIf ... (not so clear but it works)
                    click_flag = true;
            }
        }

        // get RELATIVE mouse position
        sf::Vector2i mouse_pos = sf::Mouse::getPosition(window);

        // clear previous screen
        window.clear();
        window.draw(sprite);

        // main node cicle
        for (int i = 0; i < map->get_node_n(); i++)
        {
            // get node windows pos
            float x = (map->get_x(i) - min_x) /
                      (max_x - min_x) *
                      w_w;

            float y = (max_y - map->get_y(i)) /
                      (max_y - min_y) *
                      w_size.y;

            float dist = sqrt((x - mouse_pos.x) * (x - mouse_pos.x) + (y - mouse_pos.y) * (y - mouse_pos.y));

            // click behaviour
            if (click_flag && dist < 5)
            {
                if (start_node_id == -1)
                {
                    start_node_id = i;
                }
                else if ((end_node_id == -1) && (i != start_node_id))
                {
                    end_node_id = i;
                }
                else
                {
                    start_node_id = i;
                    end_node_id = -1;
                }
                click_flag = false;
            }

            // draw node only if selected or saved as start or finish node
            if (i == start_node_id)
            {
                sf::CircleShape shape(6.f);
                shape.setFillColor(sf::Color(0, 250, 0, 250));
                shape.setOrigin({shape.getRadius(), shape.getRadius()});
                shape.setPosition({x, y});
                window.draw(shape);
            }
            else if (i == end_node_id)
            {
                sf::CircleShape shape(6.f);
                shape.setFillColor(sf::Color(250, 0, 0, 250));
                shape.setOrigin({shape.getRadius(), shape.getRadius()});
                shape.setPosition({x, y});
                window.draw(shape);
            }
            else if (dist < 5)
            {
                sf::CircleShape shape(6.f);
                shape.setFillColor(sf::Color(125, 125, 250, 175));
                shape.setOrigin({shape.getRadius(), shape.getRadius()});
                shape.setPosition({x, y});
                window.draw(shape);
            }
        }

        /// Display the new frame
        window.display();
    }

    return 0;
}
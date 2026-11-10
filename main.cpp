#include <iostream>
#include "map.h"
#include "graph.h"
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
             << "Usage: ./build/urb4n0 <map_image.png> <map_data.pycgr> [priority-queue|matrix] [space|time] [img_min_long] [img_min_lat] [img_max_long] [img_max_lat]\n\n"
             << "\033[0m";
        return -1;
    }

    // Lettura argomenti opzionali: [priority-queue | matrix], [space | time] e coordinate
    string implementation = "matrix";
    string metrics = "space";
    if (argc >= 4)
        implementation = argv[3];
    if (argc >= 5)
        metrics = argv[4];

    float min_x, min_y, max_x, max_y;

    // Map setup -------------------------------------------------
    Map map;
    try
    {
        map = Map(argv[2]);
    }
    catch (const std::exception &e)
    {
        std::cerr << e.what() << '\n';
        return -1;
    }

    // try read borders
    // try read borders
    if (argc >= 6)
    {
        try
        {
            if (argc < 9)
                throw std::invalid_argument("Missing coordinates");
            min_x = stof(argv[5]);
            min_y = stof(argv[6]);
            max_x = stof(argv[7]);
            max_y = stof(argv[8]);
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
        min_x = map.get_min_x();
        min_y = map.get_min_y();
        max_x = map.get_max_x();
        max_y = map.get_max_y();
    }

    // Creazione della struttura dati del grafo (Matrice oppure Lista di Adiacenza)
    Graph graph(map, implementation, metrics);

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

    // flag for dijkstra cicle is-runnig
    bool running_flag = false;
    // flag for redy to run
    bool is_ready_flag = false;

    // starting node id
    int start_id = 0;
    // ending node id
    int end_id = 0;

    // contatore per animare a schermo i nodi visitati in S
    int drawn_visited = 0;
    int path_drawn = 0;

    // texture for visited but not definitve nodes in final animation
    sf::RenderTexture visited_texture(w_size);
    visited_texture.clear(sf::Color::Transparent);
    visited_texture.display();
    sf::Sprite visited_sprite(visited_texture.getTexture());

    // texture for definitve path nodes in final animation
    sf::RenderTexture path_texture(w_size);
    path_texture.clear(sf::Color::Transparent);
    path_texture.display();
    sf::Sprite path_sprite(path_texture.getTexture());

    // run the program as long as the window is open
    while (window.isOpen())
    {
        // flag for click
        bool click_flag = false;
        // flag for enter key
        bool enter_flag = false;

        is_ready_flag = (start_node_id != -1 && end_node_id != -1);

        // check all the window's events that were triggered since the last iteration of the loop
        while (const std::optional event = window.pollEvent())
        {
            // "close requested" event: we close the window
            if (event->is<sf::Event::Closed>())
                window.close();

            // register click event
            if (event->is<sf::Event::MouseButtonPressed>()) // is pressed
            {
                if (event->getIf<sf::Event::MouseButtonPressed>()->button == sf::Mouse::Button::Left)
                    if (running_flag == false)
                        click_flag = true;
            }

            // register enter event
            if (event->is<sf::Event::KeyPressed>()) // is pressed
            {
                if (event->getIf<sf::Event::KeyPressed>()->code == sf::Keyboard::Key::Enter)
                {
                    if (is_ready_flag == true)
                        enter_flag = true;
                }
            }
        }

        // get RELATIVE mouse position
        sf::Vector2i mouse_pos = sf::Mouse::getPosition(window);

        // clear previous screen
        window.clear();
        window.draw(sprite);

        if (enter_flag == true)
        {
            start_id = start_node_id;
            end_id = end_node_id;
            cout << "START NODE ID: " << start_id << "\n";
            cout << "END NODE ID: " << end_id << "\n";

            // Esegue Dijkstra e stampa a terminale tempi e aggiornamenti di D[v]
            graph.dijkstra(start_id, end_id);
            drawn_visited = 0;
            path_drawn = 0;
            running_flag = true;
            visited_texture.clear(sf::Color::Transparent);
            visited_texture.display();
            path_texture.clear(sf::Color::Transparent);
            path_texture.display();
        }
        else
        {
            // main node cicle
            for (int i = 0; i < map.get_node_n(); i++)
            {
                // get node windows pos
                float x = (map.get_x(i) - min_x) /
                          (max_x - min_x) *
                          w_w;

                float y = (max_y - map.get_y(i)) /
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

                        // to erase history for new run
                        graph.visited_order.clear();
                        graph.path.clear();
                        visited_texture.clear(sf::Color::Transparent);
                        visited_texture.display();
                        path_texture.clear(sf::Color::Transparent);
                        path_texture.display();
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
        }

        // START DIJKSTRA VISUALIZATION
        if (!graph.visited_order.empty())
        {
            // Avanza gradualmente il disegno dei nodi entrati in S
            if (running_flag)
            {
                int step = std::max(1, (int)(graph.visited_order.size() / 2000));
                int prev_drawn = drawn_visited;
                drawn_visited += step;
                if (drawn_visited >= (int)graph.visited_order.size())
                {
                    drawn_visited = graph.visited_order.size();
                    running_flag = false;
                }

                // 1. Disegna i nodi esplorati in S fino a end_id
                for (int k = prev_drawn; k < drawn_visited; k++)
                {
                    int u = graph.visited_order[k];
                    if (u == end_id)
                    {
                        running_flag = false;
                        break;
                    }
                    if (k == 0 || u == start_node_id)
                    {
                        continue;
                    }

                    float x = (map.get_x(u) - min_x) / (max_x - min_x) * w_w;
                    float y = (max_y - map.get_y(u)) / (max_y - min_y) * w_size.y;

                    int u_prec = graph.visited_order[k - 1];

                    float x_prev = (map.get_x(u_prec) - min_x) / (max_x - min_x) * w_w;
                    float y_prev = (max_y - map.get_y(u_prec)) / (max_y - min_y) * w_size.y;

                    // Change visited color
                    sf::CircleShape s_node_prev(2.5f);
                    s_node_prev.setFillColor(sf::Color(125, 125, 250, 150));
                    s_node_prev.setOrigin({s_node_prev.getRadius(), s_node_prev.getRadius()});
                    s_node_prev.setPosition({x_prev, y_prev});
                    visited_texture.draw(s_node_prev);

                    // set visiting color
                    sf::CircleShape s_node(2.5f);
                    s_node.setFillColor(sf::Color(230, 0, 115, 0)); // for now not necessary, maybe later
                    s_node.setOrigin({s_node.getRadius(), s_node.getRadius()});
                    s_node.setPosition({x, y});
                    visited_texture.draw(s_node);
                }
                visited_texture.display();
            }

            window.draw(visited_sprite);

            // 2. Quando l'esplorazione arriva a destinazione, disegna il cammino minimo
            if (!running_flag)
            {
                if (path_drawn < (int)graph.path.size())
                {
                    int step = 1;
                    int prev_path = path_drawn;
                    path_drawn += step;
                    if (path_drawn > (int)graph.path.size())
                        path_drawn = graph.path.size();

                    for (int k = prev_path; k < path_drawn; k++) // int k = 0; k < (int)graph.path.size(); k++
                    {
                        int u = graph.path[k];
                        if (u == start_node_id || u == end_node_id)
                            continue;

                        float x = (map.get_x(u) - min_x) / (max_x - min_x) * w_w;
                        float y = (max_y - map.get_y(u)) / (max_y - min_y) * w_size.y;

                        sf::CircleShape path_node(4.f);
                        path_node.setFillColor(sf::Color(148, 0, 211, 255));
                        path_node.setOrigin({path_node.getRadius(), path_node.getRadius()});
                        path_node.setPosition({x, y});
                        path_texture.draw(path_node);
                    }
                    path_texture.display();
                }
                window.draw(path_sprite);

                float x = (map.get_x(start_node_id) - min_x) / (max_x - min_x) * w_w;
                float y = (max_y - map.get_y(start_node_id)) / (max_y - min_y) * w_size.y;

                sf::CircleShape path_node(6.f);
                path_node.setFillColor(sf::Color(0, 250, 0, 255));
                path_node.setOrigin({path_node.getRadius(), path_node.getRadius()});
                path_node.setPosition({x, y});
                window.draw(path_node);
                x = (map.get_x(end_node_id) - min_x) / (max_x - min_x) * w_w;
                y = (max_y - map.get_y(end_node_id)) / (max_y - min_y) * w_size.y;

                path_node.setFillColor(sf::Color(250, 0, 0, 255));
                path_node.setOrigin({path_node.getRadius(), path_node.getRadius()});
                path_node.setPosition({x, y});
                window.draw(path_node);
            }
        }

        /// Display the new frame
        window.display();
    }

    return 0;
}
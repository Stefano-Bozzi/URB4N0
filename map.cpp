#include <iostream>
#include <map.h>
#include <fstream>
#include <sstream>

/// ------------- MAP FUNCTIONS -------------

/// Represent the constructor, starting from a file MUST occur to produce a map element.
Map::Map(std::string filename)
{
    std::string myline;
    // Read from the text file
    std::ifstream file(filename);

    // temporary variables for info extraction
    std::string temp_string;
    std::vector<std::string> temp_vars;
    map_node temp_node{0, 0.0, 0.0};
    map_edge temp_edge{0, 0, 0.0, 0.0};
    bool num_node_check = false;

    // Check file-opening
    if (!file.is_open())
    {
        std::cerr << "\033[1;31m\n\n"
                  << "Error: unable to open file properly.\n\n"
                  << "\033[0m";
    }

    else
    {
        // Use a while loop together with the getline() function to read the file line by line
        while (getline(file, myline))
        {
            // ignore empty or comment lines
            if (!((myline.empty()) || (myline[0] == '#')))
            {
                // stream the line into words
                std::istringstream iss(myline);
                while (iss >> temp_string)
                {
                    temp_vars.push_back(temp_string);
                }
                // if num_node_check is false and there is only one word is the number of nodes,
                // else of edges, else if there are 3 words are nodes, else edges
                if (temp_vars.size() == 1)
                {
                    if (num_node_check == false)
                    {
                        nodes_number = std::stoi(temp_vars[0]);
                        num_node_check = true;
                    }
                    else
                    {
                        edge_number = std::stoi(temp_vars[0]);
                        std::cerr << "\033[1;33m\n\n"
                                  << "Warning: check if bidirectional edge are count as 1 or 2 separated edges in edge_number.\n\n"
                                  << "\033[0m";
                    }
                }
                else if (temp_vars.size() == 3)
                {
                    temp_node.id = std::stoi(temp_vars[0]);
                    temp_node.pos_x = std::stof(temp_vars[1]);
                    temp_node.pos_y = std::stof(temp_vars[2]);
                    nodes[temp_node.id] = temp_node;
                }
                else if (temp_vars.size() == 6)
                {
                    temp_edge.id_start = std::stoi(temp_vars[0]);
                    temp_edge.id_finish = std::stoi(temp_vars[1]);
                    temp_edge.length = std::stof(temp_vars[2]);
                    temp_edge.speed_lim = std::stof(temp_vars[4]);
                    edges.push_back(temp_edge);
                    // if there are double direction edges are equal to have another edge directed backward.
                    if (std::stoi(temp_vars[5]) == 1)
                    {
                        temp_edge.id_start = std::stoi(temp_vars[1]);
                        temp_edge.id_finish = std::stoi(temp_vars[0]);
                        temp_edge.length = std::stof(temp_vars[2]);
                        temp_edge.speed_lim = std::stof(temp_vars[4]);
                        edges.push_back(temp_edge);
                    }
                }
                else
                {
                    std::cerr << "\033[1;31m\n\n"
                              << "Error during file parsing.\n\n"
                              << "\033[0m";
                }

                temp_vars.clear();
            }
        }
    }

    // Close the file
    file.close();

    std::cout << "\nFile uploaded correctly. map created with success!\n";
}

Map::~Map()
{
}
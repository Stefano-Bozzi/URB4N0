#include <iostream>
#include "map.h"
#include <fstream>
#include <sstream>

/// ------------- MAP FUNCTIONS -------------

/// Map constructor: parses a .pycgr file to build the map data structures.
Map::Map(std::string filename)
{
    std::string myline;
    // Open the text file for reading
    std::ifstream file(filename);

    // Temporary variables for information extraction
    std::string temp_string;
    std::vector<std::string> temp_vars;
    map_node temp_node{0, 0.0, 0.0};
    map_edge temp_edge{0, 0, 0.0, 0.0};
    bool num_node_check = false;

    // Check file-opening
    if (!file.is_open())
    {
        throw std::runtime_error("\033[1;31m\n\n[ERROR] Failed to open the map data file. Please verify the file path.\n\n\033[0m");
    }

    else
    {
        // Read the file line by line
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

                // Determine data type based on the number of tokens parsed
                // 1 word: total nodes or total edges count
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
                    }
                }
                // 3 words: Node definition (ID, Lat, Lon)
                else if (temp_vars.size() == 3)
                {
                    temp_node.id = std::stoi(temp_vars[0]);
                    if (!(temp_node.id >= 0))
                    {
                        throw std::runtime_error("\033[1;31m\n\n[ERROR] Negative node id encountered. Please check file .pycgrc\n\n\033[0m");
                    }
                    temp_node.pos_y = std::stof(temp_vars[1]);
                    temp_node.pos_x = std::stof(temp_vars[2]);
                    nodes[temp_node.id] = temp_node;
                }
                // 6 words: Edge definition (Start, Finish, Length, Type, Speed, Bidirectional)
                else if (temp_vars.size() == 6)
                {
                    temp_edge.id_start = std::stoi(temp_vars[0]);
                    temp_edge.id_finish = std::stoi(temp_vars[1]);
                    temp_edge.length = std::stof(temp_vars[2]);
                    temp_edge.speed_lim = std::stof(temp_vars[4]);
                    if ((!(temp_edge.id_start >= 0)) || (!(temp_edge.id_finish >= 0)) || (!(temp_edge.length >= 0)) || (!(temp_edge.speed_lim >= 0)))
                    {
                        throw std::runtime_error("\033[1;31m\n\n[ERROR] Negative quantity in edge definition encountered (Start, Finish, Length, Type, Speed). Please check file .pycgrc\n\n\033[0m");
                    }
                    edges.push_back(temp_edge);

                    // Handle bidirectional edges by appending a reverse edge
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
                    throw std::runtime_error("\033[1;31m\n\n[ERROR] Malformed data encountered. Please ensure the file strictly follows the .pycgr format.\n\n\033[0m");
                }

                temp_vars.clear();
            }
        }
    }

    // Close the file
    file.close();
    edge_number = edges.size();

    std::cout << "\n\033[0;32m[SUCCESS] Map data parsed and Map object created successfully!\n\033[0m";
}

// --- Get max-min x-y ---

/// Return max x
float Map::get_max_x()
{
    float max_x = nodes[0].pos_x;
    for (int i = 1; i < nodes_number; i++)
    {
        if (max_x < nodes[i].pos_x)
            max_x = nodes[i].pos_x;
    }
    return max_x;
}
/// Return max y
float Map::get_max_y()
{
    float max_y = nodes[0].pos_y;
    for (int i = 1; i < nodes_number; i++)
    {
        if (max_y < nodes[i].pos_y)
            max_y = nodes[i].pos_y;
    }
    return max_y;
}
/// Return min x
float Map::get_min_x()
{
    float min_x = nodes[0].pos_x;
    for (int i = 1; i < nodes_number; i++)
    {
        if (min_x > nodes[i].pos_x)
            min_x = nodes[i].pos_x;
    }
    return min_x;
}
/// Return min y
float Map::get_min_y()
{
    float min_y = nodes[0].pos_y;
    for (int i = 1; i < nodes_number; i++)
    {
        if (min_y > nodes[i].pos_y)
            min_y = nodes[i].pos_y;
    }
    return min_y;
}
// --- Get node x-y ---

/// Return node x
float Map::get_x(int id)
{
    return nodes[id].pos_x;
}
/// Return node y
float Map::get_y(int id)
{
    return nodes[id].pos_y;
}

// --- Get node-edge total number ---

/// Return node number
int Map::get_node_n()
{
    return nodes_number;
}
/// Return edge number
int Map::get_edge_n()
{
    return edge_number;
}

// Return an edge obj
map_edge Map::get_edge(int id)
{
    return edges[id];
}

Map::~Map()
{
}
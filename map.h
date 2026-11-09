#ifndef MAP_H
#define MAP_H

#include <iostream>
#include <vector>
#include <unordered_map>
#include <string>

/// ------------- MAP CLASS AND DATA STRUCTURES -------------

/// Represents a geographical node with coordinates.
struct map_node
{
    int id;      // node id
    float pos_x; // node position x
    float pos_y; // node position y
};

/// Represents a road segment with physical properties, but without a pre-computed algorithmic weight.
struct map_edge
{
    int id_start;    // starting node
    int id_finish;   // final node
    float speed_lim; // speed limit
    float length;    // road length
};

/// Handles the parsing and storage of the map data from a .pycgr / .pycgrc file.
class Map
{
private:
    /* data */
    int nodes_number; // total number of nodes
    int edge_number;  // total number of edges
    std::unordered_map<int, map_node> nodes;
    std::vector<map_edge> edges;

public:
    Map() {}
    Map(std::string filename);
    float get_max_x();
    float get_max_y();
    float get_min_x();
    float get_min_y();
    float get_x(int);
    float get_y(int);
    int get_node_n();
    int get_edge_n();
    map_edge get_edge(int);
    ~Map();
};
#endif
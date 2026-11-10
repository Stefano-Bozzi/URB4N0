#ifndef GRAPH_H
#define GRAPH_H

#include <iostream>
#include <vector>
#include <string>
#include "map.h"

/// ------------- GRAPH CLASS AND DATA STRUCTURES -------------

/// -------- Adj List Structure -------

/// single adjacent list element. id, value, pointer to next.
struct adj_node
{
    int id;
    float weight;
    adj_node *next;
};

/// single asj list: point to head and enqueue at head
struct adj_list
{
    adj_node *head = nullptr; // default value point to nothing

    /// add an element at head
    void enqueue(int id, float weight)
    {
        adj_node *new_node = new adj_node{id, weight, head};
        head = new_node;
    }
};

/// -------------- GRAPH --------------
/// Represents a Graph with an adjacent matrix or an adjacent list.
class Graph
{
private:
    int node_n;
    int edge_n;
    std::string implementation;
    std::string metrics; // to choose from lenght to time as weight

    // 1. Adjacent Matrix -> S(n=|V|)(|V|^2)
    std::vector<std::vector<float>> GraphMatrix;

    // 2. Adjacent List -> S(n=|V|)(|V|+|E|)
    std::vector<adj_list> GraphList;

    // 3. Priority Queue (Binary Min-Heap on array Q)
    // todo

    // Binary Min-Heap methods:
    // todo

public:
    // Structures Dijkstra(G, v0) -> Space: Theta(|V|)
    std::vector<float> D;           // D[v]: estimate min distance from v0 to v
    std::vector<int> S;             // S: alredy visited nodes
    std::vector<int> V_min_S;       // V\S: remaining not visited nodes
    std::vector<int> pi;            // pi[v]: previous node for v
    std::vector<int> visited_order; // ONLY FOR VISUALIZATION: in-S-order-insertion history  (per visualizzazione grafica)
    std::vector<int> path;          // minimum path reconstructed from v_start to v_endd

    Graph(Map &map, std::string implementation, std::string metrics);
    void dijkstra(int v0, int end_id);
    ~Graph();
};
#endif
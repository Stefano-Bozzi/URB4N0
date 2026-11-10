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

/// single adj list: point to head and enqueue at head in O(1)
struct adj_list
{
    adj_node *head = nullptr; // default value point to nothing

    /// add an element at head -> Time: O(1), Space: O(1)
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

    // 1. Adjacent Matrix -> Space: S(|V|) = O(|V|^2)
    std::vector<std::vector<float>> GraphMatrix;

    // 2. Adjacent List -> Space: S(|V|, |E|) = O(|V| + |E|)
    std::vector<adj_list> GraphList;

    // 3. Priority Queue (Binary Min-Heap on array Q representing V \ S) -> Space: Theta(|V|)
    // lft son = 2*i + 1, rght son = 2*i + 2, dad = (i - 1) / 2
    std::vector<int> Q;
    std::vector<int> pos; // pos[v] tracks index of v in Q (pos[v] == -1 if v is in S) for O(1) lookup in DECREASE-KEY
    int heap_size;

    // Binary Min-Heap methods:
    void swap_heap(int i, int j); // Time Cost: O(1)
    void min_heapify(int i);      // Time Cost: O(log |V|)
    void build_min_heap(int v0);  // Time Cost: Theta(|V|)
    int extract_min();            // Time Cost: O(log |V|)
    void decrease_key(int v);     // Time Cost: O(log |V|)

public:
    // Structures Dijkstra(G, v0) -> Space: Theta(|V|)
    std::vector<float> D;           // D[v]: estimate min distance from v0 to v
    std::vector<int> S;             // S: alredy visited nodes
    std::vector<int> V_min_S;       // V\S: remaining not visited nodes (used in matrix mode)
    std::vector<int> pi;            // pi[v]: previous node for v
    std::vector<int> visited_order; // ONLY FOR VISUALIZATION: in-S-order-insertion history  (per visualizzazione grafica)
    std::vector<int> path;          // minimum path reconstructed from v_start to v_endd

    Graph(Map &map, std::string implementation, std::string metrics);
    void dijkstra(int v0, int end_id);
    ~Graph();
};
#endif
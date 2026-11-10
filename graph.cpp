#include <iostream>
#include "graph.h"
#include "map.h"
#include <chrono>
#include <limits>

/// ------------- GRAPH FUNCTIONS -------------

/// Graph constructor: from a Map obj, create a graph structure with matrix and array or list and priority queue.
/// metrics stay for weight = to space or space/speed-limit
Graph::Graph(Map &map, std::string impl, std::string metr)
{
    node_n = map.get_node_n();
    edge_n = map.get_edge_n();
    implementation = impl;
    metrics = metr;

    float INF = std::numeric_limits<float>::infinity();
    auto start_time = std::chrono::high_resolution_clock::now();

    if (implementation == "priority_queue" || implementation == "priority-queue")
    {
        implementation = "priority_queue";
        // Create adjacent List for priority queue mode
        // Costo Spazio: S(n) = O(|V|+|E|)
        // Costo Tempo : T(n) = O(|V|+|E|)
        GraphList.resize(node_n);
        for (int i = 0; i < edge_n; i++)
        {
            map_edge e = map.get_edge(i);
            float weight = 0.;
            if (metrics == "space")
                weight = e.length;
            else if (metrics == "time")
                weight = e.length / e.speed_lim;
            else
            {
                throw std::runtime_error("\033[1;31m\n\n[ERROR] Metrics not specified correctly. Please verify the usage.\n\n\033[0m");
            }
            GraphList[e.id_start].enqueue(e.id_finish, weight);
        }
    }
    else if (implementation == "matrix")
    {
        // Create adjacent Matrix for array mode
        // Costo Spazio: S(n) = Theta(|V|^2)
        // Costo Tempo : T(n) = Theta(|V|^2 + |E|) = Theta(|V|^2) per inizializzare la matrice |V|x|V| a +inf e inserire gli archi
        GraphMatrix.assign(node_n, std::vector<float>(node_n, INF));
        for (int v = 0; v < node_n; v++)
            GraphMatrix[v][v] = 0.0;

        for (int i = 0; i < edge_n; i++)
        {
            map_edge e = map.get_edge(i);
            float weight = 0.;
            if (metrics == "space")
                weight = e.length;
            else if (metrics == "time")
            {
                weight = e.length / e.speed_lim;
            }
            else
            {
                throw std::runtime_error("\033[1;31m\n\n[ERROR] Metrics not specified correctly. Please verify the usage.\n\n\033[0m");
            }
            if (weight < GraphMatrix[e.id_start][e.id_finish])
                GraphMatrix[e.id_start][e.id_finish] = weight; // questo garantisce che io non abbia cose strane di spazio/tempo. così lascio infinito e bona.
        }
    }
    else
    {
        throw std::runtime_error("\033[1;31m\n\n[ERROR] Implementation not specified correctly. Please verify the usage.\n\n\033[0m");
    }

    auto end_time = std::chrono::high_resolution_clock::now();
    float build_seconds = std::chrono::duration<float>(end_time - start_time).count();

    std::cout << "\n==================================================================\n";
    std::cout << "                 DATA STRUCTURE SETUP COMPLETED                   \n";
    std::cout << "==================================================================\n";
    std::cout << "  Nodes |V| : " << node_n << "   |   Edges |E| : " << edge_n << "\n";
    std::cout << "  Weight definition  : " << (metrics == "space" ? "space (Space - on foot)" : "Time (length / speed_lim - car)") << "\n";
    if (implementation == "priority_queue")
    {
        std::cout << "  Mode: Adjacent List + Priority Queue with Binary min-Heap\n";
        std::cout << "  S(n) : O(n+|E|)\n";
        std::cout << "  T(n)  : O(n+|E|)     -> " << build_seconds << " s\n";
    }
    else
    {
        std::cout << "  Mode: Adjacent Matrix + Array\n";
        std::cout << "  S(n) : O(n^2)\n";
        std::cout << "  T(n)  : O(n^2)     -> " << build_seconds << " s\n";
    }
    std::cout << "==================================================================\n";
    std::cout << "Select on map Start (Green) and End (Red), then press ENTER or select again other starting and ending nodes.\n\n";
}

/// Algoritmo di Dijkstra(G, v0) fedele allo pseudocodice visto a lezione
/// a lezione abbiamo visto che si passa il Graph a Dijkstra, mentre qui Dijkstra è una funzione della classe Graph che ha una private che rappresenta il grafico. in aggiunta qui dobbiamo fermarci a v_end quindi gli passiamo v0 e vend
/// inoltre a lezione abbiamo visto come strutture ausiliarie vengano definite fuori dallalgoritmo, qui per comodità viene fatto dentro ma non rientra nel conteggio del tempo di esecuzione
void Graph::dijkstra(int v0, int end_id)
{
    float INF = std::numeric_limits<float>::infinity();

    // Allocazione strutture ausiliarie D, S, pi -> Costo in Spazio: S(n) = Theta(|V|)
    D.assign(node_n, INF);
    pi.assign(node_n, -1);
    visited_order.clear();
    path.clear();

    // riservo lo spazio giusto così sono sicuro che pop e push costino O(1)
    S.clear();
    V_min_S.clear();

    S.reserve(node_n);
    V_min_S.reserve(node_n);

    // inizializzo V_min_S
    for (int i = 0; i < node_n; i++)
    {
        if (i != v0)
            V_min_S.push_back(i);
    }

    float init_sec = 0.0;
    float min_search_sec = 0.0;
    float update_sec = 0.0;
    // int print_step = 1;//every step or (node_n / 15 > 0) ? (node_n / 15) : 1;

    std::cout << "\n------------------------------------------------------------------\n";
    std::cout << "ESECUZIONE DIJKSTRA(G, v0 = " << v0 << ") -> Destinazione = " << end_id << "\n";
    std::cout << "------------------------------------------------------------------\n";

    auto total_start = std::chrono::high_resolution_clock::now();

    // -------------------------- START MAIN ALGORITHM --------------------------
    if (implementation == "priority_queue")
    {
        // ==================== CASO A: Adjacent List + Priority Queue with Binary min-Heapmap ====================
        auto t0 = std::chrono::high_resolution_clock::now();

        // Riga 1: S = {v0} -> Tempo: O(1)
        S.push_back(v0);

        // Riga 2: D[v0] = 0 -> Tempo: O(1)
        D[v0] = 0.0;

        // Righe 3-4: for each v in V \ S: D[v] = L(v0, v) -> Tempo: deg(|V|) (itero solo sui vicini di v0)

        // uso curr come puntatore al nodo corrente. la mia idea è qulla seguente:
        // nel for creo un puntatore ad un oggetto adj_node che è nella posizione v0 della GraphList
        // poi finché questo puntatore non è nullo, e vado avanti con (*curr).next ovvero curr diventa il campo next dell'oggetto puntato originariamente da curr. abbreviato con la ->
        for (adj_node *curr = GraphList[v0].head; curr != nullptr; curr = curr->next)
        {
            int v = curr->id;
            if (curr->weight < D[v])
            {
                D[v] = curr->weight;
                pi[v] = v0; // qui salvo il predecessore
            }
        }

        // Costruzione Priority Queue Q tramite BUILD-MIN-HEAP -> Tempo: Theta(|V|), Spazio: Theta(|V|)
        //build_min_heap(......);

        auto t1 = std::chrono::high_resolution_clock::now();
        init_sec = std::chrono::duration<float>(t1 - t0).count();

        // Riga 5: while S != V (al massimo |V|-1 iterazioni)
        // todo
    }
    else
    {
        // ==================== CASO B: Adjacent Matrix + Array ====================
        auto t0 = std::chrono::high_resolution_clock::now();

        // Riga 1: S = {v0} -> Tempo: O(1)
        S.push_back(v0);

        // Riga 2: D[v0] = 0 -> Tempo: O(1)
        D[v0] = 0.0;

        // Righe 3-4: for each v in V \ S: D[v] = L(v0, v) -> Tempo: Theta(|V|)
        for (int i = 0; i < V_min_S.size(); i++)
        {
            int v = V_min_S[i];
            D[v] = GraphMatrix[v0][v];
            if (D[v] < INF)
                pi[v] = v0; // qui salvo il predecessore
        }

        auto t1 = std::chrono::high_resolution_clock::now();
        init_sec = std::chrono::duration<float>(t1 - t0).count();

        // Riga 5: while S != V (al massimo |V|-1 iterazioni)
        while (!V_min_S.empty())
        {
            // Riga 6: scegli w in V \ S per cui D[w] e' minimo (scansione lineare dell'array D)
            // Costo iterazione i: Theta(|V| - i) | Costo totale sul while: Sommatoria(|V|-i) = Theta(|V|^2)
            auto tm0 = std::chrono::high_resolution_clock::now();
            int min_pos = 0;
            for (int i = 1; i < V_min_S.size(); i++)
            {
                if (D[V_min_S[i]] < D[V_min_S[min_pos]])
                    min_pos = i;
            }
            int w = V_min_S[min_pos];
            auto tm1 = std::chrono::high_resolution_clock::now();
            min_search_sec += std::chrono::duration<float>(tm1 - tm0).count();

            // Riga 7: if D[w] == +inf => break -> Tempo: O(1)
            if (D[w] == INF)
            {
                std::cout << "  Destination node number " << end_id << " NOT reachable (D[end] = +inf).\n";
                break;
            }

            // Riga 8: S = S U {w} -> Tempo: O(1)
            V_min_S[min_pos] = V_min_S.back();
            V_min_S.pop_back();

            S.push_back(w);
            visited_order.push_back(w);

            if (w == end_id)
            {
                std::cout << "[|S|=" << S.size() << " | |V\\S|=" << V_min_S.size() << "] "
                          << "Choosen destination w=" << w << " with final D[w]=" << D[w] << "\n";
                break;
            }

            // Righe 9-10: for each v in V \ S: D[v] <- min(D[v], D[w] + L(w, v))
            // Costo iterazione i: Theta(|V| - i) | Costo totale sul while: Theta(|V|^2)
            auto tu0 = std::chrono::high_resolution_clock::now();
            int updated_v = -1;
            float old_d = INF;

            for (int i = 0; i < V_min_S.size(); i++)
            {
                int v = V_min_S[i];
                if (D[w] + GraphMatrix[w][v] < D[v])
                {
                    old_d = D[v];
                    D[v] = D[w] + GraphMatrix[w][v];
                    pi[v] = w;
                    updated_v = v;
                }
            }
            auto tu1 = std::chrono::high_resolution_clock::now();
            update_sec += std::chrono::duration<float>(tu1 - tu0).count();

            // Stampa in tempo reale l'evoluzione di S e D[v]
            std::cout << "[|S|=" << S.size() << " | |V\\S|=" << V_min_S.size() << "] "
                      << "Choosen w=" << w << " with D[w]=" << D[w];
            if (updated_v != -1)
                std::cout << "  --> Relaxed D[" << updated_v << "]: " << old_d << " -> " << D[updated_v];
            std::cout << "\n";
        }
    }

    auto total_end = std::chrono::high_resolution_clock::now();
    float total_sec = std::chrono::duration<float>(total_end - total_start).count();

    // Ricostruzione del cammino minimo a ritroso da end_id a v0 tramite il vettore dei padri pi[v]
    if (end_id >= 0 && end_id < node_n && D[end_id] < INF)
    {
        int curr = end_id;
        while (curr != -1)
        {
            path.push_back(curr);
            curr = pi[curr];
        }
    }

    // Stampa finale riepilogativa con costi teorici e tempi reali in secondi
    std::cout << "\n==================================================================\n";
    std::cout << "              DIJKSTRA TIME AND SIZE COSTS                  \n";
    std::cout << "==================================================================\n";
    if (implementation == "priority_queue")
    {
        // todo
    }
    else
    {
        std::cout << "  Righe 1-4 (Init D, S, V\\S)             [Time: O(|V|)]      : " << init_sec << " s\n";
        std::cout << "  Riga 6+8  (Search min D[w] on V\\S)     [Time: O(|V|^2)]    : " << min_search_sec << " s\n";
        std::cout << "  Righe 9-10(Relaxation  D[v])           [Time: O(|V|^2)]    : " << update_sec << " s\n";
        std::cout << "  ----------------------------------------------------------------\n";
        std::cout << "  Total Time cost: T(n) = O(|V|^2)       |         Space: S(n) = O(|V|^2)        (with n:=|V|)\n";
    }
    std::cout << "  Total real time: " << total_sec << " s\n";
    std::cout << "------------------------------------------------------------------\n";
    if (D[end_id] < INF)
    {
        std::cout << "  shortest path distance D[" << end_id << "] = " << D[end_id]
                  << (metrics == "space" ? " meters\n" : " (time: length/speed)\n");
        std::cout << "  shortest path's number of nodes: " << path.size() << "\n";
        std::cout << "  shortest path (Start -> End): ";
        for (int i = path.size() - 1; i >= 0; i--)
        {
            std::cout << path[i] << (i > 0 ? " -> " : "\n");
        }
    }
    else
    {
        std::cout << "  Destination node number " << end_id << " NOT reachable (D[end] = +inf).\n";
    }
    std::cout << "==================================================================\n\n";
}

Graph::~Graph()
{
    // todo adj list
}
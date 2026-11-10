#include <iostream>
#include "graph.h"
#include "map.h"
#include <chrono>
#include <limits>
/// ------------- BINARY MIN-HEAP FUNCTIONS -------------

/// swap i and j element of the heap and update positions [ in O(1) ]
/// need:
/// - the priority queue Q
/// - pos[] array for position in Q of the nodes 
void Graph::swap_heap(int i, int j)
{
    int u = Q[i];
    int v = Q[j];
    Q[i] = v;
    Q[j] = u;
    pos[v] = i;
    pos[u] = j;
}

/// MIN-HEAPIFY(Q, i): fa scendere il nodo in posizione i lungo l'albero -> Tempo: O(log |V|)
/// questo è utile quando estraggo radice, il riordinamento è solo la discesa dell'elemento + alto verso il suo posto. al massimo mi occupa log |V|!!
/// need:
/// - the priority queue: Q
/// - the Q size: heap_size, analog to the |V\S|
/// - the distance from v0 array: D
/// - function to swap two element of Q: swap_heap
void Graph::min_heapify(int i)
{
    int l = 2 * i + 1; // figlio sinistro
    int r = 2 * i + 2; // figlio destro
    int smallest = i;

    if (l < heap_size && D[Q[l]] < D[Q[i]])
        smallest = l;
    if (r < heap_size && D[Q[r]] < D[Q[smallest]])
        smallest = r;

    if (smallest != i)
    {
        swap_heap(i, smallest);
        min_heapify(smallest); //ricorsivo
    }
}

/// BUILD-MIN-HEAP(Q): costruisce il Min-Heap da floor(n/2)-1 downto 0 -> Tempo: Theta(|V|), Spazio: Theta(|V|)
/// la geniale idea è partire da (n/2)-1. essendo un binary heap ho per costruzione le foglie tutte assieme poichè numero i nodi a strati.
/// i=n/2-1 è l'ultimo elemento nodo interno, le latre son tutte foglie.
/// need:
/// - the priority queue: Q EMPTY
/// - the Q size: heap_size, analog to the |V\S| = 0
/// - pos[] array for position in Q of the nodes EMPTY
/// - the total number of nodes: node_n 
/// - the initial node v0
/// - function min_heapify
void Graph::build_min_heap(int v0)
{
    Q.resize(node_n - 1);
    pos.assign(node_n, -1);
    heap_size = 0;

    // Inseriamo nell'array Q tutti i vertici di V \ {v0} -> Tempo: Theta(|V|)
    for (int v = 0; v < node_n; v++)
    {
        if (v != v0)
        {
            Q[heap_size] = v;
            pos[v] = heap_size;
            heap_size++;
        }
    }

    // Ciclo for da floor(n/2) - 1 downto 0 (salta le foglie che hanno altezza h=0)
    // Costo: Sommatoria su h di ceil(n / 2^(h+1)) * O(h) = O(n * Sommatoria(h / 2^h)) = Theta(|V|)
    for (int i = (heap_size / 2) - 1; i >= 0; i--)
    {
        min_heapify(i);
    }
}

// EXTRACT-MIN(Q): estrae la radice Q[0] e riordina con min_heapify -> Tempo: O(log |V|), Spazio: O(1)
/// need:
/// - the priority queue: Q
/// - the Q size: heap_size, analog to the |V\S|
/// - pos[] array for position in Q of the nodes (not directly)
/// - function min_heapify
int Graph::extract_min()
{
    /*
    int w = Q[0];
    swap_heap(Q[0],Q[heap_size]);
    Q.pop_back(); // w esce da Q (V \ S)
    heap_size--;
    min_heapify(0);
    return w;

    questo sarebbe il modo più vicino alla scrittura teorica per farlo.
    il problema è poi fare un controllo veloce del fatto che i vicini di un certo v siano o meno in S (oppure V\S)
    diventa immediato con pos[w]=-1 perché così se è in S allora ha pos = -1, se ha pos>0 allora è in V\S.
    */
   
    int w = Q[0];
    pos[w] = -1; // w esce da Q (V \ S) ed entra in S
    heap_size--;

    if (heap_size > 0)
    {
        Q[0] = Q[heap_size];
        pos[Q[0]] = 0;
        min_heapify(0);
    }
    return w;
}

/// DECREASE-KEY(Q, v): fa risalire v verso il padre (i - 1) / 2 -> Tempo: O(log |V|), Spazio: O(1)
/// questo serve perché quando aggiorno i D[v] nel rilassamento modifico il peso di un nodo con cui è ordinata la Q.
/// quidni io tramite pos[i] e decrease-key aggiorno i pesi solo da i in su! D può solo diminuire e so già che è minore di tutti quelli sotto di lui, perciò
/// evito di controllarli tutti e controllo solo per ogni nodo solo i padri!
/// need:
/// - the priority queue: Q
/// - the distance from v0 array: D
/// - pos[] array for position in Q of the nodes
/// - function swap_heap
void Graph::decrease_key(int v)
{
    int i = pos[v];
    while (i > 0)
    {
        int parent = (i - 1) / 2;
        if (D[Q[i]] < D[Q[parent]])
        {
            swap_heap(i, parent);
            i = parent;
        }
        else
        {
            break;
        }
    }
}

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
        // Costo Spazio: S(|V|, |E|) = O(|V| + |E|)
        // Costo Tempo : T(|V|, |E|) = O(|V| + |E|) -> O(|V|) allocazione array liste + O(|E|) inserimenti in testa O(1)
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
        // Costo Spazio: S(n) = O(|V|^2)
        // Costo Tempo : T(n) = O(|V|^2 + |E|) = O(|V|^2) per inizializzare la matrice |V|x|V| a +inf e inserire gli archi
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
        std::cout << "  Mode: Adjacent List + Priority Queue with Binary Min-Heap\n";
        std::cout << "  S(|V|, |E|) : O(|V| + |E|)\n";
        std::cout << "  T(|V|, |E|) : O(|V| + |E|)     -> " << build_seconds << " s\n";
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
        // ==================== CASO A: Adjacent List + Priority Queue with Binary Min-Heap ====================
        auto t0 = std::chrono::high_resolution_clock::now();

        // Riga 1: S = {v0} -> Tempo: O(1)
        S.push_back(v0);

        // Riga 2: D[v0] = 0 -> Tempo: O(1)
        D[v0] = 0.0;

        // Righe 3-4: for each v in V \ S: D[v] = L(v0, v) -> Tempo: O(deg(v0)) (itero solo sui vicini di v0)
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

        // Costruzione Priority Queue Q (che contiene V \ S) tramite BUILD-MIN-HEAP -> Tempo: Theta(|V|), Spazio: Theta(|V|)
        build_min_heap(v0);

        auto t1 = std::chrono::high_resolution_clock::now();
        init_sec = std::chrono::duration<float>(t1 - t0).count();

        // Riga 5: while S != V, ovvero while Q non e' vuota (al massimo |V|-1 iterazioni)
        while (heap_size > 0)
        {
            // Riga 6: scegli w in V \ S per cui D[w] e' minimo e rimuovilo da Q -> w = EXTRACT-MIN(Q)
            // Costo iterazione i: O(log |V|) | Costo totale sul while: Sommatoria_{i=1..|V|-1} O(log |V|) = O(|V| log |V|)
            auto tm0 = std::chrono::high_resolution_clock::now();
            
            //estraggo w min
            int w = extract_min();
            
            auto tm1 = std::chrono::high_resolution_clock::now();
            min_search_sec += std::chrono::duration<float>(tm1 - tm0).count();

            // Riga 7: if D[w] == +inf => break -> Tempo: O(1)
            if (D[w] == INF)
            {
                std::cout << "  Destination node number " << end_id << " NOT reachable (D[end] = +inf).\n";
                break;
            }

            // Riga 8: S = S U {w} -> Tempo: O(1)
            S.push_back(w);
            visited_order.push_back(w);

            if (w == end_id)
            {
                std::cout << "[|S|=" << S.size() << " | |Q|=" << heap_size << "] "
                          << "Choosen destination w=" << w << " with final D[w]=" << D[w] << "\n";
                break;
            }

            // Righe 9-10: for each v in Adj[w], lo faccio grazie ad aver salvato w => GraphList[w].head punta a tutta la sua sola lista di vicini
            auto tu0 = std::chrono::high_resolution_clock::now();
            
            int updated_v = -1;
            float old_d = INF;

            for (adj_node *curr = GraphList[w].head; curr != nullptr; curr = curr->next)
            {
                int v = curr->id;
                // Controllo in O(1) se v appartiene a V \ S (cioe' se e' ancora dentro Q: pos[v] != -1)
                if (pos[v] != -1)
                {
                    if (D[w] + curr->weight < D[v])
                    {
                        old_d = D[v];
                        D[v] = D[w] + curr->weight;
                        pi[v] = w;
                        decrease_key(v); // Aggiorna la posizione di v nel Min-Heap Q in O(log |V|)
                        updated_v = v;
                    }
                }
            }
            auto tu1 = std::chrono::high_resolution_clock::now();
            update_sec += std::chrono::duration<float>(tu1 - tu0).count();

            // Stampa in tempo reale l'evoluzione di S, Q e D[v]
            std::cout << "[|S|=" << S.size() << " | |Q|=" << heap_size << "] "
                      << "Choosen w=" << w << " with D[w]=" << D[w];
            if (updated_v != -1)
                std::cout << "  --> Relaxed D[" << updated_v << "]: " << old_d << " -> " << D[updated_v];
            std::cout << "\n";
        }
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
        std::cout << "  Righe 1-4 (Init D, S + BUILD-MIN-HEAP) [Time: O(|V|)]     : " << init_sec << " s\n";
        std::cout << "  Riga 6+8  (EXTRACT-MIN on Q)           [Time: O(|V| log |V|)] : " << min_search_sec << " s\n";
        std::cout << "  Righe 9-10(DECREASE-KEY on Adj[w])     [Time: O(|E| log |V|)] : " << update_sec << " s\n";
        std::cout << "  ----------------------------------------------------------------\n";
        std::cout << "  Total Time cost: T(|V|,|E|) = O((|V|+|E|) log |V|)  |  Space: S(|V|,|E|) = Theta(|V|+|E|)\n";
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
    for (int i = 0; i < (int)GraphList.size(); i++)
    {
        adj_node *curr = GraphList[i].head;
        while (curr != nullptr)
        {
            adj_node *temp = curr;
            curr = curr->next;
            delete temp;
        }
    }
}
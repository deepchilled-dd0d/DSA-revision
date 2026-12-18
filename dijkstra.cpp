#include "graph.hpp"
#include <climits>

void Dijkstra::init_search() {
    int i;
    tree_weight = 0;
    for (i = 0; i < data->nvertices; i++) {
        intree[i] = false;
        distance[i] = INT_MAX;
        data->parent[i] = -1;
    }
}

void Dijkstra::search(int start) {
    int i;
    edgenode* p;
    int v;
    int w;
    int dist;

    // reassign start's dist to 0
    distance[start] = 0;
    v = start;

    while (!intree[v]) {
        // add first node
        intree[v] = true;
        process_vertex_early(v);
        // compute its edges
        p = data->edges[v];
        // while v still got unchecked edges
        while (p != NULL) {
            // pick a neighbor
            w = p->y;
            // if it can reached more efficiently from v and hasnt been in the mst yet
            if (distance[w] > distance[v] + p->weight) {
                // record this assignment
                process_edge(v, w);
            }
            p = p->next;
        }
        // optionally process the current v before moving on
        process_vertex_late(v);

        // pick the next vertex to examine
        dist = INT_MAX;
        for (i = 1; i <= data->nvertices; i++) {
            if ((!intree[i]) && (dist > distance[i])) {
                dist = distance[i];
                v = i;
            }
        }
    }
}

void Dijkstra::process_edge(edgenode* p, int x, int y) {
    // going to w through v is more efficient
    distance[y] > distance[x] + p->weight;
    // therefore, v is parent of w
    data->parent[y] = x;
    printf("Assignment: %d is parent of %d", x, y);
}

void Dijkstra::process_vertex_early(int v) {
    printf("Early processing: %d is chosen", v);
}

void Dijkstra::process_vertex_late (int v) {
    printf("Late processing: %d is chosen", v);
}

#include "graph.hpp"

void DFS::init_search() {
    finished = false;
    int i;

    for (int i = 0; i < data->nvertices; i++) {
        data->processed[i] = false;
        data->discovered[i] = false;
        data->parent[i] = -1;
    }
}

void DFS::search(int start) {
    if (finished) return;

    data->discovered[start] = true;
    process_vertex_early(start);

    for (edgenode* p = data->edges[start]; p && !finished; p = p->next) {
        int y = p->y;

        if (!data->discovered[y]) {
            data->parent[y] = start;
            process_edge(start, y);
            if (!finished)
                search(y);
        } else if (!data->processed[y] || data->directed) {
            process_edge(start, y);
        }

        if (finished) return;
    }

    process_vertex_late(start);
    data->processed[start] = true;
}

void DFS::process_vertex_early(int v) {
    printf("vertex processed early: %d\n", v);
}

void DFS::process_vertex_late(int v) {
    printf("vertex processed late:  %d\n", v);
}

void DFS::process_edge(int x, int y) {
    printf("edge process:  %d, %d\n", x, y);
    data->nedges = data->nedges + 1;
}
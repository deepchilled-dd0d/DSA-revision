#include "graph.hpp"
#include <queue>
using namespace std;

void BFS::init_search() {
    int i;

    for (int i = 0; i < data->nvertices; i++) {
        data->processed[i] = false;
        data->discovered[i] = false;
        data->parent[i] = -1;
    }
}

void BFS::search(int start) {
    queue<int> q;
    int v;
    int y;

    edgenode* p;

    q.push(start);
    data->discovered[start] = true;

    while (!q.empty()) {
        v = q.front();
        q.pop();
        process_vertex_early(v);
        data->processed[v] = true;

        p = data->edges[v];
        while (p != NULL) {
            y = p->y;
            if ((!data->processed[y]) || data->directed) {
                process_edge(v,y);
            }
            if (!data->discovered[y]) {
                q.push(y);
                data->discovered[y] = true;
                data->parent[y] = v;
            }
            p = p->next;
        }
    }
    process_vertex_late(v);
}

void BFS::process_vertex_early(int v) {
    printf("vertex processed early: %d\n", v);
}

void BFS::process_vertex_late(int v) {
    printf("vertex processed late:  %d\n", v);
}

void BFS::process_edge(int x, int y) {
    printf("edge process:  %d, %d\n", x, y);
    data->nedges = data->nedges + 1;
}




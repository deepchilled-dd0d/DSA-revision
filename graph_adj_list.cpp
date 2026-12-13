#include <string>
#include <iostream>
#define MAXV 100

typedef struct edgenode {
    int y;
    int weight;
    edgenode* next;
};

typedef struct graph {
    edgenode* edges[MAXV + 1];
    int degrees[MAXV+1];

    int nvertices;
    int nedges;
    int directed;
};

void init_graph(graph* g, int is_directed) {
    g->directed = is_directed;
    g->nvertices = 0;
    g->nedges = 0;

    for (int i = 0; i < MAXV; i++) {
        g->edges[i] = NULL;
        g->degrees[i] = 0;
    }
}

void read_graph(graph* g, int is_directed) {
    int m = 0;
    int i = 0;
    int x, y = 0;

    init_graph(g, is_directed);

    scanf("%d %d", m, &(g->nvertices));

    for (i = 0; i < m; i++) {
        scanf("%d %d", x, y);
        insert_edge(g, is_directed, x, y);
    }
}

void insert_edge(graph* g, int is_directed, int x, int y) {
    edgenode* p;
    p->y = y;
    p->weight = 0;
    p->next = g->edges[x];

    g->edges[x] = p;

    g->degrees[x]++;

    if (!is_directed){
        insert_edge(g, y, x, true);
    } else {
        g->nedges++;
    }


}
void print_graph(graph* g) {
    int i;
    edgenode* p;

    for (i = 0; i < g->nvertices; i++ ){
        printf("Node number %d \n; Degree: %d \n", i, g->degrees[i] );
    }
}
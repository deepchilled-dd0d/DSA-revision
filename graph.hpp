#pragma once
#define MAXV 100
#include <cstdio>

typedef struct edgenode {
    int y;
    int weight;
    edgenode* next;
};

typedef struct graph {
    edgenode* edges[MAXV + 1];
    int degrees[MAXV+1];

    // specific to bfs and dfs
    bool processed[MAXV+1];
    bool discovered[MAXV+1];
    int parent[MAXV+1];

    int nvertices;
    int nedges;
    int directed;
};

class Graph {
    protected:

    struct graph* data;
    bool finished; //track termination state

    public:

    Graph(graph* g, int is_directed) : data(g), finished(false) {
        g->directed = is_directed;
        g->nvertices = 0;
        g->nedges = 0;

        for (int i = 0; i < MAXV; i++) {
            g->edges[i] = NULL;
            g->degrees[i] = 0;
        }
    }

    virtual void init_search() = 0;

    virtual void search(int start) = 0;

    virtual void process_vertex_early(int v) = 0;

    virtual void process_vertex_late(int v) = 0;

    virtual void process_edge(int x, int y) = 0;

    virtual ~Graph() = default;
};

class BFS : public Graph {
    public:
    BFS(graph* g, int is_directed) : Graph(g, is_directed) {};

    void init_search() override;

    void search(int start) override;

    void process_vertex_early(int v) override;

    void process_vertex_late(int v) override;

    void process_edge(int x, int y) override;

};

class DFS : public Graph {
    public:
    DFS(graph* g, int is_directed) : Graph(g, is_directed) {};

    void init_search() override;

    void search(int start) override;

    void process_vertex_early(int v) override;

    void process_vertex_late(int v) override;

    void process_edge(int x, int y) override;

};

class Prim : public Graph {
    private:

    bool intree[MAXV+1];
    int distance[MAXV+1];
    int tree_weight = 0;

    public:
    Prim(graph* g, int is_directed) : Graph(g, is_directed) {};

    void init_search() override;

    void search(int start) override;

    void process_vertex_early(int v) override;

    void process_vertex_late(int v) override;

    using Graph::process_edge;

    void process_edge(edgenode* p, int x, int y);
};

class Dijkstra : public Graph {
    private:

    bool intree[MAXV+1];
    int distance[MAXV+1];
    int tree_weight = 0;

    public:
    Dijkstra(graph* g, int is_directed) : Graph(g, is_directed) {};

    void init_search() override;

    void search(int start) override;

    void process_vertex_early(int v) override;

    void process_vertex_late(int v) override;

    using Graph::process_edge;

    void process_edge(edgenode* p, int x, int y);
};


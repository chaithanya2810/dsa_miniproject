#include "graph.h"
#include "utils.h"
#include <stdlib.h>
#include <stdio.h>

Graph *graph_create(int n) {
    if (n <= 0) return NULL;
    Graph *g = (Graph *) xmalloc(sizeof(Graph));
    g->n = n;
    g->adj = (int **) xmalloc(sizeof(int *) * (n + 1));
    for (int i = 0; i <= n; ++i) {
        g->adj[i] = (int *) xmalloc(sizeof(int) * (n + 1));
        for (int j = 0; j <= n; ++j) g->adj[i][j] = 0;
    }
    return g;
}

void graph_free(Graph *g) {
    if (!g) return;
    for (int i = 0; i <= g->n; ++i) free(g->adj[i]);
    free(g->adj);
    free(g);
}

int graph_set_edge(Graph *g, int u, int v, int val) {
    if (!g || u < 1 || v < 1 || u > g->n || v > g->n) return -1;
    g->adj[u][v] = val ? 1 : 0;
    g->adj[v][u] = val ? 1 : 0;
    return 0;
}

int graph_get_edge(Graph *g, int u, int v) {
    if (!g || u < 1 || v < 1 || u > g->n || v > g->n) return 0;
    return g->adj[u][v];
}

int graph_node_count(Graph *g) {
    return g ? g->n : 0;
}

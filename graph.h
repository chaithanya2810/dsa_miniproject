#ifndef GRAPH_H
#define GRAPH_H

#include "edge.h"

typedef struct {
    int n;      /* nodes count (1..n) */
    int **adj;  /* adjacency matrix, allocated n+1 x n+1 (1-based) */
} Graph;

Graph *graph_create(int n);
void graph_free(Graph *g);
int graph_set_edge(Graph *g, int u, int v, int val); /* val 0 or 1 */
int graph_get_edge(Graph *g, int u, int v);
int graph_node_count(Graph *g);

#endif

#include "priority.h"
#include "utils.h"
#include <stdlib.h>
#include <string.h>

/* DFS reachable count - iterative wrapper that uses recursion.
   visited array is allocated here to avoid globals. */
static void dfs_count(Graph *g, int node, int *visited) {
    visited[node] = 1;
    for (int v = 1; v <= g->n; ++v) {
        if (g->adj[node][v] && !visited[v]) dfs_count(g, v, visited);
    }
}

/* returns 1 if graph is connected (all nodes reachable from first node with degree>0).
   If graph has isolated nodes with degree zero, we still consider all nodes (connectivity for full set). */
static int is_connected(Graph *g) {
    int n = g->n;
    int *visited = (int *) xmalloc(sizeof(int) * (n + 1));
    for (int i = 0; i <= n; ++i) visited[i] = 0;

    /* Find start node: choose 1 if n>=1 */
    int start = 1;
    dfs_count(g, start, visited);

    int ok = 1;
    for (int i = 1; i <= n; ++i) {
        if (!visited[i]) { ok = 0; break; }
    }
    free(visited);
    return ok;
}

/* compute impact for each edge by temporarily removing it and testing connectivity */
void compute_impacts(Graph *g, EdgeArray *ea) {
    if (!g || !ea) return;
    for (int i = 0; i < ea->count; ++i) {
        Edge *e = &ea->arr[i];
        /* temporarily remove */
        int prev_uv = g->adj[e->u][e->v];
        g->adj[e->u][e->v] = 0;
        g->adj[e->v][e->u] = 0;

        int conn = is_connected(g);
        e->impact = conn ? 0.0f : 1.0f;

        /* restore */
        g->adj[e->u][e->v] = prev_uv;
        g->adj[e->v][e->u] = prev_uv;
    }
}

void compute_priorities(EdgeArray *ea, float w1, float w2) {
    if (!ea) return;
    for (int i = 0; i < ea->count; ++i) {
        Edge *e = &ea->arr[i];
        float defect = 1.0f - e->condition;
        e->priority = w1 * defect + w2 * e->impact;
    }
}

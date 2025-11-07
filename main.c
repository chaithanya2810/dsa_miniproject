#include <stdio.h>
#include <stdlib.h>
#include "utils.h"
#include "graph.h"
#include "edge.h"
#include "priority.h"
#include "heap.h"

/* default weights */
#define DEF_W1 0.6f
#define DEF_W2 0.4f

void print_ranking(EdgeArray *ea) {
    printf("\nID\tU\tV\tCondition\tImpact\tPriority\n");
    /* heap_sort_by_priority leaves ascending order; print reverse for descending */
    for (int i = ea->count - 1; i >= 0; --i) {
        Edge *e = &ea->arr[i];
        printf("%d\t%d\t%d\t%.3f\t\t%.0f\t%.3f\n",
               e->id, e->u, e->v, e->condition, e->impact, e->priority);
    }
}

int main_menu() {
    printf("\nMenu:\n");
    printf("1) Add road\n");
    printf("2) Update condition (by edge id)\n");
    printf("3) Recompute & show ranking\n");
    printf("4) Print adjacency matrix\n");
    printf("0) Exit\n");
    printf("Choose: ");
    int c = read_int();
    return c;
}

void print_adj(Graph *g) {
    if (!g) return;
    printf("Adjacency matrix (1-based):\n   ");
    for (int j = 1; j <= g->n; ++j) printf("%3d", j);
    printf("\n");
    for (int i = 1; i <= g->n; ++i) {
        printf("%3d", i);
        for (int j = 1; j <= g->n; ++j) printf("%3d", g->adj[i][j]);
        printf("\n");
    }
}

int main(void) {
    printf("Road Maintenance Prioritizer (Multi-file C project)\n");
    printf("Enter number of nodes (cities): ");
    int n = read_int();
    if (n <= 0) { fprintf(stderr, "Invalid node count\n"); return 1; }

    Graph *g = graph_create(n);

    printf("Enter initial number of edges: ");
    int m = read_int();
    if (m < 0) m = 0;

    EdgeArray *ea = edgearray_create( (m>0)? m : 4 );

    for (int i = 0; i < m; ++i) {
        printf("Edge %d (u v condition 0..1): ", i+1);
        int u = read_int();
        int v = read_int();
        float cond = read_float();
        if (u < 1 || u > n || v < 1 || v > n) {
            printf("Invalid endpoints; skipping\n"); --i; continue;
        }
        edgearray_add(ea, u, v, cond);
        graph_set_edge(g, u, v, 1);
    }

    /* initial compute */
    compute_impacts(g, ea);
    compute_priorities(ea, DEF_W1, DEF_W2);
    heap_sort_by_priority(ea);
    print_ranking(ea);

    int opt;
    while ((opt = main_menu()) != 0) {
        if (opt == 1) {
            printf("Add road (u v condition): ");
            int u = read_int(), v = read_int();
            float cond = read_float();
            if (u < 1 || u > g->n || v < 1 || v > g->n) {
                printf("Invalid nodes\n");
                continue;
            }
            edgearray_add(ea, u, v, cond);
            graph_set_edge(g, u, v, 1);
        } else if (opt == 2) {
            printf("Enter edge id to update: ");
            int id = read_int();
            if (id < 1 || id > ea->count) { printf("Invalid id\n"); continue; }
            printf("Enter new condition: ");
            float cnd = read_float();
            ea->arr[id-1].condition = (cnd < 0.0f) ? 0.0f : ( (cnd > 1.0f) ? 1.0f : cnd );
        } else if (opt == 3) {
            compute_impacts(g, ea);
            compute_priorities(ea, DEF_W1, DEF_W2);
            heap_sort_by_priority(ea);
            print_ranking(ea);
        } else if (opt == 4) {
            print_adj(g);
        } else {
            printf("Unknown option\n");
        }
    }

    edgearray_free(ea);
    graph_free(g);
    printf("Exiting. Freed memory.\n");
    return 0;
}

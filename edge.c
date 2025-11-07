#include <stdio.h>
#include <stdlib.h>
#include "edge.h"

// Create a new dynamic array of edges
EdgeArray *edgearray_create(int capacity) {
    EdgeArray *ea = (EdgeArray *) malloc(sizeof(EdgeArray));
    if (!ea) {
        printf("Memory allocation failed for EdgeArray.\n");
        exit(1);
    }

    ea->arr = (Edge *) malloc(sizeof(Edge) * capacity);
    if (!ea->arr) {
        printf("Memory allocation failed for Edge array.\n");
        free(ea);
        exit(1);
    }

    ea->count = 0;
    ea->capacity = capacity;
    return ea;
}

// Free the memory used by the EdgeArray
void edgearray_free(EdgeArray *ea) {
    if (!ea) return;
    free(ea->arr);
    free(ea);
}

// Add a new edge to the array
int edgearray_add(EdgeArray *ea, int u, int v, float condition) {
    if (!ea) return -1;

    // Resize if needed
    if (ea->count >= ea->capacity) {
        int newcap = ea->capacity * 2;
        Edge *newarr = (Edge *) realloc(ea->arr, sizeof(Edge) * newcap);
        if (!newarr) {
            printf("Memory reallocation failed.\n");
            return -1;
        }
        ea->arr = newarr;
        ea->capacity = newcap;
    }

    // Add new edge
    Edge *e = &ea->arr[ea->count];
    e->id = ea->count + 1;
    e->u = u;
    e->v = v;
    e->condition = condition;
    e->impact = 0.0f;
    e->priority = 0.0f;
    ea->count++;

    return e->id;
}

// Get an edge by index
Edge *edgearray_get(EdgeArray *ea, int index) {
    if (!ea || index < 0 || index >= ea->count) return NULL;
    return &ea->arr[index];
}

// Display all edges neatly
void edgearray_display(EdgeArray *ea) {
    if (!ea || ea->count == 0) {
        printf("No edges to display.\n");
        return;
    }

    printf("\n%-5s %-7s %-7s %-12s %-10s %-10s\n",
           "ID", "U", "V", "Condition", "Impact", "Priority");
    printf("-----------------------------------------------------------\n");

    for (int i = 0; i < ea->count; i++) {
        Edge e = ea->arr[i];
        printf("%-5d %-7d %-7d %-12.3f %-10.3f %-10.3f\n",
               e.id, e.u, e.v, e.condition, e.impact, e.priority);
    }
    printf("-----------------------------------------------------------\n");
}

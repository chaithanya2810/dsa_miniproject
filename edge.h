#ifndef EDGE_H
#define EDGE_H

// ----------------------
// Structure Definitions
// ----------------------

// Structure for one edge (road between two cities)
typedef struct {
    int id;          // Unique ID for edge
    int u;           // Start vertex
    int v;           // End vertex
    float condition; // Road condition (0–1, lower = worse)
    float impact;    // Computed impact (based on connectivity etc.)
    float priority;  // Computed maintenance priority
} Edge;

// Structure to store multiple edges (array of roads)
typedef struct {
    Edge *arr;       // Dynamic array of edges
    int count;       // Number of edges currently stored
    int capacity;    // Current allocated capacity
} EdgeArray;

// ----------------------
// Function Declarations
// ----------------------

/**
 * Create an EdgeArray with given initial capacity.
 */
EdgeArray *edgearray_create(int capacity);

/**
 * Free memory allocated for EdgeArray.
 */
void edgearray_free(EdgeArray *ea);

/**
 * Add a new edge (road) to the EdgeArray.
 * Returns edge ID on success, -1 on failure.
 */
int edgearray_add(EdgeArray *ea, int u, int v, float condition);

/**
 * Get pointer to edge by index.
 */
Edge *edgearray_get(EdgeArray *ea, int index);

/**
 * Print all edges in table format.
 */
void edgearray_display(EdgeArray *ea);

#endif // EDGE_H

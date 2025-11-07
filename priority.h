#ifndef PRIORITY_H
#define PRIORITY_H

#include "graph.h"
#include "edge.h"

void compute_impacts(Graph *g, EdgeArray *ea);
/* compute priorities using weights */
void compute_priorities(EdgeArray *ea, float w1, float w2);

#endif

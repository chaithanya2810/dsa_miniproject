#include "heap.h"
#include <stdlib.h>
#include <stdio.h>

/* Helper swap */
static void swap_edges(Edge *a, Edge *b) {
    Edge tmp = *a;
    *a = *b;
    *b = tmp;
}

/* heapify subtree rooted at i, for size 'n' */
static void heapify(Edge *arr, int n, int i) {
    int largest = i;
    int l = 2 * i + 1;
    int r = 2 * i + 2;
    if (l < n && arr[l].priority > arr[largest].priority)
        largest = l;
    if (r < n && arr[r].priority > arr[largest].priority)
        largest = r;
    if (largest != i) {
        swap_edges(&arr[i], &arr[largest]);
        heapify(arr, n, largest);
    }
}

/* Build max-heap */
static void build_heap(Edge *arr, int n) {
    for (int i = n / 2 - 1; i >= 0; --i)
        heapify(arr, n, i);
}

/* Heap sort: sorts arr[0..n-1] by priority ascending at end (lowest first).
   We'll read in reverse for descending priority. */
void heap_sort_by_priority(EdgeArray *ea) {
    if (!ea || ea->count <= 1) return;
    int n = ea->count;
    Edge *arr = ea->arr;
    build_heap(arr, n);
    for (int i = n - 1; i > 0; --i) {
        swap_edges(&arr[0], &arr[i]); /* move max to end */
        heapify(arr, i, 0);
    }
}

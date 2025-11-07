#include "utils.h"
#include <stdlib.h>
#include <stdio.h>

void *xmalloc(size_t size) {
    void *p = malloc(size);
    if (!p) {
        fprintf(stderr, "Memory allocation failed\n");
        exit(EXIT_FAILURE);
    }
    return p;
}

int read_int() {
    int v;
    if (scanf("%d", &v) != 1) {
        /* clear stdin and return -1 */
        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF);
        return -1;
    }
    return v;
}

float read_float() {
    float f;
    if (scanf("%f", &f) != 1) {
        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF);
        return 0.0f;
    }
    return f;
}

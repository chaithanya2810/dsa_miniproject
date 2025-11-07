#ifndef UTILS_H
#define UTILS_H

#include <stddef.h>

void *xmalloc(size_t size); /* aborts on NULL */
int read_int();
float read_float();

#endif

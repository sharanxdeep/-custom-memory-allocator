#ifndef ALLOCATOR_H
#define ALLOCATOR_H

#include <stddef.h>

#define MEMORY_SIZE 1024
#define MAX_BLOCKS 128

void init_memory(void);
void *my_malloc(size_t size);

#endif
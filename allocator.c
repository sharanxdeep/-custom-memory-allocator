#include <stdio.h>
#include <stddef.h>
#include "allocator.h"

_Alignas(max_align_t)

static unsigned char memory_pool[MEMORY_SIZE];
void init_memory(void){
    printf("Memory pool initialized \n");

    printf("Memory pool size : %zu Bytes", sizeof(memory_pool));

    printf("Starting address : %p", (void *)memory_pool);
}
#include <stdio.h>
#include <stddef.h>
#include "allocator.h"

typedef struct Block{
    size_t size;
    int is_free;
    struct Block *next;
} Block;

_Alignas(max_align_t)
static unsigned char memory_pool[MEMORY_SIZE];

static Block first_block;
static Block *head=NULL;


#define ALIGNMENT _Alignof(max_align_t)

#define HEADER_SIZE \
    (((sizeof(Block)+ALIGNMENT-1)/ALIGNMENT)*ALIGNMENT)

void init_memory(void){

    head=&first_block;

    head->size=MEMORY_SIZE - HEADER_SIZE;
    head->is_free=1;
    head->next=NULL;


    printf("Memory pool initialized \n");

    printf("Memory pool size : %zu Bytes", sizeof(memory_pool));

    printf("Starting address : %p", (void *)memory_pool);

    printf("Block header size: %zu bytes\n",sizeof(Block));

    printf("Reserved header space: %zu bytes\n", HEADER_SIZE);

    printf("Free memory: %zu bytes\n", head->size);

    printf("Is free: %d\n", head->is_free);

    printf("Alignment: %zu bytes\n", ALIGNMENT);
}
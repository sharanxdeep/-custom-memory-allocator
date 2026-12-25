#include <stdio.h>
#include <stddef.h>
#include "allocator.h"

_Alignas(max_align_t) static unsigned char memory_pool[MEMORY_SIZE];

typedef struct Block
{
    size_t size;
    int is_free;
    unsigned char *start;
} Block;

static Block blocks[MAX_BLOCKS];

static size_t block_count = 0;

#define ALIGNMENT _Alignof(max_align_t)

void init_memory(void)
{

    blocks[0].size = MEMORY_SIZE;
    blocks[0].is_free = 1;
    blocks[0].start = memory_pool;

    block_count = 1;

    printf("Memory pool initialized \n");

    printf("Memory pool size : %zu Bytes\n", sizeof(memory_pool));

    printf("Starting address: %p\n", (void *)memory_pool);

    printf("Block header size: %zu bytes\n", sizeof(Block));

    printf("Free memory: %zu bytes\n", blocks[0].size);

    printf("Is free: %d\n", blocks[0].is_free);

    printf("Alignment: %zu bytes\n", ALIGNMENT);
}

void *my_malloc(size_t size)
{
    if (size == 0 || size > MEMORY_SIZE)
    {
        fprintf(stderr, "Error: Enter valid memory size.\n");
        return NULL;
    }

    size = ((size + ALIGNMENT - 1) / ALIGNMENT) * ALIGNMENT;

    for (size_t i = 0; i < block_count; i++)
    {
        if (blocks[i].is_free == 1 && blocks[i].size >= size)
        {
            if (blocks[i].size > size)
            {
                size_t remaining_size = blocks[i].size - size;

                if (block_count == MAX_BLOCKS)
                {
                    return NULL;
                }
                for (size_t j = block_count; j > i + 1; j--)
                {
                    blocks[j] = blocks[j - 1];
                }
                blocks[i+1].size=remaining_size;
                blocks[i+1].is_free=1;
                blocks[i+1].start=blocks[i].start+size;

                blocks[i].size=size;
                block_count++;
            }
            blocks[i].is_free = 0;
            return blocks[i].start;
        }
    }

    return NULL;
}
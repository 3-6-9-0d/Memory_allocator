#include <stdio.h>
#include <stddef.h>

#define HEAP_SIZE (1024 * 1024)  // 1 MB heap

unsigned char heap[HEAP_SIZE];

typedef struct {
    size_t size;   // usable size
    int free;      // 1 = free, 0 = allocated
    int padding;   // keep header 16 bytes aligned
} block_t;

void init_heap(void) {
    block_t *first = (block_t *)heap;
    first->size = HEAP_SIZE - sizeof(block_t);
    first->free = 1;
}

void *my_malloc(size_t size) {
    block_t *block = (block_t *)heap;

    if (!block->free)
        return NULL;

    if (block->size < size)
        return NULL;

    block->free = 0;

    return (void *)((unsigned char *)block + sizeof(block_t));
}

void my_free(void *ptr) {
    if (!ptr)
        return;

    block_t *block =
        (block_t *)((unsigned char *)ptr - sizeof(block_t));

    block->free = 1;
}

int main(void) {
    init_heap();

    int *x = (int *)my_malloc(sizeof(int));
    if (!x) {
        printf("Memory allocation failed\n");
        return 1;
    }

    *x = 42;
    printf("Allocated integer: %d\n", *x);

    my_free(x);

    return 0;
}

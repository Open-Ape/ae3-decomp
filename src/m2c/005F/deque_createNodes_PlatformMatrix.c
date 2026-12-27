typedef unsigned int u32;
void *malloc_alloc_allocate(u32 n);




/* Allocates a row of blocks, eight matrices each, for the list of the last matrices of a platform. */
void deque_createNodes_PlatformMatrix(void *d, void **first, void **last) {
    for (; first < last; first++)
        *first = malloc_alloc_allocate(0x200);
}

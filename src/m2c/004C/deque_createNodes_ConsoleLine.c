typedef unsigned int u32;
void *malloc_alloc_allocate(u32 n);




/* Allocates a block of 512 bytes for each place between two places of the table of blocks. */
void deque_createNodes_ConsoleLine(void *d, void **first, void **last) {
    for (; first < last; first++)
        *first = malloc_alloc_allocate(0x200);
}

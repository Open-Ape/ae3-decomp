typedef unsigned int u32;
void *malloc_alloc_allocate(u32 n);




/* Allocates a block of 512 bytes for each place between two places in the table of blocks of a deque of names. */
void deque_createNodes_Octaword(void *d, void **first, void **last) {
    for (; first < last; first++)
        *first = malloc_alloc_allocate(0x200);
}

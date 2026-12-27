typedef unsigned int u32;
void *malloc_alloc_allocate(u32 n);




/* Allocates a range of blocks of 512 bytes for the list of sound holders. */
void deque_createNodes_SeEntityHolder(void *d, void **first, void **last) {
    for (; first < last; first++)
        *first = malloc_alloc_allocate(0x200);
}

typedef unsigned int u32;
void *malloc_alloc_allocate(u32 n);




/* Allocates a range of blocks of 512 bytes for a list of sound handles. */
void deque_createNodes_SeHandle(void *d, void **first, void **last) {
    for (; first < last; first++)
        *first = malloc_alloc_allocate(0x200);
}

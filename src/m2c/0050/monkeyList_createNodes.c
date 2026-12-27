typedef unsigned int u32;
void *malloc_alloc_allocate(u32 n);




void monkeyList_createNodes(void *d, void **first, void **last) {
    for (; first < last; first++)
        *first = malloc_alloc_allocate(0x1c0);
}

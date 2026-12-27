typedef struct { int *start, *finish, *end; } Vector;

extern Vector D_006981B8;
extern void vector_free_SpuRegion(int *, int);

/* Makes or destroys the list of used regions of sound memory. */
void spuMemory_initStatics(int init, int priority)
{
    if (((priority ^ 65535) | (init ^ 1)) == 0) {
        D_006981B8.start = 0;
        D_006981B8.finish = 0;
        D_006981B8.end = 0;
    }
    if (((priority ^ 65535) | init) == 0) {
        /* Retain the temporary allocator's stack slot across deallocation. */
        char allocator;
        vector_free_SpuRegion(D_006981B8.start, D_006981B8.end - D_006981B8.start);
        __asm__ volatile ("" : "=m"(allocator));
    }
}

extern Vector D_00745098;
extern void vector_free_OrderMessage(int *, int);

/* Sets up or frees the list of living message orders, the only static object of this file, depending on its first
 * argument. */
void interfaces_initStatics(int init, int priority)
{
    if (((priority ^ 65535) | (init ^ 1)) == 0) {
        D_00745098.start = 0;
        D_00745098.finish = 0;
        D_00745098.end = 0;
    }
    if (((priority ^ 65535) | init) == 0) {
        /* Retain the temporary allocator's stack slot across deallocation. */
        char allocator;
        vector_free_OrderMessage(D_00745098.start, D_00745098.end - D_00745098.start);
        __asm__ volatile ("" : "=m"(allocator));
    }
}

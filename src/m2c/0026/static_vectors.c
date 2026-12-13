typedef struct { int *start, *finish, *end; } Vector;
extern Vector D_006496E0;
extern void func_005143A8(int *, int);

void func_0026779C(int init, int priority)
{
    if (((priority ^ 65535) | (init ^ 1)) == 0) {
        D_006496E0.start = 0;
        D_006496E0.finish = 0;
        D_006496E0.end = 0;
    }
    if (((priority ^ 65535) | init) == 0) {
        /* Retain the temporary allocator's stack slot across deallocation. */
        char allocator;
        func_005143A8(D_006496E0.start, D_006496E0.end - D_006496E0.start);
        __asm__ volatile ("" : "=m"(allocator));
    }
}

extern Vector D_006981B8;
extern void func_005B8CD8(int *, int);

void func_00368B94(int init, int priority)
{
    if (((priority ^ 65535) | (init ^ 1)) == 0) {
        D_006981B8.start = 0;
        D_006981B8.finish = 0;
        D_006981B8.end = 0;
    }
    if (((priority ^ 65535) | init) == 0) {
        /* Retain the temporary allocator's stack slot across deallocation. */
        char allocator;
        func_005B8CD8(D_006981B8.start, D_006981B8.end - D_006981B8.start);
        __asm__ volatile ("" : "=m"(allocator));
    }
}

extern Vector D_00698220;
extern void func_005B9F58(int *, int);

void func_0036D978(int init, int priority)
{
    if (((priority ^ 65535) | (init ^ 1)) == 0) {
        D_00698220.start = 0;
        D_00698220.finish = 0;
        D_00698220.end = 0;
    }
    if (((priority ^ 65535) | init) == 0) {
        /* Retain the temporary allocator's stack slot across deallocation. */
        char allocator;
        func_005B9F58(D_00698220.start, D_00698220.end - D_00698220.start);
        __asm__ volatile ("" : "=m"(allocator));
    }
}

extern Vector D_00745098;
extern void func_005D3228(int *, int);

void func_00373A48(int init, int priority)
{
    if (((priority ^ 65535) | (init ^ 1)) == 0) {
        D_00745098.start = 0;
        D_00745098.finish = 0;
        D_00745098.end = 0;
    }
    if (((priority ^ 65535) | init) == 0) {
        /* Retain the temporary allocator's stack slot across deallocation. */
        char allocator;
        func_005D3228(D_00745098.start, D_00745098.end - D_00745098.start);
        __asm__ volatile ("" : "=m"(allocator));
    }
}

/* matching device: -fno-expensive-optimizations preserves the four-word iterator copy. */
#include "common.h"

/* The deque layout follows the iterator copies and the cleanup in func_005D8330. */
typedef struct { void *cur, *first, *last, *node; } Iterator;
typedef struct { void **map; u32 map_size; Iterator begin, end; } Deque;
extern Deque D_007450B0;
void func_005D80F4(Iterator *);
void func_005D8108(Iterator *, Iterator *);
void func_005D8330(Deque *);
void func_005D8384(Deque *, s32);

void func_0037523C(u32 action, u32 priority)
{
    u32 other = priority ^ 0xFFFF;
    if (!(other | (action ^ 1))) {
        Deque *d = &D_007450B0;
        /* matching device: keep the deque base separate from the first map store. */
        asm("" : "+r"(d));
        D_007450B0.map = 0;
        d->map_size = 0;
        func_005D80F4(&d->begin);
        func_005D80F4(&d->end);
        func_005D8384(d, 0);
    }
    if (!(other | action)) {
        /* matching device: preserve the leading iterator slot in the stack frame. */
        struct { Iterator unused, first, last, firstCopy, lastCopy; } work;
        Deque *d = &D_007450B0;
        work.first = d->begin;
        func_005D8108(&work.last, &d->end);
        func_005D8108(&work.firstCopy, &work.first);
        func_005D8108(&work.lastCopy, &work.last);
        func_005D8330(d);
    }
}

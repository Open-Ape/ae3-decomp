#include "common.h"

/* The deque layout follows the iterator copies and the cleanup in deque_destruct_base_SeEntityHolder. */
typedef struct { void *cur, *first, *last, *node; } Iterator;
typedef struct { void **map; u32 map_size; Iterator begin, end; } Deque;
extern Deque D_007450B0;
void deque_constructIterator_SeEntityHolder(Iterator *);
void deque_copyIterator_SeEntityHolder(Iterator *, Iterator *);
void deque_destruct_base_SeEntityHolder(Deque *);
void deque_initializeMap_SeEntityHolder(Deque *, s32);

/* Builds the list of all sound holders at the start of the program and destroys it at the end. */
void entitySounds_initStatics(u32 action, u32 priority)
{
    u32 other = priority ^ 0xFFFF;
    if (!(other | (action ^ 1))) {
        Deque *d = &D_007450B0;
        /* matching device: keep the deque base separate from the first map store. */
        asm("" : "+r"(d));
        D_007450B0.map = 0;
        d->map_size = 0;
        deque_constructIterator_SeEntityHolder(&d->begin);
        deque_constructIterator_SeEntityHolder(&d->end);
        deque_initializeMap_SeEntityHolder(d, 0);
    }
    if (!(other | action)) {
        /* matching device: preserve the leading iterator slot in the stack frame. */
        struct { Iterator unused, first, last, firstCopy, lastCopy; } work;
        Deque *d = &D_007450B0;
        work.first = d->begin;
        deque_copyIterator_SeEntityHolder(&work.last, &d->end);
        deque_copyIterator_SeEntityHolder(&work.firstCopy, &work.first);
        deque_copyIterator_SeEntityHolder(&work.lastCopy, &work.last);
        deque_destruct_base_SeEntityHolder(d);
    }
}

#include "common.h"

/* Inferred from the two allocations and the 12-byte record stride. */
typedef struct Allocator Allocator;
typedef void *(*Allocate)(Allocator *, s32, void *);
struct Allocator {
    Allocate *vtable;
    s32 calls;
};

typedef struct {
    s32 id;
    s32 a;
    s32 b;
} Entry;

typedef struct {
    u8 pad0[4];
    Allocator *allocator;
    u8 pad8[4];
    s32 stride;
    s32 count;
    s32 arg;
    u8 pad18[0x14];
    void *data;
    u8 pad30[4];
    Entry *entries;
} Pool;

extern s32 D_006EB1E0;

void func_0024EC14(Pool *self, s32 stride, s32 count, s32 arg)
{
    Allocator *first;
    Allocator *second;
    Entry *entries;
    s32 i;
    s32 size;
    void *data;

    self->stride = stride;
    self->arg = arg;
    first = self->allocator;
    self->count = count;
    first->calls++;
    data = first->vtable[0](first, stride * count, &D_006EB1E0);
    self->data = data;
    size = self->count * (s32)sizeof(Entry);
    second = self->allocator;
    second->calls++;

    entries = second->vtable[0](second, size, &D_006EB1E0);
    self->entries = entries;
    if (self->count > 0) {
        i = 0;
        do {
            Entry *p = &entries[i];
            i++;
            p->id = -1;
            p->a = 0;
            /* matching device: keep the entry pointer live between the last two clears. */
            asm("" : "+r"(p));
            p->b = 0;
        } while (i < self->count);
    }
}

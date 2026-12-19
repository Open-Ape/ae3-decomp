/* Create the owner's work heap once: take the free memory above a 0x60000 reserve, at most 2 MB. */
#include "common.h"

struct Heap251BC8 {
    void *base;
    s32 size;
    s32 used;
    s32 unkC;
    s32 unk10;
    s32 unk14;
};

struct Owner251BC8 {
    u8 pad0[0x10];
    Heap251BC8 *heap;
};

extern "C" s32 func_0036EED0(void);
extern "C" void *func_0036EE94(s32 size);
extern "C" s32 func_00251BC8(Owner251BC8 *self);

typedef int v4si __attribute__((vector_size(16)));

/* matching device: pminw on two ints and the low word of the result (sll x,x,0) as asm, as in
   func_00347F6C; no C form gives these instructions */
static inline v4si PMinW(s32 a, s32 b)
{
    v4si r;
    __asm__("pminw %0,%1,%2" : "=r"(r) : "r"(a), "r"(b));
    return r;
}

static inline s32 GetXi(v4si v)
{
    s32 i;
    __asm__("sll %0,%1,0" : "=r"(i) : "r"(v));
    return i;
}

s32 func_00251BC8(Owner251BC8 *self)
{
    s32 avail;
    s32 size;
    void *base;
    Heap251BC8 *heap;

    if (self->heap != 0) {
        return 1;
    }
    avail = func_0036EED0() - 0x60000;
    if (avail <= 0x7FFFF) {
        return 0;
    }
    {
        /* matching device: unused local array, reserves the retail 16-byte stack area */
        s32 limits[2];

        size = GetXi(PMinW(avail, 0x200000));
    }
    base = func_0036EE94(size);
    if (base == 0) {
        goto fail;
    }
    heap = new Heap251BC8;
    self->heap = heap;
    heap->size = size;
    heap->used = 0;
    heap->unkC = 0;
    heap->unk10 = 0;
    heap->unk14 = 0;
    heap->base = base;
    return 1;
fail:
    return 0;
}

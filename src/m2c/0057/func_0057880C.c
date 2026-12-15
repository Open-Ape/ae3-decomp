#include "common.h"

/* Provisional layout based on the count and flag tests. */
typedef struct Src {
    u8 pad0[0x44];
    s32 count;
    u8 pad48[0x10];
    s32 flags;
} Src;

typedef struct Obj {
    void *vt;
    void *owner;
    s32 f8;
    void *fC;
    Src *src;
    u8 on;
    s32 index;
} Obj;

extern s32 D_006B17A0;
extern s32 D_00698E48;
s32 func_0036F508(void *, s32, s32);

void func_0057880C(Obj *p, void *owner, Src *src, u8 second)
{
    s32 idx;
    void *table = &D_006B17A0;
    s32 initial = -1;

    /* matching device: delay the +8 clear using a memory operand without emitting a load */
    __asm__("" : "+r"(second) : "m"(p->f8));
    p->on = 0;
    p->index = initial;
    /* matching device: keep the index register live through the stack adjustment */
    __asm__("" : "+r"(initial), "+r"(src));
    /* matching device: form the vtable address before storing the owner */
    __asm__("" : "+r"(owner) : "r"(table));
    p->f8 = 0;
    p->owner = owner;
    p->vt = table;
    p->fC = 0;
    p->src = src;

    idx = second != 0;
    if (idx < src->count) {
        if (src->flags & 1) {
            p->index = idx;
            p->on = 1;
        } else {
            p->index = func_0036F508(&D_00698E48, idx, src->count);
        }
    }
}

#include "common.h"

typedef struct {
    s32 unk0;
    u32 count;
    void *items[1];
} List;

typedef struct {
    void *p;
} __attribute__((packed)) Link;

extern void *D_00769780;

void fde_split(void *ctx, s32 (*cmp)(void *, void *, void *), List *a, List *b)
{
    void **top = &D_00769780;
    u32 n = a->count;
    u32 i;
    u32 na, nb;

    for (i = 0; i < n; i++) {
        while (top != &D_00769780 && cmp(ctx, a->items[i], *top) < 0) {
            u8 *link = (u8 *)b + ((u8 *)top - (u8 *)a);
            top = *(void ***)link;
            ((Link *)link)->p = 0;
        }
        b->items[i] = top;
        top = &a->items[i];
    }
    na = 0;
    nb = 0;
    for (i = 0; i < n; i++) {
        if (b->items[i] != 0)
            a->items[na++] = a->items[i];
        else
            b->items[nb++] = a->items[i];
    }
    a->count = na;
    b->count = nb;
}

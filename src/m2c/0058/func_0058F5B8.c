#include "common.h"

typedef struct { u8 pad0[0x18]; s32 id; u8 pad1C[8]; f32 scale; u8 pad28[0x10]; } Entry;
typedef struct { u128 pos; f32 scale; } Out;
typedef struct { u8 pad0[0x80]; Out *a; u128 *b; } Gfx;
typedef struct { u8 pad0[0x4C0]; u128 tab[12]; u128 q580; } Model;
typedef struct {
    u8 pad0[0x20];
    Model *model;
    u8 pad24[8];
    Gfx *gfx;
    u8 pad30[0x20];
    s32 index;
} Obj;

extern Entry D_006B23B8[];
s32 func_0032968C(Gfx *, s32);

void func_0058F5B8(Obj *p)
{
    s32 i = p->index;
    Model *m = p->model;
    if (i != -1) {
        Gfx *g = p->gfx;
        Entry *e;
        Out *o = g->a;
        o->pos = m->q580;
        e = &D_006B23B8[i];
        o->scale = e->scale;
        {
            s32 k = func_0032968C(g, e->id);
            u8 *b = (u8 *)m + k * 64;
            u128 v = *(u128 *)(b + 0x4C0);
            *p->gfx->b = v;
        }
    }
}

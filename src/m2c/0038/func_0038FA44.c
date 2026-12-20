#include "common.h"

/* Bounds, offsets and texture coordinates inferred from paired float accesses. */
typedef struct {
    u8 pad[0x60];
    f32 left, top, right, bottom, x, y;
    u8 gap[0x10];
    f32 u0, v0, u1, v1;
} Part;
typedef struct { u8 pad[0x64]; f32 u0, v0, u1, v1; } Quad;
typedef struct { Quad *quad; u8 pad[0x14]; } Entry;
typedef struct { u8 pad[8]; Entry *entries; } Model;
Part *func_0038E4E0(Model *, s32);
void func_002889A8(Quad *, f32, f32, f32, f32);

void func_0038FA44(Model *m, s32 i, s32 mode, f32 amount)
{
    Part *p = func_0038E4E0(m, i);
    f32 left = p->left + p->x;
    f32 top = p->top + p->y;
    f32 right = p->right + p->x;
    f32 bottom = p->bottom + p->y;
    f32 u0 = p->u0 + 0.004f;
    f32 v0 = p->v0 + 0.004f;
    f32 u1 = p->u1 - 0.004f;
    f32 v1 = p->v1 - 0.004f;
    if (!mode) {
        f32 fraction = 1.0f - amount;
        func_002889A8(m->entries[i].quad, left, top + (bottom - top) * fraction, right, bottom);
        Quad *q = m->entries[i].quad;
        q->u0 = u0;
        q->v0 = v0 + (v1 - v0) * fraction;
        q->u1 = u1;
        q->v1 = v1;
    }
}

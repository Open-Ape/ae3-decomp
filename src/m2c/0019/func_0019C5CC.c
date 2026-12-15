#include "common.h"

typedef struct { u8 pad[0x38]; s32 *a; s32 n; } X;
typedef struct { u8 pad[0x1C]; void *h1C; u8 pad2[0x70]; X *x; u8 pad3[0x3E4]; s32 h478; u8 pad4[8]; u8 a484[0x128]; s32 h5AC; u8 pad5[8]; u8 a5B8[0x224]; f32 f7DC; } S;
void func_0018B5E8(void *, s32);
void func_00276DF4(void *, s32, s32, s32);

/* bounded table read; inlined, so the bound stays in a register (li; slt) */
static inline s32 TableGet(X *x, s32 i)
{
    if (i < x->n) {
        return x->a[i];
    }
    return 0;
}

s32 func_0019C5CC(S *p) {
    p->h478 = 0;
    func_0018B5E8(p->a484, 1);
    p->h5AC = 0;
    func_0018B5E8(p->a5B8, 1);
    func_00276DF4(p->h1C, TableGet(p->x, 2), 0, 0);
    p->f7DC = 3.0f;
    return 0;
}

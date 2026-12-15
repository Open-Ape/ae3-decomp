#include "common.h"

typedef struct { u8 pad[0x38]; s32 *a; s32 n; } X;
typedef struct { u8 pad[0x28]; void *h28; u8 pad2[0x44]; X *x; u8 pad3[0x65C]; f32 f6D0; } S;
void func_00276DF4(void *, s32, s32, s32);

/* bounded table read; inlined, so the bound stays in a register (li; slt) */
static inline s32 TableGet(X *x, s32 i)
{
    if (i < x->n) {
        return x->a[i];
    }
    return 0;
}

s32 func_001B5754(S *p) {
    func_00276DF4(p->h28, TableGet(p->x, 2), 0, 0);
    p->f6D0 = 5.0f;
    return 0;
}

#include "common.h"

typedef struct { u8 pad[0x38]; s32 *a; s32 n; } X;
typedef struct { u8 pad[0x10]; void *h10; X *x; u8 pad2[0x488]; u8 a4A0[4]; } S;
void func_00276DF4(void *, s32, s32, s32);
void func_00239624(void *);

/* bounded table read; inlined, so the bound stays in a register (li; slt) */
static inline s32 TableGet(X *x, s32 i)
{
    if (i < x->n) {
        return x->a[i];
    }
    return 0;
}

s32 func_001B8CA4(S *p) {
    func_00276DF4(p->h10, TableGet(p->x, 2), 0, 0);
    func_00239624(p->a4A0);
    return 0;
}

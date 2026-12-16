/* matching device: -fno-strict-aliasing for instruction scheduling and register allocation. */
#include "common.h"

struct X { u8 pad[0x38]; s32 *a; s32 n; };
struct Q { u8 pad[0x20]; s32 h20; s32 h24; bool b28; u8 pad2; u8 b2A; };
struct S { u8 pad[0x60]; X *x; u8 pad2[0x3EC]; Q q; u8 pad3[0x5]; s32 h484; u8 pad4[8]; u8 a490[4]; };
extern "C" int func_0018B5E8(void *, s32);

/* Inlining keeps the table bound in a register. */
static inline s32 TableGet(X *x, s32 i)
{
    if (i < x->n) {
        return x->a[i];
    }
    return 0;
}

static inline void SetB(bool &d, bool v) { d = v; }

extern "C" s32 func_00195864(S *p)
{
    Q *q = &p->q;
    s32 v = TableGet(p->x, 7);
    q->h20 = v;
    q->h24 = 0;
    p->h484 = 0;
    SetB(q->b28, true);
    /* matching device: materialize the second flag separately. */
    register int on asm("t7");
    asm("li %0,1" : "=r"(on));
    q->b2A = (u8)on;
    func_0018B5E8(p->a490, 3);
    return 0;
}

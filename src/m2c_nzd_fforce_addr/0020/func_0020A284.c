#include "common.h"
#include "mmi.h"

typedef struct { s128 a, b; } Name;
s32 func_0020BA78(void);
s32 func_0020BA94(void);
s32 func_0020BAAC(s32);
s32 func_0020BB7C(const Name *);
void func_0020BD78(void *, s32, f32);
s32 func_0032180C(void);
extern s32 D_00647938;

/* matching device: -fforce-addr keeps both uses of the remainder in registers. */
void func_0020A284(s32 step)
{
    s32 n = func_0020BA78();
    s32 index = func_0020BB7C((Name *)(func_0020BA94() + 16));
    s32 i;
    for (i = 0; i < n; ++i) {
        u8 use = 1;
        index = (n + index + step) % n;
        u8 *entry = (u8 *)func_0020BAAC(index);
        if (func_0032180C()) {
            Name *p = (Name *)(entry + 16);
            Name *q = (Name *)(func_0032180C() + 16);
            /* matching device: compare both 128-bit halves with the MMI helper. */
            u8 same = EQ128(p->a, q->a) && EQ128(p->b, q->b);
            use = same ^ 1;
        }
        if (use) {
            func_0020BD78(entry + 16, 0, 0.0f);
            D_00647938 = 300;
            break;
        }
    }
}

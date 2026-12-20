#include "common.h"

typedef struct Pair {
    u128 a;
    u128 b;
} Pair;

/* Field roles inferred from the held and pressed button masks. */
typedef struct Pad {
    s32 held;
    s32 pressed;
} Pad;

extern s32 D_00635470;
extern Pad D_006496F8;
extern s32 D_0064991C;
extern Pair D_006DF880;
s32 func_002366F0(void);
s32 func_00362178(const Pair *);

s32 func_004D9048(void)
{
    Pad *pad = &D_006496F8;
    Pair p;

    if (D_00635470 == 0 && (pad->held & 0x400) == 0)
        return 0;
    if (D_0064991C == 0 && func_002366F0() == 0) {
        s32 result = 0;
        if (pad->pressed & 2)
            goto accept;
        if (!(pad->pressed & 1))
            return result;
    accept:
        /* matching device: tie the affirmative result to the zero used by the button tests. */
        asm("li %0,1" : "+r"(result));
        return result;
    }
    if (pad->pressed & 2)
        return 1;
    if (pad->pressed & 1) {
        p = D_006DF880;
        func_00362178(&p);
    }
    return 0;
}

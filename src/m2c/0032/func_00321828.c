#include "common.h"

/* Each assignment copies two consecutive quadwords. */
typedef struct { u128 lo, hi; } Pair;

extern Pair D_00697010, D_00697030;
extern Pair D_007095F0, D_00709610;
extern f32 D_0074193C, D_00741940;
f32 func_0036DBF4(f32);

void func_00321828(s32 a, s32 b)
{
    if (((b ^ 0xFFFF) | (a ^ 1)) == 0) {
        Pair *dest = &D_00697010;
        *dest = D_007095F0;
        D_00697030 = D_00709610;
        D_0074193C = -func_0036DBF4(0.261799335f);
        D_00741940 = -func_0036DBF4(0.453785539f);
    }
}

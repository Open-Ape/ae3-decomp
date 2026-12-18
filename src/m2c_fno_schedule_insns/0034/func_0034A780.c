#include "common.h"

/* Inferred from the two quadwords copied from the return buffer. */
typedef struct { s128 lo, hi; } Name;

extern s32 D_00649910[];
extern const char D_00712338[];
extern s8 D_00742210;
extern Name D_00742220;

Name func_00350C18(const char *, s32, s32, s32);

/* matching device: -fno-schedule-insns separates the address setup from the two quadword stores. */
Name *func_0034A780(void)
{
    Name *result;
    Name tmp;

    if (!D_00742210)
        D_00742210 = 1;
    result = &D_00742220;
    tmp = func_00350C18(D_00712338, D_00649910[0], D_00649910[3], 0);
    *result = tmp;
    return result;
}

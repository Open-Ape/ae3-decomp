#include "common.h"

s32 func_004007B8(u32);
extern s32 D_0074E280[];

s32 func_00400978(s32 arg0) {
    s32 n;

    if (func_004007B8(arg0) != 0) {
        return -1;
    }
    n = D_0074E280[0];
    D_0074E280[0] = n + 1;
    return (n << D_0074E280[1]) | arg0;
}

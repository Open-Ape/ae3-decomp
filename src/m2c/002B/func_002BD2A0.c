#include "common.h"

extern void *D_00692720;
s32 func_005424D8(void *, s32, s32, s32, s32, u16);

s32 func_002BD2A0(s32 a, s32 b, s32 c, s32 d, u16 e) {
    if (D_00692720 != NULL) {
        return func_005424D8(D_00692720, a, b, c, d, e);
    }
    return -1;
}

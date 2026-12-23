#include "common.h"

extern s32 D_0064942C;
extern s32 D_00649430;
extern s32 *D_00649434;
extern u8 *D_00649438;
s32 func_003B4088(s32 a, f32 b);
u32 func_003B7890(s32 a);
s32 func_003AFD98(s32 a, s32 b, s32 c, s64 d, u32 e, s64 f);
s32 func_003B78B0(s32 a, s32 b);

s32 func_00253BB0(void) {
    s32 last = 0;
    s32 i;
    s32 v;
    for (i = 0; i < D_00649430; i++) {
        if (D_00649438[i] != 0) {
            s32 r = func_003B4088(D_0064942C, 0.0f);
            D_00649434[i] = r;
            last = r;
        }
    }
    v = func_003B7890(last);
    v = func_003AFD98(v, 0, 0x10, 0, 0x11000000, (s32)0x87002000);
    v = func_003AFD98(v, 0, 0x10, 0, 0, 0);
    return func_003B78B0(last, v);
}

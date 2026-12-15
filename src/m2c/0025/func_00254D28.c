#include "common.h"

extern s32 D_0064942C;
s32 func_003B3D20(s32);
void func_003B3D50(s32, s32);

s32 func_00254D28(s32 n) {
    s32 h = D_0064942C;
    s32 r = func_003B3D20(h);
    func_003B3D50(h, r + (n + 15) / 16 * 16);
    return r;
}

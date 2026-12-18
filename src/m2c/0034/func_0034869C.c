#include "common.h"

extern s32 D_00698E48;
extern const char D_00711E10[];
f32 func_0036F4D4(void *);
s32 func_0036F508(void *, s32, s32);
f32 func_0036F548(void *, f32, f32);
void func_003482C0(void *, s16 *, s32, const char *, f32);

void func_0034869C(u8 **self, f32 chance)
{
    if (!(*self)[0x851] && func_0036F4D4(&D_00698E48) < chance) {
        s16 pair[2];
        s32 index = func_0036F508(&D_00698E48, 0, 9) + 2;
        pair[0] = -1;
        pair[1] = -1;
        func_003482C0(*self + 0x3D0, pair, index, D_00711E10,
                      func_0036F548(&D_00698E48, 0.3f, 0.8f));
    }
}

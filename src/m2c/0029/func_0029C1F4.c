#include "common.h"
#include "m2c_macros.h"

s32 func_0029C104(u32);
void Octaword_fromText(void *, s32);
s32 func_0025C8D0(void *, s32);
extern s32 D_006924E8[];

s32 func_0029C1F4(u32 arg0) {
    u8 sp[0x20];
    s32 ret;

    ret = 0;
    if (arg0 < 27) {
        if (func_0029C104(arg0) != 0) {
            ret = 1;
        } else {
            Octaword_fromText(sp, D_006924E8[arg0]);
            ret = func_0025C8D0(sp, 0) != 0;
        }
    }
    return ret;
}

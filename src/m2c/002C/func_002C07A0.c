#include "common.h"
#include "m2c_macros.h"
#include "quadword_pair.h"

M2C_UNK func_002BFE84(s32, QuadwordPair);
M2C_UNK func_002C0038(s32, s32);
M2C_UNK func_002C0398(s32, s32);
extern QuadwordPair D_006F9AC0;

s32 func_002C07A0(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    if (arg2 == 0x1C) {
        func_002C0398(arg1, arg0);
    } else {
        func_002C0038(arg1, arg0);
    }
    func_002BFE84(arg1, COPY_QUADWORD_PAIR(D_006F9AC0));
    return arg3;
}

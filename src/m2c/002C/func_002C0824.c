#include "common.h"
#include "m2c_macros.h"
#include "quadword_pair.h"

M2C_UNK func_002BFE84(s32, QuadwordPair);
M2C_UNK func_002BFFD0(s32, M2C_UNK);
extern QuadwordPair D_006F9AE0;

s32 func_002C0824(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    func_002BFFD0(arg1, 0);
    func_002BFE84(arg1, COPY_QUADWORD_PAIR(D_006F9AE0));
    return arg3;
}

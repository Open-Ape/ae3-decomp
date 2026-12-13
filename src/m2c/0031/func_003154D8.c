#include "common.h"
#include "m2c_macros.h"
#include "quadword_pair.h"

M2C_UNK func_002801EC(s32, s32);
s32 func_00281870();
s32 func_0028197C(s32, QuadwordPair);
extern QuadwordPair D_00707B90;

void func_003154D8(void *arg0) {
    if (M2C_FIELD(arg0, s32 *, 8) != 0) {
        func_002801EC(func_0028197C(func_00281870(), COPY_QUADWORD_PAIR(D_00707B90)), M2C_FIELD(arg0, s32 *, 8));
    }
}

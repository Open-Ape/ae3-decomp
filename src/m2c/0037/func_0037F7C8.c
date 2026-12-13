#include "common.h"
#include "m2c_macros.h"
#include "quadword_pair.h"

void _ZdlPv(void *);
M2C_UNK func_002801EC(s32, s32);
s32 func_00281870();
s32 func_0028197C(s32, QuadwordPair);
M2C_UNK func_005ED958(s32 *);
extern QuadwordPair D_0071A020;

void func_0037F7C8(s32 **arg0) {
    s32 *temp_s0;

    func_002801EC(func_0028197C(func_00281870(), COPY_QUADWORD_PAIR(D_0071A020)), **arg0);
    temp_s0 = *arg0;
    if (temp_s0 != NULL) {
        func_005ED958(temp_s0);
        _ZdlPv(temp_s0);
    }
}

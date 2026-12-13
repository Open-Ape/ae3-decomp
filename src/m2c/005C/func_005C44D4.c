#include "common.h"
#include "m2c_macros.h"
#include "quadword_pair.h"

void _ZdlPv(void *);
M2C_UNK func_002801EC(s32, s32);
s32 func_00281870();
s32 func_0028197C(s32, QuadwordPair);
M2C_UNK func_003842F8(void *);
extern M2C_UNK D_006B4578;
extern M2C_UNK D_006B5628;
extern QuadwordPair D_007166B0;

void func_005C44D4(void *arg0) {
    void *temp_s0;

    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006B4578;
    temp_s0 = M2C_FIELD(arg0, void **, 0xC8);
    if (temp_s0 != NULL) {
        func_003842F8(temp_s0);
        _ZdlPv(temp_s0);
    }
    if (M2C_FIELD(arg0, s32 *, 0xC0) != 0) {
        func_002801EC(func_0028197C(func_00281870(), COPY_QUADWORD_PAIR(D_007166B0)), M2C_FIELD(arg0, s32 *, 0xC0));
    }
    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006B5628;
    _ZdlPv(arg0);
}

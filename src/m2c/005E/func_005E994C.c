#include "common.h"
#include "m2c_macros.h"
#include "quadword_pair.h"

void _ZdlPv(void *);
M2C_UNK func_002801EC(s32, s32);
s32 func_00281870();
s32 func_0028197C(s32, QuadwordPair);
M2C_UNK func_0037D6B8(void *);
M2C_UNK func_005E8ED4(void *);
extern M2C_UNK D_006A2E98;
extern M2C_UNK D_006B5830;
extern QuadwordPair D_007197C0;
extern QuadwordPair D_007197E0;

void func_005E994C(void *arg0) {
    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006B5830;
    if (M2C_FIELD(arg0, s32 *, 0x70) != 0) {
        func_002801EC(func_0028197C(func_00281870(), COPY_QUADWORD_PAIR(D_007197C0)), M2C_FIELD(arg0, s32 *, 0x70));
    }
    if (M2C_FIELD(arg0, s32 *, 0x110) != 0) {
        func_002801EC(func_0028197C(func_00281870(), COPY_QUADWORD_PAIR(D_007197E0)), M2C_FIELD(arg0, s32 *, 0x110));
    }
    func_0037D6B8(arg0 + 0x1F4);
    func_005E8ED4(arg0 + 0x58);
    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006A2E98;
    _ZdlPv(arg0);
}

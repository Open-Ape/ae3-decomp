#include "common.h"
#include "m2c_macros.h"
#include "quadword_pair.h"

void _ZdlPv(void *);
M2C_UNK func_002801EC(s32, s32);
s32 func_00281870();
s32 func_0028197C(s32, QuadwordPair);
M2C_UNK func_00378B88(void *);
M2C_UNK func_0037D6B8(void *);
M2C_UNK func_005E2BD4(void *);
extern M2C_UNK D_006A2E98;
extern M2C_UNK D_006B5490;
extern QuadwordPair D_00718FB0;

void func_005E3154(void *arg0) {
    void *temp_s0;

    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006B5490;
    func_002801EC(func_0028197C(func_00281870(), COPY_QUADWORD_PAIR(D_00718FB0)), M2C_FIELD(arg0, s32 *, 0x1A0));
    temp_s0 = M2C_FIELD(arg0, void **, 0x110);
    if (temp_s0 != NULL) {
        func_00378B88(temp_s0);
        _ZdlPv(temp_s0);
    }
    func_005E2BD4(arg0 + 0x1B8);
    func_0037D6B8(arg0 + 0x1A8);
    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006A2E98;
    _ZdlPv(arg0);
}

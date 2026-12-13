#include "common.h"
#include "m2c_macros.h"
#include "quadword_pair.h"

void _ZdlPv(void *);
M2C_UNK func_002801EC(s32, s32);
s32 func_00281870();
s32 func_0028197C(s32, QuadwordPair);
extern M2C_UNK D_006A2E98;
extern M2C_UNK D_006B4688;
extern QuadwordPair D_00716930;

void func_005C646C(void *arg0) {
    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006B4688;
    if (M2C_FIELD(arg0, s32 *, 0x420) != 0) {
        func_002801EC(func_0028197C(func_00281870(), COPY_QUADWORD_PAIR(D_00716930)), M2C_FIELD(arg0, s32 *, 0x420));
    }
    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006A2E98;
    _ZdlPv(arg0);
}

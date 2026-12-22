#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0032143C();             /* extern */
extern M2C_UNK D_006B3618;

void func_005A99B0(void *arg0, s32 arg1) {
    func_0032143C(arg0, 0x12C);
    M2C_FIELD(arg0, s32 *, 0xC) = arg1;
    M2C_FIELD(arg0, s8 *, 0x10) = 0;
    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006B3618;
}

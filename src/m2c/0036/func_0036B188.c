#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_001EF084(void *, s32);                 /* extern */
s32 func_003705AC();                                /* extern */
extern M2C_UNK D_006B4058;

void func_0036B188(void *arg0) {
    func_001EF084(arg0, func_003705AC());
    M2C_FIELD(arg0, s32 *, 0x18) = 0;
    M2C_FIELD(arg0, s32 *, 0x14) = 0;
    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006B4058;
}

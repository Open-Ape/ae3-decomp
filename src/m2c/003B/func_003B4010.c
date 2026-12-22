#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_003B8288(void *, M2C_UNK, M2C_UNK);    /* extern */
M2C_UNK func_003B93D8(void *);                      /* extern */
s32 func_003BE5F8();                                /* static */

s32 func_003B4010(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0x70B8) = 0;
    M2C_FIELD(arg0, s32 *, 0x70BC) = 0;
    M2C_FIELD(arg0, s32 *, 0x70C0) = 0;
    M2C_FIELD(arg0, s32 *, 0x70C4) = 0;
    func_003BE5F8();
    M2C_FIELD(arg0, s32 *, 0x70B4) = 0;
    func_003B8288(arg0, 1, 0x200);
    func_003B93D8(arg0);
    func_003BE5F8();
    return (M2C_FIELD(arg0, s32 *, 0x70B4) == 0) ? 0 : 9;
}

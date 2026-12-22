#include "common.h"
#include "m2c_macros.h"

s32 func_003B7EC0(void *arg0, void *arg1) {
    s32 temp_t7;

    func_003AF9C8(arg1);
    func_003AFA98(arg1);
    temp_t7 = M2C_FIELD(arg0, s32 *, 0x70A0);
    M2C_FIELD(arg0, s32 *, 0x70A0) = (s32) (temp_t7 + 1);
    M2C_FIELD(((temp_t7 * 4) + arg0), void **, 0x689C) = arg1;
    return 0;
}

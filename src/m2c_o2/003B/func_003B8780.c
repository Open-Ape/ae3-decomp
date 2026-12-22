#include "common.h"
#include "m2c_macros.h"

s32 func_003B8780(void *arg0, u8 *arg1) {
    M2C_FIELD(M2C_FIELD(arg0, void **, 0x20), void **, 0xC) = arg1;
    arg1 += 0x10;
    M2C_FIELD(M2C_FIELD(arg0, void **, 0x10), void **, 0x14) = arg1;
    return 0;
}

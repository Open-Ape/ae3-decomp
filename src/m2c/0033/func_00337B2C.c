#include "common.h"
#include "m2c_macros.h"

s32 func_00337B2C(void *arg0, void *arg1) {
    M2C_FIELD(arg1, s32 *, 0) = 0x80;
    M2C_FIELD(arg1, s32 *, 4) = 0x80;
    M2C_FIELD(arg1, void **, 8) = M2C_FIELD(M2C_FIELD(arg0, void **, 4), void **, 0x1F0);
    return 1;
}

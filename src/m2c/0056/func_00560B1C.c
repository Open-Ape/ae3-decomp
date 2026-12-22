#include "common.h"
#include "m2c_macros.h"

s32 func_00560B1C(void *arg0) {
    return (M2C_FIELD(M2C_FIELD(arg0, void **, 4), s32 *, 0x40) == 0) ? 0 : 3;
}

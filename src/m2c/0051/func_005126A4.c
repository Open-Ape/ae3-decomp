#include "common.h"
#include "m2c_macros.h"

s32 func_005126A4(void *arg0) {
    void *temp_t6;

    temp_t6 = M2C_FIELD(arg0, void **, 4);
    return ((s32) (M2C_FIELD(temp_t6, s32 *, 0x60) - M2C_FIELD(temp_t6, s32 *, 0x5C)) >> 4) * 0xAAAAAAAB;
}

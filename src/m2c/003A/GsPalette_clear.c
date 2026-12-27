#include "common.h"
#include "m2c_macros.h"

void *memset(void *, s32, u32);

/* Sets a palette to zeros before it is used for the first time; always returns 0. */
s32 GsPalette_clear(void *arg0) {
    void *var_s0;

    var_s0 = arg0;
    memset(var_s0, 0, 0x30);
    M2C_FIELD(var_s0, s32 *, 0) = 0;
    M2C_FIELD(var_s0, s32 *, 4) = 0;
    M2C_FIELD(var_s0, s32 *, 8) = 0;
    M2C_FIELD(var_s0, s32 *, 0xC) = 0;
    return 0;
}

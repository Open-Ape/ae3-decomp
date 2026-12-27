#include "common.h"
#include "m2c_macros.h"

/* Sets which bits of a graphics chip register come from this context instead of the material, whenever a material sets
 * that register. No caller in the game. */
s32 RenderContext_setRegisterMask(s32 arg0, s32 arg1, s64 arg2) {
    M2C_FIELD(((arg1 * 0x10) + arg0), s64 *, 0x840) = arg2;
    return 0;
}

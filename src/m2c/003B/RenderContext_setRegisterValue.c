#include "common.h"
#include "m2c_macros.h"

/* Sets the value that this context puts into the masked bits of a graphics chip register, whenever a material sets
 * that register. No caller in the game. */
s32 RenderContext_setRegisterValue(s32 arg0, s32 arg1, s64 arg2) {
    M2C_FIELD(((arg1 * 0x10) + arg0), s64 *, 0x838) = arg2;
    return 0;
}

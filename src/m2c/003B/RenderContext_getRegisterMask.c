#include "common.h"
#include "m2c_macros.h"

/* Returns which bits of a register of the graphics chip this context forces. No caller in the game. */
s64 RenderContext_getRegisterMask(s32 arg0, s32 arg1) {
    return M2C_FIELD(((arg1 * 0x10) + arg0), s64 *, 0x840);
}

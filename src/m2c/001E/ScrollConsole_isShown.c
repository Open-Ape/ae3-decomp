#include "common.h"
#include "m2c_macros.h"

/* Whether the lines may be drawn now: both show flags are set and the switch of this console, if it has one, is on. */
s32 ScrollConsole_isShown(void *arg0) {
    s32 var_v0;
    u8 *temp_t7;
    u8 var_t5;
    void *temp_a0;

    temp_t7 = M2C_FIELD(arg0, u8 **, 0x4C);
    var_t5 = 1;
    if (temp_t7 != NULL) {
        var_t5 = *temp_t7;
    }
    temp_a0 = M2C_FIELD(arg0, void **, 0x50);
    var_v0 = 0;
    if (M2C_FIELD(temp_a0, u8 *, 0x3C) != 0) {
        var_v0 = (M2C_FIELD(temp_a0, u8 *, 0x3D) != 0) ? (var_t5 != 0) : 0;
    }
    return var_v0;
}

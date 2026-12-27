#include "common.h"
#include "m2c_macros.h"

/* Moves the frame of the console and changes its size, in pixels; the value 0x7FFFFFFF leaves a number as it is.
 * Nobody calls it. */
void ScrollConsole_setBox(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    if (arg1 != 0x7FFFFFFF) {
        M2C_FIELD(arg0, s32 *, 0x30) = arg1;
    }
    if (arg2 != 0x7FFFFFFF) {
        M2C_FIELD(arg0, s32 *, 0x34) = arg2;
    }
    if (arg3 != 0x7FFFFFFF) {
        M2C_FIELD(arg0, s32 *, 0x38) = arg3;
    }
    if (arg4 != 0x7FFFFFFF) {
        M2C_FIELD(arg0, s32 *, 0x3C) = arg4;
    }
}

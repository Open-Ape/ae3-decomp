#include "common.h"
#include "m2c_macros.h"

M2C_UNK I3dColor_multiply();
M2C_UNK I3dVector_floatToInt();

/* Turns a colour of floats into whole numbers after a scale (one for textured, one for plain primitives); used by the
 * drawing functions that take vectors. */
void dmaPacket_convertColor(s32 arg0, s32 arg1, s32 arg2) {
    u8 sp[0x10];
    I3dColor_multiply(sp, arg1, arg2);
    I3dVector_floatToInt(arg0, sp);
}

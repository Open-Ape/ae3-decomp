#include "common.h"
#include "m2c_macros.h"

M2C_UNK I3dVector_add();
M2C_UNK I3dVector_multiply();
M2C_UNK I3dVector_floatToFixed4();
extern M2C_UNK D_0069A480;
extern M2C_UNK D_0069A490;

/* Turns a position of floats into the fixed-point form of the graphics chip, after the common scale and offset; used
 * by the drawing functions that take vectors. */
void dmaPacket_convertPosition(s32 arg0, s32 arg1) {
    u8 sp[0x10];
    I3dVector_multiply(sp, arg1, &D_0069A490);
    I3dVector_add(sp, sp, &D_0069A480);
    I3dVector_floatToFixed4(arg0, sp);
}

#include "common.h"
#include "m2c_macros.h"

M2C_UNK I3dVector_clear(s32);

/* Sets two neighbouring vectors to zero. No caller in the game. */
void i3d_clearTwoVectors(s32 arg0) {
    I3dVector_clear(arg0 + 0x10);
    I3dVector_clear(arg0);
}

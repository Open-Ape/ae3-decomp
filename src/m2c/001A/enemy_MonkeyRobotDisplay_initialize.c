#include "common.h"
#include "m2c_macros.h"

/* Stores the puppet, material and subcamera texture for the display and selects the first picture buffer. */
void enemy_MonkeyRobotDisplay_initialize(void *arg0, s32 arg1, s32 arg2, s32 arg3) {
    M2C_FIELD(arg0, s32 *, 0x34) = arg1;
    M2C_FIELD(arg0, s32 *, 0x38) = arg2;
    M2C_FIELD(arg0, s32 *, 0x3C) = arg3;
    M2C_FIELD(arg0, s32 *, 0x40) = 0;
}

#include "common.h"
#include "m2c_macros.h"

/* Stores both muzzle indices and the puppet and resets the beam firing delay. */
void enemy_MonkeyRobotBeamEmitter_initialize(void *arg0, s32 arg1, s32 arg2, s32 arg3) {
    M2C_FIELD(arg0, s32 *, 0) = arg1;
    M2C_FIELD(arg0, s32 *, 4) = arg2;
    M2C_FIELD(arg0, s32 *, 8) = arg3;
    M2C_FIELD(arg0, s32 *, 0xC) = 0;
}

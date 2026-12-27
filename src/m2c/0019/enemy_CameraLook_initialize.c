#include "common.h"
#include "m2c_macros.h"

s32 Puppet_findMark(void *, const void *);
M2C_UNK Octaword_fromText();

/* Binds the camera's aiming mark and resets tracking and angles, or disables the controller if the mark is missing. */
void enemy_CameraLook_initialize(void *arg0, s32 arg1, s32 arg2) {
    u8 sp[0x20];
    s32 temp_v0;

    M2C_FIELD(arg0, s32 *, 0) = arg1;
    Octaword_fromText(sp, arg2);
    temp_v0 = Puppet_findMark((void *)arg1, sp);
    M2C_FIELD(arg0, s32 *, 0xE0) = temp_v0;
    if (temp_v0 < 0) {
        M2C_FIELD(arg0, s32 *, 0) = 0;
        return;
    }
    M2C_FIELD(arg0, s8 *, 0xD0) = 0;
    M2C_FIELD(arg0, s32 *, 8) = 0;
    M2C_FIELD(arg0, s32 *, 0xC) = 0;
    M2C_FIELD(arg0, s32 *, 0xD4) = 0;
    M2C_FIELD(arg0, s32 *, 0xD8) = 0;
    M2C_FIELD(arg0, s32 *, 0xDC) = 0;
    M2C_FIELD(arg0, s32 *, 0xEC) = 0;
}

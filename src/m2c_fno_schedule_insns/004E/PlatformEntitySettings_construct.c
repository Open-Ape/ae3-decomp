/* matching device: -fno-schedule-insns preserves the instruction order and register allocation. */
#include "common.h"
#include "m2c_macros.h"


/* Start values for the settings of a moving platform: empty names, speed 1, start of the path. */
void PlatformEntitySettings_construct(void *arg0) {
    /* matching device: preserve the 32-byte temporary on the stack. */
    s128 name[2];
    M2C_FIELD(arg0, s32 *, 0x80) = 0;
    M2C_FIELD(arg0, s32 *, 0xD0) = 0;
    M2C_FIELD(arg0, f32 *, 0x140) = 1.0f;
    M2C_FIELD(arg0, s128 *, 0x230) = 0;
    M2C_FIELD(arg0, _Bool *, 0x210) = 1;
    M2C_FIELD(arg0, s128 *, 0) = 0;
    M2C_FIELD(arg0, s128 *, 0x10) = 0;
    M2C_FIELD(arg0, s128 *, 0x150) = 0;
    M2C_FIELD(arg0, s128 *, 0x160) = 0;
    M2C_FIELD(arg0, s128 *, 0x190) = 0;
    M2C_FIELD(arg0, s128 *, 0x1A0) = 0;
    M2C_FIELD(arg0, s128 *, 0xB0) = 0;
    M2C_FIELD(arg0, s128 *, 0xC0) = 0;
    M2C_FIELD(arg0, s128 *, 0x90) = 0;
    M2C_FIELD(arg0, s128 *, 0xA0) = 0;
    M2C_FIELD(arg0, s128 *, 0xE0) = 0;
    M2C_FIELD(arg0, s128 *, 0xF0) = 0;
    M2C_FIELD(arg0, s128 *, 0x100) = 0;
    M2C_FIELD(arg0, s128 *, 0x110) = 0;
    M2C_FIELD(arg0, s128 *, 0x120) = 0;
    M2C_FIELD(arg0, s128 *, 0x130) = 0;
    M2C_FIELD(arg0, s128 *, 0x170) = 0;
    M2C_FIELD(arg0, s128 *, 0x180) = 0;
    M2C_FIELD(arg0, s128 *, 0x60) = 0;
    M2C_FIELD(arg0, s128 *, 0x70) = 0;
    M2C_FIELD(arg0, s128 *, 0x1B0) = 0;
    M2C_FIELD(arg0, s128 *, 0x1C0) = 0;
    M2C_FIELD(arg0, s128 *, 0x1F0) = 0;
    M2C_FIELD(arg0, s128 *, 0x200) = 0;
    M2C_FIELD(arg0, s128 *, 0x1D0) = 0;
    M2C_FIELD(arg0, s128 *, 0x1E0) = 0;
    M2C_FIELD(arg0, s128 *, 0x220) = 0;
}

#include "common.h"
#include "m2c_macros.h"

struct Name;
struct Matrix_00277E6C Puppet_markMatrixByName(void *, const struct Name *);
M2C_UNK AngleTween_construct();

/* Initializes the position, offset, angle, distance and zoom tracks to zero before the camera starts following its
 * target. */
void CameraTracks_construct(void *arg0) {
    s128 temp_t7;
    void *var_s0;

    M2C_FIELD(arg0, s32 *, 0x4C) = 0;
    temp_t7 = 0;
    M2C_FIELD(arg0, s32 *, 0x50) = 0;
    M2C_FIELD(arg0, s32 *, 0x54) = 0;
    var_s0 = arg0;
    M2C_FIELD(arg0, s32 *, 0) = 0;
    M2C_FIELD(arg0, s32 *, 4) = 0;
    M2C_FIELD(arg0, s128 *, 0x10) = temp_t7;
    M2C_FIELD(arg0, s128 *, 0x20) = temp_t7;
    M2C_FIELD(arg0, s128 *, 0x30) = temp_t7;
    M2C_FIELD(arg0, s32 *, 0x40) = 0;
    M2C_FIELD(arg0, s32 *, 0x44) = 0;
    M2C_FIELD(arg0, s32 *, 0x60) = 0;
    M2C_FIELD(arg0, s32 *, 8) = 0;
    M2C_FIELD(arg0, s32 *, 0x48) = 0;
    M2C_FIELD(var_s0, s32 *, 0x64) = 0;
    M2C_FIELD(var_s0, s32 *, 0x68) = 0;
    M2C_FIELD(arg0, s128 *, 0x70) = temp_t7;
    M2C_FIELD(arg0, s128 *, 0x80) = temp_t7;
    M2C_FIELD(arg0, s128 *, 0x90) = temp_t7;
    M2C_FIELD(var_s0, s32 *, 0xA0) = 0;
    M2C_FIELD(var_s0, s32 *, 0xA4) = 0;
    M2C_FIELD(var_s0, s32 *, 0xA8) = 0;
    M2C_FIELD(var_s0, s32 *, 0xAC) = 0;
    M2C_FIELD(var_s0, s32 *, 0xB0) = 0;
    M2C_FIELD(var_s0, s32 *, 0xB4) = 0;
    M2C_FIELD(var_s0, s32 *, 0xC0) = 0;
    M2C_FIELD(var_s0, s32 *, 0xC4) = 0;
    M2C_FIELD(var_s0, s32 *, 0xC8) = 0;
    M2C_FIELD(arg0, s128 *, 0xD0) = temp_t7;
    M2C_FIELD(arg0, s128 *, 0xE0) = temp_t7;
    M2C_FIELD(arg0, s128 *, 0xF0) = temp_t7;
    M2C_FIELD(var_s0, s32 *, 0x100) = 0;
    M2C_FIELD(var_s0, s32 *, 0x104) = 0;
    M2C_FIELD(var_s0, s32 *, 0x108) = 0;
    M2C_FIELD(var_s0, s32 *, 0x10C) = 0;
    M2C_FIELD(var_s0, s32 *, 0x110) = 0;
    M2C_FIELD(var_s0, s32 *, 0x114) = 0;
    M2C_FIELD(var_s0, s32 *, 0x120) = 0;
    M2C_FIELD(var_s0, s32 *, 0x124) = 0;
    M2C_FIELD(var_s0, s32 *, 0x128) = 0;
    M2C_FIELD(var_s0, s128 *, 0x130) = temp_t7;
    M2C_FIELD(var_s0, s128 *, 0x140) = temp_t7;
    M2C_FIELD(var_s0, s128 *, 0x150) = temp_t7;
    M2C_FIELD(var_s0, s32 *, 0x160) = 0;
    M2C_FIELD(var_s0, s32 *, 0x164) = 0;
    M2C_FIELD(var_s0, s32 *, 0x168) = 0;
    M2C_FIELD(var_s0, s32 *, 0x16C) = 0;
    M2C_FIELD(var_s0, s32 *, 0x170) = 0;
    M2C_FIELD(var_s0, s32 *, 0x174) = 0;
    M2C_FIELD(var_s0, s32 *, 0x180) = 0;
    M2C_FIELD(var_s0, s32 *, 0x184) = 0;
    M2C_FIELD(var_s0, s32 *, 0x188) = 0;
    M2C_FIELD(var_s0, s32 *, 0x18C) = 0;
    M2C_FIELD(var_s0, s32 *, 0x190) = 0;
    M2C_FIELD(var_s0, s32 *, 0x194) = 0;
    M2C_FIELD(var_s0, s32 *, 0x198) = 0;
    AngleTween_construct(arg0 + 0x19C);
    AngleTween_construct(var_s0 + 0x1B8);
    M2C_FIELD(var_s0, s32 *, 0x1D4) = 0;
    M2C_FIELD(var_s0, s32 *, 0x1D8) = 0;
    M2C_FIELD(var_s0, s32 *, 0x1DC) = 0;
    M2C_FIELD(var_s0, s32 *, 0x1E0) = 0;
    M2C_FIELD(var_s0, s32 *, 0x1E4) = 0;
    M2C_FIELD(var_s0, s32 *, 0x1E8) = 0;
    M2C_FIELD(var_s0, s32 *, 0x1EC) = 0;
    M2C_FIELD(var_s0, s32 *, 0x1F0) = 0;
    M2C_FIELD(var_s0, s32 *, 0x1F4) = 0;
    M2C_FIELD(var_s0, s32 *, 0x1F8) = 0;
    M2C_FIELD(var_s0, s32 *, 0x1FC) = 0;
    M2C_FIELD(var_s0, s32 *, 0x200) = 0;
}

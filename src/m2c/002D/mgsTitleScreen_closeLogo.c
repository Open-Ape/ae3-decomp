#include "common.h"
#include "m2c_macros.h"

M2C_UNK Layout_setFlags(s32, M2C_UNK);
M2C_UNK Layout_setPictureOpacityFrame(s32, s32, f32);

/* Lets logo and copyright line disappear after the player has pressed start. */
void mgsTitleScreen_closeLogo(s32 arg0, s32 arg1, void *arg2) {
    s32 temp_t7;
    s32 temp_t7_2;
    s32 var_s1;
    s32 var_s2;
    void *var_s0;

    var_s0 = arg2;
    var_s1 = arg1;
    var_s2 = 0x10E;
    Layout_setPictureOpacityFrame(var_s1, M2C_FIELD(arg2, s32 *, 0x10), (f32) M2C_FIELD(arg2, s32 *, 0x18));
    temp_t7 = M2C_FIELD(var_s0, s32 *, 0x18) + 1;
    M2C_FIELD(var_s0, s32 *, 0x18) = temp_t7;
    if (temp_t7 >= 0x10E) {
        M2C_FIELD(var_s0, s32 *, 0x18) = 0x10E;
    }
    Layout_setPictureOpacityFrame(var_s1, M2C_FIELD(var_s0, s32 *, 0), (f32) M2C_FIELD(var_s0, s32 *, 8));
    temp_t7_2 = M2C_FIELD(var_s0, s32 *, 8) + 1;
    M2C_FIELD(var_s0, s32 *, 8) = temp_t7_2;
    if (temp_t7_2 >= 0x10E) {
        M2C_FIELD(var_s0, s32 *, 8) = 0x10E;
    }
    Layout_setFlags(var_s1, 8);
}

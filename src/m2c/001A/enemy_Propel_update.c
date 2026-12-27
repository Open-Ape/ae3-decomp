#include "common.h"
#include "m2c_macros.h"

s32 Puppet_getLocalMatrices(s32);
extern f32 game_pictureTime;

/* Advances the angle in radians for an enabled, bound joint and refreshes its reference pose when requested. */
void enemy_Propel_update(void *arg0) {
    f32 temp_f1;
    f32 temp_f2;
    s32 temp_v0;
    void *temp_t6;

    if ((M2C_FIELD(arg0, s32 *, 0) != 0) && (M2C_FIELD(arg0, u8 *, 8) != 0)) {
        temp_f2 = M2C_FIELD(arg0, f32 *, 0x50) + (M2C_FIELD(arg0, f32 *, 0x54) * game_pictureTime);
        M2C_FIELD(arg0, f32 *, 0x50) = temp_f2;
        if (temp_f2 < -3.1415927f) {
            M2C_FIELD(arg0, f32 *, 0x50) = (f32) (temp_f2 + 6.2831855f);
        }
        temp_f1 = M2C_FIELD(arg0, f32 *, 0x50);
        if (temp_f1 > 3.1415927f) {
            M2C_FIELD(arg0, f32 *, 0x50) = (f32) (temp_f1 - 6.2831855f);
        }
        temp_v0 = Puppet_getLocalMatrices(M2C_FIELD(arg0, s32 *, 0));
        if (M2C_FIELD(arg0, u8 *, 9) != 0) {
            temp_t6 = (void *)((M2C_FIELD(arg0, u32 *, 4) << 6) + (u32)temp_v0);
            M2C_FIELD(arg0, s128 *, 0x10) = (s128) M2C_FIELD(temp_t6, s128 *, 0);
            M2C_FIELD(arg0, s128 *, 0x20) = (s128) M2C_FIELD(temp_t6, s128 *, 0x10);
            M2C_FIELD(arg0, s128 *, 0x30) = (s128) M2C_FIELD(temp_t6, s128 *, 0x20);
            M2C_FIELD(arg0, s128 *, 0x40) = (s128) M2C_FIELD(temp_t6, s128 *, 0x30);
        }
    }
}

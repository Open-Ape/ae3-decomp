#include "common.h"
#include "m2c_macros.h"

M2C_UNK cameras_remove(s32);
M2C_UNK screenFade_fromLast(f32);

/* Removes the camera and its target after a demo and fades in if the player of camera motions works with fades. */
void DemoCameraPlayer_destruct(void *arg0) {
    s32 temp_t7;
    void **temp_t7_2;
    void *var_s0;

    var_s0 = arg0;
    if (M2C_FIELD(arg0, u8 *, 0xE8) != 0) {
        screenFade_fromLast(0.3f);
    }
    temp_t7 = M2C_FIELD(var_s0, s32 *, 0x4C);
    if (temp_t7 != 0) {
        cameras_remove(temp_t7);
    }
    temp_t7_2 = M2C_FIELD(var_s0, void ***, 0x50);
    if (temp_t7_2 != NULL) {
        M2C_FIELD(*temp_t7_2, void (**)(void **), 4)(temp_t7_2);
    }
}

#include "common.h"
#include "m2c_macros.h"

void *_Znwj(u32);
void monkeyBody_resetMentality();
s32 monkeyProcess_update();
s32 monkeyTask_update();
extern M2C_UNK monkey_ShovelSnowProcess_vtable;

/* Throws snow again and again at 2.5 times the normal speed until the madness is over, then resets the mentality and
 * ends the process. */
s32 monkey_MadShovelProcess_shovelSnow(void *arg0, s32 arg1) {
    M2C_UNK **temp_t7;
    M2C_UNK **temp_v0;
    s32 var_v0;
    void *temp_s2;

    temp_s2 = M2C_FIELD(arg0, void **, 4);
    if (M2C_FIELD(arg0, M2C_UNK ***, 0x10) == NULL) {
        temp_v0 = _Znwj(0x20);
        M2C_FIELD(temp_v0, s32 *, 8) = (s32) M2C_FIELD(arg0, s32 *, 0x18);
        M2C_FIELD(temp_v0, void **, 4) = temp_s2;
        M2C_FIELD(temp_v0, M2C_UNK **, 0) = &monkey_ShovelSnowProcess_vtable;
        M2C_FIELD(temp_v0, _Bool *, 0x1C) = 0;
        M2C_FIELD(temp_v0, f32 *, 0xC) = (f32) (M2C_FIELD(arg0, f32 *, 0x1C) * 2.5f);
        temp_t7 = M2C_FIELD(arg0, M2C_UNK ***, 0x10);
        M2C_FIELD(temp_v0, f32 *, 0x18) = -1.0f;
        if (temp_t7 != NULL) {
            M2C_FIELD(*temp_t7, void (**)(M2C_UNK **), 4)(temp_t7);
        }
        M2C_FIELD(arg0, M2C_UNK ***, 0x10) = temp_v0;
    }
    if (monkeyTask_update(arg0 + 0x10, arg1, 0, 0) != 0) {
        if (M2C_FIELD(temp_s2, f32 *, 0x4C) == 0.0f) {
            monkeyBody_resetMentality(temp_s2);
            var_v0 = 2;
            return var_v0;
        }
        return monkeyProcess_update(arg0, arg1);
    }
    var_v0 = 0;
    return var_v0;
}

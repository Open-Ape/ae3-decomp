#include "common.h"
#include "m2c_macros.h"

M2C_UNK Animator_setFirstTime(s32, f32);
f32 Animator_getLength(s32, M2C_UNK);
f32 Timer_get(void *);
M2C_UNK Timer_advance(void *, f32);
f32 Timer_clamp(void *, f32, f32);

/* Plays the motion for the untouched eaves once and stays at its last frame. */
void Eaves_State_out_onUpdate(void *arg0) {
    s32 temp_s0;
    void *temp_s1;

    temp_s1 = arg0 + 0x40;
    Timer_advance(temp_s1, 1.0f);
    temp_s0 = M2C_FIELD(M2C_FIELD(M2C_FIELD(M2C_FIELD(arg0, void **, 0x14), void **, 0x14), void **, 0x64C), s32 *, 0xFC);
    Timer_clamp(temp_s1, 0.0f, Animator_getLength(temp_s0, 0));
    Animator_setFirstTime(temp_s0, Timer_get(temp_s1));
}

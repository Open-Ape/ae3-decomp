#include "common.h"
#include "m2c_macros.h"
void *_Znwj(u32);
s32 cameras_change(s32, M2C_UNK, f32);
s32 playerCamera_find();
s32 Octaword_fromText();
void EntityState_construct_base();
void EntityState_changeTo();
void Timer_set(void *, f32);
void Timer_advance(void *, f32);
extern s32 MagnetCamera_VWaitingForTouchState_vtable;
extern s32 D_00719438;

/* Gives the view back to the player camera as soon as the player is no longer in the area, and starts waiting for the
 * next visit. */
void MagnetCamera_VWaitingForEscape_onUpdate(void *arg0) {
    u8 sp[0x20];
    void *temp_s0_2;
    s32 var_t7;
    void *temp_s0;

    Timer_advance(arg0 + 0x40, 1.0f);
    temp_s0 = M2C_FIELD(arg0, void **, 0x14);
    var_t7 = 1;
    if (!(M2C_FIELD(temp_s0, f32 *, 0x1D4) > 0.1f)) {
        var_t7 = 0;
    }
    if (!(var_t7 & 0xFF)) {
        cameras_change(playerCamera_find(), 0, M2C_FIELD(temp_s0, f32 *, 0xE0));
        temp_s0_2 = _Znwj(0x50);
        Octaword_fromText(sp, &D_00719438);
        EntityState_construct_base(temp_s0_2, sp);
        *(void **)temp_s0_2 = &MagnetCamera_VWaitingForTouchState_vtable;
        Timer_set(temp_s0_2 + 0x40, 0);
        EntityState_changeTo(arg0, temp_s0_2);
    }
}

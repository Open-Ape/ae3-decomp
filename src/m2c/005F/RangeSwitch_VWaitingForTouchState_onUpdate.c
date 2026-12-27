#include "common.h"
#include "m2c_macros.h"
void *_Znwj(u32);
s32 Octaword_fromText();
void EntityState_construct_base();
void EntityState_changeTo();
void Timer_set(void *, f32);
extern f32 game_pictureTime;
extern s32 RangeSwitch_VWaitingForEscape_vtable;
extern s32 D_0071B518;

/* Keeps the trigger off until the switch is touched after its waiting time, then changes to the state for the touched
 * switch. */
void RangeSwitch_VWaitingForTouchState_onUpdate(void *arg0) {
    u8 sp[0x20];
    void *temp_s0;
    void *o;
    void *q;
    f32 t;

    o = M2C_FIELD(arg0, void **, 0x14);
    M2C_FIELD(M2C_FIELD(o, void **, 0x5F0), void (**)(void *, s32), 0)((u8 *)o + 0x5F0, 0);
    t = M2C_FIELD(arg0, f32 *, 0x40) + game_pictureTime;
    M2C_FIELD(arg0, f32 *, 0x40) = t;
    q = M2C_FIELD(arg0, void **, 0x14);
    if (M2C_FIELD(q, f32 *, 0x608) < t && M2C_FIELD(q, u8 *, 0x60C) != 0) {
        temp_s0 = _Znwj(0x50);
        Octaword_fromText(sp, &D_0071B518);
        EntityState_construct_base(temp_s0, sp);
        M2C_FIELD(temp_s0, M2C_UNK **, 0) = &RangeSwitch_VWaitingForEscape_vtable;
        Timer_set((u8 *)temp_s0 + 0x40, 0.0f);
        EntityState_changeTo(arg0, temp_s0);
    }
}

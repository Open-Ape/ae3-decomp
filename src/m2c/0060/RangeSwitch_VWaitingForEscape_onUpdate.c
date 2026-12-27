#include "common.h"
#include "m2c_macros.h"
void *_Znwj(u32);
s32 Octaword_fromText();
void EntityState_construct_base();
void EntityState_changeTo();
void Timer_advance(void *, f32);
f32 Timer_get(void *);
extern s32 RangeSwitch_VWaitingForTouchState_vtable;
extern s32 D_0071B060;

/* Keeps the trigger on until the waiting time is over and nobody touches the switch; with one setting it stays on for
 * good. */
void RangeSwitch_VWaitingForEscape_onUpdate(void *arg0) {
    u8 sp[0x20];
    void *temp_s0;
    void *o;
    void *q;
    f32 t;

    o = M2C_FIELD(arg0, void **, 0x14);
    M2C_FIELD(M2C_FIELD(o, void **, 0x5F0), void (**)(void *, s32), 0)((u8 *)o + 0x5F0, 1);
    Timer_advance((u8 *)arg0 + 0x40, 1.0f);
    t = Timer_get((u8 *)arg0 + 0x40);
    q = M2C_FIELD(arg0, void **, 0x14);
    if (M2C_FIELD(q, f32 *, 0x608) < t && !M2C_FIELD(q, u8 *, 0x60C) && !M2C_FIELD(q, u8 *, 0x3D1)) {
        temp_s0 = _Znwj(0x50);
        Octaword_fromText(sp, &D_0071B060);
        EntityState_construct_base(temp_s0, sp);
        M2C_FIELD(temp_s0, M2C_UNK **, 0) = &RangeSwitch_VWaitingForTouchState_vtable;
        M2C_FIELD(temp_s0, s32 *, 0x40) = 0;
        EntityState_changeTo(arg0, temp_s0);
    }
}

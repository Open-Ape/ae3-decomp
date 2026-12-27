#include "common.h"
void *_Znwj(u32);
#include "m2c_macros.h"
void Animator_setFirstTime(s32, f32);
f32 Animator_getLength();
s32 Octaword_fromText();
s32 EntityState_construct_base();
void EntityState_changeTo();
void Timer_set(f32 *, f32);
f32 Timer_get();
void Timer_advance(void *, f32);
extern s32 Eaves_State_out_vtable;
extern s32 D_0071B168;

/* Plays the motion of the touched eaves and changes to the state out at its end. */
void Eaves_State_in_onUpdate(void *arg0) {
    u8 sp[0x20];
    M2C_UNK **temp_s0_2;
    f32 temp_f20;
    s32 temp_s1;
    void *temp_s0;

    temp_s0 = arg0 + 0x40;
    Timer_advance(temp_s0, 1.0f);
    temp_s1 = M2C_FIELD(M2C_FIELD(M2C_FIELD(M2C_FIELD(arg0, void **, 0x14), void **, 0x14), void **, 0x64C), s32 *, 0xFC);
    Animator_setFirstTime(temp_s1, Timer_get(temp_s0));
    temp_f20 = Timer_get(temp_s0);
    if (Animator_getLength(temp_s1, 0) < temp_f20) {
        temp_s0_2 = _Znwj(0x50);
        Octaword_fromText(sp, &D_0071B168);
        EntityState_construct_base(temp_s0_2, sp);
        *temp_s0_2 = &Eaves_State_out_vtable;
        Timer_set((f32 *)((u8 *)temp_s0_2 + 0x40), 0.0f);
        EntityState_changeTo(arg0, temp_s0_2);
    }
}

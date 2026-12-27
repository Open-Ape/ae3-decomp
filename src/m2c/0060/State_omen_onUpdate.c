#include "common.h"
#include "m2c_macros.h"
void *_Znwj(u32);
s32 Octaword_fromText();
void EntityState_construct_base();
void EntityState_changeTo();
void Timer_set(void *, f32);
void Timer_advance(void *, f32);
f32 Timer_get(void *);
extern s32 State_falling_vtable;
extern s32 D_0071BAB0;

void State_omen_onUpdate(void *arg0) {
    u8 sp[0x20];
    void *temp_s0;
    f32 v;

    Timer_advance((u8 *)arg0 + 0x40, 1.0f);
    v = Timer_get((u8 *)arg0 + 0x40);
    if (M2C_FIELD(M2C_FIELD(M2C_FIELD(arg0, void **, 0x14), void **, 0x14), f32 *, 0x3D4) < v) {
        temp_s0 = _Znwj(0x50);
        Octaword_fromText(sp, &D_0071BAB0);
        EntityState_construct_base(temp_s0, sp);
        M2C_FIELD(temp_s0, M2C_UNK **, 0) = &State_falling_vtable;
        Timer_set((u8 *)temp_s0 + 0x40, 0.0f);
        M2C_FIELD(temp_s0, s8 *, 0x44) = 0;
        EntityState_changeTo(arg0, temp_s0);
    }
}

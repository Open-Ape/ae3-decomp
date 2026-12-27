#include "common.h"
#include "m2c_macros.h"
void *_Znwj(u32);
s32 Octaword_fromText();
void EntityState_construct_base();
void EntityState_changeTo();
void Timer_set(void *, f32);
void Timer_advance(void *, f32);
extern s32 HandDownState_vtable;
extern s32 D_00718C50;

void MovingDirState_onUpdate(void *arg0) {
    u8 sp[0x20];
    void *temp_s0;

    Timer_advance(arg0 + 0x40, 1.0f);
    if (M2C_FIELD(M2C_FIELD(arg0, void **, 0x14), u8 *, 0x18C) != 0) {
        temp_s0 = _Znwj(0x50);
        Octaword_fromText(sp, &D_00718C50);
        EntityState_construct_base(temp_s0, sp);
        M2C_FIELD(temp_s0, M2C_UNK **, 0) = &HandDownState_vtable;
        Timer_set(temp_s0 + 0x44, 0.0f);
        M2C_FIELD(temp_s0, s8 *, 0x40) = 0;
        EntityState_changeTo(arg0, temp_s0);
    }
}

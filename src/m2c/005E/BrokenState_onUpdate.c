#include "common.h"
#include "m2c_macros.h"
void *_Znwj(M2C_UNK);
void Octaword_fromText(void *, void *);
void EntityState_construct_base(void *, void *);
void EntityState_changeTo(void *, void *);
void EntityTransform_constructFromName();
void Timer_set(void *, f32);
f32 Timer_get();
void Timer_advance(void *, f32);
extern M2C_UNK PrepareState_vtable;
extern M2C_UNK D_00718F38;

void BrokenState_onUpdate(void *arg0) {
    u8 sp[0xB0] __attribute__((aligned(16)));
    void *temp_s0;
    void *temp_s0_2;
    void *temp_s0_3;

    temp_s0 = arg0 + 0x40;
    Timer_advance(temp_s0, 1.0f);
    if ((M2C_FIELD(M2C_FIELD(arg0, void **, 0x14), u8 *, 0xED) == 0) && (Timer_get(temp_s0) > 0.5f)) {
        f32 zero = 0.0f;
        temp_s0_2 = M2C_FIELD(arg0, void **, 0x14);
        M2C_FIELD(sp, s128 *, 0x90) = M2C_FIELD(temp_s0_2, s128 *, 0xA0);
        M2C_FIELD(sp, s128 *, 0xA0) = M2C_FIELD(temp_s0_2, s128 *, 0xB0);
        EntityTransform_constructFromName((sp + 0x0), (sp + 0x90), 1);
        M2C_FIELD(temp_s0_2, s32 *, 0x1A4) = 0;
        M2C_FIELD(temp_s0_2, s32 *, 0x190) = 0;
        M2C_FIELD(temp_s0_2, _Bool *, 0x198) = 0;
        M2C_FIELD(temp_s0_2, s32 *, 0x194) = 0;
        M2C_FIELD(temp_s0_2, s32 *, 0x19C) = 0;
        M2C_FIELD(temp_s0_2, s128 *, 0x120) = M2C_FIELD(sp, s128 *, 0x0);
        M2C_FIELD(temp_s0_2, s128 *, 0x130) = M2C_FIELD(sp, s128 *, 0x10);
        M2C_FIELD(temp_s0_2, s128 *, 0x140) = M2C_FIELD(sp, s128 *, 0x20);
        M2C_FIELD(temp_s0_2, s128 *, 0x150) = M2C_FIELD(sp, s128 *, 0x30);
        M2C_FIELD(temp_s0_2, s128 *, 0x160) = M2C_FIELD(sp, s128 *, 0x40);
        M2C_FIELD(temp_s0_2, s128 *, 0x170) = M2C_FIELD(sp, s128 *, 0x50);
        M2C_FIELD(temp_s0_2, s128 *, 0x180) = M2C_FIELD(sp, s128 *, 0x60);
        M2C_FIELD(M2C_FIELD(M2C_FIELD(arg0, void **, 0x14), void **, 0x1A0), u8 *, 0x30) = 1;
        temp_s0_3 = _Znwj(0x50);
        Octaword_fromText((sp + 0x90), &D_00718F38);
        EntityState_construct_base(temp_s0_3, (sp + 0x90));
        M2C_FIELD(temp_s0_3, M2C_UNK **, 0) = &PrepareState_vtable;
        Timer_set(temp_s0_3 + 0x40, zero);
        Timer_set(temp_s0_3 + 0x48, zero);
        M2C_FIELD(temp_s0_3, _Bool *, 0x44) = 0;
        EntityState_changeTo(arg0, temp_s0_3);
    }
}

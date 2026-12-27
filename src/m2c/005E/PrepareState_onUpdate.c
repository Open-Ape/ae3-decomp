#include "common.h"
#include "m2c_macros.h"
void *_Znwj(unsigned);
s32 Octaword_fromText();
s32 EntityState_construct_base();
void EntityState_changeTo();
f32 Timer_get(void *, f32);
void Timer_advance(void *, f32);
s32 IcicleEntity_shouldDrop();
extern s32 DropState_vtable;
extern s32 D_00718F48;

void PrepareState_onUpdate(void *arg0)
{
    u8 sp[0x20];
    s32 **temp_s0_2;
    void *temp_s0;

    temp_s0 = arg0 + 0x40;
    Timer_advance(temp_s0, 1.0f);
    if (M2C_FIELD(arg0, u8 *, 0x44) == 0) {
        if (Timer_get(temp_s0, 1.0f) > 0.1f) {
            if (IcicleEntity_shouldDrop(M2C_FIELD(arg0, void **, 0x14)) != 0) {
                M2C_FIELD(arg0, u8 *, 0x44) = 1U;
            }
        }
    } else {
        Timer_advance(arg0 + 0x48, 1.0f);
        if (M2C_FIELD(arg0, f32 *, 0x48) > 0.1f) {
            temp_s0_2 = _Znwj(0x40);
            Octaword_fromText(sp, &D_00718F48);
            EntityState_construct_base(temp_s0_2, sp);
            *temp_s0_2 = &DropState_vtable;
            EntityState_changeTo(arg0, temp_s0_2);
        }
    }
}

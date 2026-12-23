#include "common.h"
void *_Znwj(u32);
#include "m2c_macros.h"
s32 Octaword_fromText();
s32 EntityState_construct_base();
void func_003781D0();
f32 Timer_get();
extern s32 State_out_006B6578_vtable;
extern s32 D_0071B168;

void State_in_006B6860_onUpdate(void *arg0)
{
    u8 sp[0x20];
    s32 **temp_s0;

    if (Timer_get(M2C_FIELD(arg0, s32 *, 0x14) + 0x184) > 0.2f) {
        temp_s0 = _Znwj(0x40);
        Octaword_fromText(sp, &D_0071B168);
        EntityState_construct_base(temp_s0, sp);
        *temp_s0 = &State_out_006B6578_vtable;
        func_003781D0(arg0, temp_s0);
    }
}

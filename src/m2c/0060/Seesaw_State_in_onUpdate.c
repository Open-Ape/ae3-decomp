#include "common.h"
void *_Znwj(u32);
#include "m2c_macros.h"
s32 Octaword_fromText();
s32 EntityState_construct_base();
void EntityState_changeTo();
f32 Timer_get();
extern s32 Seesaw_State_out_vtable;
extern s32 D_0071B168;

/* Changes to the state out when the player has not touched the seesaw for 0.2 seconds. */
void Seesaw_State_in_onUpdate(void *arg0)
{
    u8 sp[0x20];
    s32 **temp_s0;

    if (Timer_get(M2C_FIELD(arg0, s32 *, 0x14) + 0x184) > 0.2f) {
        temp_s0 = _Znwj(0x40);
        Octaword_fromText(sp, &D_0071B168);
        EntityState_construct_base(temp_s0, sp);
        *temp_s0 = &Seesaw_State_out_vtable;
        EntityState_changeTo(arg0, temp_s0);
    }
}

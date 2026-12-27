#include "common.h"
void *_Znwj(u32);
#include "m2c_macros.h"
s32 Octaword_fromText();
s32 EntityState_construct_base();
void EntityState_changeTo();
void Timer_set(f32 *, f32);
f32 Timer_get();
void Timer_advance(s32, f32);
s32 MessagePipe_takeText();
extern s32 State_waitfortouch_vtable;
extern s32 D_0071B180;
extern s32 D_0071BCB0;

void State_falling_onUpdate(void *arg0) {
    u8 sp[0x20];
    M2C_UNK **temp_s0_2;
    f32 temp_f20;
    s32 temp_s0;

    temp_s0 = (s32)(arg0 + 0x40);
    Timer_advance(temp_s0, 1.0f);
    Timer_advance(M2C_FIELD(M2C_FIELD(arg0, void **, 0x14), s32 *, 0x14) + 0x650, 1.0f);
    if (M2C_FIELD(arg0, u8 *, 0x44) == 0) {
        temp_f20 = Timer_get(temp_s0);
        if (Timer_get(M2C_FIELD(M2C_FIELD(arg0, void **, 0x14), s32 *, 0x14) + 0x650) < temp_f20) {
            M2C_FIELD(arg0, u8 *, 0x44) = 1U;
        }
    }
    if (MessagePipe_takeText(M2C_FIELD(M2C_FIELD(arg0, void **, 0x14), s32 *, 0x14) + 0x864, &D_0071BCB0) != 0) {
        temp_s0_2 = _Znwj(0x50);
        Octaword_fromText(sp, &D_0071B180);
        EntityState_construct_base(temp_s0_2, sp);
        *temp_s0_2 = &State_waitfortouch_vtable;
        Timer_set((f32 *)((u8 *)temp_s0_2 + 0x40), 0.0f);
        EntityState_changeTo(arg0, temp_s0_2);
    }
}

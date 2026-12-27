#include "common.h"
#include "m2c_macros.h"

void Octaword_fromText(void *, void *);
void EntityState_construct_base(void *, void *);
M2C_UNK EntityState_changeTo();
void Timer_set(void *, f32);
s32 MessagePipe_takeText();
M2C_UNK **operator_new();
extern M2C_UNK State_omen_vtable;
extern M2C_UNK *D_0071B370;
extern M2C_UNK *D_0071B3A0;

void State_waitfortouch_onUpdate(void *arg0) {
    M2C_UNK **var_s0;
    void *temp_t7;
    void *var_s1;
    u8 sp[0x20];

    var_s1 = arg0;
    temp_t7 = M2C_FIELD(M2C_FIELD(arg0, void **, 0x14), void **, 0x14);
    M2C_FIELD(temp_t7, s32 *, 0x650) = 0;
    if (MessagePipe_takeText((u8 *)temp_t7 + 0x864, &D_0071B3A0) != 0) {
        var_s0 = operator_new(0x50);
        Octaword_fromText(sp, &D_0071B370);
        EntityState_construct_base(var_s0, sp);
        *var_s0 = &State_omen_vtable;
        Timer_set((u8 *)var_s0 + 0x40, 0.0f);
        EntityState_changeTo(var_s1, var_s0);
    }
}

#include "common.h"
#include "m2c_macros.h"

void Octaword_fromText(void *, void *);
void EntityState_construct_base(void *, void *);
M2C_UNK EntityState_changeTo();
void Timer_set(void *, f32);
s32 entity_existsAndIsPlayer();
M2C_UNK **operator_new();
extern M2C_UNK Eaves_State_in_vtable;
extern M2C_UNK *D_0071B360;

/* Changes to the state in when the player touches the eaves. */
void Eaves_State_out_onTouch(void *arg0, void **arg1) {
    M2C_UNK **var_s0;
    void *var_s1;
    u8 sp[0x20];

    var_s1 = arg0;
    if (entity_existsAndIsPlayer(arg1) != 0) {
        var_s0 = operator_new(0x50);
        Octaword_fromText(sp, &D_0071B360);
        EntityState_construct_base(var_s0, sp);
        *var_s0 = &Eaves_State_in_vtable;
        Timer_set((u8 *)var_s0 + 0x40, 0.0f);
        EntityState_changeTo(var_s1, var_s0);
    }
}

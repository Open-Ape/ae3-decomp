#include "common.h"
#include "m2c_macros.h"

void Octaword_fromText(void *, void *);
void EntityState_construct_base(void *, void *);
M2C_UNK func_003781D0();
void Timer_set(void *, f32);
s32 func_0037A8AC();
M2C_UNK **func_0041B800();
extern M2C_UNK State_in_006B6718_vtable;
extern M2C_UNK *D_0071B360;

void State_out_006B6360_onTouch(void *arg0, void **arg1) {
    M2C_UNK **var_s0;
    void *var_s1;
    u8 sp[0x20];

    var_s1 = arg0;
    if (func_0037A8AC(arg1) != 0) {
        var_s0 = func_0041B800(0x50);
        Octaword_fromText(sp, &D_0071B360);
        EntityState_construct_base(var_s0, sp);
        *var_s0 = &State_in_006B6718_vtable;
        Timer_set((u8 *)var_s0 + 0x40, 0.0f);
        func_003781D0(var_s1, var_s0);
    }
}

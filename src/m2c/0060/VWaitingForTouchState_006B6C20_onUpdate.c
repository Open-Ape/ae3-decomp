#include "common.h"
#include "m2c_macros.h"

M2C_UNK Octaword_fromText();
M2C_UNK EntityState_construct_base();
M2C_UNK func_003781D0();
f32 Timer_get();
M2C_UNK Timer_advance(void *, f32);
M2C_UNK *func_0041B800();
s32 func_0060EA84();
extern M2C_UNK (*D_006B67F8)(void *, s128 *);
extern M2C_UNK (*D_006B6810)(void *, s128 *);
extern M2C_UNK *VWorking_vtable;
extern M2C_UNK D_0071C5D8;

void VWaitingForTouchState_006B6C20_onUpdate(void *arg0) {
    s128 sp[2];
    M2C_UNK *var_s0;
    void *var_s1;

    var_s0 = arg0 + 0x40;
    var_s1 = arg0;
    Timer_advance(var_s0, 1.0f);

    if (0.1f < Timer_get(var_s0)) {
        if (func_0060EA84(M2C_FIELD(var_s1, void **, 0x14)) != 0) {
            var_s0 = func_0041B800(0x60);
            Octaword_fromText(sp, &D_0071C5D8);
            EntityState_construct_base(var_s0, sp);
            *var_s0 = &VWorking_vtable;
            func_003781D0(var_s1, var_s0);
        }

    }
}

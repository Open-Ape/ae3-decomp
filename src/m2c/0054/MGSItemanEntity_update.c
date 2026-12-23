#include "common.h"
#include "m2c_macros.h"
s32 func_00359F44();
s32 func_003BAF48();
void func_00441F40();
s32 func_00547D44();
extern void *D_0064943C;

void MGSItemanEntity_update(void *arg0) {
    u8 sp[0x40];
    s32 temp_s0;
    s32 temp_s1;
    s32 var_v0;

    temp_s1 = M2C_FIELD(arg0, s32 *, 0x5C);
    if (temp_s1 != 0) {
        temp_s0 = func_003BAF48(M2C_FIELD(D_0064943C, s32 *, 4));
        func_00441F40(sp);
        func_00359F44(sp, temp_s0);
        var_v0 = temp_s1;
        do {
            var_v0 = func_00547D44(var_v0, (*(s128 *)(sp + 48)));
        } while (var_v0 != 0);
    }
}

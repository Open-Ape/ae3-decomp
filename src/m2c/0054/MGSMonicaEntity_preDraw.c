#include "common.h"
#include "m2c_macros.h"
s32 func_00359F44();
s32 func_003BAF48();
void func_00441F40();
s32 func_0054B838();
extern void *D_0064943C;
extern void *D_00693C84;

void MGSMonicaEntity_preDraw(s32 arg0) {
    u8 sp[0x40];
    s32 temp_s0;
    void *var_s0;

    temp_s0 = func_003BAF48(M2C_FIELD(D_0064943C, s32 *, 4));
    func_00441F40(sp);
    func_00359F44(sp, temp_s0);
    var_s0 = D_00693C84;
    if (D_00693C84 != NULL) {
        do {
            func_0054B838(var_s0, arg0, (*(s128 *)(sp + 48)));
            var_s0 = M2C_FIELD(var_s0, void **, 0xE0);
        } while (var_s0 != NULL);
    }
}

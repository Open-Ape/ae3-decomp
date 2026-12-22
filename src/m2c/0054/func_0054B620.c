#include "common.h"
#include "m2c_macros.h"

s32 func_002EB150();                                /* extern */
M2C_UNK func_0054BB8C(void *, s32);                 /* extern */
extern void *D_00693C84;

void func_0054B620(void) {
    s32 temp_v0;
    void *var_a0;
    void *var_s0;

    temp_v0 = func_002EB150();
    var_s0 = D_00693C84;
    if (D_00693C84 != NULL) {
        var_a0 = var_s0;
        do {
            func_0054BB8C(var_a0, temp_v0);
            var_s0 = M2C_FIELD(var_s0, void **, 0xE0);
            var_a0 = var_s0;
        } while (var_s0 != NULL);
    }
}

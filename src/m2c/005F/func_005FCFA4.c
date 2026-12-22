#include "common.h"
#include "m2c_macros.h"

void func_0035AB88(void *, void *);
void func_00378100(void *, void *);
M2C_UNK func_003781D0();          /* extern */
void func_0037A6DC(void *, f32);
s32 func_0037A8AC();                         /* extern */
M2C_UNK **func_0041B800(); /* extern */
extern M2C_UNK D_006B66E0;
extern M2C_UNK *D_0071B370;

void func_005FCFA4(void *arg0, void **arg1) {
    M2C_UNK **var_s0;
    void *var_s1;
    u8 sp[0x20];

    var_s1 = arg0;
    if (func_0037A8AC(arg1) != 0) {
        var_s0 = func_0041B800(0x50);
        func_0035AB88(sp, &D_0071B370);
        func_00378100(var_s0, sp);
        *var_s0 = &D_006B66E0;
        func_0037A6DC((u8 *)var_s0 + 0x40, 0.0f);
        func_003781D0(var_s1, var_s0);
    }
}

#include "common.h"
#include "m2c_macros.h"

void func_0035AB88(void *, void *);
void func_00378100(void *, void *);
M2C_UNK func_003781D0();          /* extern */
void func_0037A6DC(void *, f32);
s32 func_0037E060();              /* extern */
M2C_UNK **func_0041B800(); /* extern */
extern M2C_UNK D_006B66E0;
extern M2C_UNK *D_0071B370;
extern M2C_UNK *D_0071B3A0;

void func_005FD0A4(void *arg0) {
    M2C_UNK **var_s0;
    void *temp_t7;
    void *var_s1;
    u8 sp[0x20];

    var_s1 = arg0;
    temp_t7 = M2C_FIELD(M2C_FIELD(arg0, void **, 0x14), void **, 0x14);
    M2C_FIELD(temp_t7, s32 *, 0x650) = 0;
    if (func_0037E060((u8 *)temp_t7 + 0x864, &D_0071B3A0) != 0) {
        var_s0 = func_0041B800(0x50);
        func_0035AB88(sp, &D_0071B370);
        func_00378100(var_s0, sp);
        *var_s0 = &D_006B66E0;
        func_0037A6DC((u8 *)var_s0 + 0x40, 0.0f);
        func_003781D0(var_s1, var_s0);
    }
}

#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0035AB88(); /* extern */
M2C_UNK func_00378100();          /* extern */
M2C_UNK func_003781D0();          /* extern */
s32 func_0037D360();                                /* extern */
M2C_UNK **func_0041B800(); /* extern */
extern f32 D_00635488;
extern M2C_UNK D_006B5F38;
extern M2C_UNK D_0071AEC0;

void func_005F8494(void *arg0) {
    u8 sp[0x20];
    M2C_UNK **temp_s0;
    f32 temp_f0;
    s32 var_v0;
    void *temp_t6;

    temp_t6 = M2C_FIELD(arg0, void **, 0x14);
    temp_f0 = M2C_FIELD(arg0, f32 *, 0x40) + D_00635488;
    M2C_FIELD(arg0, f32 *, 0x40) = temp_f0;
    if ((M2C_FIELD(temp_t6, f32 *, 0x124) < temp_f0) && (M2C_FIELD(temp_t6, u8 *, 0xF70) != 0) && (M2C_FIELD(temp_t6, u8 *, 0x10DC) != 0)) {
        var_v0 = 0;
        if (M2C_FIELD(temp_t6, u8 *, 0xF30) == 0) {
            var_v0 = func_0037D360();
        }
        if (!(var_v0 & 0xFF)) {
            temp_s0 = func_0041B800(0x40);
            func_0035AB88(sp, &D_0071AEC0);
            func_00378100(temp_s0, sp);
            *temp_s0 = &D_006B5F38;
            func_003781D0(arg0, temp_s0);
        }
    }
}

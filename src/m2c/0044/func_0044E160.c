#include "common.h"
#include "m2c_macros.h"
void func_00104434();
s32 func_00104470();
void func_00105378();
s32 func_0010BC3C();
s32 func_00208470();
void func_0026CCF0(f32);
extern u8 D_0072C6D8;

void func_0044E160(void *arg0)
{
    f32 temp_f20;
    s32 var_t6;

    if ((func_0010BC3C() != 0) && (M2C_FIELD(arg0, s32 *, 0x60) != 2) && (D_0072C6D8 == 0)) {
        func_00104434(arg0, 1);
        D_0072C6D8 = 1;
    } else {
        var_t6 = -1;
        if ((M2C_FIELD(arg0, u8 *, 0x78) == 0) && !(M2C_FIELD(arg0, f32 *, 0x6C) > 0.0f)) {
            var_t6 = M2C_FIELD(arg0, s32 *, 0x60);
        }
        switch (var_t6) { /* irregular */
        case 0:
            D_0072C6D8 = 0;
            func_00104470(arg0, 1);
            M2C_FIELD(arg0, f32 *, 0x6C) = 7.0f;
            return;
        case 2:
            func_00105378(M2C_FIELD(arg0, s32 *, 0x124));
            func_00208470(0);
            return;
        case 1:
            temp_f20 = 0.4f;
            func_00104470(arg0, 1);
            func_0026CCF0(temp_f20);
            M2C_FIELD(arg0, f32 *, 0x6C) = temp_f20;
            break;
        }
    }
}

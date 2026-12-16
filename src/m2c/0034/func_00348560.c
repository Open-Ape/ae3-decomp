#include "common.h"
#include "m2c_macros.h"
void func_00165220();
void func_00165410(void *, f32);
s32 func_00323FD4();
M2C_UNK func_003482C0(void *, void *, M2C_UNK, M2C_UNK *, f32);
int func_00350988();
extern M2C_UNK D_00711DC0;
extern M2C_UNK D_00711DD8;
extern M2C_UNK D_00711DF0;

void func_00348560(void *arg0) {
    M2C_UNK *var_s3;
    M2C_UNK *var_s4;
    void *var_s0;
    void *var_s1;
    void *var_s2;

    var_s0 = arg0;
    var_s1 = M2C_FIELD(arg0, void **, 0);
    var_s2 = (void *)1;
    if (M2C_FIELD(var_s1, s32 *, 0x470) & 1) {
        {
            /* matching device: stage the value before releasing s3. */
            register __typeof__(var_s3) staged asm("s3") = NULL;
            __asm__("" : "+r"(staged));
            var_s3 = staged;
        }
        var_s4 = NULL;
        if (func_00350988() == 0) {
            if (func_00323FD4(M2C_FIELD(var_s1, s32 *, 4)) != 0) {
                if (M2C_FIELD(var_s0, s32 *, 0x14) != 2) {
                    M2C_FIELD(var_s0, s32 *, 0x14) = 2;
                    var_s3 = &D_00711DC0;
                    var_s4 = &D_00711DD8;
                }
            } else if (M2C_FIELD(var_s0, s32 *, 0x14) != 1) {
                M2C_FIELD(var_s0, s32 *, 0x14) = 1;
                var_s3 = &D_00711DF0;
            }
        } else {
            M2C_FIELD(var_s0, s32 *, 0x14) = 0;
        }
        var_s1 = var_s0 + 8;
        var_s2 = var_s0 + 0xC;
        func_00165220(var_s1);
        func_00165220(var_s2);
        if (var_s3 != NULL) {
            func_003482C0(var_s0, var_s1, 6, var_s3, 1.0f);
            func_00165410(var_s1, 0.25f);
        }
        if (var_s4 != NULL) {
            func_003482C0(var_s0, var_s2, 6, var_s4, 1.0f);
            func_00165410(var_s2, 0.25f);
            M2C_FIELD(var_s0, s32 *, 0x10) = 0;
        }
    }
}

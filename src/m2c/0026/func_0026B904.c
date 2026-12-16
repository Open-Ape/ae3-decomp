#include "common.h"
#include "m2c_macros.h"
u32 func_003A6D00();
s32 func_003A6D18();
u32 func_003A7028();
s32 func_003A7040();

void func_0026B904(void *arg0, s32 arg1) {
    s32 var_s4;
    s32 var_s5;
    u32 temp_v0;
    u32 temp_v0_3;
    /* matching device: pin var_s1 to its original register. */
    register u32 var_s1 asm("s1");
    u32 var_s2;
    u32 var_s3;
    u32 var_s6;
    void **temp_v0_2;
    void **temp_v0_4;
    void **var_s0;

    var_s1 = 0;
    var_s4 = arg1 & 0xFF;
    var_s5 = M2C_FIELD(M2C_FIELD(arg0, void **, 0x3C), s32 *, 4) + 0x10;
    temp_v0 = func_003A7028(var_s5);
    var_s3 = temp_v0;
    if (temp_v0 != 0) {
        do {
            temp_v0_2 = (void **)func_003A7040(var_s5, var_s1);
            var_s0 = temp_v0_2;
            temp_v0_3 = func_003A6D00(temp_v0_2);
            if (temp_v0_3 != 0) {
                /* matching device: separate inner loop initialization from the saved count. */
                int zero = 0;
                do { var_s2 = zero; } while (zero);
                var_s6 = temp_v0_3;
                do {
                    temp_v0_4 = (void **)func_003A6D18(var_s0, var_s2);
                    var_s2 += 1;
                    M2C_FIELD(*temp_v0_4, s8 *, 0x30) = (s8) ((var_s4 != zero) * 2);
                    M2C_FIELD(*var_s0, s8 *, 0xC) = 1;
                } while (var_s2 < var_s6);
            }
            var_s1 += 1;
        } while (var_s1 < var_s3);
    }
}

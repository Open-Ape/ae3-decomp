#include "common.h"
#include "m2c_macros.h"
void _ZdlPv(void *);
s32 func_001651E4(s32);
void func_0016525C(s32, M2C_UNK);
void func_00512228(void *);
void func_00512398(void *);

s32 func_0050FFFC(void **arg0, void **arg1, s32 arg2) {
    s32 temp_s1;
    /* matching device: pin var_s3 to its original register. */
    register void **var_s3 asm("s3");
    /* matching device: pin var_t7 to its original register. */
    register void **var_t7 asm("t7");
    void *temp_s0;

    var_t7 = arg0;
    if (arg0 != arg1) {
        var_s3 = arg0;
        /* matching device: constrain the lifetime of var_s3. */
        __asm__("" : "+r"(var_s3));
        do {
            temp_s0 = *var_t7;
            temp_s1 = (s32)temp_s0 + 0x84;
            if (temp_s0 != NULL) {
                /* matching device: keep the surrounding instructions in order. */
                __asm__ volatile("" ::: "memory");
                if (func_001651E4(temp_s1) != 0) {
                    func_0016525C(temp_s1, 3);
                }
                func_00512228(temp_s0 + 0x80);
                func_00512398(temp_s0 + 0x70);
                _ZdlPv(temp_s0);
            }
            var_t7 = var_s3 + 1;
            /* matching device: constrain the lifetime of var_t7. */
            __asm__("" : "+r"(var_t7));
            var_s3 = var_t7;
        } while (var_t7 != arg1);
    }
    return arg2;
}

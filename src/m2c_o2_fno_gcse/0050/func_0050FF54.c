/* matching device: -fno-gcse preserves the instruction order. */
#include "common.h"
#include "m2c_macros.h"

void _ZdlPv(void *);
void func_0036EDE8(s32);

s32 func_0050FF54(void **arg0, void **arg1, s32 arg2) {
    s32 temp_a0;
    s32 temp_t6;
    s32 var_t7;
    void **var_a0;
    void **var_s1;
    void *temp_s0;

    var_a0 = arg0;
    var_s1 = var_a0;
    /* matching device: keep var_s1 live here. */
    __asm__ volatile("" : : "r"(var_s1));
loop_1:
    if (var_a0 != arg1) {
        temp_s0 = *var_a0;
        var_a0 = var_s1 + 1;
        if (temp_s0 != NULL) {
            temp_a0 = M2C_FIELD(temp_s0, s32 *, 4);
            temp_t6 = M2C_FIELD(temp_s0, s32 *, 8);
            if (temp_a0 != temp_t6) {
                var_t7 = temp_a0;
                do {
                    var_t7 += 0x40;
                } while (var_t7 != temp_t6);
            }
            if (temp_a0 != 0) {
                func_0036EDE8(temp_a0);
            }
            _ZdlPv(temp_s0);
            var_a0 = var_s1 + 1;
        }
        var_s1 = var_a0;
        goto loop_1;
    }
    return arg2;
}

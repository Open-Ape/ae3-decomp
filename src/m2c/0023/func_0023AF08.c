#include "common.h"
#include "m2c_macros.h"

void func_0023BEA8();            /* static */

void func_0023AF08(void *arg0, void *arg1) {
    s16 *var_t6;
    s32 temp_t7;
    s32 var_t5;
    u16 *temp_a3;
    void *var_s0;
    void *var_s1;

    var_s0 = arg0;
    M2C_FIELD(arg0, s32 *, 4) = 1;
    var_s1 = arg1;
    func_0023BEA8(M2C_FIELD(arg0, s16 **, 0), M2C_FIELD(arg0, s32 *, 0x68) + 1);
    temp_a3 = M2C_FIELD(M2C_FIELD(var_s0, s16 **, 0), u16 **, 0x12C);
    temp_t7 = M2C_FIELD(var_s0, s32 *, 0x68);
    *temp_a3 = (u16) M2C_FIELD(var_s0, s32 *, 0x68);
    if (temp_t7 <= 0) {
        goto block_3;
    }
    var_t5 = temp_t7;
    var_t6 = temp_a3 + 1;
loop_2:
    var_t5 -= 1;
    *var_t6 = -1;
    var_t6 += 1;
    if (var_t5 != 0) {
        goto loop_2;
    }
block_3:
    func_0023AC48(var_s0 + 8, var_s1, M2C_FIELD(var_s0, s16 **, 0), temp_a3);
    return;
}

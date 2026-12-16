/* matching device: -Os -G0 -fno-strict-aliasing preserves instruction ordering and register allocation. */
#include "common.h"
#include "m2c_macros.h"
u32 func_001E1FA4(s32, M2C_UNK *);
extern M2C_UNK D_006DB920;

void func_001E5BB8(void *arg0) {
    s32 var_a0;
    u16 *temp_s2;
    u16 *var_a0_2;
    /* matching device: pin var_t6 to its original register. */
    register u16 *var_t6 asm("t6");
    u16 *var_t6_2;
    u16 *var_t7_2;
    u16 var_t5;
    u16 var_t7;
    void *temp_a0;
    void *temp_s0;

    var_a0 = 0;
    temp_s0 = M2C_FIELD(arg0, void **, 0x18);
    var_t6 = M2C_FIELD(temp_s0, u16 **, 0xB8);
    /* matching device: constrain the lifetime of var_t6. */
    __asm__("" : "+r"(var_t6));
    var_t7 = *var_t6;
    temp_s2 = var_t6;
loop_1:
    var_t6 += 1;
    if (var_t7 != 0) {
        var_t7 = *var_t6;
        var_a0 += 1;
        goto loop_1;
    }
    M2C_FIELD(temp_s0, u16 **, 0xBC) = (u16 *)func_001E1FA4((var_a0 * 2) + 4, &D_006DB920);
    var_t6_2 = temp_s2;
    temp_a0 = M2C_FIELD(arg0, void **, 0x18);
    var_t5 = *temp_s2;
    var_t7_2 = M2C_FIELD(temp_a0, u16 **, 0xBC);
loop_4:
    var_t6_2 += 1;
    if (var_t5 != 0) {
        *var_t7_2 = var_t5;
        var_t5 = *var_t6_2;
        var_t7_2 += 1;
        goto loop_4;
    }
    *var_t7_2 = 0;
    var_a0_2 = M2C_FIELD(temp_a0, u16 **, 0xBC);
    while (*var_a0_2 != 0) {
        var_a0_2++;
    }
}

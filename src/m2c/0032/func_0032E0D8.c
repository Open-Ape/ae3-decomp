#include "common.h"
#include "m2c_macros.h"
void func_0026B524();
extern f32 D_00635484;

void func_0032E0D8(void *arg0) {
    s32 var_s1;
    void *temp_t7;
    void *var_s0;

    var_s0 = arg0;
    var_s1 = 1;
    loop: {
        temp_t7 = M2C_FIELD(var_s0, void **, 0x3C);
        if (temp_t7 != NULL) {
            func_0026B524(*M2C_FIELD(M2C_FIELD(temp_t7, void **, 0x5C), s32 **, 4), 0xD);
            M2C_FIELD(M2C_FIELD(var_s0, void **, 0x3C), s32 *, 0x3A0) = (s32) (D_00635484 * 50.499996f * 0.016666666f);
        }
        var_s1 -= 1;
        var_s0 += 4;
        if (var_s1 >= 0)
            goto loop;
    }
}

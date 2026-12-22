#include "common.h"
#include "m2c_macros.h"

s32 func_0026AC6C(void **arg0) {
    s32 var_t5;
    s32 var_t6;
    s32 var_t6_2;
    s32 var_t6_3;
    s32 var_v0;
    void *temp_a0;
    void *temp_a0_2;
    void *temp_t4;
    void *temp_t4_2;
    void *temp_t4_3;

    temp_a0 = *arg0;
    var_v0 = 0;
    temp_t4 = M2C_FIELD(temp_a0, void **, 0x44);
    var_t6 = 0;
    if (temp_t4 != NULL) {
        var_t6 = ((s32) (M2C_FIELD(temp_t4, s32 *, 4) - M2C_FIELD(temp_t4, s32 *, 0)) >> 6) != 0;
    }
    if (!(var_t6 & 0xFF)) {
        temp_t4_2 = M2C_FIELD(temp_a0, void **, 0x40);
        var_t6_2 = 0;
        if (temp_t4_2 != NULL) {
            var_t6_2 = ((s32) (M2C_FIELD(temp_t4_2, s32 *, 4) - M2C_FIELD(temp_t4_2, s32 *, 0)) >> 6) != 0;
        }
        if (!(var_t6_2 & 0xFF) && (M2C_FIELD(temp_a0, u8 *, 0) == 0)) {
            temp_t4_3 = M2C_FIELD(temp_a0, void **, 0x48);
            var_t6_3 = 0;
            if (temp_t4_3 != NULL) {
                var_t6_3 = ((s32) (M2C_FIELD(temp_t4_3, s32 *, 4) - M2C_FIELD(temp_t4_3, s32 *, 0)) >> 6) != 0;
            }
            if (!(var_t6_3 & 0xFF)) {
                temp_a0_2 = M2C_FIELD(temp_a0, void **, 0x4C);
                var_t5 = 0;
                if (temp_a0_2 != NULL) {
                    var_t5 = (((s32) (M2C_FIELD(temp_a0_2, s32 *, 4) - M2C_FIELD(temp_a0_2, s32 *, 0)) >> 4) * 0xAAAAAAAB) != 0;
                }
                if (var_t5 & 0xFF) {
                    goto block_13;
                }
            } else {
                goto block_13;
            }
        } else {
            goto block_13;
        }
    } else {
block_13:
        var_v0 = 1;
    }
    return var_v0 & 0xFF;
}

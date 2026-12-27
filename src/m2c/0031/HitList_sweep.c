#include "common.h"
#include "m2c_macros.h"

/* Lets the attacks look for things that they touch, one after the other, until one of them has hit something. */
void HitList_sweep(M2C_UNK ***arg0) {
    /* matching device: align the local storage for quadword accesses. */
    u8 sp[0x20] __attribute__((aligned(16)));
    M2C_UNK ***var_s0;
    M2C_UNK *temp_t5;
    M2C_UNK *temp_t6;
    M2C_UNK *temp_t7;
    M2C_UNK *temp_t7_2;
    void *temp_t6_2;

    var_s0 = arg0;
    temp_t7 = **arg0;
    temp_t6 = M2C_FIELD(temp_t7, M2C_UNK **, 0);
    M2C_FIELD(sp, M2C_UNK **, 0x10) = temp_t7;
    M2C_FIELD(sp, M2C_UNK **, 0x0) = temp_t6;
    if (temp_t6 != temp_t7) {
loop_1:
        temp_t6_2 = M2C_FIELD(M2C_FIELD(sp, M2C_UNK **, 0x0), void **, 8);
        if (!(M2C_FIELD(temp_t6_2, s32 *, 0x1C) & 1)) {
            M2C_FIELD(M2C_FIELD(temp_t6_2, void **, 0), void (**)(void *), 0)(temp_t6_2);
            if (M2C_FIELD(M2C_FIELD(M2C_FIELD(sp, M2C_UNK **, 0x0), void **, 8), s32 *, 0x20) <= 0) {
                goto block_3;
            }
        } else {
block_3:
            M2C_FIELD(sp, M2C_UNK **, 0x10) = M2C_FIELD(sp, M2C_UNK **, 0x0);
            temp_t5 = **var_s0;
            temp_t7_2 = M2C_FIELD(M2C_FIELD(sp, M2C_UNK **, 0x0), M2C_UNK **, 0);
            M2C_FIELD(sp, M2C_UNK **, 0x10) = temp_t5;
            M2C_FIELD(sp, M2C_UNK **, 0x0) = temp_t7_2;
            if (temp_t7_2 != temp_t5) {
                goto loop_1;
            }
        }
    }
}

#include "common.h"
#include "m2c_macros.h"

/* Lets every attack find out whether it can hit at this moment of the motion, and draws those that can. */
void HitList_updateAndDraw(M2C_UNK ***arg0) {
    /* matching device: preserve the alignment of the local temporary area. */
    u8 sp[0x20] __attribute__((aligned(16)));
    M2C_UNK ***var_s0;
    M2C_UNK *temp_t5;
    M2C_UNK *temp_t6;
    M2C_UNK *temp_t7;
    M2C_UNK *temp_t7_2;
    void **temp_a0;
    void **temp_t6_2;

    temp_t7 = **arg0;
    temp_t6 = *(s32 **)temp_t7;
    M2C_FIELD(sp, s32 **, 0x10) = temp_t7;
    M2C_FIELD(sp, s32 **, 0x0) = temp_t6;
    if (temp_t6 != temp_t7) {
        var_s0 = arg0;
        do {
            temp_a0 = M2C_FIELD(M2C_FIELD(sp, s32 **, 0x0), void ***, 8);
            M2C_FIELD(*temp_a0, void (**)(void **), 0x10)(temp_a0);
            temp_t6_2 = M2C_FIELD(M2C_FIELD(sp, s32 **, 0x0), void ***, 8);
            if (!(M2C_FIELD(temp_t6_2, s32 *, 0x1C) & 1)) {
                M2C_FIELD(M2C_FIELD(temp_t6_2, void **, 0), void (**)(void **), 0x18)(temp_t6_2);
            }
            M2C_FIELD(sp, s32 **, 0x10) = M2C_FIELD(sp, s32 **, 0x0);
            temp_t5 = **var_s0;
            temp_t7_2 = M2C_FIELD(M2C_FIELD(sp, s32 **, 0x0), M2C_UNK **, 0);
            M2C_FIELD(sp, s32 **, 0x10) = temp_t5;
            M2C_FIELD(sp, s32 **, 0x0) = temp_t7_2;
        } while (temp_t7_2 != temp_t5);
    }
}

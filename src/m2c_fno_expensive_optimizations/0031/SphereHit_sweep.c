/* matching device: compile this folder with -Os -G0 -fno-expensive-optimizations. */
#include "common.h"
#include "m2c_macros.h"

void FoundObjects_constructInSphere(void *, s128, f32, void *, u8);
void EntityHitList_destruct();

/* Checks objects inside the attack sphere until one passes the filter and registers a hit, then increments the hit
 * count once. */
void SphereHit_sweep(void *arg0) {
    /* matching device: preserve the alignment of the local temporary area. */
    u8 sp[0x10] __attribute__((aligned(16)));
    s32 *temp_t7_2;
    s32 temp_s0;
    s32 temp_s2;
    s32 var_s3;
    void *temp_t7;

    var_s3 = 0;
    temp_t7 = M2C_FIELD(arg0, void **, 0x24);
    FoundObjects_constructInSphere(sp, M2C_FIELD(temp_t7, s128 *, 0), M2C_FIELD(temp_t7, f32 *, 0x10), 0, 4);
    if (M2C_FIELD(sp, s32 *, 0x4) > 0) {
loop_1:
        temp_s2 = var_s3 * 8;
        temp_t7_2 = (s32 *)(temp_s2 + M2C_FIELD(sp, s32 *, 0x0));
        var_s3 += 1;
        temp_s0 = *temp_t7_2;
        if (M2C_FIELD(M2C_FIELD(arg0, void **, 0), s32 (**)(void *, s32), 8)(arg0, temp_s0) & 0xFF) {
            if (M2C_FIELD(M2C_FIELD(arg0, void **, 0), s32 (**)(void *, s32, s32), 4)(arg0, temp_s0, M2C_FIELD((temp_s2 + M2C_FIELD(sp, s32 *, 0x0)), s32 *, 4)) & 0xFF) {
                M2C_FIELD(arg0, s32 *, 0x20) = (s32) (M2C_FIELD(arg0, s32 *, 0x20) + 1);
            } else {
                goto block_6;
            }
        } else {
block_6:
            if (var_s3 >= M2C_FIELD(sp, s32 *, 0x4)) {

            } else {
                goto loop_1;
            }
        }
    }
    EntityHitList_destruct(sp);
}

/* matching device: -fno-gcse for instruction selection and scheduling */
#include "common.h"
#include "m2c_macros.h"
extern u8 playerStatus[];

s32 StageMonkeys_isFree(void **arg0, s32 arg1) {
    s32 temp_t6;
    s32 var_t5;
    s32 var_v0;
    void *temp_a0;

    /* matching device: retain the indexed address before the byte offset */
    u8 *p = arg1 + playerStatus;
    asm volatile("" : "+r"(p));
    var_v0 = 0;
    if (M2C_FIELD(p, u8 *, 0xCC) == 0) {
        temp_a0 = *arg0;
        var_t5 = 0;
        if (M2C_FIELD(temp_a0, s32 *, 4) > 0) {
loop_2:
            temp_t6 = var_t5 * 8;
            var_t5 += 1;
            var_v0 = 1;
            if (arg1 != *(s32 *)(temp_t6 + M2C_FIELD(temp_a0, s32 *, 0))) {
                if (var_t5 >= M2C_FIELD(temp_a0, s32 *, 4)) {
                    var_v0 = 0;
                } else {
                    goto loop_2;
                }
            }
        }
    }
    return var_v0;
}

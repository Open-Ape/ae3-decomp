#include "common.h"
#include "m2c_macros.h"

extern void *D_006A59F8;

/* The loop advances by 24 bytes and truncates three float fields to integers. */
s32 func_0011505C(void *self) {
    s32 index = 0;
    s32 result;
    for (;;) {
        if (index >= M2C_FIELD(D_006A59F8, s32 *, 0xC)) {
            /* matching device: t7 is dead on success, so the branch can always load the stride. */
            result = 1;
            asm("" : "+r"(result) : : "t7");
            break;
        }
        u32 base = (u32)M2C_FIELD(self, u8 **, 0x44);
        f32 *item = (f32 *)(24 * index + base);
        index++;
        if ((s32)item[5] != 60 && (s32)item[1] != 35) {
            if ((s32)item[0] != 0) {
                result = 0;
                break;
            }
            /* matching device: keep this back edge separate from the two earlier tests. */
            asm("");
        }
    }
    return result;
}

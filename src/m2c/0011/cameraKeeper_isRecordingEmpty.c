#include "common.h"
#include "m2c_macros.h"
#include "cinema_clock.h"


/* The loop advances by 24 bytes and truncates three float fields to integers. */
s32 cameraKeeper_isRecordingEmpty(void *self) {
    s32 index = 0;
    s32 result;
    for (;;) {
        if (index >= D_006A59F8->frames) {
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

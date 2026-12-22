#include "common.h"
#include "m2c_macros.h"

s32 func_001DBA64(void *arg0) {
    s32 i;
    s32 *slot = (s32 *)((u8 *)arg0 + 0x38);
    for (i = 0; i < 16; ++i, slot += 4) {
        if (*slot == 0) {
            M2C_FIELD(arg0, s32 *, 0x30)++;
            return i;
        }
    }
    return -1;
}

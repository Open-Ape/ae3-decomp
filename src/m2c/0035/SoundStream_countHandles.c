#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK D_00742C48;

typedef struct {
#ifdef VERSION_SCPS_15096
    u8 pad[0x24];
#else
    u8 pad[0x64];
#endif
    s32 *p[2];
} S742C48;

/* Returns how many stream handles exist; always 2 after the start, no matter whether they play. */
s32 SoundStream_countHandles(void) {
    s32 count = 0;
    s32 i;

    for (i = 0; i < 2; i++) {
        if (*((S742C48 *)&D_00742C48)->p[i] != 0) {
            count++;
        }
    }
    return count;
}

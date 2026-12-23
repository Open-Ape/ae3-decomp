// sceMcEnd (libmc): waits for the pending memory card command, deletes the two semaphores (DeleteSema =
// DeleteSema). Built with EE GCC 2.9-ee-991111 -O2 -G0: retail fills jal delay slots (not 2.96) and spaces the
// register saves 16 bytes apart (ra at 16(sp), as in sceMcInit: s0/s1/s2 at 0x30/0x40/0x50), which 3.2 does not.
#include "common.h"

extern s32 D_0069E60C;
extern s32 D_0069E610;
s32 sceMcSync(s32 mode, s32 *cmd, s32 *result);
s32 DeleteSema(s32 sema);

s32 sceMcEnd(void)
{
    if (D_0069E60C >= 0) {
        sceMcSync(0, 0, 0);
        DeleteSema(D_0069E60C);
        D_0069E60C = -1;
        DeleteSema(D_0069E610);
    }
    return 1;
}

#include "common.h"

s32 isDebugDisplayOn();
extern s32 D_006496FC;

s32 func_0037ACC4(void) {
    s32 v;
    if (isDebugDisplayOn() != 0) {
        v = D_006496FC & 0x200;
        return v != 0;
    }
    return 0;
}

#include "common.h"

extern s32 (*D_0069C0B8)(s32, s32);
extern s32 D_00746D20;
extern s32 (**D_00746DF8)(s32, s32, s32, s32);

s32 sdpr2_getDebugOutput(void) {
    return D_00746D20;
}

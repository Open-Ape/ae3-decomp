#include "common.h"

extern u8 playerDebugShown;

u8 playerDebug_isShown(s32 arg0) {
    return (&playerDebugShown)[arg0];
}

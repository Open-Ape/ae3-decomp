/* Three helpers that this build leaves out: they do nothing and return 0. */
#ifdef VERSION_SCPS_15096
#include "common.h"

s32 func_JP_001EC9D4(void) {
    return 0;
}

/* Called with a place, a size, a colour and 0 (func_001F11C4). */
s32 func_JP_001EC9DC(s32 x, s32 y, s32 width, s32 height, u64 color, s32 arg5) {
    return 0;
}

s32 func_JP_001EC9E4(void) {
    return 0;
}
#endif

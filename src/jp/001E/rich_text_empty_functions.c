/* Three functions that do nothing and return 0. One of them is still called, so a window has no background. */
#ifdef VERSION_SCPS_15096
#include "common.h"

/* Returns 0 and nothing else; nobody calls it. */
s32 richText_unusedReturnZeroFirst(void) {
    return 0;
}

/* CTitledWin_draw asks here for a grey area with a place, a size and a color. Nothing is drawn. */
s32 richText_drawArea(s32 x, s32 y, s32 width, s32 height, u64 color, s32 arg5) {
    return 0;
}

/* Returns 0 and nothing else; nobody calls it. */
s32 richText_unusedReturnZeroSecond(void) {
    return 0;
}
#endif

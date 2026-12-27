#include "common.h"

extern s32 D_006999B8;

/* From here on debug lines, shapes and texts are drawn even if the debug display is off; the sound test uses it. */
void debugDisplay_beginForced(void) {
    D_006999B8 += 1;
}

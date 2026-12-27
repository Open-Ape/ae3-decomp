#include "common.h"

s32 isDebugDisplayOn();
extern s32 D_006496FC;

/* Whether a certain button of the controller was pressed in this frame while the debug display is on; nothing uses it. */
s32 isDebugButtonPressed(void) {
    s32 v;
    if (isDebugDisplayOn() != 0) {
        v = D_006496FC & 0x200;
        return v != 0;
    }
    return 0;
}

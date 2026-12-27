#include "common.h"

/* Probably tells whether a slot of the cast is one of the five that appear in the picture, four actors and the camera
 * monkey; nothing calls it. */
s32 castKeeper_isShownSlot(s32 arg0) {
    return arg0 < 5;
}

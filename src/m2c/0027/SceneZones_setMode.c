#include "common.h"

u8 SceneZonesImpl_setMode(void *, s32, s32);

/* Sets the mode of the zone with a name; in mode 2 its state does not fall back to 0. Nobody calls it. */
s32 SceneZones_setMode(s32 *arg0, s32 arg1, s32 arg2) {
    return SceneZonesImpl_setMode(arg0[0], arg1, arg2);
}

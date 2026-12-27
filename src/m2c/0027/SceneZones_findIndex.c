#include "common.h"
#include "m2c_macros.h"

M2C_UNK SceneZonesImpl_findIndex(void *, void *);

/* Returns the number of the zone with a name, or -1. */
s32 SceneZones_findIndex(s32 *arg0, void *arg1) {
    return SceneZonesImpl_findIndex(*arg0, arg1);
}

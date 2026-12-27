#include "common.h"
#include "m2c_macros.h"

M2C_UNK SceneZonesImpl_update(s32);

/* Finds out which zones are in use now that the points of this frame are known. */
void SceneZones_update(s32 *arg0) {
    SceneZonesImpl_update(*arg0);
}

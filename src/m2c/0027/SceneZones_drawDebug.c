#include "common.h"
#include "m2c_macros.h"

M2C_UNK SceneZonesImpl_drawDebug(s32);

/* Draws the boxes of the zones if the debug option that shows regions is on. */
void SceneZones_drawDebug(s32 *arg0) {
    SceneZonesImpl_drawDebug(*arg0);
}

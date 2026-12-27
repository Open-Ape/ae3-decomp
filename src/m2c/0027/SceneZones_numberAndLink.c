#include "common.h"
#include "m2c_macros.h"

M2C_UNK SceneZonesImpl_linkNeighbors(s32);
M2C_UNK SceneZonesImpl_numberZones(s32);

/* Makes a set of new zones ready: gives them numbers and finds their neighbors. */
void SceneZones_numberAndLink(s32 *arg0) {
    SceneZonesImpl_numberZones(*arg0);
    SceneZonesImpl_linkNeighbors(*arg0);
}

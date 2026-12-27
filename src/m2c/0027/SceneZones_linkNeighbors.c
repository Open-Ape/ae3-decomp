#include "common.h"
#include "m2c_macros.h"

M2C_UNK SceneZonesImpl_linkNeighbors(s32);

/* Finds the neighbors of all zones again; nobody calls it from outside. */
void SceneZones_linkNeighbors(s32 *arg0) {
    SceneZonesImpl_linkNeighbors(*arg0);
}

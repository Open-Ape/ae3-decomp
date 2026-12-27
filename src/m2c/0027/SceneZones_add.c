#include "common.h"
#include "m2c_macros.h"

M2C_UNK SceneZonesImpl_add(void *, const s128 *, const s128 *, s128);

/* Adds a zone to the scene; nobody calls it, the zones come from files. */
void SceneZones_add(s32 *arg0, const s128 *arg1, const s128 *arg2, s128 arg3) {
    SceneZonesImpl_add(*arg0, arg1, arg2, arg3);
}

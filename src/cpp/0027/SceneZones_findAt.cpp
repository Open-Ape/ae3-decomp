#include "common.h"

extern "C" void *SceneZonesImpl_findAt(s32, s128, s32);
extern "C" s32 SceneZonesImpl_get(s32, s32);

/* Finds the zone at a place and begins the search with the zone of the given number. */
extern "C" void *SceneZones_findAt(s32 *arg0, s128 arg1, s32 arg2) {
    return SceneZonesImpl_findAt(*arg0, arg1, SceneZonesImpl_get(*arg0, arg2));
}

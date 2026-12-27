#include "common.h"
#include "m2c_macros.h"

s32 SceneZonesImpl_getStateOfSphere(void *, u128);

/* Tells whether a sphere touches one of the points that wake zones: 2 if it does or if there are no points, otherwise
 * 0; nobody calls it. */
s32 SceneZones_getStateOfSphere(void **arg0, u128 arg1) {
    return SceneZonesImpl_getStateOfSphere(*arg0, arg1);
}

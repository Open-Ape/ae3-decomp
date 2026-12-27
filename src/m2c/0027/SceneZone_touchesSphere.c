#include "common.h"

typedef struct {
    u128 q;
} Key;

s32 i3d_testOrientedBoxSphere(Key *, void *, void *);

/* Tells whether a sphere, or a point if the radius in W is 0, touches the box of the zone. */
s32 SceneZone_touchesSphere(u8 *self, Key key) {
    return i3d_testOrientedBoxSphere(&key, self + 0x60, self + 0x20) != 0;
}

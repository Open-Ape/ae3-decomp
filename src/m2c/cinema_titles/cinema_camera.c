/* matching device: -fno-optimize-sibling-calls */
#include "common.h"
#include "m2c_ee_packed.h"
#include "cinema_clock.h"

typedef struct {
    float x, z, targetX, targetY, targetZ, fov;
} Shot;

typedef struct {
    u8 pad[0x40];
    int active;
    Shot *samples[1];
    s8 *track;
} Camera;

extern s128 cameraKeeper_getPositionOf(Camera *, int);
extern s128 cameraKeeper_getTargetOf(Camera *, int);

/* Place of the current camera in the world. */
s128 cameraKeeper_getPosition(Camera *camera) {
    return cameraKeeper_getPositionOf(camera, camera->active);
}

/* Point at which the current camera looks. */
s128 cameraKeeper_getTarget(Camera *camera) {
    return cameraKeeper_getTargetOf(camera, camera->active);
}

extern void cameraKeeper_setPosition(Camera *, s128);
extern void cameraKeeper_setTarget(Camera *, s128);
extern void cameraKeeper_setFieldOfView(Camera *, float);

/* Puts the film camera at a frame of the given track; frames behind the end count as the last one. The camera always
 * stands 8 units high. */
void cameraKeeper_showTrackFrame(Camera *camera, int track, int frame) {
    Shot **base = (Shot **)(track * 4 + (unsigned)camera + 0x40);
    if (frame >= D_006A59F8->frames)
        frame = D_006A59F8->frames - 1;
    cameraKeeper_setPosition(camera, m2c_ee_vec4_bits(base[1][frame].x, 8.0f, base[1][frame].z, 0));
    cameraKeeper_setTarget(camera, m2c_ee_vec4_bits(base[1][frame].targetX, base[1][frame].targetY, base[1][frame].targetZ, 0));
    cameraKeeper_setFieldOfView(camera, base[1][frame].fov);
}

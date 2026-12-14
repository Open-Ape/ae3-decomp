/* matching device: -fno-optimize-sibling-calls */
#include "common.h"
#include "m2c_ee_packed.h"

typedef struct {
    float x, z, targetX, targetY, targetZ, fov;
} Shot;

typedef struct {
    u8 pad[0x40];
    int active;
    Shot *samples[1];
    s8 *track;
} Camera;

extern s128 func_00115818(Camera *, int);
extern s128 func_00115840(Camera *, int);

s128 func_0011589C(Camera *camera) {
    return func_00115818(camera, camera->active);
}

s128 func_001158D0(Camera *camera) {
    return func_00115840(camera, camera->active);
}

extern struct { int pad[3], frames; } *D_006A59F8;
extern void func_00115884(Camera *, s128);
extern void func_001158B8(Camera *, s128);
extern void func_001158EC(Camera *, float);

void func_001155EC(Camera *camera, int track, int frame) {
    Shot **base = (Shot **)(track * 4 + (unsigned)camera + 0x40);
    if (frame >= D_006A59F8->frames)
        frame = D_006A59F8->frames - 1;
    func_00115884(camera, m2c_ee_vec4_bits(base[1][frame].x, 8.0f, base[1][frame].z, 0));
    func_001158B8(camera, m2c_ee_vec4_bits(base[1][frame].targetX, base[1][frame].targetY, base[1][frame].targetZ, 0));
    func_001158EC(camera, base[1][frame].fov);
}

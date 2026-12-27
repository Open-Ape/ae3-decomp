#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
extern "C" {
extern void *D_0064943C;
void SceneCamera_lookAt(void *, u128, u128, u128, f32);
u128 simd_Vector_with(u128, s32, f32);
}

struct Component {
    u128 *vector;
    s32 axis;

    /* matching device: preserve one stack slot per component and read the vector first. */
    void set(u128 *v, s32 index, f32 f)
    {
        u128 value = *v;
        vector = v;
        axis = index;
        *v = simd_Vector_with(value, axis, f);
    }
};

/* Two packed vectors followed by scalar settings, inferred from the component writes. */
struct Camera {
    u128 pos, target;
    f32 angle, height;
};

/* Gives the camera of the character choice its first place, target, angle and height. */
/* matching device: -mvu0-use-vf1-vf31 -fno-expensive-optimizations keeps the VU and component load order. */
extern "C" void CharacterSelectCamera_construct(Camera *cam)
{
    /* matching device: vf0 supplies (0, 0, 0, 1). */
    register Vec zero asm("vf0");
    Vec up, down;
    Component px, py, pz;
    Component tx, ty, tz;
    f32 height = 14.5f;
    f32 start = 0.0f;

    /* matching device: supply a VU destination. The two masks overwrite all four lanes. */
    __asm__("" : "=j"(up));
    up = __builtin_mips5900_vsub(13, zero, zero, up);
    up = __builtin_mips5900_vaddbc(2, zero, zero, 8, up);
    down = __builtin_mips5900_vsub(15, zero, zero, up);
    down = __builtin_mips5900_vsub(15, down, up, down);
    SceneCamera_lookAt(D_0064943C, cam->target, cam->pos, (u128)down, start);

    px.set(&cam->pos, 0, -33.9f);
    py.set(&cam->pos, 1, height);
    pz.set(&cam->pos, 2, 4.2f);
    tx.set(&cam->target, 0, -33.5f);
    ty.set(&cam->target, 1, height);
    tz.set(&cam->target, 2, 5.2f);
    cam->angle = 0.4f;
    cam->height = start;
}

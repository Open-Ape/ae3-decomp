/*
 * The first values of the camera of the screen before a stage (stage_start.h). A file of its own: only with
 * -fno-expensive-optimizations the vectors and the loads come in the order of the original.
 */
#include "game/game/stage_start.h"

typedef float Vec __attribute__((vector_size(16)));

/* matching device: the constant (0, 0, 0, 1) in its register. */
register Vec unit asm("vf0");

extern "C" {
extern void *D_0064943C;                    /* the camera of the picture */
void SceneCamera_lookAt(void *camera, u128 position, u128 target, u128 down, f32);
u128 simd_Vector_with(u128 vector, s32 lane, f32 value);      /* the vector with another number in one lane */
}

/* matching device: keeps one place on the stack for each of them and reads the vector first. */
struct VectorSetter {
    u128 *vector;
    s32 lane;

    void set(u128 *v, s32 index, f32 value)
    {
        u128 before = *v;
        vector = v;
        lane = index;
        *v = simd_Vector_with(before, lane, value);
    }
};

/* The first values of the camera do not matter: the first step puts it to its place before anything is drawn. */
extern "C" void StageStartCamera_construct(StageStartCamera *self) throw()
{
    Vec up, down;
    VectorSetter placeX, placeY, placeZ;
    VectorSetter targetX, targetY, targetZ;
    f32 height = -0.5f;
    f32 zero = 0.0f;

    /* matching device: gives the vector unit a register to write to. The two masks write all four lanes. */
    __asm__("" : "=j"(up));
    up = __builtin_mips5900_vsub(13, unit, unit, up);
    up = __builtin_mips5900_vaddbc(2, unit, unit, 8, up);
    down = __builtin_mips5900_vsub(15, unit, unit, up);
    down = __builtin_mips5900_vsub(15, down, up, down);
    SceneCamera_lookAt(D_0064943C, self->target.quad, self->place.quad, (u128)down, zero);

    placeX.set(&self->place.quad, 0, 28.7f);
    placeY.set(&self->place.quad, 1, height);
    placeZ.set(&self->place.quad, 2, -5.1f);
    targetX.set(&self->target.quad, 0, 27.8f);
    targetY.set(&self->target.quad, 1, height);
    targetZ.set(&self->target.quad, 2, -5.0f);
    self->unknown_20 = -1.4f;
    self->unknown_24 = zero;
}

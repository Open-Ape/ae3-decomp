#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
/* The paired timers and the final two copies suggest two interpolated vectors. */
typedef struct {
    u8 pad[0x30];
    u128 out[2];
    u8 gap[0x50];
    u128 current[2], target[2];
    f32 remaining[2];
} Object;
extern f32 D_00635488;

/* matching device: -mvu0-use-vf1-vf31 keeps both factors in VU0 broadcasts. */
static inline void Advance(Object *p, int i, f32 dt)
{
    f32 time = p->remaining[i];
    if (time > 0.0f) {
        v4sf current = (v4sf)p->current[i];
        v4sf target = (v4sf)p->target[i];
        v4sf step = __builtin_mips5900_vsub(15, target, current, target);
        step = __builtin_mips5900_vmulf(15, step, 1.0f / time, step);
        step = __builtin_mips5900_vmulf(15, step, dt, step);
        p->current[i] = (u128)__builtin_mips5900_vadd(15, current, step, current);
        p->remaining[i] = time - dt;
    }
}

void func_00453B28(Object *p)
{
    f32 dt = D_00635488;
    Advance(p, 0, dt);
    Advance(p, 1, dt);
    p->out[0] = p->current[0];
    p->out[1] = p->current[1];
}

/* matching device: folder enables the VU0 vector registers. */
#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
typedef struct { u128 *value; s32 lane; } Component;
typedef struct {
    u8 pad[96];
    u128 pos;
    Vec step, target;
    u8 pad90[80];
    _Bool active;
} State;

u128 func_0044BD80(u128, s32, f32);

void func_0038A498(State *self, f32 x, f32 duration)
{
    Component c;
    self->active = 1;
    c.value = &self->pos;
    c.lane = 0;
    u128 value = func_0044BD80(*c.value, c.lane, x);
    self->pos = value;
    Vec diff = __builtin_mips5900_vsub(15, (Vec)value, self->target, self->target);
    self->step = __builtin_mips5900_vmulf(15, diff, 1.0f / duration, diff);
}

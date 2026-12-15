#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef struct {
    u8 pad[8];
    f32 time, end, speed;
    v4sf pos, target;
    f32 value, goal, blend;
} Motion;

extern f32 D_00635484;

void func_0038C638(Motion *m)
{
    v4sf p = m->pos;
    v4sf diff = __builtin_mips5900_vsub(15, m->target, p, p);
    diff = __builtin_mips5900_vmulf(15, diff, m->speed, diff);
    m->pos = __builtin_mips5900_vadd(15, p, diff, p);
    m->value += (m->goal - m->value) * m->blend;
    if (!(m->end <= m->time))
        m->time += 60.0f / D_00635484;
}

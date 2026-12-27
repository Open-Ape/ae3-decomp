#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
struct Owner { s32 id; Vec *output; };
struct Data { u8 pad[0x10]; u16 **points; };
extern "C" s128 NavTriangle_getCorner(u16 **, s32);

/* When blocked, sets the destination to the midpoint of the blocking edge of the navigation triangle. */
extern "C" void ShieldRobotWallListener_onBlocked(Owner *self, Data *data, void *unused, s32 index)
{
    u16 **points = data->points;
    Vec first = (Vec)NavTriangle_getCorner(points, (index + 1) % 3);
    Vec second = (Vec)NavTriangle_getCorner(points, (index + 2) % 3);
    Vec sum = __builtin_mips5900_vadd(15, first, second, first);
    self->output[0x6B0 / 16] = __builtin_mips5900_vmulf(15, sum, 0.5f, sum);
}

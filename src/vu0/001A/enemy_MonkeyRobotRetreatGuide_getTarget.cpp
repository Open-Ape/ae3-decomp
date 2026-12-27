#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
extern "C" int EntityHandle_get(char *);

struct Target {
    u8 pad[0x48];
    Vec *base;
};
struct Owner {
    int field;
    Target *target;
};

/* Provides a retreat point by reflecting the tracked entity's position across the robot. */
extern "C" Vec enemy_MonkeyRobotRetreatGuide_getTarget(Owner *self)
{
    Target *p = self->target;
    Vec v = p->base[4];
    v = __builtin_mips5900_vmulf(15, v, 2.0f, v);
    Vec *m = (Vec *)EntityHandle_get((char *)p + 0x78C);
    return __builtin_mips5900_vsub(15, v, m[3], v);
}

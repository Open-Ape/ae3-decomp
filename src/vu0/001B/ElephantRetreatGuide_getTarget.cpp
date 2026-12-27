#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
extern "C" int EntityHandle_get(char *);

struct Target {
    u8 pad[0x38];
    Vec *base;
};
struct Owner {
    int field;
    Target *target;
};

/* Gives the retreat action a destination directly away from the player, as far from the elephant as the player is. */
extern "C" Vec ElephantRetreatGuide_getTarget(Owner *self)
{
    Target *p = self->target;
    Vec v = p->base[4];
    v = __builtin_mips5900_vmulf(15, v, 2.0f, v);
    Vec *m = (Vec *)EntityHandle_get((char *)p + 0x680);
    return __builtin_mips5900_vsub(15, v, m[3], v);
}

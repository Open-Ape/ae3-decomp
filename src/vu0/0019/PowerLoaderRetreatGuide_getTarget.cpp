#include "common.h"

typedef float Vec __attribute__((vector_size(16)));

struct Target {
    u8 pad[0x30];
    Vec *base;
};
struct Owner {
    int field;
    Target *target;
};

extern "C" Vec PowerLoader_getPlayerPoint(void *);

/* Returns the reflection of the nearest player point through the loader's position as a retreat destination. */
extern "C" Vec PowerLoaderRetreatGuide_getTarget(Owner *self)
{
    Target *p = self->target;
    Vec v = p->base[4];
    v = __builtin_mips5900_vmulf(15, v, 2.0f, v);
    return __builtin_mips5900_vsub(15, v, PowerLoader_getPlayerPoint((char *)p + 0x10), v);
}

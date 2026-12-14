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

extern "C" Vec func_0019EDF4(void *);

extern "C" Vec func_0019F458(Owner *self)
{
    Target *p = self->target;
    Vec v = p->base[4];
    v = __builtin_mips5900_vmulf(15, v, 2.0f, v);
    return __builtin_mips5900_vsub(15, v, func_0019EDF4((char *)p + 0x10), v);
}

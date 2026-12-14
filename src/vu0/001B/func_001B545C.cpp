#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
extern "C" int func_0020B468(char *);

struct Target {
    u8 pad[0x38];
    Vec *base;
};
struct Owner {
    int field;
    Target *target;
};

extern "C" Vec func_001B545C(Owner *self)
{
    Target *p = self->target;
    Vec v = p->base[4];
    v = __builtin_mips5900_vmulf(15, v, 2.0f, v);
    Vec *m = (Vec *)func_0020B468((char *)p + 0x680);
    return __builtin_mips5900_vsub(15, v, m[3], v);
}

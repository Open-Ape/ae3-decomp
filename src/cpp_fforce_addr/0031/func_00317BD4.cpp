#include "common.h"

/* matching device: -fforce-addr preserves the load order for id and names. */
typedef int v4si __attribute__((vector_size(16)));

struct Name { v4si a, b; };

/* matching device: packed equality on each half of the key. */
static inline bool Eq128(v4si a, v4si b)
{
    s32 r;
    __asm__("pceqw %0,%1,%2\n\tppach %0,$0,%0\n\tnor %0,$0,%0\n\tsltiu %0,%0,1" : "=r"(r) : "r"(a), "r"(b));
    return r;
}

static inline bool operator==(const Name &x, const Name &y)
{
    return Eq128(x.a, y.a) && Eq128(x.b, y.b);
}

struct Owner { u8 pad[16]; Name *names; s32 id; };
extern "C" s32 *func_00275D5C(s32, s32);

extern "C" bool func_00317BD4(Owner *self)
{
    s32 id = self->id;
    Name *p = self->names;
    const Name &key = *reinterpret_cast<const Name *>(func_00275D5C(id, 0));
    bool found = false;
    if (key == p[17] || key == p[9] || key == p[10])
        found = true;
    return found;
}

#include "common.h"
#include "name_compare.h"

/* matching device: -fforce-addr preserves the load order for id and names. */

struct Name { u128 a, b; };

static inline bool operator==(const Name &x, const Name &y)
{
    return sameName(x.a, y.a) && sameName(x.b, y.b);
}

struct Owner { u8 pad[16]; Name *names; s32 id; };
extern "C" s32 *Puppet_getMotionName(s32, s32);

extern "C" bool monkeyBody_isMoving(Owner *self)
{
    s32 id = self->id;
    Name *p = self->names;
    const Name &key = *reinterpret_cast<const Name *>(Puppet_getMotionName(id, 0));
    bool found = false;
    if (key == p[17] || key == p[9] || key == p[10])
        found = true;
    return found;
}

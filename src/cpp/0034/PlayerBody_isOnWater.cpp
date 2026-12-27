#include "common.h"
#include "name_compare.h"
#include "m2c_macros.h"

struct Name { u128 a, b; };
extern "C" {
extern const Name D_00711680;
s32 GroundContact_getMaterial(void *);
}

static inline bool same(const Name &a, const Name &b)
{
    return sameName(a.a, b.a) && sameName(a.b, b.b);
}

extern "C" bool PlayerBody_isOnWater(u8 *self)
{
    Name *p = (Name *)GroundContact_getMaterial(self + 0x300);
    if (p) return same(*p, Name(D_00711680));
    return false;
}

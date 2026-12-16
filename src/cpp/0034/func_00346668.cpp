#include "common.h"
#include "m2c_macros.h"

#include "mmi.h"
struct Name { u128 a, b; };
extern "C" {
extern const Name D_00711680;
s32 func_003507D0(void *);
}

static inline bool same(const Name &a, const Name &b)
{
    return EQ128(a.a, b.a) && EQ128(a.b, b.b);
}

extern "C" bool func_00346668(u8 *self)
{
    Name *p = (Name *)func_003507D0(self + 0x300);
    if (p) return same(*p, Name(D_00711680));
    return false;
}

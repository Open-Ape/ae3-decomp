#include "common.h"

struct Obj;
struct ObjVt {
    s32 pad[2];
    bool (*fn8)(Obj *, u32 *, s32, s32, s32);
};
struct Obj {
    ObjVt *vt;
    s32 f4;
};
struct Dev {
    s32 f0;
    Obj *f4;
    Obj *f8;
    u8 pad[0x14 - 0xC];
    s32 f14;
};

/* Debug trace compiled out in the retail build; the empty loop it leaves
   behind keeps the join block from being scheduled above the branch. */
#define FS_TRACE() while (0) { }

static inline bool doOpen(Obj *o, u32 *out, s32 a, s32 b)
{
    bool r = o->vt->fn8(o, out, a, b, 0);
    if (r) {
        o->f4 = 1;
    }
    return r;
}

extern "C" {
s32 func_001D9DE8(Dev *, s32);
s32 func_001D9EBC(Dev *, s32);

bool func_001DA940(Dev *self, u32 *out, s32 name, s32 a3)
{
    func_001D9EBC(self, func_001D9DE8(self, name));
    bool r = doOpen(self->f4, out, self->f14, a3);
    FS_TRACE();
    *out |= 0x40000000;
    return r;
}
}

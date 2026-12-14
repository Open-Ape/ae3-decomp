#include "common.h"

struct Obj;
struct ObjVt {
    s32 pad[6];
    bool (*fn18)(Obj *, u32 *, s32);
};
struct Obj {
    ObjVt *vt;
    s32 f4;
};
struct Dev {
    s32 f0;
    Obj *f4;
    Obj *f8;
    u8 pad[0x15C - 0xC];
    s32 f15C;
};

/* Debug trace compiled out in the retail build; the empty loop it leaves
   behind keeps the join block from being scheduled above the branch. */
#define FS_TRACE() while (0) { }

static inline bool doOpen(Obj *o, u32 *out, s32 a)
{
    bool r = o->vt->fn18(o, out, a);
    if (r) {
        o->f4 = 5;
    }
    return r;
}

extern "C" {
char *func_001D9DE8(Dev *, char *);
char *func_001D9E30(Dev *, const char *);

bool func_001DAE98(Dev *self, u32 *out, char *name)
{
    func_001D9E30(self, func_001D9DE8(self, name));
    bool r = doOpen(self->f8, out, self->f15C);
    FS_TRACE();
    *out |= 0x20000000;
    return r;
}
}

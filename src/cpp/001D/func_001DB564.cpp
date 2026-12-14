#include "common.h"

struct Obj;
struct ObjVt {
    s32 pad[13];
    bool (*fn34)(Obj *, s32);
};
struct Obj {
    ObjVt *vt;
};
struct Dev {
    s32 f0;
    Obj *f4;
    Obj *f8;
};

static inline bool doIt(Obj *o, s32 flags)
{
    bool r = o->vt->fn34(o, flags);
    return r;
}

extern "C" {
s32 func_001DA1D4(void *);

bool func_001DB564(Dev *self, s32 flags)
{
    if (flags & 0x60000000) {
        if ((bool)((flags >> 29) & 1) != 0) {
            return doIt(self->f8, flags & 0x9FFFFFFF);
        }
        if ((bool)((flags >> 30) & 1) != 0) {
            return doIt(self->f4, flags & 0x9FFFFFFF);
        }
    }
    return doIt((Obj *)func_001DA1D4(self), flags);
}
}

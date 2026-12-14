#include "common.h"

struct Obj;
struct ObjVt {
    s32 pad[14];
    bool (*fn38)(Obj *, s32, s32);
};
struct Obj {
    ObjVt *vt;
};
struct Dev {
    s32 f0;
    Obj *f4;
    Obj *f8;
};

static inline bool doIt(Obj *o, s32 flags, s32 c)
{
    bool r = o->vt->fn38(o, flags, c);
    return r;
}

extern "C" {
s32 func_001DA1D4(void *);

bool func_001DB5FC(Dev *self, s32 flags, s32 c)
{
    if (flags & 0x60000000) {
        if ((bool)((flags >> 29) & 1) != 0) {
            return doIt(self->f8, flags & 0x9FFFFFFF, c);
        }
        if ((bool)((flags >> 30) & 1) != 0) {
            return doIt(self->f4, flags & 0x9FFFFFFF, c);
        }
    }
    return doIt((Obj *)func_001DA1D4(self), flags, c);
}
}

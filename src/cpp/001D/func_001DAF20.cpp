#include "common.h"

struct Obj;
struct ObjVt {
    s32 pad[7];
#ifdef VERSION_SCPS_15096
    bool (*fn1C)(Obj *, u32 *, s32, s32, s32, s32, s32);
#else
    bool (*fn1C)(Obj *, u32 *, s32, s32, s32, s32, s32, s32, s32);
#endif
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

/* The Japanese version has no t2 and t3, the two values the open method takes after the file mode. */
#ifdef VERSION_SCPS_15096
static inline bool doOpen(Obj *o, u32 *out, s32 a, s32 b, s32 c, s32 d)
{
    bool r = o->vt->fn1C(o, out, a, b, c, d, 0);
    if (r) {
        o->f4 = 6;
    }
    return r;
}
#else
static inline bool doOpen(Obj *o, u32 *out, s32 a, s32 b, s32 c, s32 d, s32 e, s32 f)
{
    bool r = o->vt->fn1C(o, out, a, b, c, d, e, f, 0);
    if (r) {
        o->f4 = 6;
    }
    return r;
}
#endif

extern "C" {
s32 func_001D9DE8(Dev *, s32);
s32 func_001D9EBC(Dev *, s32);
s32 func_001D9E30(Dev *, s32);
Obj *func_001DA1D4(Dev *);
void _ZN10FileSystem9cacheFileEv(Dev *);

#ifdef VERSION_SCPS_15096
bool func_001DAF20(Dev *self, u32 *out, s32 name, s32 a3, s32 t0, s32 t1)
{
    if (t1 == 0) {
        name = func_001D9EBC(self, func_001D9DE8(self, name));
        _ZN10FileSystem9cacheFileEv(self);
        return doOpen(func_001DA1D4(self), out, name, a3, t0, 0);
    }
    func_001D9E30(self, func_001D9DE8(self, name));
    bool r = doOpen(self->f8, out, self->f15C, a3, t0, t1);
    *out |= 0x20000000;
    return r;
}
#else
bool func_001DAF20(Dev *self, u32 *out, s32 name, s32 a3, s32 t0, s32 t1, s32 t2, s32 t3)
{
    if (t1 == 0) {
        name = func_001D9EBC(self, func_001D9DE8(self, name));
        _ZN10FileSystem9cacheFileEv(self);
        return doOpen(func_001DA1D4(self), out, name, a3, t0, t2, t3, 0);
    }
    func_001D9E30(self, func_001D9DE8(self, name));
    bool r = doOpen(self->f8, out, self->f15C, a3, t0, 0, 0, t1);
    *out |= 0x20000000;
    return r;
}
#endif
}

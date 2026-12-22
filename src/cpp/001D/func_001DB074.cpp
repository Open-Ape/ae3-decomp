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
    u8 pad0[0x18];
    s32 f18;
    u8 pad1C[0x3ED - 0x1C];
    u8 f3ED;
};

/* The Japanese version has no t1 and t2, the two values the open method takes after the file mode. */
#ifdef VERSION_SCPS_15096
static inline bool doOpen(Obj *o, u32 *out, s32 a, s32 b, s32 c)
{
    bool r = o->vt->fn1C(o, out, a, b, c, 0, 1);
    if (r) {
        o->f4 = 6;
    }
    return r;
}
#else
static inline bool doOpen(Obj *o, u32 *out, s32 a, s32 b, s32 c, s32 d, s32 e)
{
    bool r = o->vt->fn1C(o, out, a, b, c, d, e, 0, 1);
    if (r) {
        o->f4 = 6;
    }
    return r;
}
#endif

extern "C" {
char *func_001D9DE8(Dev *, char *);
char *func_001D9EBC(Dev *, const char *);
s32 func_001DA1D4(void *);
void _ZN10FileSystem9cacheFileEv(Dev *);

#ifdef VERSION_SCPS_15096
bool func_001DAF20(Dev *, u32 *, s32, s32, s32, s32);

bool func_001DB074(Dev *self, u32 *out, char *name, s32 a3, s32 t0)
{
    if (!self->f3ED) {
        return func_001DAF20(self, out, (s32)name, a3, t0, 0);
    }
    func_001D9EBC(self, func_001D9DE8(self, name));
    _ZN10FileSystem9cacheFileEv(self);
    return doOpen((Obj *)func_001DA1D4(self), out, self->f18, a3, t0);
}
#else
bool func_001DAF20(Dev *, u32 *, s32, s32, s32, s32, s32, s32);

bool func_001DB074(Dev *self, u32 *out, char *name, s32 a3, s32 t0, s32 t1, s32 t2)
{
    if (!self->f3ED) {
        return func_001DAF20(self, out, (s32)name, a3, t0, 0, t1, t2);
    }
    func_001D9EBC(self, func_001D9DE8(self, name));
    _ZN10FileSystem9cacheFileEv(self);
    return doOpen((Obj *)func_001DA1D4(self), out, self->f18, a3, t0, t1, t2);
}
#endif
}

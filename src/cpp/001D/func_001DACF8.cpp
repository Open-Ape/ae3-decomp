#include "common.h"

struct Obj;
struct ObjVt {
    s32 pad[4];
#ifdef VERSION_SCPS_15096
    bool (*fn10)(Obj *, u32 *, s32, s32, s32, s32, s32);
#else
    bool (*fn10)(Obj *, u32 *, s32, s32, s32, s32, u8, s32);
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

/* The Japanese version has no t2, the flag that goes into the read request. */
#ifdef VERSION_SCPS_15096
static inline bool doRead(Obj *o, u32 *out, s32 a, s32 b, s32 c, s32 d)
{
    bool r = o->vt->fn10(o, out, a, b, c, d, 1);
    if (r) {
        o->f4 = 3;
    }
    return r;
}
#else
static inline bool doRead(Obj *o, u32 *out, s32 a, s32 b, s32 c, s32 d, u8 e)
{
    bool r = o->vt->fn10(o, out, a, b, c, d, e, 1);
    if (r) {
        o->f4 = 3;
    }
    return r;
}
#endif

extern "C" {
s32 func_001D9DE8(Dev *, s32);
s32 func_001D9EBC(Dev *, s32);
Obj *func_001DA1D4(Dev *);
void _ZN10FileSystem9cacheFileEv(Dev *);
s32 func_00435D60(s32);

#ifdef VERSION_SCPS_15096
bool func_001DAC20(Dev *, u32 *, s32, s32, s32, s32);

bool func_001DACF8(Dev *self, u32 *out, s32 name, s32 a3, s32 t0, s32 t1)
{
    if (!self->f3ED) {
        return func_001DAC20(self, out, name, a3, t0, t1);
    }
    func_001D9EBC(self, func_001D9DE8(self, name));
    _ZN10FileSystem9cacheFileEv(self);
    func_00435D60(0);
    return doRead(func_001DA1D4(self), out, self->f18, a3, t0, t1);
}
#else
bool func_001DAC20(Dev *, u32 *, s32, s32, s32, s32, u8);

bool func_001DACF8(Dev *self, u32 *out, s32 name, s32 a3, s32 t0, s32 t1, u8 t2)
{
    if (!self->f3ED) {
        return func_001DAC20(self, out, name, a3, t0, t1, t2);
    }
    func_001D9EBC(self, func_001D9DE8(self, name));
    _ZN10FileSystem9cacheFileEv(self);
    func_00435D60(0);
    return doRead(func_001DA1D4(self), out, self->f18, a3, t0, t1, t2);
}
#endif
}

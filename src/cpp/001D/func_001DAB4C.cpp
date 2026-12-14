#include "common.h"

struct Obj;
struct ObjVt {
    s32 pad[3];
    bool (*fn0C)(Obj *, u32 *, s32, s32, s32, s32, s32);
};
struct Obj {
    ObjVt *vt;
    s32 f4;
};
struct Dev {
    s32 f0;
    Obj *f4;
    s32 pad8[4];
    s32 f18;
    u8 pad1C[0x3ED - 0x1C];
    u8 f3ED;
};

static inline bool doOpen(Obj *o, u32 *out, s32 a, s32 b, s32 c, s32 d)
{
    bool r = o->vt->fn0C(o, out, a, b, c, d, 1);
    if (r) {
        o->f4 = 2;
    }
    return r;
}


extern "C" {
char *func_001D9DE8(Dev *, char *);
char *func_001D9EBC(Dev *, const char *);
s32 func_00435D60(s32);

bool func_001DAA88(Dev *, u32 *, s32, s32, s32, s32);

bool func_001DAB4C(Dev *self, u32 *out, char *name, s32 a3, s32 t0, s32 t1)
{
    if (!self->f3ED) {
        return func_001DAA88(self, out, (s32)name, a3, t0, t1);
    }
    func_001D9EBC(self, func_001D9DE8(self, name));
    func_00435D60(0);
    bool r = doOpen(self->f4, out, self->f18, a3, t0, t1);
    *out |= 0x40000000;
    return r;
}
}

#include "common.h"

struct Obj;
struct ObjVt {
    s32 pad[5];
    bool (*fn14)(Obj *, u32 *, s32, s32, s32, s32);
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

static inline bool doOpen(Obj *o, u32 *out, s32 a, s32 b, s32 c, s32 d)
{
    bool r = o->vt->fn14(o, out, a, b, c, d);
    if (r) {
        o->f4 = 4;
    }
    return r;
}

/* Debug trace compiled out in the retail build (empty loop left behind). */
#define FS_TRACE() while (0) { }

extern "C" {
char *func_001D9DE8(Dev *, char *);
char *func_001D9E30(Dev *, const char *);

bool func_001DADE0(Dev *self, u32 *out, char *name, s32 a3, s32 t0, s32 t1)
{
    func_001D9E30(self, func_001D9DE8(self, name));
    bool r = doOpen(self->f8, out, self->f15C, a3, t0, t1);
    FS_TRACE();
    *out |= 0x20000000;
    return r;
}
}

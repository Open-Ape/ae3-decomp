#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));

struct Ent_001917A8 {
    u8 pad0[0x710];
    v4sf unk710;
};
struct Obj_001917A8 {
    u8 pad0[0x4];
    Ent_001917A8 *ent;
};
struct Arg_001917A8 {
    u8 pad0[0x10];
    void *unk10;
};

extern "C" v4sf NavTriangle_getCorner(void *, s32);
extern "C" v4sf NavTriangle_getCentre(void *);

/* Redirects the thief halfway from the blocked edge's midpoint to the center of the navigation triangle. */
extern "C" void ThiefWallListener_onBlocked(Obj_001917A8 *self, Arg_001917A8 *arg, s32 a2, s32 idx)
{
    void *m = arg->unk10;
    v4sf a = NavTriangle_getCorner(m, (idx + 1) % 3);
    v4sf b = NavTriangle_getCorner(m, (idx + 2) % 3);
    v4sf s = __builtin_mips5900_vadd(15, a, b, s);
    s = __builtin_mips5900_vmulf(15, s, 0.5f, s);
    v4sf c = NavTriangle_getCentre(m);
    s = __builtin_mips5900_vadd(15, s, c, s);
    self->ent->unk710 = __builtin_mips5900_vmulf(15, s, 0.5f, s);
}

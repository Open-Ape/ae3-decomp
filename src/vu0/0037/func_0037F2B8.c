/* matching device: -Os -G0 -mvu0-use-vf1-vf31 for the EE instruction schedule. */
#include "common.h"
typedef float Vec __attribute__((vector_size(16)));
typedef struct { s128 lo, hi; } Name;

typedef struct { Vec r[4]; } Matrix;
typedef struct { u16 id, generation; } Handle;

static inline s128 transformOrigin(const Matrix *m)
{
    /* matching device: the homogeneous origin is in vf0. */
    register Vec v asm("vf0");
    Vec t = __builtin_mips5900_vmulbc(15, m->r[0], v, 1, m->r[0]);
    t = __builtin_mips5900_vmaddbc(15, t, m->r[1], v, 2, t);
    t = __builtin_mips5900_vmaddbc(15, t, m->r[2], v, 4, t);
    return (s128)__builtin_mips5900_vmaddbc(15, t, m->r[3], v, 8, t);
}

void func_00165578(Handle *, const Name *, s128);

void func_00441F40(void *);
s32 func_0037EF48(void ***, const Name *, s32);

void func_0037F2B8(void ***self, const Name *effect, const Name *joint)
{
    struct {
        Name effect, joint;
        Matrix m;
        Handle handle;
        Name copy;
    } w;

    w.effect = *effect;
    w.joint = *joint;
    func_00441F40(&w.m);
    if (func_0037EF48(self, &w.joint, (s32)&w.m)) {
        s128 pos = transformOrigin(&w.m);
        w.copy = w.effect;
        func_00165578(&w.handle, &w.copy, pos);
    }
}

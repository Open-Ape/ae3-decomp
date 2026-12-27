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

void effects_playAt(Handle *, const Name *, s128);

void Matrix_construct(void *);
s32 EntityModel_getMarkMatrix(void ***, const Name *, s32);

/* Starts a named effect at the position of a named mark of the model; nothing happens if the mark does not exist. */
void EntityModel_startEffectAtMark(void ***self, const Name *effect, const Name *joint)
{
    struct {
        Name effect, joint;
        Matrix m;
        Handle handle;
        Name copy;
    } w;

    w.effect = *effect;
    w.joint = *joint;
    Matrix_construct(&w.m);
    if (EntityModel_getMarkMatrix(self, &w.joint, (s32)&w.m)) {
        s128 pos = transformOrigin(&w.m);
        w.copy = w.effect;
        effects_playAt(&w.handle, &w.copy, pos);
    }
}

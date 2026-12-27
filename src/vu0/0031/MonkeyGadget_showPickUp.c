#include "common.h"

/* matching device: enable VU0 for the origin transform. */
typedef float Vec __attribute__((vector_size(16)));

/* Layouts inferred from the quadword copies and the stack slots. */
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
Matrix Puppet_markMatrixByName(void *, const Name *);
s32 sound_play(const Name *);
extern Name D_00707BB0, D_00707BD0, D_00707BF0;

/* Plays effect and sound in the right hand of a monkey that has just picked up a gadget. */
void MonkeyGadget_showPickUp(void **self)
{
    struct {
        Matrix m;
        Name name;
        Handle handle;
        Name effect;
    } w;
    void *obj = self[1];

    if (obj) {
        w.name = D_00707BB0;
        w.m = Puppet_markMatrixByName(obj, &w.name);

        s128 lo = D_00707BD0.lo;
        s128 hi = D_00707BD0.hi;
        /* matching device: delay the upper name copy until the first row is available. */
        asm("" : "+r"(hi) : "m"(w.m.r[0]));
        w.name.lo = lo;
        w.name.hi = hi;
        w.effect.lo = lo;
        w.effect.hi = hi;

        s128 pos = transformOrigin(&w.m);
        effects_playAt(&w.handle, &w.effect, pos);

        w.name = D_00707BF0;
        sound_play(&w.name);
    }
}

#include "common.h"

typedef int Vec __attribute__((vector_size(16)));
typedef long long Pair __attribute__((vector_size(16)));

/* Field roles inferred from the optional row inputs and matrix copy. */
struct Matrix { Vec row[4]; Matrix(); };
struct Transform {
    Vec row[4], extra;
    u8 pad50[0x78];
    s32 enabled;
    u8 padCC[4];
    Vec *origin, *direction, *other;
    void *source;
};

extern "C" void func_0015DF6C(Transform *, void *);
extern "C" void func_0015E104(Matrix *, Vec, Vec);
extern "C" Vec func_0044C3C8(Vec, f32);

static inline Vec SetW(Vec v)
{
    Vec t;
    /* matching device: share the homogeneous component in t5 across both packs. */
    register int w asm("t5") = 0x3F800000;
    /* matching device: rotate the new W into the high pair, keeping the low pair. */
    asm("ppacw %0,%1,%2" : "=r"(t) : "r"(w), "r"(v));
    t = __builtin_mips5900_prot3w(t);
    return (Vec)__builtin_mips5900_pcpyld((Pair)t, (Pair)v);
}

extern "C" void func_00164520(Transform *self)
{
    if (!self->enabled)
        return;
    if (self->source) {
        func_0015DF6C(self, self->source);
        return;
    }
    /* matching device: reuse the origin pointer register for the vector. */
    register Vec *originPtr asm("t6") = self->origin;
    asm("" : "+r"(originPtr));
    if (originPtr) {
        /* matching device: keep the loaded origin in t6 for the first pack. */
        register Vec origin asm("t6") = *originPtr;
        asm("" : "+r"(origin));
        /* matching device: alternate t7 and t6 for the two updated vectors. */
        register Vec tmp asm("t7") = SetW(origin);
        asm("" : "+r"(tmp));
        /* matching device: reuse t6 for the final pack and store. */
        origin = SetW(tmp);
        asm("" : "+r"(origin));
        self->row[3] = origin;
    }
    Vec *dir = self->direction;
    if (dir) {
        Vec origin = self->row[3];
        Matrix m;
        func_0015E104(&m, *dir, origin);
        self->row[0] = m.row[0];
        self->row[1] = m.row[1];
        self->row[2] = m.row[2];
        self->row[3] = func_0044C3C8(m.row[3], 1.0f);
    }
    if (self->other)
        self->extra = *self->other;
}

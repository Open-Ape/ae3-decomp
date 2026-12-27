#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

/* matching device: -mvu0-use-vf1-vf31 exposes the unit vector in vf0. */
register v4sf vz asm("vf0");

extern "C" void Matrix_construct(void *);

struct Matrix {
    v4si x, y, z, w;
};

/* matching device: -fno-schedule-insns keeps the two sets of row stores interleaved. */
static inline void Identity(Matrix &out)
{
    Matrix m;
    Matrix_construct(&m);
    v2di z = (v2di)(__int128_t)0;
    v2di r3 = __builtin_mips5900_pcpyud(z, (v2di)__builtin_mips5900_prot3w((v4si)vz));
    v2di r1 = __builtin_mips5900_pcpyud(r3, z);
    v4si r0 = __builtin_mips5900_prot3w((v4si)r1);
    v4si r2 = __builtin_mips5900_prot3w(r0);
    out.w = (v4si)r3;
    out.y = (v4si)r1;
    m.y = (v4si)r1;
    out.z = (v4si)r2;
    out.x = (v4si)r0;
    m.w = (v4si)r3;
    m.x = (v4si)r0;
    m.z = (v4si)r2;
}

/* Layouts inferred from the two quadword copies and the 20-byte allocation. */
struct Name { u128 first, second; };
struct Entry { int data[5]; };
extern "C" void CollisionBody_construct(Entry *, void *, const Matrix &);

struct Binding {
    Name name;
    Entry *entry;
    void *owner;
    int index;
};

/* Makes one collision mesh of a model from its file data and remembers the name of the node that carries it; the
 * number of the node is still open. */
extern "C" void CollisionPart_construct(Binding *self, void *p, const Name &key)
{
    self->owner = p;
    self->name.first = key.first;

    /* matching device: prepare the allocation size in a0 between the two key copies. */
    register unsigned size asm("a0") = sizeof(Entry);
    asm("" : "+r"(size));
    self->index = -1;
    self->name.second = key.second;
    Entry *e = static_cast<Entry *>(::operator new(size));
    Matrix out;
    Identity(out);
    CollisionBody_construct(e, self->owner, out);
    self->entry = e;
}

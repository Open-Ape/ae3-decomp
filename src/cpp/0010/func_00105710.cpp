#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

/* matching device: read the VU0 constant vector for the identity matrix. */
register v4sf vz asm("vf0");

struct Vec4 {
    union { v4si v; v2di d; };
    Vec4() {}
};

struct Matrix {
    Vec4 r[4];
    Matrix();

    void unit()
    {
        v2di z = (v2di)(__int128_t)0;
        v2di r3 = __builtin_mips5900_pcpyud(z, (v2di)__builtin_mips5900_prot3w((v4si)vz));
        v2di r1 = __builtin_mips5900_pcpyud(r3, z);
        v4si r0 = __builtin_mips5900_prot3w((v4si)r1);
        /* matching device: keep the third row in t4 while both copies are stored. */
        register v4si r2 asm("t4") = __builtin_mips5900_prot3w(r0);
        /* matching device: finish the rotation before storing the local rows. */
        asm("" : "+r"(r2));
        r[3].v = (v4si)r3;
        r[0].d = (v2di)r0;
        r[2].d = (v2di)r2;
        r[1].d = r1;
    }
};

struct M44 {
    v2di r0;
    v2di r1;
    v2di r2;
    v4si r3;
};

/* The lookup takes a two-quadword name and writes four matrix rows. */
struct Name { u128 a, b; };

extern "C" {
Name Octaword_fromText(const char *s) throw();
void *func_00268AA4(void *o) throw();
s32 func_002564AC(void *node, Name *n, Matrix *m) throw();
}

extern "C" M44 func_00105710(void *obj, const char *name)
{
    Matrix m;
    M44 t;
    void *node = func_00268AA4(obj);
    Name n = Octaword_fromText(name);
    if (func_002564AC(node, &n, &m)) {
        t.r0 = m.r[0].d;
        t.r1 = m.r[1].d;
        t.r2 = m.r[2].d;
        t.r3 = m.r[3].v;
        return t;
    }

    Matrix u;
    u.unit();
    t.r1 = u.r[1].d;
    /* matching device: order the two axis stores in the identity fallback. */
    *(volatile v2di *)&t.r2 = u.r[2].d;
    *(volatile v2di *)&t.r0 = u.r[0].d;
    t.r3 = u.r[3].v;
    return t;
}

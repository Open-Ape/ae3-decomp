// Returns the identity matrix, built from vf0 (0, 0, 0, 1) with prot3w/pcpyud through a local Matrix (out-of-line
// constructor at 0x00441F40). The rows are a union of v4si/v2di as in DbgDraw::initialize.
#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

struct M44 {
    v2di r0;
    v2di r1;
    v2di r2;
    v4si r3;
};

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
        v4si r2 = __builtin_mips5900_prot3w(r0);
        r[1].d = (v2di)r1;
        r[0].d = (v2di)r0;
        r[2].d = (v2di)r2;
        r[3].v = (v4si)r3;
    }
};

extern "C" M44 PlatformPlugin_getMatrix();

M44 PlatformPlugin_getMatrix()
{
    Matrix m;
    M44 t;

    m.unit();
    t.r0 = m.r[0].d;
    t.r1 = m.r[1].d;
    t.r2 = m.r[2].d;
    t.r3 = m.r[3].v;
    return t;
}

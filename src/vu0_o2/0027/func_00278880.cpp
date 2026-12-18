/* matching device: -O2 and -mvu0-use-vf1-vf31 schedule both identity copies. */
#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

/* matching device: vf0 is the constant vector (0, 0, 0, 1). */
register v4sf vz asm("vf0");

struct Vec4 {
    union { v4si v; v2di d; };
};

struct Matrix {
    Vec4 r[4];
    Matrix();

    void unit(Matrix &out)
    {
        v2di z = (v2di)(__int128_t)0;
        v2di r3 = __builtin_mips5900_pcpyud(z, (v2di)__builtin_mips5900_prot3w((v4si)vz));
        v2di r1 = __builtin_mips5900_pcpyud(r3, z);
        v4si r0 = __builtin_mips5900_prot3w((v4si)r1);
        v4si r2 = __builtin_mips5900_prot3w(r0);
        out.r[3].v = (v4si)r3;
        out.r[1].v = (v4si)r1;

        /* matching device: keep the first two global stores together. */
        asm("" : "+m"(out.r[3]));
        r[1].v = (v4si)r1;

        /* matching device: start the second pair after local row 1. */
        asm("" ::: "memory");
        out.r[2].v = (v4si)r2;
        out.r[0].v = (v4si)r0;
        r[3].v = (v4si)r3;
        r[0].v = (v4si)r0;
        r[2].v = (v4si)r2;
    }
};

extern "C" {
extern Matrix D_00649D70;

void func_00278880(s32 a, s32 b)
{
    if (((b ^ 0xFFFF) | (a ^ 1)) == 0) {
        Matrix m;
        m.unit(D_00649D70);
    }
}
}

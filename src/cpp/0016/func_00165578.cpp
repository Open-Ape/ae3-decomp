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

struct MData { v2di r0; v2di r1; v2di r2; v4si r3; };

/* func_0016563C returns a pair of halfwords through the first argument. */
struct Result { s16 first, second; };

extern "C" {
extern s8 D_007313C0;
extern MData D_007313D0;
Result *func_0016563C(Result *ret, s128 *a, MData *m) throw();
}

/* Initialize the shared identity once and replace its translation on every call. */
extern "C" Result *func_00165578(Result *ret, s128 *a, v4si pos)
{
    if (!D_007313C0) {
        Matrix m;
        m.unit();
        /* matching device: store the guard before the row copies. */
        *(volatile s8 *)&D_007313C0 = 1;
        /* matching device: keep row 2 live while scheduling the row 0 store. */
        asm("sq %1,%0" : "=m"(D_007313D0.r0) : "r"(m.r[0].d), "r"(m.r[2].d));
        D_007313D0.r1 = m.r[1].d;
        D_007313D0.r2 = m.r[2].d;
        D_007313D0.r3 = m.r[3].v;
    }
    D_007313D0.r3 = pos;
    func_0016563C(ret, a, &D_007313D0);
    return ret;
}

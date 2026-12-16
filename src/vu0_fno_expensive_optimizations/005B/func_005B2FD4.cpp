/* matching device: -Os -G0 -mvu0-use-vf1-vf31 -fno-expensive-optimizations for instruction scheduling and register allocation. */
#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

/* matching device: use the VU constant register as the source of 1.0. */
register v4sf vz asm("vf0");

struct Vec4 {
    union { v4si v; v2di d; u128 q; };
    Vec4() {}
};

struct Matrix {
    Vec4 r[4];
};

struct Obj_5B2FD4 {
    s32 f0;
    s32 f4;
    s32 f8;
    u8 padC[4];
    Matrix m;
    u8 sub[0x60];
    u128 fB0;
    u8 padC0[0x10];
    s32 fD0;
    f32 fD4;
    f32 fD8;
    bool fDC;
};

extern "C" {
void func_005B2FD4(Obj_5B2FD4 *p);
void func_00441F40(void *);
void func_005A7E2C(void *);
}

void func_005B2FD4(Obj_5B2FD4 *p)
{
    p->f0 = 0;
    p->f4 = 0;
    p->f8 = 0;
    func_00441F40(&p->m);
    func_005A7E2C(p->sub);
    p->fD0 = 0;
    p->fDC = false;
    p->fD4 = 1.0f;
    p->fD8 = 1.0f;
    /* matching device: finish the scalar stores before building the matrix. */
    __asm__("" : "+r"(p) : : "memory");
    v4si w = __builtin_mips5900_prot3w((v4si)vz);
    Vec4 zero;
    zero.d = (v2di)(__int128_t)0;
    v2di z = zero.d;
    v2di r3 = __builtin_mips5900_pcpyud(z, (v2di)w);
    v2di r1 = __builtin_mips5900_pcpyud(r3, z);
    /* matching device: preserve the register used for r0. */
    register v4si r0 asm("t6") = __builtin_mips5900_prot3w((v4si)r1);

    v4si r2 = __builtin_mips5900_prot3w(r0);
    p->m.r[3].q = (u128)r3;
    p->m.r[1].q = (u128)r1;
    p->m.r[0].q = (u128)r0;
    p->m.r[2].q = (u128)r2;
    p->fB0 = 0;
}

// Passes an identity matrix and a (10, 20, 10, 0) size vector to func_0028572C at the position at 0xF0, then
// calls func_00108710 with that position moved up by 5 and a name built from D_006C2878.
#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

/* matching device: vf0 (the constant 0, 0, 0, 1 row) read as a global register variable. */
register v4sf vz asm("vf0");

/* matching device: the two half packs are asm ppacw so they keep the retail order. */
static inline v4si MakeVec4(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy, zw;
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return __builtin_mips5900_ppacw(zw, xy);
}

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
        r[3].v = (v4si)r3;
        v2di r1 = __builtin_mips5900_pcpyud(r3, z);
        r[1].d = (v2di)r1;
        v4si r0 = __builtin_mips5900_prot3w((v4si)r1);
        r[0].d = (v2di)r0;
        v4si r2 = __builtin_mips5900_prot3w(r0);
        r[2].d = (v2di)r2;
    }
};

struct M44 {
    v2di r0;
    v2di r1;
    v2di r2;
    v4si r3;
};

static inline M44 Unit()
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

struct boss_White {
    u8 pad0[0xF0];
    v4sf fF0;
};

struct Label { u8 b[0x20]; };
extern "C" void Octaword_fromText(Label *, const void *);
extern "C" void func_00108710(v4sf, Label *);
extern u8 D_006C2878;
extern "C" void func_0028572C(s32, v4sf, M44 *, v4si, boss_White *, s32);

extern "C" void boss_White_doPreDraw(boss_White *p)
{
    v4si scale = MakeVec4(10.0f, 20.0f, 10.0f, 0.0f);
    M44 copy;
    Matrix m;
    m.unit();
    copy.r0 = m.r[0].d; copy.r1 = m.r[1].d; copy.r2 = m.r[2].d; copy.r3 = m.r[3].v;
    func_0028572C(8, p->fF0, &copy, scale, p, 0);
    Label name;
    v4sf off = (v4sf)MakeVec4(0.0f, 5.0f, 0.0f, 0.0f);
    v4sf pos = __builtin_mips5900_vadd(15, p->fF0, off, p->fF0);
    Octaword_fromText(&name, &D_006C2878);
    func_00108710(pos, &name);
}

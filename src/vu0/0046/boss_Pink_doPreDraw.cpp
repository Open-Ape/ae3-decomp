// Per-frame update: refreshes the tracked position, and in mode 13 (when one of three checks passes and the
// blocking check does not) marks the position with an identity matrix; with the scale at 1.0 and the flag at 0x14D
// set, calls func_00108710 with the position of the matrix it builds and the name from D_006BDAE0.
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

struct boss_Pink {
    u8 pad0[0x58];
    s32 f58;
    u8 pad5C[0x84];
    s32 fE0;
    u8 padE4[0xC];
    v4sf fF0;
    u8 pad100[0x4D];
    u8 b14D;
    u8 pad14E[0x3AE];
    u8 f4FC[0x2534];
    u8 f2A30[0x44];
    f32 f2A74;
};
struct Mat {
    v4si r[4];
};
struct Holder {
    u8 pad0[0x30];
    v4si f30;
};

struct Label { u8 b[0x20]; };
extern "C" void Octaword_fromText(Label *, const void *);
extern "C" void func_00108710(v4sf, Label *);
extern "C" void func_0028572C(s32, v4sf, M44 *, v4si, boss_Pink *, s32);
extern "C" s32 func_001651E4(void *);
extern "C" Holder *func_001652A8(void *);
extern "C" void func_0010F56C(M44 *, s32, const void *);
extern "C" v4si func_0044C3C8(v4si, f32);
extern "C" void func_00246604(void *);
extern "C" s32 func_00236908(void);
extern "C" s32 func_00236928(void);
extern "C" s32 func_00236878(void);
extern "C" s32 func_0026CC60(void);
extern "C" void *func_0010F894(s32);
extern "C" void func_00105710(Mat *, void *, const void *);
extern u8 D_006BD4A8;
extern u8 D_006BDAE0;

extern "C" void boss_Pink_doPreDraw(boss_Pink *p)
{
    M44 mtx;

    if (func_001651E4(p->f4FC)) {
        func_0010F56C(&mtx, p->fE0, &D_006BD4A8);
        v4si pos = mtx.r3;
        func_001652A8(p->f4FC)->f30 = func_0044C3C8(pos, 1.0f);
    }
    func_00246604(p->f2A30);
    if (p->f58 == 13 && (func_00236908() || func_00236928() || func_00236878()) && !func_0026CC60()) {
        v4si scale = MakeVec4(10.0f, 20.0f, 10.0f, 0.0f);
        Matrix m;
        m.unit();
        mtx.r0 = m.r[0].d; mtx.r1 = m.r[1].d; mtx.r2 = m.r[2].d; mtx.r3 = m.r[3].v;
        func_0028572C(8, p->fF0, &mtx, scale, p, 0);
    }
    if (p->f2A74 == 1.0f && p->b14D) {
        Mat m;
        Label name;
        func_00105710(&m, func_0010F894(p->fE0), &D_006BD4A8);
        v4sf pos = (v4sf)m.r[3];
        Octaword_fromText(&name, &D_006BDAE0);
        func_00108710(pos, &name);
    }
}

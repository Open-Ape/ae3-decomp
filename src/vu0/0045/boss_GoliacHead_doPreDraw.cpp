// Passes the vector at 0x100 to func_00276538, copies the object matrix into the optional children at 0x1CC and
// 0x1D0, draws a (60, 5, 60) box in mode 1, then registers the handle at 0x1D4 and gives it a translation matrix.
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


struct XMatrix {
    v4si x, y, z;
    v4sf w;
    XMatrix() {}
    XMatrix(const XMatrix &m) { x = m.x; y = m.y; z = m.z; w = m.w; }
};

extern "C" void func_00441F40(XMatrix *);

static inline XMatrix Translate(v4sf t)
{
    XMatrix m;
    func_00441F40(&m);
    v4sf w;
    w = __builtin_mips5900_vmove(7, t, w);
    w = __builtin_mips5900_vmove(8, vz, w);
    v2di z = (v2di)(__int128_t)0;
    v2di r3 = __builtin_mips5900_pcpyud(z, (v2di)__builtin_mips5900_prot3w((v4si)vz));
    v2di r1 = __builtin_mips5900_pcpyud(r3, z);
    v4si r0 = __builtin_mips5900_prot3w((v4si)r1);
    v4si r2 = __builtin_mips5900_prot3w(r0);
    m.w = w;
    m.x = r0;
    m.y = (v4si)r1;
    m.z = r2;
    return XMatrix(m);
}

struct Mat {
    v4si r[4];
};
struct Sub {
    u8 pad0[0x190];
    u8 b190;
};
struct boss_GoliacHead {
    u8 pad0[0x58];
    s32 f58;
    u8 pad5C[0x84];
    s32 fE0;
    u8 padE4[0xC];
    v4sf fF0;
    v4si f100;
    u8 pad110[0xB0];
    Sub *f1C0;
    u8 pad1C4[8];
    void *f1CC;
    void *f1D0;
    void *f1D4;
};

extern "C" void func_0028572C(s32, v4si, M44 *, v4si, boss_GoliacHead *, s32);
extern "C" void func_00276538(s32, v4si);
extern "C" void *func_0010F894(s32);
extern "C" void func_00105710(Mat *, void *, const void *);
extern "C" void func_00275F78(void *, Mat *);
extern "C" void *func_00268A50(void *);
extern "C" s32 func_002460A0(void *, boss_GoliacHead *);
extern "C" void func_00267F8C(void *, XMatrix);
extern u8 D_006BAF78;

extern "C" void boss_GoliacHead_doPreDraw(boss_GoliacHead *p)
{
    func_00276538(p->fE0, p->f100);
    if (p->f1CC) {
        Mat m;
        func_00105710(&m, func_0010F894(p->fE0), &D_006BAF78);
        func_00275F78(p->f1CC, &m);
    }
    if (p->f1D0) {
        Mat m;
        func_00105710(&m, func_0010F894(p->fE0), &D_006BAF78);
        func_00275F78(p->f1D0, &m);
    }
    if (p->f58 == 1 && p->f1C0 && p->f1C0->b190) {
        v4si scale = MakeVec4(60.0f, 5.0f, 60.0f, 0.0f);
        M44 copy;
        Matrix m;
        m.unit();
        copy.r0 = m.r[0].d; copy.r1 = m.r[1].d; copy.r2 = m.r[2].d; copy.r3 = m.r[3].v;
        func_0028572C(1, MakeVec4(-380.0f, -20.0f, 0.0f, 0.0f), &copy, scale, p, 0);
    }
    func_002460A0(func_00268A50(p->f1D4), p);
    func_00267F8C(p->f1D4, Translate(p->fF0));
}

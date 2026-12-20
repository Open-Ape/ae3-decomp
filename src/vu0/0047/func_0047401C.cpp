/* matching device: -mvu0-use-vf1-vf31 permits the VU constant register. */
#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

/* matching device: read the VU constant row. */
register v4sf vz asm("vf0");

/* matching device: pack the two scalar pairs before joining the vector. */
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

/* Inferred from the common timer test and the two calls using the same owner. */
struct Object {
    u8 pad[0x60];
    s32 step;
    u8 gap[8];
    f32 timer;
    u8 gap70[8];
    u8 disabled;
    u8 gap79[0x67];
    void *handle;
    u8 gapE4[12];
    v4si pos;
    u8 gap100[0x4F0];
    u8 *owner;
    u8 gap5F4[0x8FC];
    u8 part[0x4B4];
    u8 flagA, flagB;
};

extern "C" {
extern const char D_006BEA08[];
void func_0010EFE0(void *, const char *);
void func_0010CD9C(void *);
void func_00104470(Object *, s32);
void *func_00107118(s32, void *, void *, s32, s32, s32);
void func_0010CD14(void *);
void func_0010CD64(void *, f32);
void func_00108A08(f32);
void func_00109578(void *, s32, v4si, M44 *, v4si, Object *, s32);

void func_0047401C(Object *p)
{
    s32 step = -1;
    if (!p->disabled && !(p->timer > 0.0f))
        step = p->step;
    switch (step) {
    case 0:
        func_0010EFE0(p->handle, D_006BEA08);
        func_0010CD9C(p->owner + 0x540);
        func_0010CD9C(p->owner + 0x620);
        func_00104470(p, 1);
        p->timer = 0.5f;
        func_0010CD14(func_00107118(0, p->owner + 0x2030, p->owner + 0x20B0, 0, 0, 0));
        func_0010CD64(p->owner + 0x2030, 0.5f);
        func_00108A08(0.3f);
        p->flagB = p->flagA = 0;
        break;
    case 1: {
        v4si size = MakeVec4(20.0f, 20.0f, 30.0f, 0.0f);
        M44 copy;
        Matrix m;
        m.unit();
        copy.r0 = m.r[0].d;
        copy.r1 = m.r[1].d;
        copy.r2 = m.r[2].d;
        copy.r3 = m.r[3].v;
        func_00109578(p->part, 8, p->pos, &copy, size, p, 0);
        break;
    }
    case 2:
        break;
    }
}
}

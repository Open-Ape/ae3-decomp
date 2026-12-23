/* matching device: -mvu0-use-vf1-vf31 for translation and scaling. */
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
};

struct Matrix {
    Vec4 r[4];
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

struct Identity {
    v2di r0;
    v2di r1;
    v2di r2;
    v4si r3;
};

struct XMatrix {
    v2di x, y, z;
    v4sf w;
};

extern "C" void func_00441F40(void *);

static inline void Translate(XMatrix &copy, v4sf t)
{
    XMatrix m;
    func_00441F40(&m);
    v4sf w;
    /* matching device: read the basis before the two masked moves define all four lanes. */
    __asm__("" : "=j"(w) : "r"((u128)vz));
    w = __builtin_mips5900_vmove(7, t, w);
    w = __builtin_mips5900_vmove(8, vz, w);
    v2di z = (v2di)(__int128_t)0;
    v2di r3 = __builtin_mips5900_pcpyud(z, (v2di)__builtin_mips5900_prot3w((v4si)vz));
    v2di r1 = __builtin_mips5900_pcpyud(r3, z);
    v4si r0 = __builtin_mips5900_prot3w((v4si)r1);
    v4si r2 = __builtin_mips5900_prot3w(r0);
    m.w = w;
    m.y = (v2di)r1;
    m.x = (v2di)r0;
    m.z = (v2di)r2;
    copy.x = m.x;
    copy.y = m.y;
    copy.z = m.z;
    copy.w = m.w;
}

struct M44 { v4sf r0, r1, r2, r3; };
struct ScaleMatrix {
    v4sf r[4];
    ScaleMatrix &scale(v4sf s)
    {
        v4sf z = __builtin_mips5900_vsub(11, s, s, s);
        v4sf x = __builtin_mips5900_vsub(14, s, s, s);
        s = __builtin_mips5900_vsub(13, s, s, s);
        r[1] = s;
        r[0] = x;
        r[2] = z;
        r[3] = vz;
        return *this;
    }
};
static inline M44 Scale(v4si v)
{
    ScaleMatrix m;
    M44 t;
    func_00441F40(&m);
    t.r3 = vz;
    m.scale((v4sf)v);
    t.r0 = m.r[0];
    t.r1 = m.r[1];
    t.r2 = m.r[2];
    return t;
}

struct Name { s128 a, b; };
/* The interval, timer and model fields are inferred from the draw calls. */
struct State { u8 pad[0xBC]; f32 start; f32 end; };
struct boss_Dragon {
    u8 pad[0x58]; s32 state;
    u8 pad5C[0x84]; void *model;
    u8 padE4[0x3C]; f32 step;
    u8 pad124[12]; f32 timer;
    u8 pad134[0x7C]; void *child;
    u8 pad1B4[0x21FC]; u8 block[1];
};
extern State *D_00631638;
extern char D_006C2690[], D_006C2878[];
extern "C" {
void func_00246604(void *);
void func_0028572C(s32, v4si, Identity *, v4si, boss_Dragon *, s32);
void *func_0010F894(void *);
void func_00105710(void *, void *, const char *);
void Octaword_fromText(Name *, const char *);
void func_00108710(v4si, Name *);
void *func_00268A50(void *);
s32 func_002460A0(void *, boss_Dragon *);
void func_00441F70(void *, const void *, const void *);
s32 func_00267F8C(void *, const void *);

void boss_Dragon_doPreDraw(boss_Dragon *p)
{
    union { Identity copy; XMatrix translation; } first;
    union { Identity origin; Matrix matrix; } second;
    Name name;
    func_00246604(p->block);
    f32 start = D_00631638->start;
    f32 end = D_00631638->end - 40.0f;
    f32 width = end - start;
    /* matching device: apply the absolute value in place before packing the width. */
    __asm__("abs.s %0,%0" : "+f"(width));
    f32 mid = (end + start) * 0.5f;
    if (p->timer > 0.0f) {
        v4si scale = MakeVec4(100.0f, 0.5f, width, 0.0f);
        Identity &copy = first.copy;
        func_00441F40(&second);
        Matrix &m = second.matrix;
        m.unit();
        copy.r0 = m.r[0].d;
        copy.r1 = m.r[1].d;
        copy.r2 = m.r[2].d;
        copy.r3 = m.r[3].v;
        func_0028572C(1, MakeVec4(0, 0, mid, 0), &copy, scale, p, 0);
        p->timer -= p->step;
    }
    if (p->model && p->state != 13 && p->state != 15) {
        Identity &origin = second.origin;
        func_00105710(&origin, func_0010F894(p->model), D_006C2690);
        /* matching device: prepare Y in t7, then load the origin into s0. */
        register f32 y asm("t7") = 10.0f;
        register v4si pos asm("s0") = origin.r3;
        __asm__("" : "+r"(pos) : "r"(y));
        v4sf sum = (v4sf)pos;
        /* matching device: pack XY in t6 and reuse t7 for ZW. */
        register v4si xy asm("t6");
        __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(0.0f));
        register v4si zw asm("t7");
        __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(0.0f), "r"(20.0f));
        /* matching device: the offset stays in vf2 while a1 and a0 are prepared in that order. */
        register v4sf delta asm("vf2") = (v4sf)__builtin_mips5900_ppacw(zw, xy);
        register const char *str asm("a1");
        __asm__("la %0,%1" : "=r"(str) : "i"(D_006C2878), "j"(delta));
        register Name *label asm("a0");
        __asm__("move %0,%1" : "=r"(label) : "r"(&name), "r"(str));
        /* matching device: add in place so the transfer to s0 fills the call delay slot. */
        __asm__("vadd.xyzw %0,%0,%1" : "+j"(sum) : "j"(delta), "r"(str), "r"(label));
        v4si value = (v4si)sum;
        Octaword_fromText(label, str);
        func_00108710(value, &name);
    }
    if (p->child) {
        func_002460A0(func_00268A50(p->child), p);
        Translate(first.translation, (v4sf)MakeVec4(0, 0, -5, 0));
        M44 scale = Scale(MakeVec4(0.6f, 1, 1, 0));
        func_00441F40(&second);
        func_00441F70(&second, &first, &scale);
        func_00267F8C(p->child, &second);
    }
}
}

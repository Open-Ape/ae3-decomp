/* matching device: -mvu0-use-vf1-vf31 enables the vector operations; -fforce-addr keeps the member addresses in registers. */
#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

/* matching device: vf0 is the constant (0, 0, 0, 1). */
register v4sf vz asm("vf0");

static inline u128 Q(v4sf a) { return (u128)a; }
static inline u128 Q(v4si a) { return (u128)a; }
static inline v4sf F(u128 a) { return (v4sf)a; }

static inline u128 MakeVec4(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy, zw;
    /* matching device: pack each pair of scalar words before joining the halves. */
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    /* matching device: the same pack for the upper pair. */
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return Q(__builtin_mips5900_ppacw(zw, xy));
}

struct Vec4 {
    u128 q;
};

struct Matrix {
    Vec4 r[4];
};

struct Rows {
    v2di x, y, z;
    v4sf w;
    Rows() {}
    Rows(const Rows &m) { x = m.x; y = m.y; z = m.z; w = m.w; }
    Rows &operator=(const Rows &m) { x = m.x; y = m.y; z = m.z; w = m.w; return *this; }
    Rows &operator=(const Matrix &m) { *(Matrix *)this = m; return *this; }
};

extern "C" {
void func_00441F40(Rows *);
void func_00441F70(void *, const void *, const void *);
Matrix *func_00359E74(Rows *, u128);
u128 func_0044BD3C(f32 x, f32 y, f32 z, f32 w);
f32 func_0044C39C(u128);
f32 func_0044C3A8(u128);
f32 func_0044C3B8(u128);
u128 func_0044C3C8(u128, f32);
u128 func_0044C3DC(u128, u128);
f32 func_0036DA14(f32);
f32 func_0036DBF4(f32);
}

/* matching device: the angles are read right after the matrix is reset, before the translation is filled in. */
static inline Rows Translate(u128 t, const u128 &next, u128 &angles)
{
    Rows m;
    func_00441F40(&m);
    angles = next;
    v4sf w;
    w = __builtin_mips5900_vmove(7, (v4sf)t, w);
    w = __builtin_mips5900_vmove(8, vz, w);
    v2di z = (v2di)(__int128_t)0;
    v2di r3 = __builtin_mips5900_pcpyud(z, (v2di)__builtin_mips5900_prot3w((v4si)vz));
    v2di r1 = __builtin_mips5900_pcpyud(r3, z);
    v4si r0 = __builtin_mips5900_prot3w((v4si)r1);
    v4si r2 = __builtin_mips5900_prot3w(r0);
    m.w = (v4sf)w;
    m.x = (v2di)r0;
    m.y = (v2di)r1;
    m.z = (v2di)r2;
    return Rows(m);
}

static inline Matrix operator*(const Rows &a, const Matrix &b)
{
    Matrix r;
    func_00441F40((Rows *)&r);
    func_00441F70(&r, &a, &b);
    return r;
}

static inline u128 AxisQuat(u128 axis, f32 half)
{
    f32 s = func_0036DA14(half);
    v4sf v = __builtin_mips5900_vmulf(15, F(axis), s, __builtin_mips5900_vpromotef(s));
    return func_0044C3C8(Q(v), func_0036DBF4(half));
}

static inline u128 EulerQuat(u128 a)
{
    u128 qx = AxisQuat(func_0044BD3C(1.0f, 0.0f, 0.0f, 0.0f), func_0044C39C(a) * 0.5f);
    u128 qy = AxisQuat(func_0044BD3C(0.0f, 1.0f, 0.0f, 0.0f), func_0044C3A8(a) * 0.5f);
    u128 qz = AxisQuat(func_0044BD3C(0.0f, 0.0f, 1.0f, 0.0f), func_0044C3B8(a) * 0.5f);
    return func_0044C3DC(func_0044C3DC(qz, qy), qx);
}

static inline Matrix QuatMatrix(u128 q)
{
    Rows m;
    func_00441F40(&m);
    return Matrix(*func_00359E74(&m, q));
}

struct Alloc { char pad; } __attribute__((aligned(16)));
struct String { char *p; } __attribute__((aligned(16)));

struct Name {
    u128 a, b;
    Name() { a = 0; b = 0; }
    Name(const Name &o) : a(o.a), b(o.b) {}
};

struct Obj {
    void *vt;
    u8 pad4[0x5C];
    u128 f60;
    u128 f70;
    void *f80;
    u8 pad84[0xC];
    Rows m90;
    s32 fD0;
    s32 fD4;
    s32 fD8;
    s32 fDC;
    void *fE0;
    s32 fE4;
    u8 padE8[8];
    u128 fF0;
    u128 f100;
    u8 f110[4];
    bool f114;
    u8 pad115[3];
    void *f118;
    u8 pad11C[4];
    v4sf f120;
    u8 f130[4];
    s32 f134;
};

struct Params {
    u128 a, b;
};

extern "C" {
extern char D_006EF830[];
extern char D_006EF848[];
extern char D_006EF850[];
extern char D_006EF858[];
extern char D_006AFAA0[];
extern Name D_006EF810;
extern Name D_0073FD10;
extern u128 D_0073FD30;
extern u128 D_0073FD40;
extern u128 D_0073FD50;
extern void *D_00691FE0;
void func_0020AE70(Obj *, const char *, s32, Params *, s32);
void func_0037A6DC(void *, f32);
/* matching device: the call also sets up a second argument. */
void func_00524504(void *, Alloc *);
void func_00524544(void *);
/* matching device: the name is passed by address here. */
void func_002911F0(const Name &);
/* matching device: the name is passed by address here. */
void func_0029128C(const Name &);
void func_00627128(String *s, const char *str, Alloc *a);
void func_006271F8(String *s);
void func_00626C70(Alloc *a);
u128 *func_00524214(void *, String *);
u8 *func_00240118(const Name &, Rows *);
void func_0038A854(void *, u128);
void func_0038A5E8(void *, u128, f32);
void func_005242F4(s32 *, void **);
void func_00524E64(Obj *);
void func_00523C44(Obj *self, Params *p, s32 arg);
}

static inline s32 zero128(u128 v)
{
    s32 r;
    /* matching device: compare against the zero register and reduce the mask to 0 or 1. */
    asm("pceqw %0,%1,$0\n\tppach %0,$0,%0\n\tnor %0,$0,%0\n\tsltiu %0,%0,1" : "=r"(r) : "r"(v));
    return r;
}

static inline bool IsZero(const Name &n) { return zero128(n.a) && zero128(n.b); }

void func_00523C44(Obj *self, Params *p, s32 arg)
{
    f32 zero = 0.0f;
    f32 one = 1.0f;
    f32 tilt = -0.8168110251f;
    f32 half = 0.5f;
    v4sf unused[1]; /* matching device: the original reserves this slot. */
    Alloc a0;
    func_0020AE70(self, D_006EF830, 0x140, p, 1);
    self->f60 = p->a;
    self->vt = D_006AFAA0;
    self->f70 = p->b;
    Rows *pm = &self->m90;
    func_00441F40(pm);
    self->fD0 = arg;
    self->fD4 = 0;
    self->fF0 = 0;
    self->f100 = 0;
    self->fD8 = 0;
    self->fDC = 0;
    self->fE4 = 0;
    func_0037A6DC(self->f110, zero);
    self->f114 = 0;
    self->f120 = vz;
    func_00524504(self->f130, &a0);
    s32 *list = &self->fD4;
    self->f134 = 0;
    func_00524544(self->f130);
    void **pE0 = &self->fE0;
    void **p118 = &self->f118;
    func_002911F0(Name());
    func_0029128C(Name());
    String s1;
    Alloc a1;
    String s2;
    Alloc a2;
    String s3;
    Alloc a3;
    func_00627128(&s1, D_006EF848, &a1);
    u128 *first = func_00524214(self->f130, &s1);
    *first = func_0044BD3C(tilt, -0.8796460032f, zero, one);
    func_006271F8(&s1);
    func_00627128(&s2, D_006EF850, &a2);
    u128 *second = func_00524214(self->f130, &s2);
    *second = func_0044BD3C(tilt, 0.8796460032f, zero, one);
    func_006271F8(&s2);
    func_00626C70(&a2);
    func_00627128(&s3, D_006EF858, &a3);
    *(v4sf *)func_00524214(self->f130, &s3) = vz;
    func_006271F8(&s3);
    func_00626C70(&a3);
    u128 angles;
    self->m90 = Translate(D_0073FD30, D_0073FD50, angles) * QuatMatrix(EulerQuat(angles));
    u8 *t = func_00240118(Name(D_006EF810), pm);
    self->f80 = t;
    t[0x30] = 0;
    D_00691FE0 = self;
    void *o = operator new(0xF0);
    func_0038A854(o, D_0073FD30);
    self->fE0 = o;
    func_0038A5E8(o, D_0073FD40, 0.3f);
    func_005242F4(list, pE0);
    o = operator new(0xF0);
    func_0038A854(o, Q(vz));
    self->f118 = o;
    func_005242F4(list, p118);
    if (!IsZero(D_0073FD10))
        func_00524E64(self);
}

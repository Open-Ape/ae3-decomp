/* matching device: -fforce-addr for instruction scheduling and register allocation. */
#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

/* matching device: use the VU constant vector. */
register v4sf vz asm("vf0");

static inline u128 Q(v4sf a) { return (u128)a; }
static inline u128 Q(v4si a) { return (u128)a; }
static inline v4sf F(u128 a) { return (v4sf)a; }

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
v4sf *func_00441F70(void *, const void *, const void *);
Matrix *func_00359E74(Rows *, u128);
s128 func_0044BD3C(f32 x, f32 y, f32 z, f32 w);
f32 func_0044C39C(v4sf);
f32 func_0044C3A8(v4sf);
f32 func_0044C3B8(v4sf);
s128 func_0044C3C8(s128, f32);
v4sf func_0044C3DC(v4sf, v4sf);
f32 func_0036DA14(f32);
f32 func_0036DBF4(f32);
}

static inline Rows Translate(u128 t)
{
    Rows m;
    func_00441F40(&m);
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

static inline u128 EulerQuat(u128 angle)
{
    /* matching device: retain a in s1 across helper calls. */
    register u128 a asm("s1") = angle;
    __asm__("" : "+r"(a));
    /* matching device: retain qx in s4 across helper calls. */
    register u128 qx asm("s4") = AxisQuat(func_0044BD3C(1.0f, 0.0f, 0.0f, 0.0f), func_0044C39C(F(a)) * 0.5f);
    __asm__("" : "+r"(qx));
    u128 qy = AxisQuat(func_0044BD3C(0.0f, 1.0f, 0.0f, 0.0f), func_0044C3A8(F(a)) * 0.5f);
    u128 qz = AxisQuat(func_0044BD3C(0.0f, 0.0f, 1.0f, 0.0f), func_0044C3B8(F(a)) * 0.5f);
    return Q(func_0044C3DC(func_0044C3DC(F(qz), F(qy)), F(qx)));
}

static inline Matrix QuatMatrix(u128 q)
{
    Rows m;
    func_00441F40(&m);
    return Matrix(*func_00359E74(&m, q));
}

static inline Matrix operator*(const Matrix &a, const Matrix &b)
{
    Matrix r;
    func_00441F40((Rows *)&r);
    func_00441F70(&r, &a, &b);
    return r;
}

struct Part {
    u8 pad0[0x80];
    u128 f80;
};

struct Obj {
    u8 pad0[0x80];
    void *f80;
    u8 pad84[0xC];
    Rows m90;
    u8 padD0[4];
    void *fD4;
    void *fD8;
    u8 padDC[4];
    Part *fE0;
    u8 padE4[0x34];
    Part *f118;
    u8 pad11C[4];
    u128 f120;
};

struct Fn {};
struct Iterator { void *current; };

extern "C" {
extern const u128 D_0073FD50;
Fn func_005252B0(Iterator, Iterator, Fn);
s32 func_00267F8C(void *, const Rows *);
void func_005245A4(Obj *self);
}

void func_005245A4(Obj *self)
{
    Rows *pm = &self->m90;
    Iterator last = {self->fD8};
    Iterator first = {self->fD4};
    func_005252B0(first, last, Fn());
    self->m90 = Translate(self->fE0->f80) * QuatMatrix(EulerQuat(self->f118->f80)) *
                QuatMatrix(EulerQuat(self->f120)) * QuatMatrix(EulerQuat(D_0073FD50));
    func_00267F8C(self->f80, pm);
}

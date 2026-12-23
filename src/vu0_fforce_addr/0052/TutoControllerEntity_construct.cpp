/* matching device: -mvu0-use-vf1-vf31 enables the vector operations; -fforce-addr keeps the member addresses in registers. */
#include "game/entity/TutoControllerEntity.h"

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
f32 fastSin(f32);
f32 fastCos(f32);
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
    f32 s = fastSin(half);
    v4sf v = __builtin_mips5900_vmulf(15, F(axis), s, __builtin_mips5900_vpromotef(s));
    return func_0044C3C8(Q(v), fastCos(half));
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

extern "C" {
extern char D_006EF830[];
extern char D_006EF848[];
extern char D_006EF850[];
extern char D_006EF858[];
extern char TutoControllerEntity_vtable[];
extern Name D_006EF810;
extern Name D_0073FD10;
extern u128 D_0073FD30;
extern u128 D_0073FD40;
extern u128 D_0073FD50;
extern void *D_00691FE0;
void Entity_construct_base(TutoControllerEntity *, const char *, s32, simd::Octaword *, s32);
void Timer_set(void *, f32);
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
void func_00524E64(TutoControllerEntity *);
void TutoControllerEntity_construct(TutoControllerEntity *self, simd::Octaword *p, u8 *trigger);
}

static inline s32 zero128(u128 v)
{
    s32 r;
    /* matching device: compare against the zero register and reduce the mask to 0 or 1. */
    asm("pceqw %0,%1,$0\n\tppach %0,$0,%0\n\tnor %0,$0,%0\n\tsltiu %0,%0,1" : "=r"(r) : "r"(v));
    return r;
}

static inline bool IsZero(const Name &n) { return zero128(n.a) && zero128(n.b); }

void TutoControllerEntity_construct(TutoControllerEntity *self, simd::Octaword *p, u8 *trigger)
{
    f32 zero = 0.0f;
    f32 one = 1.0f;
    f32 tilt = -0.8168110251f;
    f32 half = 0.5f;
    v4sf unused[1]; /* matching device: the original reserves this slot. */
    Alloc a0;
    Entity_construct_base(self, D_006EF830, sizeof(TutoControllerEntity), p, 1);
    *(u128 *)&self->controllerName = p->lo;
    *(void **)self = TutoControllerEntity_vtable;
    self->controllerName.hi = p->hi;
    Rows *pm = (Rows *)self->matrix;
    func_00441F40(pm);
    self->trigger = trigger;
    self->firstTrack = 0;
    self->motion.lo = 0;
    self->motion.hi = 0;
    self->lastTrack = 0;
    self->trackLimit = 0;
    self->leaving = 0;
    Timer_set(&self->time, zero);
    self->manual = 0;
    self->angles = vz;
    func_00524504(self->poses, &a0);
    s32 *list = (s32 *)&self->firstTrack;
    self->f134 = 0;
    func_00524544(self->poses);
    void **pE0 = &self->positionTrack;
    void **p118 = &self->angleTrack;
    func_002911F0(Name());
    func_0029128C(Name());
    String s1;
    Alloc a1;
    String s2;
    Alloc a2;
    String s3;
    Alloc a3;
    func_00627128(&s1, D_006EF848, &a1);
    u128 *first = func_00524214(self->poses, &s1);
    *first = func_0044BD3C(tilt, -0.8796460032f, zero, one);
    func_006271F8(&s1);
    func_00627128(&s2, D_006EF850, &a2);
    u128 *second = func_00524214(self->poses, &s2);
    *second = func_0044BD3C(tilt, 0.8796460032f, zero, one);
    func_006271F8(&s2);
    func_00626C70(&a2);
    func_00627128(&s3, D_006EF858, &a3);
    *(v4sf *)func_00524214(self->poses, &s3) = vz;
    func_006271F8(&s3);
    func_00626C70(&a3);
    u128 angles;
    *(Rows *)self->matrix = Translate(D_0073FD30, D_0073FD50, angles) * QuatMatrix(EulerQuat(angles));
    u8 *t = func_00240118(Name(D_006EF810), pm);
    self->model = t;
    t[0x30] = 0;
    D_00691FE0 = self;
    void *o = operator new(0xF0);
    func_0038A854(o, D_0073FD30);
    self->positionTrack = o;
    func_0038A5E8(o, D_0073FD40, 0.3f);
    func_005242F4(list, pE0);
    o = operator new(0xF0);
    func_0038A854(o, Q(vz));
    self->angleTrack = o;
    func_005242F4(list, p118);
    if (!IsZero(D_0073FD10))
        func_00524E64(self);
}

#include "common.h"

/* matching device: -mvu0-use-vf1-vf31 for VU0 math. */
typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
static inline u128 Q(v4sf a) { return (u128)a; }
static inline u128 Q(v4si a) { return (u128)a; }
static inline v4sf F(u128 a) { return (v4sf)a; }

static inline u128 MakeVec4(f32 x, f32 y, f32 z, f32 w)
{
    /* matching device: interleave scalar pairs before packing all four lanes. */
    v4si xy;
    u128 zw;
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return Q(__builtin_mips5900_ppacw((v4si)zw, xy));
}

struct Vec4;

struct ElemRef {
    Vec4 *const p;
    const s32 i;
    ElemRef(Vec4 *p_, s32 i_) : p(p_), i(i_) {}
    f32 read(s32 shift) const;
    operator f32() const { return read(i * 4); }
    void operator=(f32) const;
};

struct Vec4 {
    u128 q;
    Vec4() {}
    Vec4(u128 a) { q = a; }
    ElemRef operator[](s32 i) { return ElemRef(this, i); }
};

inline f32 ElemRef::read(s32 shift) const
{
    /* matching device: retain the EE shift latency and extract the low float word. */
    u128 t;
    __asm__("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(t) : "r"(shift), "r"(p->q));
    f32 f;
    __asm__("sll %0,%1,0" : "=r"(f) : "r"(t));
    return f;
}

struct Matrix {
    Vec4 r[4];
    Matrix();
};

extern "C" {
s128 simd_Vector_make(f32, f32, f32, f32);
v4sf *Matrix_multiply(Matrix *, const Matrix *, const Matrix *);
f32 fastSin(f32);
f32 fastCos(f32);
}

static inline Matrix operator*(const Matrix &a, const Matrix &b)
{
    Matrix r;
    Matrix_multiply(&r, &a, &b);
    return r;
}

static inline Vec4 operator*(const Matrix &m, Vec4 p)
{
    v4sf t, o;
    t = __builtin_mips5900_vmulbc(15, F(m.r[0].q), F(p.q), 1, t);
    t = __builtin_mips5900_vmaddbc(15, t, F(m.r[1].q), F(p.q), 2, t);
    t = __builtin_mips5900_vmaddbc(15, t, F(m.r[2].q), F(p.q), 4, t);
    o = __builtin_mips5900_vmaddbc(15, t, F(m.r[3].q), F(p.q), 8, o);
    return Vec4(Q(o));
}

static inline Matrix RotY(f32 a)
{
    Matrix m;
    f32 s = fastSin(a);
    f32 c = fastCos(a);
    u128 r0 = MakeVec4(c, 0.0f, -s, 0.0f);
    u128 r1 = simd_Vector_make(0.0f, 1.0f, 0.0f, 0.0f);
    u128 r2 = simd_Vector_make(s, 0.0f, c, 0.0f);
    u128 r3 = simd_Vector_make(0.0f, 0.0f, 0.0f, 1.0f);
    m.r[0].q = r0;
    m.r[1].q = r1;
    m.r[2].q = r2;
    m.r[3].q = r3;
    return Matrix(m);
}

static inline Matrix RotX(f32 a)
{
    Matrix m;
    f32 s = fastSin(a);
    f32 c = fastCos(a);
    u128 r0 = MakeVec4(1.0f, 0.0f, 0.0f, 0.0f);
    u128 r1 = simd_Vector_make(0.0f, c, s, 0.0f);
    u128 r2 = simd_Vector_make(0.0f, -s, c, 0.0f);
    u128 r3 = simd_Vector_make(0.0f, 0.0f, 0.0f, 1.0f);
    m.r[0].q = r0;
    m.r[1].q = r1;
    m.r[2].q = r2;
    m.r[3].q = r3;
    return Matrix(m);
}

static inline Matrix RotZ(f32 a)
{
    Matrix m;
    f32 s = fastSin(a);
    f32 c = fastCos(a);
    u128 r0 = MakeVec4(c, s, 0.0f, 0.0f);
    u128 r1 = simd_Vector_make(-s, c, 0.0f, 0.0f);
    u128 r2 = simd_Vector_make(0.0f, 0.0f, 1.0f, 0.0f);
    u128 r3 = simd_Vector_make(0.0f, 0.0f, 0.0f, 1.0f);
    m.r[0].q = r0;
    m.r[1].q = r1;
    m.r[2].q = r2;
    m.r[3].q = r3;
    return Matrix(m);
}

struct Parent {
    u8 pad0[0x50];
    Vec4 position, rotation;
};

typedef long long v2di __attribute__((vector_size(16)));
/* matching device: vf0 supplies the homogeneous row and unit basis. */
register v4sf vz asm("vf0");

static inline Matrix Translate(Vec4 t)
{
    Matrix m;
    v4sf w;
    w = __builtin_mips5900_vmove(7, F(t.q), w);
    w = __builtin_mips5900_vmove(8, vz, w);
    v2di z = (v2di)(__int128_t)0;
    v2di r3 = __builtin_mips5900_pcpyud(z, (v2di)__builtin_mips5900_prot3w((v4si)vz));
    u128 r1 = (u128)__builtin_mips5900_pcpyud(r3, z);
    v4si r0 = __builtin_mips5900_prot3w((v4si)r1);
    v4si r2 = __builtin_mips5900_prot3w(r0);
    m.r[3].q = Q(w);
    m.r[1].q = r1;
    m.r[0].q = Q(r0);
    m.r[2].q = Q(r2);
    return Matrix(m);
}

static inline Matrix Scale(Vec4 scale)
{
    Matrix m;
    v4sf s = F(scale.q);
    m.r[0].q = Q(__builtin_mips5900_vsub(14, s, s, s));
    m.r[1].q = Q(__builtin_mips5900_vsub(13, s, s, s));
    m.r[2].q = Q(__builtin_mips5900_vsub(11, s, s, s));
    m.r[3].q = Q(vz);
    return Matrix(m);
}

struct DbgDraw;
extern "C" void DbgDraw_construct(DbgDraw *) throw();

/* The debug-draw context: a function-local static built by DbgDraw_construct on first use (guard D_0072C6C8). */
struct DbgDraw {
    u8 data[0x10];
    DbgDraw() { DbgDraw_construct(this); }
};

inline DbgDraw &GetD_0072C6E0()
{
    static DbgDraw s;
    return s;
}

struct Actor {
    u8 pad0[0x250];
    void *model;
    u8 pad254[0xC];
    Vec4 position;
    u8 pad270[0x34];
    s32 index;
    u8 pad2A8[0xC];
    s32 state;
    u8 pad2B8[8];
    Parent *parent;
};

struct Entry {
    u8 pad0[0xA0];
    f32 radius;
    u8 padA4[0x1C];
};

extern "C" {
extern Entry D_00694470[];
extern const u128 D_00649130, D_00649110;
u128 simd_Vector_with(u128, s32, f32);
void DbgDraw_addBox(DbgDraw *, const Matrix &, u128, s32);
}

inline void ElemRef::operator=(f32 value) const
{
    p->q = simd_Vector_with(p->q, i, value);
}

/* Draws the outline of the fighter's body and the reach of its present attack as debug shapes; nobody calls it in the
 * finished game. */
extern "C" void ApeFistChar_drawHitAreas(Actor *self)
{
    if (!self->model)
        return;

    Matrix world;
    /* matching device: keep the X lane shift across rotation calls. */
    s32 shift = 0;
    world = Translate(self->parent->position);
    /* matching device: preserve the separate Z lane index when forming the reference. */
    s32 zIndex = 2;
    world = world * RotY(self->parent->rotation[1]) * RotX(self->parent->rotation[0].read(shift)) *
            RotZ(self->parent->rotation[zIndex]);
    DbgDraw &draw = GetD_0072C6E0();
    Vec4 point = world * self->position;
    point[1] = point[1] + 5.5f;
    DbgDraw_addBox(&draw, Translate(point) * Scale(MakeVec4(5.0f, 11.0f, 5.0f, 0.0f)), D_00649130, 0);
    if (self->state == -1)
        return;
    if (self->state != -2) {
        DbgDraw_addBox(&draw, Translate(point) *
                     Scale(MakeVec4(D_00694470[self->index].radius, 11.0f,
                                    D_00694470[self->index].radius, 0.0f)), D_00649110, 0);
    }
}

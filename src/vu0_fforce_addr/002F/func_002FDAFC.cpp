/* matching device: enable VU0 for the matrices; -fforce-addr orders the matrix by vector product. */
#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

/* matching device: use VU registers and the fixed vf0 basis. */
register v4sf vz asm("vf0");

static inline u128 Q(v4sf a) { return (u128)a; }
static inline u128 Q(v4si a) { return (u128)a; }

static inline u128 MakeVec4(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy;
    u128 zw;
    /* matching device: pack the scalar lanes without a memory round trip. */
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    /* matching device: pack the scalar lanes without a memory round trip. */
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return Q(__builtin_mips5900_ppacw((v4si)zw, xy));
}

struct Vec4;

/* A lane of a vector: the read shifts it down, the write goes through the out-of-line setter. */
struct ElemRef {
    Vec4 *const p;
    const s32 i;
    ElemRef(Vec4 *p_, s32 i_) : p(p_), i(i_) {}
    operator f32() const;
    void operator=(f32 f);
};

struct Vec4 {
    u128 q;
    Vec4() {}
    Vec4(u128 a) { q = a; }
    ElemRef operator[](s32 i) { return ElemRef(this, i); }
};

extern "C" u128 func_0044BD80(u128, s32, f32);

inline ElemRef::operator f32() const
{
    u128 t;
    /* matching device: retain the EE shift latency and extract the low float word. */
    __asm__("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(t) : "r"(i * 4), "r"(p->q));
    f32 f;
    /* matching device: move the low word to a float register. */
    __asm__("sll %0,%1,0" : "=r"(f) : "r"(t));
    return f;
}

inline void ElemRef::operator=(f32 f)
{
    p->q = func_0044BD80(p->q, i, f);
}

struct Matrix {
    Vec4 r[4];
    Matrix();
    Vec4 &operator[](s32 i) { return r[i]; }
};

/* The same matrix as four float rows. */
struct Frame {
    v4sf x, y, z, w;
    Frame() {}
    Frame(const Frame &m) { x = m.x; y = m.y; z = m.z; w = m.w; }
    Frame &operator=(const Frame &m) { x = m.x; y = m.y; z = m.z; w = m.w; return *this; }
};

struct Part {
    u8 pad0[0x40];
    u128 position;
    u8 pad50[0x30];
    u128 scale;
};

/* Rest pose of a set; only the origin is used here. */
struct Pose {
    u8 pad0[0x40];
    Vec4 origin;
    u8 pad50[0xA0];
};

/* A 32-byte bone name. */
struct Name {
    v4si lo, hi;
    Name() {}
};

/* Four pairs of parts, selected by the current set. */
struct Self {
    u8 pad0[0x1668];
    s32 set;
    u8 pad166C[0x44];
    Part *part[4][2];
    u8 pad16D0[0x38];
    f32 direction, turn;
    u8 pad1710[0x10];
    Vec4 heading;
    f32 rate, lean;
    u8 pad1738[4];
    f32 angle;
};

extern "C" {
s128 func_0044BD3C(f32, f32, f32, f32);
f32 func_0036DA14(f32);
f32 func_0036DBF4(f32);
v4sf *func_00441F70(Matrix *, const Matrix *, const Matrix *);
void func_00275F78(Part *, Matrix *);
void func_00276234(Part *, Vec4 *);
Frame func_00277E6C(Part *, const Name &);
void func_00277118(Part *, s32, f32);
void func_00274460(void *, s32, s32, f32);
extern f32 D_00635484;
extern Pose D_00649730[];
extern const Name D_00703580;
extern struct Bank { u8 pad0[0x30]; void *sound; } *D_00649434;
}

struct Rows {
    u128 x;
    v4si y;
    u128 z;
    v4sf w;
    Rows() {}
    Rows(const Rows &m) { x = m.x; y = m.y; z = m.z; w = m.w; }
};
extern "C" void func_00441F40(Rows *);

static inline Rows Translate(u128 t)
{
    Rows m;
    func_00441F40(&m);
    v4sf w;
    w = __builtin_mips5900_vmove(7, (v4sf)t, w);
    w = __builtin_mips5900_vmove(8, vz, w);
    v2di z = (v2di)(__int128_t)0;
    /* The axis variable is reused for the Z row, as in func_003A1C70. */
    u128 axis = (u128)vz;
    v2di r3 = __builtin_mips5900_pcpyud(z, (v2di)__builtin_mips5900_prot3w((v4si)axis));
    v2di r1 = __builtin_mips5900_pcpyud(r3, z);
    u128 r0 = (u128)__builtin_mips5900_prot3w((v4si)r1);
    axis = (u128)__builtin_mips5900_prot3w((v4si)r0);
    m.w = w;
    m.y = (v4si)r1;
    m.x = r0;
    m.z = axis;
    return Rows(m);
}

struct M44 {
    v4sf r0, r1, r2, r3;
};

struct ScaleMatrix {
    v4sf r[4];
    ScaleMatrix() {}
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

static inline M44 ScaleV(u128 v)
{
    ScaleMatrix m;
    M44 t;
    func_00441F40((Rows *)&m);
    t.r3 = vz;
    m.scale((v4sf)v);
    t.r0 = m.r[0];
    t.r1 = m.r[1];
    t.r2 = m.r[2];
    return t;
}

static inline Matrix operator*(const Matrix &a, const M44 &b)
{
    Matrix r;
    func_00441F70(&r, &a, (const Matrix *)&b);
    return r;
}

static inline Matrix operator*(const Rows &a, const Matrix &b)
{
    Matrix r;
    func_00441F70(&r, (const Matrix *)&a, &b);
    return r;
}

static inline Matrix operator*(const Matrix &a, const Matrix &b)
{
    Matrix r;
    func_00441F70(&r, &a, &b);
    return r;
}

static inline Matrix RotY(f32 a)
{
    Matrix m;
    f32 s = func_0036DA14(a);
    f32 c = func_0036DBF4(a);
    u128 r0 = MakeVec4(c, 0.0f, -s, 0.0f), r1 = func_0044BD3C(0.0f, 1.0f, 0.0f, 0.0f),
         r2 = func_0044BD3C(s, 0.0f, c, 0.0f), r3 = func_0044BD3C(0.0f, 0.0f, 0.0f, 1.0f);
    m[0].q = r0;
    m[1].q = r1;
    m[2].q = r2;
    m[3].q = r3;
    return Matrix(m);
}

static inline Matrix RotX(f32 a)
{
    Matrix m;
    f32 s = func_0036DA14(a);
    f32 c = func_0036DBF4(a);
    u128 r0 = MakeVec4(1.0f, 0.0f, 0.0f, 0.0f), r1 = func_0044BD3C(0.0f, c, s, 0.0f),
         r2 = func_0044BD3C(0.0f, -s, c, 0.0f), r3 = func_0044BD3C(0.0f, 0.0f, 0.0f, 1.0f);
    m[0].q = r0;
    m[1].q = r1;
    m[2].q = r2;
    m[3].q = r3;
    return Matrix(m);
}

static inline Vec4 operator*(Vec4 v, f32 f)
{
    return Vec4(Q(__builtin_mips5900_vmulf(15, (v4sf)v.q, f, (v4sf)v.q)));
}

static inline Vec4 operator+(Vec4 a, Vec4 b)
{
    return Vec4(Q(__builtin_mips5900_vadd(15, (v4sf)a.q, (v4sf)b.q, (v4sf)a.q)));
}

static inline Vec4 operator*(const Frame &m, Vec4 p)
{
    v4sf t, o;
    t = __builtin_mips5900_vmulbc(15, m.x, (v4sf)p.q, 1, t);
    t = __builtin_mips5900_vmaddbc(15, t, m.y, (v4sf)p.q, 2, t);
    t = __builtin_mips5900_vmaddbc(15, t, m.z, (v4sf)p.q, 4, t);
    o = __builtin_mips5900_vmaddbc(15, t, m.w, (v4sf)p.q, 8, o);
    return Vec4(Q(o));
}

/* Turns the pair of parts by the current angle and leans them; the second part follows the first one's hand. */
extern "C" void func_002FDAFC(Self *self, bool move, f32 speed, f32 tilt)
{
    self->angle += (6.2831855f / D_00635484) * speed * (-self->direction * self->turn);
    if (self->angle >= 3.1415927f)
        self->angle -= 6.2831855f;
    if (self->angle <= -3.1415927f)
        self->angle += 6.2831855f;

    Matrix result;
    Matrix rot;
    Vec4 point, offset, scale;
    if (move) {
        Pose *pose = D_00649730 + self->set;
        Vec4 step = self->heading * (self->lean * 0.2857142686843872f);
        offset = pose->origin * 0.0f + step;
        Part *part = self->part[self->set][0];
        point = Vec4(part->position) + offset;
        func_00276234(part, &point);
    }

    rot = RotY(self->angle) * RotX(0.62831855f - self->lean * tilt * 0.3590391278266907f);
    result = Translate(self->part[self->set][0]->position) * rot * ScaleV(self->part[self->set][0]->scale);
    func_00275F78(self->part[self->set][0], &result);

    const Name name;
    (Name &)name = D_00703580; /* "mark_lhand" */
    {
        Frame hand = func_00277E6C(self->part[self->set][0], name);
        result.r[0].q = (u128)hand.x;
        result.r[1].q = (u128)hand.y;
        result.r[2].q = (u128)hand.z;
        result.r[3].q = (u128)hand.w;
        offset = hand * Vec4(MakeVec4(-1.0f, -1.0f, -0.4f, 1.0f));
    }
    func_00276234(self->part[self->set][1], &offset);

    rot = RotY(self->angle) * RotX(0.31415927f - self->rate * tilt * 0.17951956391334534f);
    scale = self->part[self->set][1]->scale;
    scale[1] = scale[1] - self->lean * 0.1428571343421936f;
    scale[2] = scale[2] + self->lean * 0.1428571343421936f;
    result = Translate(self->part[self->set][1]->position) * rot * ScaleV(scale.q);
    func_00275F78(self->part[self->set][1], &result);

    func_00277118(self->part[self->set][0], 0, self->rate * speed * 0.4285714030265808f);
    func_00277118(self->part[self->set][1], 0, self->rate * speed * 0.4285714030265808f);
    func_00274460(D_00649434->sound, (s32)(self->lean * 13.714285f), 0x808080, 1.0f);
}

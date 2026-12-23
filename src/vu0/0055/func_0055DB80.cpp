/* matching device: -mvu0-use-vf1-vf31 enables the vector arithmetic. */
// func_0055DB80: the break of a decoy. Plays the explosion sound and an effect at the given point, then throws the
// parts that belong to the decoy's name (armor, pumpkin, jar, tanuki and the three cyborgs).
#include "common.h"
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));
/* matching device: vf0 supplies the constant W lane. */
register Vec unit asm("vf0");

struct NameBits {
    s128 lo, hi;
};
struct Name : NameBits {
    Name(const NameBits &o) { *(NameBits *)this = o; }
    Name(const Name &o) { *(NameBits *)this = o; }
};

struct Rows {
    v4si x, y, z;
    Vec w;
    Rows() {}
    Rows(const Rows &m) { x = m.x; y = m.y; z = m.z; w = m.w; }
};
struct ScaleMatrix {
    Vec r[4];
    ScaleMatrix() {}
    /* matching device: copy the three scale rows and supply the last row from vf0. */
    ScaleMatrix(const ScaleMatrix &m)
    {
        r[0] = m.r[0];
        r[1] = m.r[1];
        r[2] = m.r[2];
        r[3] = unit;
    }
};
struct Matrix {
    s128 r[4];
    Matrix() {}
    Matrix(const Matrix &m) { r[0] = m.r[0]; r[1] = m.r[1]; r[2] = m.r[2]; r[3] = m.r[3]; }
};

struct Handle;
extern "C" void func_00165518(Handle *, const NameBits *, s128, s128) throw();
/* Filled in by func_00165518, which starts the named effect at a point with a size. */
struct Handle {
    u16 id, generation;
};

/* matching device: one object keeps the handle and both name copies on the stack until the end. */
struct BreakEffect {
    Handle handle;
    NameBits ground, smoke;
};

struct Parts {
    const char *name[4];
};
/* How the parts are thrown. */
struct Throw {
    s32 mode, count;
    const Parts *parts;
    f32 speed;
    Matrix frame;
    Throw(s32 mode, s32 count, const Parts *parts, f32 speed, const Matrix &frame)
        : mode(mode), count(count), parts(parts), speed(speed), frame(frame) {}
};

struct Decoy {
    u8 pad[0x10];
    Name name;
    u8 pad30[0x20];
    s128 direction;

    bool is(const Name &o) const;
    bool isPaired(const Name &o) const;
};

extern "C" {
extern const Name D_00704F00, D_00704F20, D_00704F40, D_00704F60, D_00704F80, D_00704FA0, D_00704FC0, D_00705030,
    D_00705080, D_007050D0, D_00705130, D_007051A0, D_00705200;
extern const Parts D_006B0E08, D_006B0E18, D_006B0E28, D_006B0E38, D_006B0E48, D_006B0E58, D_006B0E68;
s32 func_0036252C(const Name *, s128, s32, s32, s32, s32, s32, f32) throw();
void func_00441F40(void *) throw();
void func_00441F70(Matrix *, const void *, const void *) throw();
s128 func_0044BD3C(f32, f32, f32, f32) throw();
void PieceEntity_create(const Throw *, s128, s128) throw();
}

static inline s128 bits(Vec v) { return (s128)v; }
static inline Vec asVec(s128 q) { return (Vec)q; }

static inline Vec add(Vec a, Vec b)
{
    return __builtin_mips5900_vadd(15, a, b, a);
}

static inline Vec sub(Vec a, Vec b)
{
    return __builtin_mips5900_vsub(15, a, b, a);
}

static inline Vec scale(Vec a, f32 f)
{
    return __builtin_mips5900_vmulf(15, a, f, a);
}

static inline s128 pack(f32 x, f32 y, f32 z, f32 w)
{
    s128 xy = m2c_ee_ppacw_bits(y, x);
    s128 zw = m2c_ee_ppacw_bits(w, z);
    return m2c_ee_ppacw(zw, xy);
}

static inline Vec normalized(Vec v)
{
    Vec d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, d, 1));
    v = __builtin_mips5900_vmulf(15, v, inv, v);
    return v;
}

static inline Vec unitY()
{
    Vec v;
    v = __builtin_mips5900_vsub(13, unit, unit, v);
    return __builtin_mips5900_vaddbc(2, unit, unit, 8, v);
}

/* The X, Y and Z of a vector with a new W. */
static inline s128 withW(Vec v, f32 w)
{
    s128 t = m2c_ee_ppacw_bits(w, v);
    return m2c_ee_pcpyld(m2c_ee_prot3w(t), (s128)v);
}

/* The same test, 0 or 1, reduced with a branch. */
static inline s64 equalLow(s128 a, s128 b)
{
    u64 bits = m2c_ee_ppach(0, m2c_ee_pceqw(a, b));
    u64 n;
    /* matching device: keep the inversion separate so the branch can pair with a store. */
    asm("nor %0,$0,%1" : "=r"(n) : "r"(bits));
    s64 result = 0;
    if (n == 0) {
        result = 1;
        bits = 0; /* matching device: defer the zero-test conversion until after combine. */
    }
    return result;
}

/* 1 when both quadwords hold the same words. */
static inline s32 equalWords(s128 a, s128 b)
{
    s128 equal = m2c_ee_pceqw(a, b);
    u64 different = ~(u64)m2c_ee_ppach(0, equal);
    s32 result;
    /* matching device: test all four packed lanes with one unsigned comparison. */
    asm("sltiu %0,%1,1" : "=r"(result) : "r"(different));
    return result;
}

inline bool Decoy::is(const Name &o) const
{
    bool equal = false;
    if (equalWords(name.lo, o.lo))
        equal = equalWords(name.hi, o.hi) != 0;
    return equal;
}

/* matching device: the first three tests need the branching form, the later ones the flag form. */
inline bool Decoy::isPaired(const Name &o) const
{
    bool equal = false;
    if (equalLow(name.lo, o.lo))
        equal = equalWords(name.hi, o.hi) != 0;
    return equal;
}

static inline void playSound(const Name &name, s128 position)
{
    Name copy = name;
    func_0036252C(&copy, position, 64, 64, 0, 0, 0, 1.0f);
}

static inline Rows Translate(s128 t)
{
    Rows m;
    func_00441F40(&m);
    Vec w;
    w = __builtin_mips5900_vmove(7, asVec(t), w);
    w = __builtin_mips5900_vmove(8, unit, w);
    v2di z = (v2di)(__int128_t)0;
    v2di r3 = __builtin_mips5900_pcpyud(z, (v2di)__builtin_mips5900_prot3w((v4si)unit));
    v2di r1 = __builtin_mips5900_pcpyud(r3, z);
    v4si r0 = __builtin_mips5900_prot3w((v4si)r1);
    v4si r2 = __builtin_mips5900_prot3w(r0);
    m.w = w;
    m.x = r0;
    m.y = (v4si)r1;
    m.z = r2;
    return Rows(m);
}

static inline ScaleMatrix Scale(f32 k)
{
    ScaleMatrix m;
    func_00441F40(&m);
    Vec v = asVec(func_0044BD3C(k, k, k, 0.0f));
    m.r[0] = __builtin_mips5900_vsub(14, v, v, v);
    m.r[1] = __builtin_mips5900_vsub(13, v, v, v);
    m.r[2] = __builtin_mips5900_vsub(11, v, v, v);
    ScaleMatrix result = m;
    /* matching device: finish the temporary as well as its returned copy. */
    m.r[3] = unit;
    return result;
}

static inline Matrix operator*(const Rows &a, const ScaleMatrix &b)
{
    Matrix r;
    func_00441F40(&r);
    func_00441F70(&r, &a, &b);
    return r;
}

extern "C" void func_0055DB80(Decoy *self, s128 position)
{
    s128 center = bits(add(asVec(position), scale(unitY(), 5.0f)));
    playSound(D_00704F00, center);
    if (self->isPaired(Name(D_00704F20)))
        playSound(D_00704F40, center);
    BreakEffect effect;
    if (!self->isPaired(Name(D_00704F60))) {
        effect.ground = Name(D_00704F80);
        func_00165518(&effect.handle, &effect.ground, position, pack(2.0f, 2.0f, 2.0f, 1.0f));
    } else {
        effect.smoke = Name(D_00704FA0);
        func_00165518(&effect.handle, &effect.smoke, position, pack(4.0f, 4.0f, 4.0f, 1.0f));
    }
    const Parts *parts = 0;
    f32 size = 1.0f;
    if (self->isPaired(Name(D_00704FC0))) {
        parts = &D_006B0E08;
    } else if (self->is(Name(D_00705030))) {
        parts = &D_006B0E18;
        size = 0.7f;
    } else if (self->is(Name(D_00705080))) {
        parts = &D_006B0E28;
        size = 0.4f;
    } else if (self->is(Name(D_007050D0))) {
        parts = &D_006B0E38;
    } else if (self->is(Name(D_00705130))) {
        parts = &D_006B0E48;
    } else if (self->is(Name(D_007051A0))) {
        parts = &D_006B0E58;
#ifndef VERSION_SCPS_15096
    } else if (self->is(Name(D_00705200))) {
        parts = &D_006B0E68;
#endif
    }
    if (parts) {
        s128 from = center;
        Matrix frame = Translate(from) * Scale(size);
        Throw params(1, 8, parts, 17.0f, frame);
        s128 aim = withW(normalized(asVec(self->direction)), 0.0f);
        Vec back = scale(asVec(aim), 9.0f);
        PieceEntity_create(&params, withW(sub(asVec(from), back), 1.0f), aim);
    }
}

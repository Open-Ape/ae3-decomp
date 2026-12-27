#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));
typedef m2c_ee_v4si Words;
typedef m2c_ee_v2di Pair;

/* matching device: vf0 supplies zero in XYZ and one in W. */
register Vec unit asm("vf0");

static inline s128 Q(Vec v) { return (s128)v; }
static inline Vec F(s128 v) { return (Vec)v; }

static inline f32 GetX(s128 v)
{
    f32 x;
    /* matching device: extract the low vector word with EE sign extension. */
    asm("sll %0,%1,0" : "=r"(x) : "r"(v));
    return x;
}

static inline f32 GetZ(s128 v) { return GetX(m2c_ee_pcpyud(v, 0)); }

static inline s128 SetY(s128 v, f32 y)
{
    s128 lo;
    /* matching device: insert the scalar into y while preserving x. */
    asm("pextlw %0,%1,%2" : "=r"(lo) : "r"(y), "r"(v));
    return m2c_ee_pcpyld(m2c_ee_pcpyud(v, v), lo);
}

static inline s128 MakeVec4(f32 x, f32 y, f32 z, f32 w)
{
    s128 xy = m2c_ee_ppacw_bits(y, x);
    s128 zw = m2c_ee_ppacw_bits(w, z);
    return m2c_ee_ppacw(zw, xy);
}

static inline Vec Add(Vec a, Vec b) { return __builtin_mips5900_vadd(15, a, b, a); }
static inline Vec Sub(Vec a, Vec b) { return __builtin_mips5900_vsub(15, a, b, a); }

static inline Vec LengthSquared(Vec v)
{
    Vec d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    return __builtin_mips5900_vaddbc(15, d, d, 4, d);
}

static inline f32 Length(Vec v) { return __builtin_sqrtf(GetX(Q(LengthSquared(v)))); }

static inline Vec Normalize(Vec v)
{
    f32 scale = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, LengthSquared(v), 1));
    return __builtin_mips5900_vmulf(15, v, scale, v);
}

struct Vec4 {
    s128 q;
    Vec4() {}
};

struct Matrix {
    s128 x, y, z, w;
    Matrix();
    Matrix(const Matrix &m) { x = m.x; y = m.y; z = m.z; w = m.w; }
};

/* The debug-draw context: a function-local static built by DbgDraw_construct on first use (guard D_0072C6C8). */
struct DbgDraw;
extern "C" void DbgDraw_construct(DbgDraw *) throw();

struct DbgDraw {
    u8 data[0x10];
    DbgDraw() { DbgDraw_construct(this); }
};

inline DbgDraw &GetD_0072C6E0()
{
    static DbgDraw s;
    return s;
}

struct Target {
    virtual void f0();
    virtual void f1();
    virtual s128 position();
    virtual s128 facing();
};

/* Each point is stored without its height, which is tracked separately. */
struct Camera {
    u8 pad000[0x8C];
    Target *target;
    u8 pad090[0x20];
    s128 eye;
    u8 pad0C0[0x10];
    s128 eyeGoal;
    u8 pad0E0[0xC];
    f32 eyeY;
    u8 pad0F0[4];
    f32 eyeGoalY;
    u8 pad0F8[0x18];
    s128 eyeOffset;
    u8 pad120[0x2C];
    f32 eyeOffsetY;
    u8 pad150[0x20];
    s128 focus;
    u8 pad180[0x10];
    s128 focusGoal;
    u8 pad1A0[0xC];
    f32 focusY;
    u8 pad1B0[4];
    f32 focusGoalY;
    u8 pad1B8[0x18];
    s128 focusOffset;
    u8 pad1E0[0x2C];
    f32 focusOffsetY;
    u8 pad210[0xD8];
    f32 frontRange, backRange;
    u8 pad2F0[0x1F4];
    f32 blend;
};

struct Angles { f32 x, y, z, w; } __attribute__((aligned(16)));

extern "C" {
s32 debugCamera_showsTraces();
s32 cameras_getCurrent();
s32 playerCamera_find();
void DbgDraw_addLine(DbgDraw *, s128, s128, s128, s128) throw();
void DbgDraw_addSphere(DbgDraw *, s128, s128, s32, f32) throw();
f32 fastSin(f32);
f32 fastCos(f32);
Matrix *Matrix_multiply(Matrix *, const Matrix *, const Matrix *);
s128 simd_Vector_make(f32, f32, f32, f32);
}

static inline Matrix Translate(s128 t)
{
    Matrix m;
    Vec w;
    w = __builtin_mips5900_vmove(7, F(t), w);
    w = __builtin_mips5900_vmove(8, unit, w);
    Pair zero = (Pair)(__int128_t)0;
    s128 r3 = (s128)__builtin_mips5900_pcpyud(zero, (Pair)__builtin_mips5900_prot3w((Words)unit));
    s128 r1 = (s128)__builtin_mips5900_pcpyud((Pair)r3, zero);
    s128 r0 = m2c_ee_prot3w(r1);
    s128 r2 = m2c_ee_prot3w(r0);
    m.w = Q(w);
    m.x = r0;
    m.y = r1;
    m.z = r2;
    return Matrix(m);
}

static inline Matrix RotY(f32 a)
{
    Matrix m;
    f32 s = fastSin(a);
    f32 c = fastCos(a);
    s128 r0 = MakeVec4(c, 0.0f, -s, 0.0f), r1 = simd_Vector_make(0.0f, 1.0f, 0.0f, 0.0f),
         r2 = simd_Vector_make(s, 0.0f, c, 0.0f), r3 = simd_Vector_make(0.0f, 0.0f, 0.0f, 1.0f);
    m.x = r0;
    m.y = r1;
    m.z = r2;
    m.w = r3;
    return Matrix(m);
}

static inline Matrix operator*(const Matrix &a, const Matrix &b)
{
    Matrix r;
    Matrix_multiply(&r, &a, &b);
    return r;
}

static inline s128 Transform(const Matrix &m, s128 v)
{
    Vec p = F(v);
    Vec a = __builtin_mips5900_vmulbc(15, F(m.x), p, 1, p);
    a = __builtin_mips5900_vmaddbc(15, a, F(m.y), p, 2, a);
    a = __builtin_mips5900_vmaddbc(15, a, F(m.z), p, 4, a);
    return Q(__builtin_mips5900_vmaddbc(15, a, F(m.w), p, 8, a));
}

static inline void SetForward(Matrix &m, s128 forward)
{
    m.x = MakeVec4(-GetZ(forward), 0.0f, GetX(forward), 0.0f);
    m.z = forward;
}

/* Draws the camera's eye and focus, their goals, and the ranges around the focus. */
extern "C" void PlayerCamera_drawTraces(Camera *self)
{
    if (!debugCamera_showsTraces())
        return;

    s128 focusGoal = Q(Add(F(SetY(self->focusGoal, self->focusGoalY)), F(SetY(self->focusOffset, self->focusOffsetY))));
    s128 focus = Q(Add(F(SetY(self->focus, self->focusY)), F(SetY(self->focusOffset, self->focusOffsetY))));
    s128 eyeGoal = Q(Add(F(SetY(self->eyeGoal, self->eyeGoalY)), F(SetY(self->eyeOffset, self->eyeOffsetY))));
    s128 eye = Q(Add(F(SetY(self->eye, self->eyeY)), F(SetY(self->eyeOffset, self->eyeOffsetY))));

    DbgDraw_addSphere(&GetD_0072C6E0(), focusGoal, MakeVec4(0.9f, 0.7f, 0.2f, 0.9f), 0, 2.0f);
    DbgDraw_addSphere(&GetD_0072C6E0(), focus, MakeVec4(0.9f, 0.2f, 0.3f, 0.9f), 0, 2.0f);
    if (cameras_getCurrent() == playerCamera_find())
        return;

    DbgDraw_addSphere(&GetD_0072C6E0(), eyeGoal, MakeVec4(0.3f, 0.6f, 0.9f, 0.7f), 0, 1.0f);
    s128 eyeColor;
    if (self->blend < 1.0f)
        eyeColor = MakeVec4(1.0f, 0.0f, 0.0f, 0.9f);
    else
        eyeColor = MakeVec4(0.2f, 1.0f, 0.5f, 0.9f);
    DbgDraw_addSphere(&GetD_0072C6E0(), eye, eyeColor, 0, 1.0f);
    s128 lineColor = MakeVec4(0.2f, 0.2f, 0.2f, 1.0f);
    DbgDraw_addLine(&GetD_0072C6E0(), eye, lineColor, focus, lineColor);

    s128 forward = Q(Normalize(Sub(F(focus), F(eye))));
    f32 distance = Length(Sub(F(focus), F(eyeGoal)));
    Matrix aim = Translate(focus);
    SetForward(aim, forward);

    s128 ringColor = MakeVec4(0.3f, 0.5f, 1.0f, 1.0f);
    s128 facingColor = MakeVec4(1.0f, 0.7f, 0.2f, 1.0f);
    {
        Matrix body = Translate(focus);
        s128 facing = self->target->facing();
        SetForward(body, facing);
        s128 end = Transform(body, MakeVec4(0.0f, 0.0f, distance, 1.0f));
        DbgDraw_addLine(&GetD_0072C6E0(), focus, facingColor, end, facingColor);
    }

    Vec4 ring[18];
    s32 i;
    for (i = 0; i < 16; i++)
        ring[i].q = Transform(aim * RotY(i * 0.3926991f), MakeVec4(distance, 0.0f, 0.0f, 1.0f));
    ring[16] = ring[0];
    ring[17] = ring[8];
    for (i = 0; i < 16; i++) {
        const Vec4 *point = &ring[i];
        s128 to = point[1].q;
        s128 from = point[0].q;
        DbgDraw_addLine(&GetD_0072C6E0(), from, ringColor, to, ringColor);
    }

    f32 front = self->frontRange * 0.017453290f;
    f32 back = self->backRange * 0.017453290f;
    f32 rear = back + 3.1415923f;
    f32 rest = 3.1415923f - back;
    Angles angles;
    {
        Angles limits = {front, -front, rear, rest};
        angles = limits;
    }
    /* matching device: hold the angle cursor in s4. */
    register const f32 *angle asm("s4") = &angles.x;
    for (i = 0; i < 4; i++) {
        s128 end = Transform(aim * RotY(*angle++ + -1.5707961f), MakeVec4(distance, 0.0f, 0.0f, 1.0f));
        DbgDraw_addLine(&GetD_0072C6E0(), focus, ringColor, end, ringColor);
    }
}

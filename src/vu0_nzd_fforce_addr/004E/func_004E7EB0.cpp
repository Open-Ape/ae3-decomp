/* matching device: -mvu0-use-vf1-vf31 enables the VU0 vector builtins, -fforce-addr keeps the addresses of the table
   entries in one register and -mno-check-zero-division leaves out the check on the remainder. */
// func_004E7EB0: breaks an object into the pieces of a formation. Picks the quarter turn from the line between two
// points (0020BC24 and 0020BC18), places each piece from a table (one table for pairs, one for up to eight pieces), and
// gives it a velocity, a spin and a life time. Field names are inferred from their use.
#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

/* matching device: vf0 is the constant vector (0, 0, 0, 1). */
register v4sf vz asm("vf0");

static inline u128 Q(v4sf a) { return (u128)a; }
static inline u128 Q(v4si a) { return (u128)a; }
static inline v4sf F(u128 a) { return (v4sf)a; }

static inline u128 Vec(f32 x, f32 y, f32 z, f32 w)
{
    u128 xy;
    u128 zw;
    /* matching device: each inner pack takes the low words of two scalar inputs. */
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return Q(__builtin_mips5900_ppacw((v4si)zw, (v4si)xy));
}

static inline f32 GetX(u128 v)
{
    f32 f;
    /* matching device: read the low word as a float without conversion. */
    __asm__("sll %0,%1,0" : "=r"(f) : "r"(v));
    return f;
}

static inline u128 SetW(u128 v, f32 w)
{
    v4si t;
    /* matching device: join the new W with the original Z. */
    __asm__("ppacw %0,%1,%2" : "=r"(t) : "r"(w), "r"(v));
    return (u128)__builtin_mips5900_pcpyld((v2di)__builtin_mips5900_prot3w(t), (v2di)v);
}

static inline v4sf Add(v4sf a, v4sf b) { return __builtin_mips5900_vadd(15, a, b, a); }
static inline v4sf Sub(v4sf a, v4sf b) { return __builtin_mips5900_vsub(15, a, b, a); }
static inline v4sf Mul(v4sf a, f32 b) { return __builtin_mips5900_vmulf(15, a, b, a); }

/* matching device: the same operations without inline parameters. Copies of the spilled vectors would be moved out of the
   loop. */
#define ADD(a, b) __builtin_mips5900_vadd(15, a, b, a)
#define SUB(a, b) __builtin_mips5900_vsub(15, a, b, a)
#define MUL(a, b) __builtin_mips5900_vmulf(15, a, b, a)

static inline v4sf Cross(v4sf a, v4sf b)
{
    return __builtin_mips5900_vopmsub(__builtin_mips5900_vopmula(a, b), b, a);
}

static inline v4sf Normalized(v4sf v)
{
    v4sf d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(vz, 8, d, 1));
    d = __builtin_mips5900_vmulf(15, v, inv, d);
    return d;
}

static inline f32 Dot(const u128 &a, const u128 &b)
{
    v4sf d;
    d = __builtin_mips5900_vmul(15, F(a), F(b), d);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    return GetX(Q(d));
}

static inline f32 Length(u128 v) { return __builtin_sqrtf(Dot(v, v)); }

struct Matrix;
extern "C" {
void func_00441F40(Matrix *);
Matrix *func_00441F70(Matrix *, const Matrix *, const Matrix *);
}

struct Matrix {
    u128 x, y, z, w;
    Matrix() { func_00441F40(this); }
};

struct Name { u128 a, b; };

struct Vec4 {
    u128 q;
    Vec4(f32 x, f32 y, f32 z, f32 w) { q = Vec(x, y, z, w); }
};

/* One place of a formation. */
struct Place {
    Vec4 position;
    Vec4 rotation;
    s32 name;
    f32 power, spin;
};

struct Group {
    s32 kind;
    s32 pad4;
    const char **names;
    f32 size;
    Matrix matrix;
};

struct Part {
    Matrix matrix;
    u128 velocity;
    u128 axis;
    s32 handle;
    f32 delay, life;
    s32 time;
    f32 spin;
    u8 pad74[0xC];
};

struct Owner {
    u8 pad[0x58];
    s32 count;
    Part *parts;
    s32 scene;
    u8 pad64[0xC];
    u128 position;
};

extern "C" {
extern u8 D_00698E48[];
u128 func_0020BC18();
u128 func_0020BC24();
void *func_00253074();
s32 func_00253260(void *, const Name *);
s32 func_0027F8CC(s32, const Name *, const Matrix *, s32);
void func_0035AB88(Name *, const char *);
Matrix *func_00359E74(Matrix *, u128);
f32 func_0036DA14(f32);
f32 func_0036DBF4(f32);
f32 func_0036F548(void *, f32, f32);
u128 func_0044BD3C(f32, f32, f32, f32);
f32 func_0044C39C(u128);
f32 func_0044C3A8(u128);
f32 func_0044C3B8(u128);
u128 func_0044C3C8(u128, f32);
u128 func_0044C3DC(u128, u128);
f32 func_004748AC(u128, u128);
}

static inline Matrix operator*(const Matrix &a, const Matrix &b)
{
    Matrix r;
    func_00441F70(&r, &a, &b);
    return r;
}

static inline v4sf Transform(const Matrix &m, v4sf v)
{
    v4sf t = v;
    t = __builtin_mips5900_vmulbc(15, F(m.x), v, 1, t);
    t = __builtin_mips5900_vmaddbc(15, t, F(m.y), v, 2, t);
    t = __builtin_mips5900_vmaddbc(15, t, F(m.z), v, 4, t);
    return __builtin_mips5900_vmaddbc(15, t, F(m.w), v, 8, t);
}

static inline Matrix RotateX(f32 angle)
{
    Matrix m;
    f32 s = func_0036DA14(angle);
    f32 c = func_0036DBF4(angle);
    u128 x = Vec(1.0f, 0.0f, 0.0f, 0.0f);
    u128 y = func_0044BD3C(0.0f, c, s, 0.0f);
    u128 z = func_0044BD3C(0.0f, -s, c, 0.0f);
    u128 w = func_0044BD3C(0.0f, 0.0f, 0.0f, 1.0f);
    m.x = x;
    m.y = y;
    m.z = z;
    m.w = w;
    return Matrix(m);
}

static inline Matrix RotateY(f32 angle)
{
    Matrix m;
    f32 s = func_0036DA14(angle);
    f32 c = func_0036DBF4(angle);
    u128 x = Vec(c, 0.0f, -s, 0.0f);
    u128 y = func_0044BD3C(0.0f, 1.0f, 0.0f, 0.0f);
    u128 z = func_0044BD3C(s, 0.0f, c, 0.0f);
    u128 w = func_0044BD3C(0.0f, 0.0f, 0.0f, 1.0f);
    m.x = x;
    m.y = y;
    m.z = z;
    m.w = w;
    return Matrix(m);
}

static inline s32 Min(s32 a, s32 b)
{
    s32 r;
    /* matching device: pminw and the low word of its result have no C form. */
    __asm__("pminw %0,%1,%2" : "=r"(r) : "r"(a), "r"(b));
    __asm__("sll %0,%1,0" : "=r"(r) : "r"(r));
    return r;
}

/* matching device: keep the comparison as a number for the table index. */
static inline s32 Later(s32 i) { return i > 0; }

static inline u128 AxisAngle(u128 axis, f32 angle)
{
    f32 half = angle * 0.5f;
    f32 s = func_0036DA14(half);
    v4sf v = F(axis);
    u128 scaled = Q(__builtin_mips5900_vmulf(15, v, s, v));
    return func_0044C3C8(scaled, func_0036DBF4(half));
}

static inline u128 Euler(u128 angles)
{
    u128 x = AxisAngle(func_0044BD3C(1.0f, 0.0f, 0.0f, 0.0f), func_0044C39C(angles));
    u128 y = AxisAngle(func_0044BD3C(0.0f, 1.0f, 0.0f, 0.0f), func_0044C3A8(angles));
    u128 z = AxisAngle(func_0044BD3C(0.0f, 0.0f, 1.0f, 0.0f), func_0044C3B8(angles));
    return func_0044C3DC(func_0044C3DC(z, y), x);
}

static inline Matrix Rotation(u128 q)
{
    Matrix m;
    return Matrix(*func_00359E74(&m, q));
}

/* matching device: give the guard byte of each static table its address name. */
asm("D_0072D3E0 = _ZGVZ13func_004E7EB0E6circle");
asm("D_0072D3E8 = _ZGVZ13func_004E7EB0E4pair");

extern "C" void func_004E7EB0(Owner *p, Group *group, u128 center, u128 force)
{
    /* matching device: the labels give the tables their address names. */
    static const Place circle[8] asm("D_00772400") = {
        { Vec4(0.0f, 0.0f, 0.5f, 1.0f), Vec4(-1.0f, 0.0f, 0.0f, 0.0f), 0, 1.0f, 1.5f },
        { Vec4(0.0f, 0.5f, 0.0f, 1.0f), Vec4(0.0f, 0.0f, 0.0f, 0.0f), 0, 1.0f, 1.5f },
        { Vec4(0.5f, 0.0f, 0.0f, 1.0f), Vec4(-1.0f, 1.0f, 0.0f, 0.0f), 0, 1.0f, 1.5f },
        { Vec4(0.0f, 0.5f, 0.5f, 1.0f), Vec4(0.0f, 1.0f, 0.0f, 0.0f), 1, 1.0f, 1.0f },
        { Vec4(0.5f, 0.5f, 0.0f, 1.0f), Vec4(0.0f, 0.0f, 0.0f, 0.0f), 1, 1.0f, 1.0f },
        { Vec4(-0.5f, 0.0f, 0.5f, 1.0f), Vec4(-1.0f, 0.0f, 0.0f, 0.0f), 1, 1.0f, 1.5f },
        { Vec4(0.5f, 0.0f, 0.5f, 1.0f), Vec4(-1.0f, 0.0f, 0.0f, 0.0f), 1, 1.0f, 1.5f },
        { Vec4(0.5f, 0.0f, -0.5f, 1.0f), Vec4(-1.0f, 0.0f, 0.0f, 0.0f), 1, 1.0f, 1.5f },
    };
    static const Place pair[2] asm("D_007723A0") = {
        { Vec4(0.0f, 0.5f, 0.0f, 1.0f), Vec4(0.0f, 0.0f, 0.0f, 0.0f), 0, 1.0f, 1.5f },
        { Vec4(0.0f, 0.0f, 0.25f, 1.0f), Vec4(1.0f, 0.0f, 0.0f, 0.0f), 1, 1.5f, 3.0f },
    };

    f32 radius = Length(Q(Add(Add(F(group->matrix.x), F(group->matrix.y)), F(group->matrix.z)))) * group->size * 0.5773502f;
    Matrix turn;
    f32 best = 1.0f, bestAngle = 0.0f;
    u128 from = func_0020BC24();
    u128 to = func_0020BC18();
    u128 facing = Q(Sub(F(from), F(to)));
    for (s32 i = 0; i < 4; ++i) {
        f32 angle = i * 1.5707961f;
        turn = RotateY(angle);
        u128 corner = Q(Transform(turn, Mul(Add(F(group->matrix.z), F(group->matrix.x)), radius)));
        f32 d = Dot(facing, corner);
        if (d < best) {
            bestAngle = angle;
            best = d;
        }
    }
    s32 swaps = 0;
    turn = RotateY(bestAngle);

    for (s32 i = 0; i < p->count; ++i) {
        const Place *place;
        if (group->kind == 1)
            place = &pair[Later(i)];
        else
            place = &circle[Min(i, 7)];
        s32 index = place->name;
        const char *text = group->names[index];
        Part *part = &p->parts[i];
        if (!text) {
            part->handle = 0;
            continue;
        }
        Matrix frame = group->matrix * turn;
        frame.w = Q(vz);
        u128 position = place->position.q;
        Matrix rotation = Rotation(Euler(Q(Mul(F(place->rotation.q), 1.5707961f))));
        /* matching device: set before the test, so that the constant is moved out of the loop. */
        s32 period = 3;
        if (group->kind == 1 && i != 0) {
            f32 yaw = func_0036F548(D_00698E48, -0.26179934f, 1.8325955f);
            f32 pitch = func_0036F548(D_00698E48, -1.3962632f, 0.6981316f);
            frame = frame * RotateY(yaw) * RotateX(pitch);
            const char *other = group->names[index + 1];
            if (other) {
                ++swaps;
                if (swaps % period == 2)
                    text = other;
            }
        }
        u128 up = Q(Mul(F(frame.y), group->size * 0.5f));
        Matrix world = frame * rotation;
        world.w = SetW(Q(Add(Add(Transform(frame, Mul(F(position), group->size)), F(up)), F(p->position))), 1.0f);
        part->matrix = world;
        Name name;
        func_0035AB88(&name, text);
        if (func_00253260(func_00253074(), &name) < 0) {
            part->handle = 0;
            continue;
        }
        part->handle = func_0027F8CC(p->scene, &name, &world, 0);
        f32 sum = 0.0f;
        u128 side = Q(Mul(F(world.z), group->size));
        u128 at = world.w;
        f32 strength = Length(force);
        f32 range = radius * strength * 0.5f;
        s32 s = -1;
        for (s32 k = 0; k < 2; ++k) {
            f32 sign = s;
            v4sf o = MUL((v4sf)side, sign);
            o = MUL(o, 0.5f);
            o = ADD((v4sf)at, o);
            u128 delta = Q(SUB(o, (v4sf)center));
            f32 distance = __builtin_sqrtf(func_004748AC(delta, delta));
            if (distance < range)
                sum += sign * (1.0f - distance / range);
            s += 2;
        }
        sum *= func_0036F548(D_00698E48, 1.0f, strength);
        part->time = 0;
        part->spin = (sum * 15.707961f + func_0036F548(D_00698E48, -3.1415923f, 3.1415923f)) * place->spin;
        v4sf away = Normalized(SUB((v4sf)center, (v4sf)at));
        part->axis = SetW(Q(Normalized(Cross(away, F(force)))), 0.0f);
        v4sf lift = F(Vec(0.0f, func_0036F548(D_00698E48, 150.0f, 400.0f), 0.0f, 0.0f));
        part->velocity = Q(Mul(Mul(Add(Add(Mul(away, -90.0f), Mul(F(force), 60.0f)), lift), sum + 0.2f), place->power));
        part->delay = func_0036F548(D_00698E48, 0.0f, 0.06f);
        part->life = func_0036F548(D_00698E48, 0.5f, 0.75f);
    }
}

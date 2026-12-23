#include "game/entity/boss_bossBase.h"
#include "m2c_ee_packed.h"

/* matching device: -mvu0-use-vf1-vf31 enables VU0 arithmetic. */
typedef float Vec __attribute__((vector_size(16)));
/* matching device: the constant W lane supplies one to the reciprocal square root. */
register Vec unit asm("vf0");

static inline s128 &Bits(simd::Vector &v) { return *(s128 *)&v; }

struct Point;
struct Lane {
    Point *const p;
    const s32 index;
    Lane(Point *p, s32 i) : p(p), index(i) {}
    operator f32() const;
};
struct Point {
    s128 q;
    Lane operator[](s32 i) { return Lane(this, i); }
};

inline Lane::operator f32() const
{
    s128 t;
    /* matching device: keep the shift latency before extracting a lane. */
    asm("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(t) : "r"(index * 4), "r"(p->q));
    f32 f;
    /* matching device: read the low word as a scalar. */
    asm("sll %0,%1,0" : "=r"(f) : "r"(t));
    return f;
}

struct Direction { s128 v; };
struct Name { s128 lo, hi; };
struct Matrix { s128 row[4]; };


/* Names are inferred from the way the launch states use the fields. */
struct Actor : boss_bossBase {
    u8 gap124[0x1CC];
    s32 mode;
    u8 gap2F4[0x2C];
    f32 lifetime;
    u8 gap324[0x28];
    s32 duration;
    u8 gap350[0x1150];
    u8 effect[0x18D0];
    u8 part[4];

    Actor();
};

struct boss_MissileLauncher : boss_bossBase {
    s32 count;
    f32 lifetime, time;
    Actor *owner;

    boss_MissileLauncher();
};

extern "C" {

extern u8 D_00698E48[];
extern const u8 boss_MissileLauncher_vtable[];
extern s8 D_0072C720, D_0072C748;
extern f32 D_0072C710, D_0072C714, D_0072C718, D_0072C71C;
extern Direction D_007714D0, D_007714E0;
void boss_bossBase_construct_base(void *, const Name &, s128, s32);
void func_001043E8(Actor *, s32, s32);
void func_00104434(Actor *, s32);
void func_00104470(Actor *, s32);
f32 func_001044B8(Actor *, s32);
s32 func_001058DC(const char *);
s32 func_00105B30(const s32 *, s32);
Matrix *func_0010647C(Matrix *, s128);
s128 func_00108830();
void func_0010A73C(void *, s32);
void func_0010A744(void *, s32);
void func_0010CD14(void *);
void func_0010CD9C(void *);
boss_MissileLauncher *entities_find_0020B130(const Name &);
Name Octaword_fromText(const char *);
s32 func_0036F508(void *, s32, s32);
f32 fastSin(f32);
f32 fastCos(f32);
void func_00441F40(Matrix *);
void func_00441F70(Matrix *, const Matrix *, const Matrix *);
s128 func_0044BD3C(f32, f32, f32, f32);
s32 func_0047C514(Actor *);
}

/* matching device: pack the low pair before the high pair. */
static inline s128 Pack(f32 x, f32 y, f32 z, f32 w)
{
    s128 xy = m2c_ee_ppacw_bits(y, x);
    s128 zw = m2c_ee_ppacw_bits(w, z);
    return m2c_ee_ppacw(zw, xy);
}

static inline s128 Splat(f32 f)
{
    s128 pair = m2c_ee_ppacw_bits(f, f);
    return m2c_ee_ppacw(pair, pair);
}

static inline s128 SetY(s128 v, f32 y)
{
    s128 lo;
    /* matching device: interleave the new Y word with the original X. */
    asm("pextlw %0,%1,%2" : "=r"(lo) : "r"(y), "r"(v));
    return m2c_ee_pcpyld(m2c_ee_pcpyud(v, v), lo);
}

static inline s128 Q(Vec v) { return (s128)v; }
static inline Vec Scale(Vec v, f32 f) { return __builtin_mips5900_vmulf(15, v, f, v); }
static inline Vec Add(Vec a, Vec b) { return __builtin_mips5900_vadd(15, a, b, a); }
static inline Vec Sub(Vec a, Vec b) { return __builtin_mips5900_vsub(15, a, b, a); }

static inline Vec Squares(Vec v)
{
    Vec d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    return __builtin_mips5900_vaddbc(15, d, d, 4, d);
}

static inline Vec Direct(Vec v)
{
    Vec d = Squares(v);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, d, 1));
    d = __builtin_mips5900_vmulf(15, v, inv, d);
    return d;
}

static inline Vec AddB(Vec a, Vec b) { return __builtin_mips5900_vadd(15, a, b, b); }
static inline Vec Normalize(Vec v)
{
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, Squares(v), 1));
    return __builtin_mips5900_vmulf(15, v, inv, v);
}

static inline f32 Length(Vec v)
{
    f32 f;
    /* matching device: read the low word as a scalar. */
    asm("sll %0,%1,0" : "=r"(f) : "r"(Squares(v)));
    return __builtin_sqrtf(f);
}

static inline Vec Transform(const Matrix &m, Vec v)
{
    Vec t, o;
    t = __builtin_mips5900_vmulbc(15, (Vec)m.row[0], v, 1, t);
    t = __builtin_mips5900_vmaddbc(15, t, (Vec)m.row[1], v, 2, t);
    t = __builtin_mips5900_vmaddbc(15, t, (Vec)m.row[2], v, 4, t);
    o = __builtin_mips5900_vmaddbc(15, t, (Vec)m.row[3], v, 8, o);
    return o;
}

static inline void Rotation(Matrix &result, f32 angle)
{
    Matrix m;
    func_00441F40(&m);
    f32 s = fastSin(angle);
    f32 c = fastCos(angle);
    s128 x = Pack(c, 0.0f, -s, 0.0f);
    s128 y = func_0044BD3C(0.0f, 1.0f, 0.0f, 0.0f);
    s128 z = func_0044BD3C(s, 0.0f, c, 0.0f);
    s128 w = func_0044BD3C(0.0f, 0.0f, 0.0f, 1.0f);
    m.row[0] = x;
    m.row[1] = y;
    m.row[2] = z;
    m.row[3] = w;
    result = m;
}

static inline boss_MissileLauncher *Find(const char *n) { return entities_find_0020B130(Octaword_fromText(n)); }
static inline bool Behind(Point &place)
{
    f32 z = place[2];
    Point player;
    player.q = func_00108830();
    return z > player[2];
}

static inline void Launch(Actor *p, s32 count)
{

    boss_MissileLauncher *missile = (boss_MissileLauncher *)operator new(sizeof(boss_MissileLauncher));
    s128 position = Bits(p->origin);
    f32 lifetime = p->lifetime;
    s128 none = func_0044BD3C(0.0f, 0.0f, 0.0f, 0.0f);
    boss_bossBase_construct_base(missile, Octaword_fromText("MissileLauncher"), none, 6);
    missile->time = 0.0f;
    *(const void **)missile = boss_MissileLauncher_vtable;
    Bits(missile->origin) = position;
    missile->count = count;
    missile->lifetime = lifetime;
    missile->owner = p;
}

extern "C" void func_00479104(Actor *p)
{
    const s32 chances[8] = { 20, 40, 30, 10, 5, 10, 30, 40 };
    /* Two function-local statics with empty constructors. */
    s8 &first = D_0072C720;
    if (!first)
        first = 1;
    if (!D_0072C748)
        D_0072C748 = 1;
    s32 state = -1;
    if (!p->awaitsMotion && !(p->stepDelay > 0.0f))
        state = p->step;
    switch (state) {
    case 0:
        D_0072C714 = 0.0f;
        func_00104470(p, 1);
        func_0010A73C(p->part, 1);
        func_0010A744(p->part, 1);
        D_007714D0.v = Splat(0.0f);
        func_0010CD14(p->effect);
        Launch(p, func_001058DC("MISSILE") + 1);
    case 1: {
        p->mode = 2;
        s32 choice = func_00105B30(chances, 8);
        D_0072C718 = D_0072C710 = ((f32)func_0036F508(D_00698E48, 0, 4) + 1.0f) * 0.5f;
        Direction &aim = D_007714E0;
        Matrix both;
        Matrix turn;
        Rotation(turn, (f32)choice * 0.7853981853f);
        {
            Matrix look;
            func_0010647C(&look, Q(Normalize((Vec)SetY(Bits(p->direction), 0.0f))));
            func_00441F40(&both);
            func_00441F70(&both, &turn, &look);
        }
        Point &place = *(Point *)&p->origin;
        Vec ahead = Transform(both, (Vec)Pack(0.0f, 0.0f, 1.0f, 1.0f));
        D_0072C71C = 120.0f;
        aim.v = Q(ahead);
        Vec flat = (Vec)SetY(place.q, 0.0f);
        if (Length(flat) > 100.0f) {
            Vec away = __builtin_mips5900_vsub(15, unit, unit, unit);
            away = __builtin_mips5900_vsub(15, away, flat, away);
            Vec back = __builtin_mips5900_vmul(15, away, away, away);
            back = __builtin_mips5900_vaddbc(11, back, back, 2, back);
            back = __builtin_mips5900_vaddbc(15, back, back, 4, back);
            f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, back, 1));
            back = __builtin_mips5900_vmulf(15, away, inv, back);
            aim.v = Q(Normalize(Add(ahead, back)));
        }
        if (place[2] > 50.0f)
            D_007714E0.v = Q(Normalize(Add((Vec)D_007714E0.v, (Vec)Pack(0.0f, 0.0f, -1.0f, 0.0f))));
        if (Behind(place))
            D_007714E0.v = Q(Normalize(Add((Vec)D_007714E0.v, (Vec)Pack(0.0f, 0.0f, -1.0f, 0.0f))));
        func_00104470(p, 1);
    }
    case 2: {
        f32 part = func_001044B8(p, 1) / D_0072C710;
        f32 speed = D_0072C71C;
        Vec step = Add(Scale(Scale((Vec)D_007714E0.v, speed), part), (Vec)D_007714D0.v);
        s128 position = Q(Add((Vec)Bits(p->origin), Scale(step, p->frameTime)));
        Bits(p->origin) = position;
        boss_MissileLauncher *missile = Find("MissileLauncher");
        if (missile)
            Bits(missile->origin) = position;
        D_007714D0.v = Q(Scale((Vec)D_007714D0.v, 0.9f));
        if (func_001044B8(p, 1) > D_0072C710) {
            speed = D_0072C71C;
            D_007714D0.v = Q(Add(Scale((Vec)D_007714E0.v, speed), (Vec)D_007714D0.v));
            D_0072C714 += 1.0f;
            if (D_0072C714 < (f32)p->duration) {
                func_00104434(p, 1);
            } else {
                func_0010CD9C(p->effect);
                func_001043E8(p, func_0047C514(p), 1);
            }
        }
        break;
    }
    }
}

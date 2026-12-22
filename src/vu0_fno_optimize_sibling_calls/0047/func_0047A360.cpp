/* matching device: -mvu0-use-vf1-vf31 enables the vector motion.
   -fno-optimize-sibling-calls keeps the state changes on the common exit. */
#include "common.h"
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
typedef long long Pair __attribute__((vector_size(16)));
/* matching device: vf0.w supplies one for the reciprocal square root. */
register Vec unit asm("vf0");

/* matching device: pack each pair of scalar words before combining the halves. */
static inline s128 Pack(f32 x, f32 y, f32 z, f32 w)
{
    Words xy, zw;
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (s128)__builtin_mips5900_ppacw(zw, xy);
}

extern "C" s128 func_0044BD80(s128, s32, f32);

struct Point;

/* The selector keeps the vector address and its lane number on the stack. */
struct Lane {
    Point *const p;
    const s32 index;
    Lane(Point *p, s32 i) : p(p), index(i) {}
    inline operator f32() const;
    inline s128 operator=(f32 value) const;
};

struct Point {
    s128 q;
    Lane operator[](s32 i) { return Lane(this, i); }
};

inline Lane::operator f32() const
{
    s128 shifted;
    f32 value;
    /* matching device: shift the requested word down after the three EE delay slots. */
    asm("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(shifted) : "r"(index * 4), "r"(p->q));
    /* matching device: read the low word as a scalar. */
    asm("sll %0,%1,0" : "=r"(value) : "r"(shifted));
    return value;
}

inline s128 Lane::operator=(f32 value) const { return p->q = func_0044BD80(p->q, index, value); }

static inline f32 getY(s128 v)
{
    f32 y;
    Words turned = __builtin_mips5900_prot3w((Words)v);
    /* matching device: read the low word as a scalar. */
    asm("sll %0,%1,0" : "=r"(y) : "r"(turned));
    return y;
}

static inline s128 setY(s128 v, f32 y)
{
    Pair xy;
    /* matching device: replace the Y lane while keeping X, Z and W. */
    asm("pextlw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(v));
    Pair zw = __builtin_mips5900_pcpyud((Pair)v, (Pair)v);
    return (s128)__builtin_mips5900_pcpyld(zw, xy);
}

/* The compiler converts between the two 128-bit modes only through a variable. */
static inline s128 bits(Vec v) { return (s128)v; }

static inline Vec add(Vec a, Vec b) { return __builtin_mips5900_vadd(15, a, b, a); }
static inline Vec sub(Vec a, Vec b) { return __builtin_mips5900_vsub(15, a, b, a); }
static inline Vec scale(Vec v, f32 f) { return __builtin_mips5900_vmulf(15, v, f, v); }

static inline Vec normalized(Vec v)
{
    Vec d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, d, 1));
    return __builtin_mips5900_vmulf(15, v, inv, v);
}

static inline Vec direct(Vec v)
{
    Vec d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    d = __builtin_mips5900_vmulf(15, v, __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, d, 1)), d);
    return d;
}

struct Name { char chars[32]; };

struct Hit {
    s128 point, normal;
    s32 word20, word24, word28;
    u8 found;
};

struct Effect {
    s128 direction, position;
    f32 strength;
    s128 kind;
    s64 serial;
};

/* Layout inferred from the state dispatch, the dash motion and the part calls. */
struct Actor {
    u8 pad00[0x60];
    s32 step;
    u8 pad64[8];
    f32 timer;
    u8 pad70[8];
    u8 disabled;
    u8 pad79[0x67];
    void *model;
    u8 padE4[0xC];
    Point position;
    s128 direction;
    u8 pad110[0x10];
    f32 dt;
    u8 pad124[0xC];
    void *shadow;
    u8 pad134[0x80];
    f32 speed;
    u8 pad1B8[8];
    s128 velocity;
    u8 pad1D0[0x120];
    s32 phase;
    u8 pad2F4[0x10];
    f32 floor;
    u8 pad308[0x20];
    f32 dashSpeed, turnRate, dashTime, friction, homing;
    u8 pad33C[0x18];
    s32 dashCount;
    u8 pad358[0x1CF8];
    s128 origin;
    f32 elapsed;

    u8 *at(s32 offset) { return (u8 *)this + offset; }

    s32 activeStep() const
    {
        s32 value = -1;
        if (!disabled && !(timer > 0.0f))
            value = step;
        return value;
    }
};

extern "C" {
extern s8 D_0072C738;
extern Point D_007714C0;
extern s32 D_0072C72C;
extern s64 D_006A2F28;
extern f32 D_006310BC;
extern const char D_006BFA08[], D_006BF9E0[], D_006C0830[];
void func_0010EFE0(void *, const char *);
void func_0010CD14(void *);
void func_0010CD64(void *, f32);
void func_0035AB88(Name *, const char *);
Actor *func_0020B130(const Name *);
void func_001043E8(Actor *, s32, s32);
void func_00104434(Actor *, s32);
void func_00104470(Actor *, s32);
f32 func_001044B8(Actor *, s32);
void *func_0047E678(void *);
s128 func_001063BC(s128);
s128 func_0010670C(s128, s128, f32);
s32 func_0010E7F0(void *, s32);
f32 func_00107000(s128, s128);
void func_0029023C(Hit *, s128, s128, void *, s32, s32);
s128 func_00108830();
void func_00108CD8(void *, s128, s128, Actor *, f32, Effect);
s32 func_0047C514(Actor *);
}

static inline s128 vertical(f32 y)
{
    s128 zw = m2c_ee_ppacw_bits(0.0f, 0.0f);
    s128 xy = m2c_ee_ppacw_bits(y, 0.0f);
    return m2c_ee_ppacw(zw, xy);
}

static inline bool below(f32 a, f32 b) { return a < b; }

static inline Actor *findActor(const char *text)
{
    Name unused, name;
    func_0035AB88(&name, text);
    return func_0020B130(&name);
}

static inline void stopShadow()
{
    Actor *a = findActor(D_006C0830);
    if (a)
        func_001043E8(a, 2, 1);
}

static inline s64 nextSerial() { return D_006A2F28++; }

static inline void play(Actor *p, const char *name)
{
    func_0010EFE0(p->model, name);
    func_0010EFE0(p->shadow, name);
}

extern "C" void func_0047A360(Actor *p)
{
    f32 dashSpeed = p->dashSpeed;
    /* The guard of the function's static direction, which needs no initialization. */
    if (!D_0072C738)
        D_0072C738 = 1;
    switch (p->activeStep()) {
    case 0: {
        p->phase = 0;
        p->velocity = vertical(0.0f);
        play(p, D_006BFA08);
        func_0010CD14(p->at(0xDA0));
        p->speed = dashSpeed;
        D_0072C72C = 0;
        Actor *a = findActor(D_006C0830);
        if (a)
            func_001043E8(a, 1, 1);
        else
            func_0047E678(::operator new(0x230));
        func_0010CD14(p->at(0x1EA0));
        func_00104470(p, 1);
        break;
    }
    case 1:
        p->direction = func_0010670C(p->direction, func_001063BC(p->position.q), p->turnRate);
        if (func_0010E7F0(p->model, 0)) {
            func_00104470(p, 1);
            func_0010CD14(p->at(0xE20));
            func_0010CD14(p->at(0x18A0));
        }
        break;
    case 2: {
        p->position.q = bits(add((Vec)p->position.q, scale(scale((Vec)p->direction, p->speed), p->dt)));
        bool low = below(p->position[1], p->floor);
        if (low) {
            p->position[1] = p->position[1] + (p->floor - p->position[1]) * p->dt;
            p->direction = bits(normalized((Vec)setY(p->direction, getY(p->direction) * 0.5f)));
        }
        if (func_00107000(p->direction, func_001063BC(p->position.q)) < 0.2f)
            func_00104470(p, 1);
        Vec start = add((Vec)p->position.q, (Vec)vertical(5.0f));
        Hit hit;
        func_0029023C(&hit, (s128)start, bits(add(start, scale((Vec)p->direction, 30.0f))), p, 0, 0);
        if (hit.found)
            func_00104470(p, 1);
        if (func_001044B8(p, 1) >= p->dashTime)
            func_00104470(p, 1);
        Vec aim = (Vec)func_001063BC(p->position.q);
        Vec dir = (Vec)p->direction;
        Vec turned = add(scale(scale(sub(aim, dir), p->homing), p->dt), dir);
        p->direction = (s128)turned;
        p->direction = bits(normalized(turned));
        Vec goal = add((Vec)func_00108830(), (Vec)vertical(15.0f));
        Vec want = direct(sub(goal, (Vec)p->position.q));
        Vec last = (Vec)p->direction;
        p->direction = bits(add(scale(scale(sub(want, last), p->homing), p->dt), last));
        D_007714C0.q = p->direction;
        Effect effect;
#ifdef VERSION_SCPS_15096
        effect.direction = 0;
#else
        /* matching device: read the heading once through an integer register. */
        register s128 heading asm("t7") = p->direction;
        effect.direction = heading;
#endif
        s128 none = 0;
        effect.position = none;
        effect.strength = 20.0f;
        effect.kind = none;
        effect.serial = nextSerial();
        /* matching device: keep the start point in vf3 and the running sum in vf2. */
        register Vec from asm("vf3");
        register Vec v asm("vf2");
#ifdef VERSION_SCPS_15096
        Vec h = (Vec)p->direction;
        /* matching device: load the start point after the heading and keep vf2 for the sum. */
        asm("lqc2 %0,%2" : "=j"(from), "=j"(v) : "m"(p->position.q), "j"(h));
        /* matching device: scale into vf2 so vf1 is free for the upward offset. */
        asm("vmulx.xyzw %0,%1,%2x" : "+j"(v) : "j"(h), "j"(10.0f));
#else
        /* matching device: load the start point only after the heading has been read. */
        asm("lqc2 %0,%1" : "=j"(from) : "m"(p->position.q), "r"(heading));
        Vec h;
        /* matching device: reserve the sum's register from the heading transfer onwards. */
        asm("qmtc2 %2,%0" : "=j"(h), "=j"(v) : "r"(heading));
        /* matching device: scale after the heading has been stored in the effect. */
        asm("vmulx.xyzw %0,%1,%2x" : "+j"(v) : "j"(h), "j"(10.0f), "m"(effect.direction));
#endif
        v = __builtin_mips5900_vadd(15, from, v, v);
        Vec up = (Vec)vertical(10.0f);
        /* matching device: copy the sum before the upward offset is added. */
        asm("" : "=j"(from) : "0"(v));
        asm("vadd.xyzw %0,%0,%1" : "+j"(v) : "j"(up));
        func_00108CD8(p->at(0x24D0), (s128)from, (s128)v, p, 10.0f, effect);
        break;
    }
    case 3:
        p->position.q = bits(add((Vec)p->position.q, scale(scale((Vec)D_007714C0.q, p->speed), p->dt)));
        p->speed -= dashSpeed * p->friction * p->dt;
        p->direction = func_0010670C(p->direction, func_001063BC(p->position.q), p->turnRate);
        if (p->speed <= 0.0f) {
            p->speed = dashSpeed;
            func_00104470(p, 1);
        }
        break;
    case 4: {
        if (++D_0072C72C < p->dashCount) {
            play(p, D_006BFA08);
            func_00104434(p, 1);
        } else {
            stopShadow();
            play(p, D_006BF9E0);
            func_001043E8(p, 12, 1);
            p->timer = D_006310BC;
            p->origin = p->position.q;
            p->elapsed = 0.0f;
            p->direction = bits(normalized((Vec)setY(p->direction, 0.0f)));
            func_0010CD64(p->at(0xF20), 0.2f);
            p->phase = 2;
        }
        Point target;
        target.q = func_00108830();
        if (target[1] < -5.0f) {
            stopShadow();
            play(p, D_006BF9E0);
            p->direction = bits(normalized((Vec)setY(p->direction, 0.0f)));
            func_001043E8(p, 12, 1);
            func_0010CD64(p->at(0xF20), 0.2f);
            p->timer = D_006310BC;
            p->origin = p->position.q;
            p->elapsed = 0.0f;
            p->phase = 2;
        }
        break;
    }
    case 5:
        func_001043E8(p, func_0047C514(p), 1);
        break;
    }
}

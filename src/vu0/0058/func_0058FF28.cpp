#include "common.h"
#include "m2c_ee_packed.h"

namespace {
/* Layouts inferred from the calls and field accesses. Field names are guesses. */
typedef float Vec __attribute__((vector_size(16)));
typedef f32 (*Curve)(f32);
struct Track {
    f32 time, duration;
    Curve curve;
    f32 current, start, end;
};
struct Tilt {
    f32 time, duration;
    Curve curve;
    f32 pad, current, start, end;
};
struct Actor {
    u8 pad[0x20];
    s128 position;
    u8 pad30[0x2C];
    f32 height;
    u8 pad60[0x80];
    u8 facing[0x80];
    Tilt pitch;
    u8 pad17C[0x84];
    f32 f200, f204;
    u8 pad208[8];
    s128 velocity[3];
    f32 f240, f244, f248, f24C, f250, f254;
    u8 pad258[0x178];
    u8 sound[0x94];
    f32 scale;
    u8 pad468[0x24];
    s32 flags;
    u8 pad490[0x35C];
    f32 elapsed, length;
};
struct Hit { u8 pad[0x10]; Vec position; };
struct Weapon {
    u8 pad[0x90];
    u8 group[0x14];
    s32 level, padA8;
    const char *sound;
    s32 fB0;
};
struct Settings { u8 pad[0x2C]; f32 power; };
struct Globals { u8 pad[0xF0]; Settings *settings; };
struct Query {
    s128 center;
    Vec direction;
    s32 mask;
    f32 radius, nearRange, farRange;
};
struct Action {
    u8 pad[0x20];
    Actor *actor;
    u8 pad24[8];
    Weapon *weapon;
    u8 pad30[0x10];
    s128 direction;
    s64 serial;
    Track rise;
    s32 frames;
};

/* matching device: use VU0 registers for vector arithmetic; vf0 supplies the unit W lane. */
register Vec unit asm("vf0");

static inline Vec setY(s128 v, f32 y)
{
    s128 lo;
    /* matching device: insert the height between the X and Z lanes. */
    asm("pextlw %0,%1,%2" : "=r"(lo) : "r"(y), "r"(v));
    return (Vec)m2c_ee_pcpyld(m2c_ee_pcpyud(v, v), lo);
}

static inline f32 getY(Vec v)
{
    f32 y;
    /* matching device: read the signed low word after rotating Y into place. */
    asm("sll %0,%1,0" : "=r"(y) : "r"(m2c_ee_prot3w((s128)v)));
    return y;
}

static inline Vec vector(f32 x, f32 y, f32 z, f32 w)
{
    s128 xy = m2c_ee_ppacw_bits(y, x);
    s128 zw = m2c_ee_ppacw_bits(w, z);
    return (Vec)m2c_ee_ppacw(zw, xy);
}

static inline Vec scale(Vec v, f32 s) { return __builtin_mips5900_vmulf(15, v, s, v); }
static inline Vec add(Vec a, Vec b) { return __builtin_mips5900_vadd(15, a, b, a); }
static inline Vec sub(Vec a, Vec b) { return __builtin_mips5900_vsub(15, a, b, a); }

static inline Vec dot(Vec a, Vec b)
{
    Vec d = __builtin_mips5900_vmul(15, a, b, a);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    return __builtin_mips5900_vaddbc(15, d, d, 4, d);
}

static inline f32 atMost(f32 a, f32 b)
{
    f32 r;
    /* matching device: one-instruction minimum. */
    asm("min.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}

static inline void normalize(Vec v, Vec &out, f32 &length)
{
    /* matching device: keep the difference and its squared length in these registers. */
    register Vec delta asm("vf3") = v;
    asm("" : "+j"(delta)); /* matching device: finish the difference before squaring it. */
    register Vec square asm("vf2") = dot(delta, delta);
    f32 q = __builtin_mips5900_vrsqrt(unit, 8, square, 1);
    f32 low;
    /* matching device: read the low word of the squared length. */
    asm("sll %0,%1,0" : "=r"(low) : "r"(square));
    length = __builtin_sqrtf(low);
    out = scale(delta, __builtin_mips5900_vwaitq(q));
}

static inline bool finished(const Actor *actor) { return actor->length <= actor->elapsed; }
}

extern "C" {
extern s64 D_006A2F28;
extern Globals *D_00697CF4;
extern const char D_0070C1F0[], D_0070C2C8[];
s128 func_0047DACC(s128, f32);
/* matching device: the vector is s128 here and a float vector in the definition. */
f32 func_0044C3A8(s128);
/* matching device: the last argument is s32 here and u8 in the definition. */
s32 func_003531A4(void *, Query *, s32, s32);
/* matching device: the result is a pointer here and s32 in the definition. */
Hit *func_00352DA4(void *, s32);
f32 func_003317FC(f32);
f32 func_0057F63C(f32);
f32 func_0057F644(f32);
f32 func_0057F658(f32);
/* matching device: the third argument is a function pointer here and s32 in the definition. */
void func_003452F8(Actor *, Vec, Curve, f32, f32);
/* matching device: the caller also passes a float, and the vector is s128 here. */
void func_00355A50(void *, s128, f32);
void func_003497A8(void *, s32);
void func_00349B50(void *, const char *);
void func_00346380(Actor *, s32, s128);
void func_003296F8(Weapon *);
void func_00329814(Weapon *, s64, f32, f32, f32);
f32 func_003318A0(Track *, f32);
f32 func_00331948(Track *);
}

static inline s64 nextSerial() { return D_006A2F28++; }

extern "C" s32 func_0058FF28(Action *self)
{
    /* matching device: a 128-bit use of s0 gives that register a 16-byte save slot. */
    register s128 wide asm("s0");
    asm volatile("" : "=r"(wide));
    Actor *actor = self->actor;
    s32 frames = --self->frames;
    if (frames > 0)
        return 0;
    if (frames == 0) {
        f32 zero = 0.0f;
        s128 still = func_0047DACC((s128)0, zero);
        actor->velocity[1] = actor->velocity[2] = actor->velocity[0] = still;
        actor->f204 = zero;
        actor->f200 = zero;
        f32 speed = func_0044C3A8((s128)0);
        actor->f24C = speed;
        actor->f254 = speed;
        actor->f250 = speed;
        actor->f244 = zero;
        actor->f240 = zero;
        self->serial = nextSerial();
        Weapon *weapon = self->weapon;
        Query query;
        f32 range = weapon->level > 0 ? 50.0f : 35.0f;
        void *group = weapon->group;
        Vec direction = (Vec)self->direction;
        Vec step = scale(direction, range);
        Vec origin = setY(actor->position, actor->height);
        query.center = (s128)origin;
        query.direction = direction;
        Vec aim = add(add(origin, step), vector(0.0f, -15.0f, 0.0f, 0.0f));
        query.mask = 4;
        query.radius = range;
        query.nearRange = 1.04719734f;
        query.farRange = 0.0f;
        /* matching device: keep the range register load where it is. */
        asm("" : "+f"(range));
        func_003531A4(group, &query, 1, 1);
        Hit *hit = func_00352DA4(group, 0);
        if (hit)
            aim = add(hit->position, vector(0.0f, -5.0f, 0.0f, 0.0f));
        Vec heading;
        normalize(sub(aim, origin), heading, range);
        self->direction = (s128)heading;
        f32 time = 0.25f;
        func_003452F8(actor, heading, func_003317FC, range, time);
        self->rise.time = atMost(0.0f, time);
        self->rise.current = 0.0f;
        self->rise.start = 0.0f;
        self->rise.duration = time;
        self->rise.end = getY(sub(aim, origin));
        self->rise.curve = func_0057F644;
        f32 turn = 15.7079611f;
        asm("" : "+f"(turn)); /* matching device: load the turn rate before the direction. */
        func_00355A50(actor->facing, self->direction, turn);
        /* matching device: keep zero in this register and the duration live across the call. */
        register f32 low asm("$f21");
        asm volatile("" : "=f"(low) : "0"(0.0f), "f"(time));
        f32 y = getY((Vec)self->direction);
        actor->pitch.curve = y > low ? func_0057F658 : func_0057F63C;
        f32 none = 0.0f;
        /* matching device: keep this reset although the timer is set again below. */
        *(volatile f32 *)&actor->pitch.time = none;
        actor->pitch.current = none;
        actor->pitch.start = none;
        actor->pitch.end = y * -1.39626324f;
        actor->pitch.duration = 0.15f;
        actor->pitch.time = atMost(none, 0.15f);
        void *sound = actor->sound;
#ifdef VERSION_SCPS_15096
        func_003497A8(sound, 0x29);
#else
        func_003497A8(sound, 0x2A);
#endif
        func_00349B50(sound, D_0070C2C8);
        self->weapon->sound = D_0070C1F0;
        self->weapon->fB0 = 0;
        func_00346380(actor, 2, self->direction);
        func_003296F8(self->weapon);
    } else {
        func_00329814(self->weapon, self->serial, 14.0f, 23.0f, D_00697CF4->settings->power);
        Track *rise = &self->rise;
        if (func_003318A0(rise, rise->time) >= 0.8f) {
            if (finished(actor)) {
                Vec step = scale((Vec)self->direction, 150.0f);
                Vec velocity = setY((s128)step, 0.0f);
                actor->f204 = 0.0f;
                actor->f200 = 0.0f;
                actor->flags &= ~0x20;
                actor->velocity[1] = actor->velocity[2] = actor->velocity[0] = (s128)velocity;
            }
        } else {
            f32 speed = func_00331948(rise) * actor->scale;
            *(s32 *)&actor->f240 = 0;
            *(s32 *)&actor->f244 = 0;
            actor->f250 = actor->f254 = actor->f24C = speed;
        }
    }
    return 0;
}

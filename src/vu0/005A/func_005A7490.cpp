#include "common.h"
#include "m2c_ee_packed.h"

namespace {
/* Layouts inferred from the calls and field accesses. Field names are guesses. */
typedef float Vec __attribute__((vector_size(16)));
typedef f32 (*Curve)(f32);
struct Track {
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
    Vec facing;
    u8 padF0[0x70];
    Track pitch;
    u8 pad17C[0x1B8];
    s32 mode;
    u8 pad338[0x98];
    u8 sound[0xF0];
    s128 foot;
    u8 pad4D0[0x3C8];
    s32 f898;
};
struct Action {
    u8 pad[0x20];
    Actor *actor;
    u8 pad24[0x14];
    f32 step, limit;
    u8 pad40[8];
    f32 boost;
    s32 frames;
};
struct Request { s32 kind; f32 time; s32 count; };
struct Name { s128 lo, hi; };
struct Handle { u16 id, generation; };
struct Effect { s32 duration, frame; s128 *position; };
struct Entry { u8 pad[8]; f32 speed; };
struct Random;

/* matching device: use VU0 registers for vector arithmetic; vf0 supplies the zero vector. */
register Vec unit asm("vf0");

static inline Vec setY(s128 v, f32 y)
{
    s128 lo;
    /* matching device: insert the height between the X and Z lanes. */
    asm("pextlw %0,%1,%2" : "=r"(lo) : "r"(y), "r"(v));
    return (Vec)m2c_ee_pcpyld(m2c_ee_pcpyud(v, v), lo);
}

static inline Vec negate(Vec v)
{
    Vec zero = __builtin_mips5900_vsub(15, unit, unit, unit);
    return __builtin_mips5900_vsub(15, zero, v, zero);
}

static inline Vec scale(Vec v, f32 s) { return __builtin_mips5900_vmulf(15, v, s, v); }
static inline Vec add(Vec a, Vec b) { return __builtin_mips5900_vadd(15, a, b, a); }

static inline s128 vector(f32 x, f32 y, f32 z, f32 w)
{
    s128 xy = m2c_ee_ppacw_bits(y, x);
    s128 zw = m2c_ee_ppacw_bits(w, z);
    return m2c_ee_ppacw(zw, xy);
}

static inline f32 atLeast(f32 a, f32 b)
{
    f32 r;
    /* matching device: one-instruction maximum. */
    asm("max.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}

static inline f32 atMost(f32 a, f32 b)
{
    f32 r;
    /* matching device: one-instruction minimum. */
    asm("min.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}
}

extern "C" {
extern Random D_00698E48;
extern const char D_007103B8[], D_007103D0[], D_007103E0[];
f32 func_00345160(Actor *);
s32 func_00325E2C(Actor *);
/* matching device: the result is s32 here and a pointer in the definition. */
s32 func_00326030(Actor *);
/* matching device: the result is s32 here and a pointer in the definition. */
s32 func_0033F41C(Actor *, Request *);
s32 func_0033EB20(Actor *);
/* matching device: the result is s32 here and a pointer in the definition. */
s32 func_0033ED6C(Actor *);
s32 func_003439A0(Actor *, s32);
s32 func_0036F508(Random *, s32, s32);
/* matching device: the result is s32 here and a pointer in the definition. */
s32 func_0033CD88(Actor *, s32);
void func_003451C0(Actor *, f32);
/* matching device: the result is unused here and int in the definition. */
void func_003455A4(Actor *, f32, f32);
void func_005A782C(Action *, Actor *);
s32 func_00350988();
void func_0020C0F8(f32, f32, f32, f32);
void func_00168838(f32, f32);
void func_00168968(f32, f32, f32);
f32 func_0057F658(f32);
void func_0035AB88(Name *, const char *);
/* matching device: the last vector is a float vector here and s128 in the definition. */
void *func_00165494(Handle *, Name *, s128, s128, Vec);
Effect *func_0016533C(Handle *);
Entry *func_001652F0(Handle *);
void func_00349B70(void *, const char *, f32);

s32 func_005A7490(Action *self)
{
    s32 kind = 0x10;
    Actor *actor = self->actor;
    s32 tilt = func_00345160(actor) >= 0.98f ? 2 : 0;
    if (!tilt)
        kind = 0x30;
    if (func_00325E2C(actor))
        return func_00326030(actor);
    Request request;
    request.kind = kind;
    request.time = -1.0f;
    request.count = 0;
    s32 result = func_0033F41C(actor, &request);
    if (result)
        return result;
    if (func_0033EB20(actor))
        return func_0033ED6C(actor);
    if (!func_003439A0(actor, 2)) {
        actor->f898 = 0;
        return func_0033CD88(actor, func_0036F508(&D_00698E48, 2, 5));
    }
    f32 low = 0.3f;
    func_003451C0(actor, atLeast(func_00345160(actor), low) * 11.3446388f);
    f32 step = self->step;
    if (actor->mode == 4)
        step *= 0.15f;
    func_003455A4(actor, step, self->limit + self->boost);
    func_005A782C(self, actor);
    if (func_00350988() == 6) {
        self->boost *= 0.9f;
        if (--self->frames == 0) {
            func_0020C0F8(0.2f, 5.0f, 0.7f, 0.0f);
            func_00168838(0.4f, low);
            func_00168968(1.0f, 0.0f, -1.5f);
            actor->pitch.curve = func_0057F658;
            actor->pitch.current = 0.0f;
            actor->pitch.start = 0.0f;
            actor->pitch.duration = 0.2f;
            actor->pitch.time = atMost(0.0f, 0.2f);
            actor->pitch.end = 0.436332256f;
            Handle handle;
            Name name;
            func_0035AB88(&name, D_007103B8);
            Vec back = negate(actor->facing);
            Vec position = add(setY(actor->position, actor->height), scale(actor->facing, 35.0f));
            func_00165494(&handle, &name, (s128)position, vector(1.0f, 1.0f, 1.0f, 0.0f), back);
            func_0035AB88(&name, D_007103D0);
            s128 *foot = &actor->foot;
            func_00165494(&handle, &name, *foot, vector(0.5f, 0.5f, 0.5f, 0.0f), negate(actor->facing));
            func_0016533C(&handle)->position = foot;
            Effect *effect = func_0016533C(&handle);
            effect->duration = 30;
            effect->frame = 0;
            func_001652F0(&handle)->speed = 2.0f;
            func_00349B70(actor->sound, D_007103E0, 0.6f);
            self->boost = 80.0f;
        }
    }
    return 0;
}
}

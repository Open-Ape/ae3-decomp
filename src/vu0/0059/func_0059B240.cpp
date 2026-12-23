#include "common.h"
#include "m2c_ee_packed.h"

namespace {
/* Inferred from the steering, collision and timer checks. */
typedef float Vec __attribute__((vector_size(16)));
struct Info { u8 pad[0x10]; s32 kind; };
struct Actor {
    u8 pad[4];
    Info *info;
    u8 pad08[0x184];
    f32 turn;
    u8 pad190[0x240];
    u8 sound[0x90];
    f32 scale;
    u8 pad464[0x10];
    u8 flags;
    u8 pad475[0x18B];
    s128 position;
    u8 pad610[0x190];
    s128 normal;
    u8 pad7B0[0x3C];
    f32 time, duration;
};
struct Action {
    u8 pad[0x20];
    Actor *actor;
    u8 pad24[0x14];
    f32 angle;
    s32 period;
    s64 serial;
    u8 pad48[0x68];
    s32 delay, counter;
    f32 turn;
};
struct Clip { s128 data[3]; };
struct Query { s32 kind; f32 range; s32 flags; };
struct Gauge { u8 pad[0x80]; s32 limit, value; };
struct Game { u8 pad[0xA4]; f32 lower, upper; u8 padAC[12]; f32 cost; };

/* matching device: use VU0 for the direction vectors and vf0 for zero. */
register Vec unit asm("vf0");
static inline f32 absY(s128 v)
{
    f32 f;
    /* matching device: read the rotated Y lane and take its EE absolute value. */
    asm("sll %0,%1,0" : "=r"(f) : "r"(m2c_ee_prot3w(v)));
    /* matching device: take the single-precision absolute value before returning the lane. */
    asm("abs.s %0,%1" : "=f"(f) : "f"(f));
    return f;
}

static inline s128 flat(s128 v)
{
    s128 lo;
    /* matching device: clear Y while preserving X, Z and W. */
    asm("pextlw %0,%1,%2" : "=r"(lo) : "r"(0.0f), "r"(v));
    return m2c_ee_pcpyld(m2c_ee_pcpyud(v, v), lo);
}

static inline s32 atLeastOne(s32 value)
{
    /* matching device: clamp in t7 and extract the low word back into t5. */
    register s32 one asm("t7") = 1;
    register s32 x asm("t5") = value;
    asm("pmaxw %0,%1,%0" : "+r"(one) : "r"(x));
    /* matching device: return the signed low word through t5. */
    register s32 low asm("t5");
    asm("sll %0,%1,0" : "=r"(low) : "r"(one));
    return low;
}
}

extern "C" {
extern const char D_0070E968[], D_0070E978[], D_0070E988[], D_0070E9A0[];
extern Game *D_00697CF4;
extern Gauge *D_00697204;
extern f32 D_00635484, D_00635488;
extern s64 D_006A2F28;
void func_00345520(Actor *, f32);
s32 func_00350FA8(Clip *, const char *);
void *func_00344DA0(Actor *);
void *func_0031AF8C(void *, Clip *, s32, f32);
void func_00348C5C(void *, s32);
void func_00349B2C(void *, const char *);
void func_00349B50(void *, const char *);
void func_0020C0F8(f32, f32, f32, f32);
void func_00168838(f32, f32);
s32 func_003439A0(Actor *, s32);
void func_00345570(Actor *, f32);
void func_0059B9E8(Action *);
s32 func_0033F41C(Actor *, Query *);
void func_003451C0(Actor *, f32);
void func_00345610(Actor *, f32, f32, f32, f32);
void func_003455A4(Actor *, f32, f32);
Vec func_0034628C(Actor *);
f32 func_00346238(Actor *);
f32 func_0057F64C(f32);
void func_003452F8(Actor *, s128, f32 (*)(f32), f32, f32);
void func_00349344(void *, s128, Vec, f32);
void func_00349EC8(void *, s32, f32);
void func_00348C24(void *, s32);
void func_0034869C(void *, f32);
void func_0059B6C0(Action *);

s32 func_0059B240(Action *self)
{
    Actor *actor = self->actor;
    if (--self->delay == 0) {
        f32 zero = 0.0f;
        /* matching device: preserve the multiplication by negative speed at zero. */
        asm("" : "+f"(zero));
        func_00345520(actor, zero * -78.0f);
        Clip clip;
        func_00350FA8(&clip, D_0070E968);
        func_0031AF8C(func_00344DA0(actor), &clip, 20, 1.7f);
        func_00348C5C(actor->sound, 4);
        func_00349B2C(actor->sound, D_0070E978);
        func_00349B50(actor->sound, D_0070E988);
        func_0020C0F8(0.5f, 5.0f, 1.0f, zero);
        func_00168838(0.3f, 0.3f);
    }
    self->angle += D_00635488 * 30.0f;
    if (!func_003439A0(actor, 2)) {
        func_00345570(actor, 0.9f);
        self->period = 8;
    } else {
        func_003451C0(actor, 10.471973f);
        func_00345610(actor, 0.6108651f, 0.3f, 10.0f, 0.1f);
        if (self->delay <= 0) {
            s32 done = actor->duration <= actor->time;
            /* matching device: retain the low byte test after the float comparison. */
            asm("" : "+r"(done));
            if ((u8)done) {
                f32 upper = D_00697CF4->upper;
                func_003455A4(actor, upper, D_00697CF4->lower);
                if (actor->flags & 8) {
                    s128 normal = actor->normal;
                    if (absY(normal) < 0.34202f) {
                        Vec base = func_0034628C(actor);
                        Vec diff = __builtin_mips5900_vsub(15, (Vec)normal, base, base);
                        s128 dir = flat((s128)diff);
                        f32 speed = func_00346238(actor) * actor->scale * 10.0f;
                        /* matching device: issue the maximum in place after the speed multiply. */
                        asm("max.s %0,%0,%1" : "+f"(speed) : "f"(7.0f));
                        func_003452F8(actor, dir, func_0057F64C, speed, 0.25f);
                        s32 cost = (s32)(D_00697CF4->cost * D_00635484);
                        D_00697204->value = atLeastOne(D_00697204->value - cost);
                        Vec zero = __builtin_mips5900_vsub(15, unit, unit, unit);
                        Vec back = __builtin_mips5900_vsub(15, zero, (Vec)dir, zero);
                        func_00349344(actor->sound, actor->position, back, 1.5f);
                        func_00349B2C(actor->sound, D_0070E9A0);
                        func_00349EC8(actor->sound, 11, 0.7f);
                    }
                }
            }
            if (self->delay <= 0)
                self->turn = actor->turn * -0.2f;
        }
        if (--self->counter == 0) {
            self->counter = (s32)(D_00635484 * 12.499998f * 0.016666666f);
            func_00348C24(actor->sound, 0);
            func_0034869C(actor->sound, 0.05f);
        }
        if (--self->period <= 0) {
            self->period = 8;
            s64 serial = D_006A2F28++;
            self->serial = serial;
        }
        func_0059B6C0(self);
    }
    func_0059B9E8(self);
    Query query;
    s32 kind = 0x30;
    if ((f32)D_00697204->value / (f32)D_00697204->limit <= 0.0f || actor->info->kind != 4)
        kind = 0x32;
    query.kind = kind;
    query.range = -1.0f;
    query.flags = 6;
    return func_0033F41C(actor, &query);
}
}

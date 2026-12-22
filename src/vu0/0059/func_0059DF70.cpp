/* matching device: -mvu0-use-vf1-vf31 enables the VU0 vector operations. */
#include "common.h"
#include "m2c_ee_packed.h"

namespace {

/* Inferred from the interpolation tracks, the landing reset and the motion accessors. */
typedef float Vec __attribute__((vector_size(16)));
typedef f32 (*Curve)(f32);
struct Track {
    f32 time, duration;
    Curve curve;
    f32 value, current, start, end;
};
struct Slide {
    f32 x, y;
    u8 pad8[8];
    s128 position, previous, next;
    f32 velocity, acceleration;
    u8 pad48[4];
    f32 height, oldHeight, nextHeight;
    u8 pad58[8];
};
struct Item { u8 pad[0x30]; Vec position; };
struct List { u8 pad[4]; Item **items; u8 pad8[0x10]; u32 kind; s32 index; };
struct Link { u8 pad[0x10]; Vec push; };
struct Part { u8 pad[0xC]; Link *link; };
struct Actor {
    u8 pad[0xE0];
    Vec facing;
    u8 padF0[0x144 - 0xF0];
    Track lift, pitch, roll;
    u8 pad198[0x200 - 0x198];
    Slide slide;
    s128 offset;
    u8 pad270[0x2E4 - 0x270];
    Part *part;
    s32 controller, control;
    u8 pad2F0[0x40C - 0x2F0];
    List *list;
    u8 pad410[0x47B - 0x410];
    u8 stopped;
    u8 pad47C[0x580 - 0x47C];
    Vec source;
    u8 pad590[0x84C - 0x590];
    s32 active;
    u8 pad850[0x8BC - 0x850];
    f32 fade;
};
struct Settings {
    u8 pad[0x44];
    f32 time;
    u8 pad48[0x24];
    f32 limit;
    u8 pad70[0x58];
    f32 progress, rate;
    u8 padD0[4];
    f32 fD4, fD8, fDC;
};
struct Self {
    u8 pad[0x20];
    Actor *actor;
    u8 pad24[0xC];
    Settings settings;
    u8 pad110[0x180 - 0x110];
    s32 action;
    u8 pad184[0x30];
    Track push;
    s8 thrown, pad1D1, fallen;
};
struct Motion { u8 pad[0x34]; f32 scale; };
struct Node { u8 pad[0x148]; Motion *motion; };
struct Handle { u8 pad[8]; Node *node; };
struct Random;

/* matching device: use the unit lane of vf0 for the reciprocal length. */
register Vec unit asm("vf0");

static inline Vec normalize(Vec v)
{
    Vec d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 q = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, d, 1));
    return __builtin_mips5900_vmulf(15, v, q, v);
}

static inline s128 setY(s128 v, f32 y)
{
    s128 lo;
    /* matching device: insert the height between the X and Z lanes. */
    asm("pextlw %0,%1,%2" : "=r"(lo) : "r"(y), "r"(v));
    return m2c_ee_pcpyld(m2c_ee_pcpyud(v, v), lo);
}

static inline f32 minimum(f32 a, f32 b)
{
    f32 result;
    /* matching device: keep the EE minimum for constant durations. */
    asm("min.s %0,%1,%2" : "=f"(result) : "f"(a), "f"(b));
    return result;
}

static inline s128 pack(f32 x, f32 y, f32 z, f32 w)
{
    s128 xy = m2c_ee_ppacw_bits(y, x);
    s128 zw = m2c_ee_ppacw_bits(w, z);
    return m2c_ee_ppacw(zw, xy);
}

#ifdef VERSION_SCPS_15096
/* A random number from 0 up to 1, drawn from the VU0 generator. */
static inline f32 random_unit()
{
    typedef float Lanes __attribute__((vector_size(16)));
    /* matching device: vf0 supplies the constant 1. */
    register Lanes one asm("vf0");
    Lanes drawn;
    f32 value;
    /* matching device: draw with an asm statement, so that the subtraction follows directly. The number is read as
       well as written, which keeps its register free of the values before it. */
    __asm__ volatile("vrnext.x %0,R" : "+j"(drawn));
    drawn = __builtin_mips5900_vsubbc(1, drawn, one, 8, drawn);
    /* matching device: read the low vector word as a float. */
    __asm__("sll %0,%1,0" : "=r"(value) : "r"(drawn));
    return value;
}

static inline f32 random_between(f32 low, f32 high)
{
    f32 unit = random_unit();
    return low + (high - low) * unit;
}
#endif

static inline bool reached(const f32 &duration, const f32 &time)
{
    return duration <= time;
}

}

extern "C" {
extern f32 D_00635488;
extern Random D_00698E48;
extern u8 *D_00697208;
Item *func_00352868(Item *);
f32 func_00331948(Track *);
f32 func_0036F548(Random *, f32, f32);
s128 func_0047DACC(s128, f32);
f32 func_0044C3A8(s128);
f32 func_0057F64C(f32);
f32 func_003317FC(f32);
void func_00343FB8(Actor *);
s32 func_00344E14(Actor *);
Handle *func_00344D90(Actor *);
s32 func_00343800(Actor *);
s32 func_00350970();
void func_00332428(void *, s32);
void func_00335818(u8 *, u128, f32);
u8 func_003513D0();

s32 func_0059DF70(Self *self)
{
    Actor *actor = self->actor;
    Settings *settings = &self->settings;
    List *list = actor->list;
    Item *item = func_00352868(list->items[list->index]);
    /* matching device: name the unit weight before the test so that its constant is formed there. */
    f32 one = 1.0f;
    self->settings.time += D_00635488;
    Vec direction;
    if (item) {
        Vec d = __builtin_mips5900_vsub(15, actor->source, item->position, actor->source);
        Vec weight = (Vec)pack(one, 1.5f, one, 0);
        direction = normalize(__builtin_mips5900_vmul(15, d, weight, d));
    } else {
        direction = actor->facing;
    }
    if (!reached(self->push.duration, self->push.time)) {
        actor->part->link->push = __builtin_mips5900_vmulf(15, direction, self->push.value, direction);
        func_00331948(&self->push);
    }
    if (self->thrown) {
        if (!self->fallen && 0.2f <= settings->time) {
            self->fallen = 1;
#ifdef VERSION_SCPS_15096
            f32 height = random_between(130.0f, 180.0f);
            f32 speed = random_between(-20.0f, 40.0f);
#else
            f32 height = func_0036F548(&D_00698E48, 130.0f, 180.0f);
            f32 speed = func_0036F548(&D_00698E48, -20.0f, 40.0f);
#endif
            Vec push = __builtin_mips5900_vmulf(15, direction, speed, direction);
            /* matching device: keep the product as a separate VU0 value until the height is inserted. */
#ifdef VERSION_SCPS_15096
            asm("" : "=j"(push) : "0"(push));
#else
            asm("" : "=j"(push) : "0"(push), "r"(height));
#endif
            s128 v = setY((s128)push, height);
            s128 flat = func_0047DACC(v, 0.0f);
            actor->slide.previous = actor->slide.next = actor->slide.position = flat;
            actor->slide.y = 0.0f;
            actor->slide.x = 0.0f;
            f32 h = func_0044C3A8(v);
            actor->slide.oldHeight = actor->slide.nextHeight = actor->slide.height = h;
            actor->slide.acceleration = 0.0f;
            actor->slide.velocity = 0.0f;
            actor->active = 3;
            f32 pitch = func_0036F548(&D_00698E48, -1.3962632f, 1.3962632f);
            /* matching device: keep the first of the two time writes, here and in the other tracks. */
            *(volatile f32 *)&actor->pitch.time = 0.0f;
            actor->pitch.duration = 0.6f;
            actor->pitch.curve = func_0057F64C;
            actor->pitch.current = 0.0f;
            actor->pitch.start = 0.0f;
            actor->pitch.end = pitch;
            actor->pitch.time = minimum(0.0f, 0.6f);
            f32 roll = func_0036F548(&D_00698E48, -1.3962632f, 1.3962632f);
            *(volatile f32 *)&actor->roll.time = 0.0f;
            actor->roll.current = 0.0f;
            actor->roll.start = 0.0f;
            actor->roll.duration = 0.5f;
            actor->roll.end = roll;
            actor->roll.curve = func_0057F64C;
            actor->roll.time = minimum(0.0f, 0.5f);
            f32 rise = func_0036F548(&D_00698E48, 2.0f, 17.0f);
            actor->offset = pack(0.0f, rise, 0.0f, 0.0f);
        }
        if (self->fallen) {
            func_00343FB8(actor);
            actor->slide.acceleration = 0.0f;
            actor->slide.velocity = 0.0f;
            f32 h = actor->slide.height + -3.0f;
            actor->slide.oldHeight = actor->slide.nextHeight = actor->slide.height = h;
        }
        actor->fade = 0.5f;
    }
    if (actor->stopped) {
        if (!func_00344E14(actor)) {
            f32 old = func_00344D90(actor)->node->motion->scale;
            f32 scale;
            if (func_00343800(actor))
                scale = minimum(old + 0.045f, 0.8f);
            else
                scale = minimum(old + 0.025f, 0.4f);
            func_00344D90(actor)->node->motion->scale = scale;
        }
        settings->progress = 0.0f;
        settings->rate = 0.0f;
        settings->fD8 = settings->fDC = settings->fD4 = 60.0f;
    } else {
#ifdef VERSION_SCPS_15096
        f32 scale = random_between(0.5f, 0.6f);
#else
        f32 scale = func_0036F548(&D_00698E48, 0.5f, 0.6f);
#endif
        f32 limit = settings->limit;
        if (self->action == 2)
            scale *= 0.7f;
        if (settings->time < limit) {
            f32 t = (1.0f - minimum(settings->time / limit, 1.0f)) * 0.5f;
            scale = (t * t - t) * 0.5f;
        }
        u32 kind = actor->list->kind;
        if (!func_00343800(actor) && !(kind - 2 < 2) && kind != 12)
            scale *= !func_00350970() ? 0.85f : 1.25f;
        if (!func_00344E14(actor))
            func_00344D90(actor)->node->motion->scale = scale;
        if (0.5f <= settings->time) {
            if (actor->control == 10)
                func_00332428(&actor->controller, 1);
            /* matching device: keep the shared zero after the join, out of the branch delay slot. */
            asm("");
            func_00335818(D_00697208, 0, 0.0f);
            f32 current = actor->lift.current;
            *(volatile f32 *)&actor->lift.time = 0.0f;
            actor->lift.duration = 0.2f;
            actor->lift.curve = func_003317FC;
            actor->lift.time = minimum(0.0f, 0.2f);
            actor->lift.end = 0.0f;
            actor->lift.start = current;
            return func_003513D0();
        }
    }
    return 0;
}
}

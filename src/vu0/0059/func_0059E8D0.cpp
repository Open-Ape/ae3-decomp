#include "common.h"
#include "m2c_ee_packed.h"

namespace {
/* Inferred from the interpolation tracks, animation and sound selection. */
typedef float Vec __attribute__((vector_size(16)));
typedef f32 (*Curve)(f32);
struct Track {
    f32 time, duration;
    Curve curve;
    f32 pad, current, start, end;
};
struct Item { u8 pad[0x68]; f32 weight; };
struct List { u8 pad[4]; Item **items; u8 pad08[16]; s32 kind, index; };
struct Actor {
    u8 pad[0x20];
    s128 position;
    u8 pad30[0x2C];
    f32 height;
    u8 pad60[0x50];
    f32 time, duration;
    Curve curve;
    f32 current, start, end;
    u8 padC8[0x28];
    Track yaw;
    u8 pad10C[0x54];
    Track pitch, roll;
    u8 pad198[0xC8];
    s128 offset;
    u8 pad270[0x78];
    u8 controller[0xE8];
    u8 sound[0x3C];
    List *list;
    u8 pad410[0x4A8];
    s32 mode;
};
struct Action {
    u8 pad[0x20];
    Actor *actor;
    Vec target;
    u8 pad40[0x140];
    s32 kind;
    u8 pad184[0x4C];
    s8 blocked;
    s32 frames;
    u8 pad1D8[0x20];
    f32 delay, soundDelay;
};
struct Part { u8 pad[0x40]; s32 enabled; };
struct Node { u8 pad[0x140]; Part *part; };
struct Clip { s128 data[3]; };
struct Random;

/* matching device: use VU0 for the horizontal direction and vf0.w for reciprocal length. */
register Vec unit asm("vf0");
static inline Vec setY(s128 v, f32 y)
{
    s128 lo;
    /* matching device: insert a height between the X and Z lanes. */
    asm("pextlw %0,%1,%2" : "=r"(lo) : "r"(y), "r"(v));
    return (Vec)m2c_ee_pcpyld(m2c_ee_pcpyud(v, v), lo);
}

static inline Vec dot(Vec a, Vec b)
{
    Vec d = __builtin_mips5900_vmul(15, a, b, a);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    return __builtin_mips5900_vaddbc(15, d, d, 4, d);
}

static inline Vec direction(Actor *actor, Vec *target)
{
    Vec pos = setY(actor->position, actor->height);
    Vec d = __builtin_mips5900_vsub(15, *target, pos, pos);
    d = setY((s128)d, 0.0f);
    Vec len = dot(d, d);
    f32 q = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, len, 1));
    return __builtin_mips5900_vmulf(15, d, q, d);
}

static inline f32 minimum(f32 a, f32 b)
{
    f32 result;
    /* matching device: keep the EE minimum for constant durations. */
    asm("min.s %0,%1,%2" : "=f"(result) : "f"(a), "f"(b));
    return result;
}
}

extern "C" {
extern f32 D_00635484;
extern Random D_00698E48;
extern const char D_0070EF48[], D_0070EF60[];
extern const s32 D_0070EF38[4];
f32 func_0036F548(Random *, f32, f32);
s32 func_0036F508(Random *, s32, s32);
f32 func_0044C39C(Vec);
f32 func_003317FC(f32);
f32 func_0057F64C(f32);
f32 func_0057F658(f32);
f32 func_003363D4(f32);
void func_0020C0F8(f32, f32, f32, f32);
s128 func_0044BD3C(f32, f32, f32, f32);
void func_00349B50(void *, const char *);
void func_003452F8(Actor *, Vec, Curve, f32, f32);
void func_00168A3C();
void func_00168838(f32, f32);
s32 func_00343800(Actor *);
void func_00343FB8(Actor *);
s32 func_003439A0(Actor *, s32);
s128 func_003451A0(Actor *);
s32 func_00350FA8(Clip *, const char *);
void *func_00344DA0(Actor *);
Node *func_0031AF8C(void *, Clip *, s32, f32);
void func_00332428(void *, s32);
void func_00349778(void *, s32, s32, f32);
void func_003497A8(void *, s32);

/* A random number between two limits. The Japanese version draws it here from the VU0 generator; the lane is read by a
   call in most places and inline in two of them. */
#ifdef VERSION_SCPS_15096
static inline Vec Draw()
{
    Vec drawn;
    /* matching device: draw with an asm statement, so that the subtraction follows directly. The number is read as
       well as written, which keeps its register free of the values before it. */
    asm volatile("vrnext.x %0,R" : "+j"(drawn));
    return __builtin_mips5900_vsubbc(1, drawn, unit, 8, drawn);
}

static inline f32 RandomPart()
{
    return func_0044C39C(Draw());
}

static inline f32 RandomBetween(f32 low, f32 high)
{
    f32 part = RandomPart();
    return low + (high - low) * part;
}

static inline f32 RandomBetweenInline(f32 low, f32 high)
{
    f32 part;
    /* matching device: read the low vector word as a float. */
    asm("sll %0,%1,0" : "=r"(part) : "r"(Draw()));
    return low + (high - low) * part;
}
#else
#define RandomBetween(low, high) func_0036F548(&D_00698E48, low, high)
#define RandomBetweenInline(low, high) func_0036F548(&D_00698E48, low, high)
#endif

/* The scale track has no unused word in front of its values. */
struct ScaleTrack { f32 time, duration; Curve curve; f32 current, start, end; };

/* Holds a track at one value, then starts it towards another.
   matching device: a macro, so that every field keeps its offset from the actor. */
#define START_TRACK_WITH(least, track, from, to, length, shape) \
    do { \
        (track).time = (track).duration = 0.0f; \
        (track).start = (track).end = (track).current = (from); \
        (track).end = (to); \
        (track).duration = (length); \
        (track).time = least((track).time, (length)); \
        (track).curve = (shape); \
    } while (0)
#define START_TRACK(track, from, to, length, shape) START_TRACK_WITH(minimum, track, from, to, length, shape)

#ifdef VERSION_SCPS_15096
static inline f32 HeldMinimum(f32 a, f32 b)
{
    f32 result = minimum(a, b);
    /* matching device: one more step behind the minimum, so that the length is loaded before the random range is
       applied. */
    asm("" : "+f"(result));
    return result;
}
#endif

void func_0059E8D0(Action *self, u8 shake)
{
    /* matching device: the clip follows four reserved quadwords in the stack frame. */
    s128 reserve[4];
    Clip clip;
    Actor *actor = self->actor;
    Vec *target = &self->target;
    if (--self->frames == (s32)(D_00635484 * 0.85f)) {
        if (shake) {
            s32 kind = actor->list->kind;
            if ((u32)(kind - 2) >= 2) {
                f32 pitch = RandomBetween(-0.52359867f, 0.17453291f);
#ifdef VERSION_SCPS_15096
                START_TRACK_WITH(HeldMinimum, actor->pitch, 0.0f, pitch, 0.2f, func_003317FC);
#else
                START_TRACK(actor->pitch, 0.0f, pitch, 0.2f, func_003317FC);
#endif
                f32 angle = RandomBetween(-2.2689276f, 2.2689276f);
                f32 current = actor->yaw.current;
                f32 yaw = func_003363D4(current + angle);
                f32 duration = RandomBetween(0.3f, 0.5f);
                START_TRACK(actor->yaw, current, yaw, duration, func_003317FC);
                f32 roll = RandomBetween(-0.26179934f, 0.26179934f);
                START_TRACK(actor->roll, 0.0f, roll, 0.3f, func_0057F64C);
            }
            func_0020C0F8(-0.3f, 3.0f, 1.0f, 0.0f);
        }
        if (!self->blocked) {
            Actor *body = self->actor;
#ifdef VERSION_SCPS_15096
            f32 chance = RandomPart() * 100.0f;
#else
            f32 chance = RandomBetween(0.0f, 100.0f);
#endif
            body->mode = chance <= 75.0f ? (chance > 50.0f ? 3 : 0) : 1;
#ifdef VERSION_SCPS_15096
            /* The number is drawn, but the end stays at zero. */
            RandomPart();
            f32 end = 0.0f;
#else
            f32 end = RandomBetween(0.0f, 0.0f);
#endif
            f32 duration = RandomBetween(0.2f, 0.3f);
            body->offset = func_0044BD3C(0.0f, 9.0f, 0.0f, 0.0f);
            START_TRACK(*(ScaleTrack *)&body->time, 0.0f, end, duration, func_0057F658);
            func_00349B50(body->sound, D_0070EF48);
            f32 speed = RandomBetweenInline(-3.0f, 10.0f);
            func_003452F8(actor, direction(actor, target), func_003317FC, speed, 0.3f);
            List *list = self->actor->list;
            f32 limit = list->items[list->index]->weight * 0.8f + 0.5f;
#ifdef VERSION_SCPS_15096
            if (limit < RandomPart())
#else
            if (limit < RandomBetween(0.0f, 1.0f))
#endif
                self->delay = RandomBetween(16.0f, 20.0f);
        }
        if (shake) {
            func_00168A3C();
            func_00168838(0.2f, 0.5f);
        }
    }
    if (func_00343800(actor))
        func_00343FB8(actor);
    if (--self->delay == 0.0f) {
        if (func_003439A0(actor, 2)) {
            /* matching device: keep the facing vector in vf1 during normalization. */
            register Vec facing asm("vf1") = (Vec)func_003451A0(actor);
            asm("" : "+j"(facing));
            Vec d = dot(facing, direction(actor, target));
            f32 value;
            /* matching device: read the low word of the dot product. */
            asm("sll %0,%1,0" : "=r"(value) : "r"(d));
            if (!(value >= 0.0f))
                goto sound;
        }
        func_00350FA8(&clip, D_0070EF60);
        f32 rate = RandomBetweenInline(1.0f, 2.0f);
        func_0031AF8C(func_00344DA0(actor), &clip, 6, rate)->part->enabled = 1;
        /* matching device: preserve the reset before starting the second track. */
        *(volatile f32 *)&actor->time = 0.0f;
        actor->end = 3.0f;
        actor->start = 0.0f;
        actor->curve = func_0057F658;
        actor->duration = 0.3f;
        actor->time = minimum(0.0f, 0.3f);
        actor->current = 0.0f;
        func_00332428(actor->controller, 11);
    }
sound:
    if (--self->soundDelay == 0.0f) {
        s32 sounds[4];
        __builtin_memcpy(sounds, D_0070EF38, sizeof(sounds));
        s32 id = sounds[func_0036F508(&D_00698E48, 0, 4)];
        if (self->kind == 3)
            func_00349778(actor->sound, id, 3, 0.2f);
        else
            func_003497A8(actor->sound, id);
    }
}
}

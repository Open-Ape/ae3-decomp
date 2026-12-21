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
                f32 pitch = func_0036F548(&D_00698E48, -0.52359867f, 0.17453291f);
                /* matching device: preserve the pitch reset before the minimum. */
                f32 zero = 0.0f;
                *(volatile f32 *)&actor->pitch.time = zero;
                actor->pitch.current = 0.0f;
                actor->pitch.time = minimum(zero, 0.2f);
                actor->pitch.start = 0.0f;
                actor->pitch.duration = 0.2f;
                actor->pitch.end = pitch;
                actor->pitch.curve = func_003317FC;
                f32 angle = func_0036F548(&D_00698E48, -2.2689276f, 2.2689276f);
                f32 current = actor->yaw.current;
                f32 yaw = func_003363D4(current + angle);
                f32 duration = func_0036F548(&D_00698E48, 0.3f, 0.5f);
                actor->yaw.current = current;
                actor->yaw.duration = duration;
                actor->yaw.time = minimum(0.0f, duration);
                actor->yaw.start = current;
                actor->yaw.end = yaw;
                actor->yaw.curve = func_003317FC;
                f32 roll = func_0036F548(&D_00698E48, -0.26179934f, 0.26179934f);
                actor->roll.current = 0.0f;
                actor->roll.start = 0.0f;
                actor->roll.duration = 0.3f;
                actor->roll.end = roll;
                actor->roll.curve = func_0057F64C;
                actor->roll.time = minimum(0.0f, 0.3f);
            }
            func_0020C0F8(-0.3f, 3.0f, 1.0f, 0.0f);
        }
        if (!self->blocked) {
            Actor *body = self->actor;
            f32 chance = func_0036F548(&D_00698E48, 0.0f, 100.0f);
            body->mode = chance <= 75.0f ? (chance > 50.0f ? 3 : 0) : 1;
            f32 end = func_0036F548(&D_00698E48, 0.0f, 0.0f);
            f32 duration = func_0036F548(&D_00698E48, 0.2f, 0.3f);
            body->offset = func_0044BD3C(0.0f, 9.0f, 0.0f, 0.0f);
            body->curve = func_0057F658;
            body->current = 0.0f;
            body->end = end;
            body->start = 0.0f;
            body->duration = duration;
            body->time = minimum(0.0f, duration);
            func_00349B50(body->sound, D_0070EF48);
            f32 speed = func_0036F548(&D_00698E48, -3.0f, 10.0f);
            func_003452F8(actor, direction(actor, target), func_003317FC, speed, 0.3f);
            List *list = self->actor->list;
            f32 limit = list->items[list->index]->weight * 0.8f + 0.5f;
            if (limit < func_0036F548(&D_00698E48, 0.0f, 1.0f))
                self->delay = func_0036F548(&D_00698E48, 16.0f, 20.0f);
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
        f32 rate = func_0036F548(&D_00698E48, 1.0f, 2.0f);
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

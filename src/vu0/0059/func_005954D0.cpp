/* matching device: -mvu0-use-vf1-vf31 enables the VU0 vector operations. */
#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
typedef f32 (*Ease)(f32);

/* Layouts inferred from the shared actor setters and the descriptor calls. Field names are guesses. */
struct Curve { f32 time, duration; Ease shape; f32 value, from, to; };
struct Clip { u8 pad0[0x40]; s32 active; };
struct Node { u8 pad0[0x140]; Clip *clip; };
struct Motion;
/* Enumerated types: their stores may be moved across the integer and float fields. */
enum Loop { LOOP_OFF, LOOP_ON };
enum Mode { MODE_NONE, MODE_SPIN = 0x13 };
struct Params { f32 start, end, rate; };
struct Name { s128 text[2]; Params params; };
struct Actor {
    u8 pad0[0x144];
    f32 time, duration;
    Ease shape;
    Loop looped;
    f32 value, from, to;
    u8 pad160[0x210 - 0x160];
    s128 velocity;
    u8 pad220[0x460 - 0x220];
    f32 scale;
    u8 pad464[0x840 - 0x464];
    Mode mode;
    u8 pad844[0x8B8 - 0x844];
    s32 count;
};
struct Action {
    u8 pad0[0x20];
    Actor *actor;
    u8 pad24[0xC0 - 0x24];
    s128 origin;
    u8 padD0[0x170 - 0xD0];
    f32 low, high;
    u8 pad178[0x190 - 0x178];
    s128 start;
    Curve curve;
    u8 pad1B8[8];
    s32 frames;
};

extern "C" {
void func_0031ADC4(Params *, f32, f32);
Node *func_0031AF8C(Motion *, Name *, s32, f32);
f32 func_003317FC(f32);
Motion *func_00344DA0(Actor *);
s32 func_00350F54(Name *, const char *, Params *);
extern f32 D_00635484;
extern const char D_0070D448[];
}

/* matching device: compute the minimum of two constants at run time. */
static inline f32 Min(f32 a, f32 b)
{
    f32 r;
    asm("min.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}

/* matching device: emits nothing, but keeps `other` in its register until `value` is used. */
static inline f32 Hold(f32 value, f32 other)
{
    asm("" : "=f"(value) : "0"(value), "f"(other));
    return value;
}

static inline f32 length(Vec v)
{
    Vec d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    s128 bits = (s128)d;
    f32 squared;
    /* matching device: extract the low word before the FPU transfer. */
    asm("sll %0,%1,0" : "=r"(squared) : "r"(bits));
    return __builtin_sqrtf(squared);
}

extern "C" void func_005954D0(Action *self)
{
    Name name;
    Params params;
    Actor *actor = self->actor;
    f32 speed = length((Vec)actor->velocity) * actor->scale;
    f32 span = 0.8f;
    f32 zero = 0.0f;
    f32 duration = 0.4f;
    actor->looped = LOOP_ON;
    self->curve.value = zero;
    self->curve.from = zero;
    self->curve.time = zero;
    actor->mode = MODE_SPIN;
    self->curve.duration = duration;
    actor->count = 0;
    self->start = self->origin;
    self->curve.time = Min(zero, duration);
    self->curve.to = (speed + 0.15f) * 15.0f;
    self->curve.shape = func_003317FC;
    f32 held = Hold(span, zero);
    f32 time = Min(zero, span);
    actor->to = 18.849552f;
    actor->from = actor->value;
    actor->time = time;
    actor->duration = held;
    actor->shape = func_003317FC;
    self->frames = (s32)(D_00635484 * 6.4999986f * 0.016666666f);
    func_0031ADC4(&params, 1.0f, 6.0f);
    func_00350F54(&name, D_0070D448, &params);
    Node *node = func_0031AF8C(func_00344DA0(actor), &name, 3, 1.0f);
    node->clip->active = 1;
    self->low = 13.0f;
    self->high = 20.1f;
}

#include "common.h"

/* matching device: -mvu0-use-vf1-vf31 enables the vector difference and dot product. */
typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
typedef long long Pair __attribute__((vector_size(16)));

/* Layout shared with the jump action at monkey_JumpProcess_fly; names are inferred. The quadword fields are integers, so
   their stores do not hold back the float loads that follow. */
struct Name { s128 lo, hi; };
struct KeyList { s32 count; s32 *keys; };
struct KeyTimes { f32 times[8]; s32 count; };
struct Model {
    u8 pad0[0x40];
    u128 position;
    u8 pad50[0xBC];
    f32 blendRate;
};
struct Data { u8 pad0[0x368]; f32 speed; };
struct Actor {
    u8 pad0[8];
    Data *data;
    u8 padC[8];
    Model *model;
};
struct Clip {
    u8 pad0[0x20];
    Name name;
    char flags[0x20];
    f32 gravity, speed;
    u8 pad68[4];
    f32 height, maxRise;
};
struct Action {
    void *vtable;
    Actor *actor;
    u8 pad8[0x18];
    u128 start, end, delta;
    bool last;
    f32 elapsed, delay, duration, length, rise, fall, flight, gravity;
};

extern "C" {
extern s8 D_0072D4E0;
extern KeyList D_0072D4E8;
extern const char D_00704A20[];
void LetterFlags_construct(KeyList *, const char *);
s32 LetterFlags_parse(KeyList *, const char *);
void monkeyJump_destroyOptionLetters(void);
s32 atexit(void (*)(void));
void MotionTriggers_construct(KeyTimes *, const Name *);
s32 Puppet_setMotion(Model *, const Name *, s32, s32, f32);
void Puppet_applyMotions(Model *);
f32 Puppet_getMotionLength(Model *, s32, s32);
}

/* The flag names are parsed once; the list is a function-local static in the original. */
static inline s32 clipFlags(const char *text)
{
    if (!D_0072D4E0) {
        LetterFlags_construct(&D_0072D4E8, D_00704A20);
        D_0072D4E0 = 1;
        atexit(monkeyJump_destroyOptionLetters);
    }
    return LetterFlags_parse(&D_0072D4E8, text);
}

/* matching device: scalar absolute value outside the compiler's latency model. */
static inline f32 magnitude(f32 x)
{
    f32 r;
    asm("abs.s %0,%1" : "=f"(r) : "f"(x));
    return r;
}

/* matching device: keep zero as the first operand of the maximum. */
static inline f32 maximum(f32 a, f32 b)
{
    f32 r;
    asm("max.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}

static inline Vec sub(Vec a, Vec b) { return __builtin_mips5900_vsub(15, a, b, a); }

static inline f32 low(Vec v)
{
    f32 x;
    /* matching device: extract the low lane without conversion. */
    asm("sll %0,%1,0" : "=r"(x) : "r"(v));
    return x;
}

static inline f32 getY(Vec v)
{
    f32 y;
    /* matching device: extract the rotated Y lane as a scalar. */
    asm("sll %0,%1,0" : "=r"(y) : "r"(__builtin_mips5900_prot3w((Words)v)));
    return y;
}

static inline Vec setY(Vec v, f32 y)
{
    Words low;
    /* matching device: pair Y with the original X without widening the scalar. */
    asm("pextlw %0,%1,%2" : "=r"(low) : "r"(y), "r"(v));
    Pair high = __builtin_mips5900_pcpyud((Pair)v, (Pair)v);
    return (Vec)__builtin_mips5900_pcpyld(high, (Pair)low);
}

static inline f32 length3(Vec v)
{
    Vec d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    return __builtin_sqrtf(low(d));
}

static inline f32 play(Model *model, const Name *name, f32 time)
{
    if (Puppet_setMotion(model, name, 1, 0, time))
        Puppet_applyMotions(model);
    return Puppet_getMotionLength(model, 0, 0);
}

/* Works out how long and how high the monkey flies to reach the point, and starts the jump motion, at the take-off if
 * the options say so. */
extern "C" void monkey_JumpProcess_begin(Action *self, Clip *clip)
{
    Actor *actor = self->actor;
    Data *data = actor->data;
    Model *model = actor->model;
    s32 flags = clipFlags(clip->flags);

    Vec start = (Vec)model->position;
    Vec end = (Vec)self->end;
    self->start = (u128)start;
    f32 rise = getY(end) - getY(start);
    Vec delta = setY(sub(end, start), 0.0f);
    self->delta = (u128)delta;
    f32 gravity = clip->gravity;
    self->gravity = gravity;
    f32 travel = length3(delta) / (data->speed * clip->speed);
    f32 height = clip->height;
    f32 least = __builtin_sqrtf(2.0f * (magnitude(rise) + height) / gravity)
              + __builtin_sqrtf(2.0f * height / gravity);
    if (least < travel) {
        self->duration = travel;
        f32 flight = 2.0f * rise / (gravity * travel) + travel;
        self->flight = flight;
        if (clip->maxRise < gravity * flight * 0.5f) {
            self->gravity = 2.0f * (clip->maxRise * travel - rise) / (travel * travel);
            self->flight = clip->maxRise * travel * travel / (clip->maxRise * travel - rise);
        }
    } else {
        self->duration = least;
        self->flight = __builtin_sqrtf((maximum(0.0f, rise) + clip->height) * (8.0f / gravity));
    }

    KeyTimes keys;
    MotionTriggers_construct(&keys, &clip->name);
    self->delay = keys.times[0];
    self->rise = keys.times[1];
    self->fall = keys.times[2];
    if ((flags & 1) == 1) {
        self->elapsed = keys.times[0];
        self->length = play(model, &clip->name, keys.times[0]);
        model->blendRate = 1.0f;
    } else {
        self->length = play(model, &clip->name, 0.0f);
    }
    self->last = (flags >> 1) & 1;
}

/* Advances the mover by one frame: position, height, hit record, timers and attached parts. */
/* matching device: -mvu0-use-vf1-vf31 enables the EE vector operations. */
#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
typedef long Pair __attribute__((mode(V2DI)));

static inline Vec add(Vec a, Vec b)
{
    return __builtin_mips5900_vadd(15, a, b, a);
}

static inline Vec setY(Vec v, f32 y)
{
    Words lo;
    /* matching device: interleave the new Y word with the original X. */
    asm("pextlw %0,%1,%2" : "=r"(lo) : "r"(y), "r"(v));
    Pair hi = __builtin_mips5900_pcpyud((Pair)v, (Pair)v);
    return (Vec)__builtin_mips5900_pcpyld(hi, (Pair)lo);
}

static inline f32 maximum(f32 a, f32 b)
{
    f32 r;
    /* matching device: max.s with a result register of its own. */
    asm("max.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}

static inline f32 minimum(f32 a, f32 b)
{
    f32 r;
    /* matching device: min.s with a result register of its own. */
    asm("min.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}

/* The payload of a hit message. */
struct Hit {
    s128 direction, point;
    f32 amount;
    s128 kind;
    s64 serial;
    Hit(s128 d, s128 p, f32 a, s128 k, s64 s)
        : direction(d), point(p), amount(a), kind(k), serial(s) {}
};

struct HitRecord {
    s32 pending;
    Hit hit;
    s32 handled;
};

struct Place {
    f32 speed, lift;
    u8 pad8[8];
    Vec pos, last, next;
    f32 fall, rise;
    u8 pad48[4];
    f32 height, lastHeight, nextHeight;
};

struct Tween {
    f32 value, limit;
    f32 (*update)(f32);
    s32 unkC;
    f32 from, step, to;
};

/* Field names inferred from the frame update. */
struct Mover {
    s32 unk0;
    void *group;
    u8 pad8[8];
    Place place;
    u8 pad70[0x17C - 0x70];
    Tween tween;
    u8 pad198[0x260 - 0x198];
    Vec offset;
    u8 pad270[0x2E8 - 0x270];
    u8 trail[0x68];
    HitRecord record;
    u8 pad3C0[0x10];
    u8 sound[0x34];
    void *parts[2];
    u8 pad40C[0x45C - 0x40C];
    f32 time, rate;
    u8 pad464[0x475 - 0x464];
    u8 grounded;
    u8 pad476[3];
    u8 unk479, unk47A;
    u8 pad47B[2];
    u8 paused;
    u8 pad47E[6];
    s32 frames;
    u8 pad488[0x790 - 0x488];
    Vec velocity;
    u8 pad7A0[0x7C8 - 0x7A0];
    s32 delay;
    f32 duration;
    s32 airborne;
    u8 pad7D4[0x834 - 0x7D4];
    f32 hold, phaseA, phaseB;
    u8 pad840[0x84C - 0x840];
    s32 busy;
    u8 pad850[0x8BC - 0x850];
    f32 timerA;
    u8 pad8C0[4];
    f32 timerB;
    u8 pad8C8[0x910 - 0x8C8];
    bool unk910, unk911;
    u8 pad912[2];
    f32 timerC, pushTime;
    u8 pad91C[4];
    Vec push;
    u8 pad930[0x10];
    u8 effect[0x10];
};

/* The frame step is read as a member, so stores through the mover reload it. */
struct FrameTime {
    f32 step;
};

extern "C" {
extern s64 D_006A2F28;
extern void *D_00697CF8;
extern FrameTime D_00635488;
void func_003435C4(Mover *);
Vec func_0047DACC(Vec, f32);
f32 func_0044C3A8(Vec);
void func_003453B4(Mover *);
void func_003450AC(Mover *);
void func_003556BC(Place *);
void func_00323CD0(void *);
void func_00332610(void *);
void func_0031C4D4(void *);
void func_00344F3C(Mover *);
void func_00348054(void *);
f32 func_00331948(void *);
void func_0034683C(Mover *);
void func_0033C498(void *);
f32 func_0057F658(f32);
}

static inline s64 nextSerial()
{
    return D_006A2F28++;
}

extern "C" void func_003432A8(Mover *self)
{
    if (self->paused)
        func_003435C4(self);
    Vec move = self->velocity;
    if (self->airborne > 0)
        move = setY(move, 0.0f);
    Place *place = &self->place;
    self->place.pos = add(self->place.pos, setY(move, 0.0f));
    Vec pos = func_0047DACC(self->place.pos, 0.0f);
    self->place.pos = pos;
    self->place.next = pos;
    self->place.last = pos;
    self->place.lift = 0.0f;
    self->place.speed = 0.0f;
    f32 height = self->place.height + func_0044C3A8(move);
    self->place.height = height;
    self->place.nextHeight = height;
    self->place.lastHeight = height;
    self->place.rise = 0.0f;
    self->place.fall = 0.0f;
    func_003453B4(self);
    if (self->airborne > 0) {
        func_003450AC(self);
    } else {
        func_003556BC(place);
        if (self->group)
            func_00323CD0(self->group);
        func_00332610(self->trail);
        self->grounded = 0;
    }
    void *list = D_00697CF8;
    self->record.pending = 0;
    self->record.handled = 0;
    Hit hit(0, 0, 0.0f, 0, nextSerial());
    self->record.hit = hit;
    func_0031C4D4(list);
    func_00344F3C(self);
    func_00348054(self->sound);
    self->timerA -= D_00635488.step;
    self->timerB -= D_00635488.step;
    self->frames--;
    self->timerA = maximum(self->timerA, 0.0f);
    self->timerB = maximum(self->timerB, 0.0f);
    if (self->hold > 0.0f)
        self->hold = maximum(self->hold - D_00635488.step, 0.0f);
    f32 rate = self->rate;
    self->phaseA += rate;
    self->phaseB += rate;
    if (--self->delay == 0) {
        self->tween.to = self->tween.from * 0.5f;
        self->tween.from = 0.0f;
        self->tween.step = 0.0f;
        self->tween.limit = self->duration;
        self->tween.value = 0.0f;
        self->tween.value = minimum(self->tween.value, self->tween.limit);
        self->tween.update = func_0057F658;
        self->offset = setY(self->offset, 6.0f);
    }
    self->pushTime -= 1.0f;
    if (self->pushTime <= 0.0f)
        self->push = __builtin_mips5900_vmulf(15, self->push, 0.93f, self->push);
    self->timerC -= D_00635488.step;
    self->timerC = maximum(self->timerC, 0.0f);
    func_00331948(self->effect);
    if (!self->busy)
        self->unk911 = false;
    func_0034683C(self);
    self->unk479 = 0;
    self->unk47A = 0;
    self->time += D_00635488.step;
    self->unk910 = false;
    for (u32 i = 0; i < 2; i++) {
        /* matching device: the array pointer puts the base first in the address sum. */
        void **parts = self->parts;
        if (parts[i])
            func_0033C498(parts[i]);
    }
}

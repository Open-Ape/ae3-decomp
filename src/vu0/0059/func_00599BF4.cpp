#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
typedef long long Pair __attribute__((vector_size(16)));

/* Layouts inferred from the height clamp, the fall and the motion calls. */
struct Params {
    u8 pad[0x74];
    f32 gain, limit;
    u8 pad7C[4];
    f32 turnRate, turnScale;
    u8 pad88[0x9C - 0x88];
    f32 clearance;
};
struct Actor {
    u8 pad[0x10];
    f32 f10, f14;
    u8 pad18[8];
    u128 pos, previous, next;
    f32 f50, f54;
    u8 pad58[4];
    f32 y, oldY, nextY;
    u8 pad68[0x240 - 0x68];
    f32 f240, f244;
    u8 pad248[4];
    f32 f24C, f250, f254;
    u8 pad258[0x474 - 0x258];
    u8 contact;
    u8 pad475[0x860 - 0x475];
    u128 ground;
};
struct Self {
    u8 pad[0x20];
    Actor *actor;
    u8 pad24[0x34 - 0x24];
    s32 mode;
    f32 speed;
};

struct State;

extern "C" {
extern Params *D_00697CF4;
u128 func_0047DACC(u128, f32);
f32 func_0044C3A8(u128);
State *func_003513D0();
s32 func_003439A0(Actor *, s32);
void func_003455A4(Actor *, f32, f32);
void func_00345570(Actor *, f32);
void func_0033449C(Actor *);
}

/* matching device: read the low word as a float after rotating Y into place. */
static inline f32 getY(u128 v)
{
    f32 y;
    __asm__("sll %0,%1,0" : "=r"(y) : "r"(__builtin_mips5900_prot3w((Words)v)));
    return y;
}

static inline u128 setY(u128 v, f32 y)
{
    Words low;
    /* matching device: insert Y while retaining the low word of the input. */
    __asm__("pextlw %0,%1,%2" : "=r"(low) : "r"(y), "r"(v));
    return (u128)__builtin_mips5900_pcpyld(__builtin_mips5900_pcpyud((Pair)v, (Pair)v), (Pair)low);
}

static inline u128 position(Actor *actor) { return setY(actor->pos, actor->y); }
static inline bool above(const u128 &pos, f32 y) { return y < getY(pos); }
static inline void place(Actor *actor, u128 pos)
{
    actor->previous = actor->next = actor->pos = func_0047DACC(pos, 0.0f);
    actor->f10 = actor->f14 = 0.0f;
    actor->oldY = actor->nextY = actor->y = func_0044C3A8(pos);
    actor->f50 = actor->f54 = 0.0f;
}

static inline void setVertical(Actor *actor, f32 v)
{
    actor->f250 = actor->f254 = actor->f24C = v;
    actor->f244 = 0.0f;
    actor->f240 = 0.0f;
}

extern "C" State *func_00599BF4(Self *self)
{
    Actor *actor = self->actor;
    f32 ceiling = getY(actor->ground) + D_00697CF4->clearance;
    if (above(position(actor), ceiling)) {
        place(actor, setY(position(actor), ceiling));
        setVertical(actor, 0.0f);
    }
    f32 margin;
    switch (self->mode) {
    case 2: margin = 10.0f; break;
    case 3: margin = 6.0f; break;
    default: margin = 11.0f; break;
    }
    bool done = false;
    if (actor->contact & 0x10) {
        self->speed = 0.0f;
        done = true;
    } else if (ceiling - margin < actor->y) {
        func_00345570(actor, 0.5f);
        setVertical(actor, 0.0f);
        self->speed *= 0.82f;
        if (self->speed < D_00697CF4->limit)
            done = true;
    } else {
        self->speed -= D_00697CF4->gain;
    }
    setVertical(actor, self->speed);
    State *next;
    if (done) {
        next = func_003513D0();
    } else {
        if (func_003439A0(actor, 2))
            func_003455A4(actor, D_00697CF4->turnScale, D_00697CF4->turnRate);
        else
            func_00345570(actor, 0.96f);
        func_0033449C(actor);
        next = 0;
    }
    return next;
}

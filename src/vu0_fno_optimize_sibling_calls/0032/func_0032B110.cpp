/* Runs one frame of the follower: leans it with the actor, moves its state on and lands it after a jump. */
/* matching device: the folder enables the VU0 vector registers and keeps the last call a normal call. */
#include "common.h"
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
typedef long Pair __attribute__((mode(V2DI)));

static inline Vec add(Vec a, Vec b) { return __builtin_mips5900_vadd(15, a, b, a); }
static inline Vec sub(Vec a, Vec b) { return __builtin_mips5900_vsub(15, a, b, a); }

static inline f32 least(f32 a, f32 b)
{
    f32 r;
    /* matching device: the compiler would fold the minimum of two constants. */
    asm("min.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}

static inline u128 setY(u128 v, f32 y)
{
    Words lo;
    /* matching device: interleave the new Y word with the original X. */
    asm("pextlw %0,%1,%2" : "=r"(lo) : "r"(y), "r"(v));
    Pair hi = __builtin_mips5900_pcpyud((Pair)v, (Pair)v);
    return (u128)__builtin_mips5900_pcpyld(hi, (Pair)lo);
}

static inline f32 getX(Vec v)
{
    f32 x;
    /* matching device: the copy orders the read before the product. */
    u128 lanes = (u128)v;
    /* matching device: take the low word of the vector. */
    asm("sll %0,%1,0" : "=r"(x) : "r"(lanes));
    return x;
}

static inline f32 getY(u128 v) { return getX((Vec)__builtin_mips5900_prot3w((Words)v)); }

static inline f32 dot(Vec a, Vec b)
{
    Vec d = __builtin_mips5900_vmul(15, a, b, a);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    return getX(d);
}

static inline s128 pack(f32 x, f32 y, f32 z, f32 w)
{
    s128 xy = m2c_ee_ppacw_bits(y, x);
    s128 zw = m2c_ee_ppacw_bits(w, z);
    return m2c_ee_ppacw(zw, xy);
}

/* Layouts and names are inferred from the calls and the field accesses. */
typedef f32 (*Curve)(f32);
struct Body {
    u8 pad0[0x20];
    u128 position;
    u8 pad30[0x2C];
    f32 height;
    u8 pad60[0x2B0];
    u128 normal;
    u8 pad320[0x150];
    s32 flags;
    u8 pad474[7];
    bool held;
    u8 pad47C;
    bool landed;
    u8 pad47E[0x3C2];
    s32 action;
    u8 pad844[8];
    s32 locked;
};
struct Owner { u8 pad0[4]; Body *body; };
struct Model { u8 pad0[8]; s32 motion; };
struct Part { u8 pad0[4]; Model *model; };
struct Target { u8 pad0[4]; Part *part; };

struct Blend {
    f32 time, duration;
    Curve curve;
    f32 unkC;
    f32 value, start, end;
};
struct Turn {
    f32 time, duration;
    Curve curve;
    f32 value, start, end;
};
struct Move {
    f32 time, duration;
    Curve curve;
    f32 unkC;
    u128 value, start, end;
};
struct Follower {
    u8 pad0[0x5C];
    f32 clock;
    u8 pad60[4];
    Owner *owner;
    Target *target;
    u8 pad6C[4];
    Move move;
    Turn turn;
    u8 padC8[0x78];
    u128 heading;
    u8 pad150[0x70];
    Blend side, bend;
    u8 pad1F8[8];
    Move entryMove;
    Turn entryTurn;
    u8 pad258[8];
    Move spinMove;
    Turn spinTurn;
    u8 pad2B8[8];
    u128 lean;
    u8 pad2D0[0xDC];
    s32 state;
    u8 pad3B0[4];
    f32 age, idle, fade;
    u8 pad3C0[4];
    s32 pad3C4;
    bool playing, active;
    u8 pad3CA;
    bool hurried, resting;
    u8 pad3CD[7];
    s32 wait;
    s32 effect;
    u8 pad3DC[0x28];
    s32 life, delay;
    u8 pad40C[0x298];
    s32 frames;
};

extern "C" {
extern f32 D_00635488;
extern const f32 D_0070C7F8; /* 0.01f */
u128 func_0034526C(Body *);
f32 func_0034522C(Body *);
f32 func_0057F63C(f32);
void func_003559B0(void *);
/* matching device: the center is declared as u128; the definition takes a float vector. */
s32 func_003564C4(void *, u128, f32);
void func_00345570(Body *, f32);
void func_0035669C(void *);
void func_0033AAEC(Part *);
void func_003556BC(void *);
/* matching device: the argument is declared as s32; the definition takes a pointer. */
s32 func_0031B5E8(s32);
/* matching device: the vector is declared as u128; the definition takes a float vector. */
f32 func_0044C3A8(u128);
void func_0032C7C4(Follower *, s32);
void func_0032CFD4(Follower *);
s32 func_0032CA78(Follower *);
u128 func_0047DACC(u128, f32);
/* matching device: the target is declared as u128; the definition takes a float vector. */
void func_003563C8(void *, u128, f32, f32);
/* matching device: the vector is declared as u128 and the third argument as the curve it holds; the definition takes an integer vector and s32. */
void func_003319A4(void *, u128, Curve, f32);
void func_0032A458(Follower *, const char *, s32, s32, f32);
f32 func_003318A0(void *, f32);
void func_0032B82C(Follower *);
s32 func_001651E4(void *);
void func_00165220(void *);
void func_00168AD8(f32, f32);
void func_0032C39C(Follower *);
void func_0032BED4(Follower *);
void func_0032B110(Follower *self);
}

static inline u128 worldPosition(Follower *self)
{
    f32 height = self->turn.value;
    return func_0047DACC(self->move.value, height);
}
static inline bool charging(Follower *self) { return self->state >= 3 && self->state <= 5; }

void func_0032B110(Follower *self)
{
    Body *body = self->owner->body;
    self->frames--;
    self->active = true;
    u128 position = setY(body->position, body->height);
    if (self->delay <= 0) {
        u128 front = func_0034526C(body);
        f32 zero = 0.0f;
        f32 along = dot((Vec)front, (Vec)self->heading);
        f32 across = getX((Vec)front);
        self->bend.start = self->bend.value;
        self->bend.end = across * 0.34906581f;
        self->bend.time = zero;
        self->bend.duration = 0.7f;
        self->bend.time = least(zero, 0.7f);
        self->bend.curve = func_0057F63C;
        self->side.start = self->side.value;
        self->side.end = along * 0.34906581f;
        self->side.time = zero;
        self->side.duration = 0.5f;
        self->side.time = least(zero, 0.5f);
        self->side.curve = func_0057F63C;
        self->lean = (u128)pack(zero, 10.0f, -self->side.value, zero);
    }
    if (--self->delay == 0)
        func_003559B0(&self->heading);
    if (self->delay <= 0) {
        Vec below = add((Vec)position, (Vec)pack(0, -5.0f, 0, 0));
        if (func_003564C4(&self->move, (u128)below, 12.0f))
            func_00345570(self->owner->body, 0.8f);
    }
    if (self->life > 0) {
        func_0035669C(&self->move);
        if (--self->life != 0)
            return;
    }
    func_0033AAEC(self->target->part);
    func_003556BC(&self->move);
    s32 motion = self->target->part->model->motion;
    if (self->state == 2) {
        self->playing = !(self->entryTurn.duration <= self->entryTurn.time);
        if (func_0031B5E8(motion)) {
            f32 zero = 0.0f;
            u128 origin = setY(0, zero);
            self->entryMove.value = origin;
            self->entryMove.end = origin;
            self->entryMove.start = origin;
            self->entryMove.duration = zero;
            self->entryMove.time = zero;
            f32 facing = func_0044C3A8(0);
            self->entryTurn.value = facing;
            self->entryTurn.end = facing;
            self->entryTurn.start = facing;
            self->entryTurn.duration = zero;
            self->entryTurn.time = zero;
            if (self->fade >= 0.0f) {
                self->fade -= D_00635488;
                if (self->fade <= 0.0f)
                    func_0032C7C4(self, 0);
            }
        }
        return;
    }
    if (self->state == 0) {
        if (func_0031B5E8(motion) || (self->hurried && self->age >= 0.35f))
            self->state = 1;
    } else if (self->state == 6 || self->state == 7) {
        func_0032C39C(self);
    } else if (charging(self)) {
        func_0032BED4(self);
    } else if (self->state == 8) {
        if (--self->wait == 0)
            self->state = 1;
    } else {
        f32 idle = self->idle;
        self->clock = -1.0f;
        if (idle >= 5.0f && !body->held)
            func_0032A458(self, "cmd", 16, 0, 1.0f);
        else if (idle > 0.0f)
            func_0032A458(self, "std", 16, 0, 1.0f);
        self->idle += D_00635488;
    }
    func_0032CFD4(self);
    s32 moved = 0;
    if (!self->resting || func_0034522C(body) != 0.0f)
        moved = func_0032CA78(self);
    if (body->locked == 0 && body->action != 24 && body->action != 18 && body->action != 12) {
        u128 goal = setY(body->position, body->height);
        u128 current = worldPosition(self);
        Vec offset = sub((Vec)goal, (Vec)current);
        f32 rise = getY((u128)offset);
        if (__builtin_fabsf(rise) > 50.0f)
            func_003563C8(&self->move, body->normal, 0.6f, 3.0f);
        if (rise > 4.0f && moved) {
            f32 next = self->spinTurn.value * 0.7f + 0.8f;
            self->spinTurn.value = next;
            self->spinTurn.end = next;
            self->spinTurn.start = next;
            self->spinTurn.duration = 0.0f;
            self->spinTurn.time = 0.0f;
        }
    }
    if (body->landed) {
        func_003319A4(&self->spinMove, 0, func_0057F63C, 0.0f);
        if (!(body->flags & 0x40)) {
            func_0032A458(self, "std", 16, 0, 1.0f);
            self->state = 1;
        }
    }
    if (func_003318A0(&self->turn, self->turn.time) == 1.0f) {
        f32 zero = 0.0f;
        u128 step = setY(self->spinMove.value, self->spinTurn.value);
        Vec raised = add((Vec)self->move.value, (Vec)setY(step, zero));
        self->move.value = (u128)raised;
        u128 place = func_0047DACC(self->move.value, zero);
        self->move.value = place;
        self->move.end = place;
        self->move.start = place;
        self->move.duration = zero;
        self->move.time = zero;
        f32 facing = self->turn.value + func_0044C3A8(step);
        self->turn.value = facing;
        self->turn.end = facing;
        self->turn.start = facing;
        self->turn.duration = zero;
        self->turn.time = zero;
    }
    func_0032B82C(self);
    if (!charging(self)) {
        void *effect = &self->effect;
        if (func_001651E4(effect)) {
            func_00165220(effect);
            /* matching device: form the address of the constant in t4. */
            register const f32 *volume asm("t4") = &D_0070C7F8;
            asm("" : "+r"(volume));
            func_00168AD8(*volume, 0.0f);
        }
    }
    self->age += D_00635488;
}

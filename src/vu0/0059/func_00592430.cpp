#include "common.h"

/* matching device: -mvu0-use-vf1-vf31 enables the vector arithmetic. */
typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
typedef long long Pair __attribute__((vector_size(16)));

struct Settings { u8 pad[0x24]; f32 swing, unused, thrust; };
struct Manager { u8 pad[0xF0]; Settings *settings; };
struct Weapon { u8 pad[0xB4]; u8 tip[4]; };
struct Target {
    u8 pad[0x80];
    u128 position;
    u8 pad90[0xBC - 0x90];
    f32 height;
    u8 padC0[0x3AC - 0xC0];
    s32 mode;
    u8 pad3B0[0x6A4 - 0x3B0];
    s32 stun;

    bool busy() const { return mode >= 3 && mode <= 5; }
    bool open() const { return stun <= 0 && !busy(); }
};
struct Owner {
    u8 pad[4];
    s32 id;
    u8 pad8[0x4C];
    s32 level;

    bool skilled() const { return level >= 4; }
};
typedef f32 (*Ease)(f32);
/* matching device: single max.s instruction. */
static inline f32 Max(f32 a, f32 b)
{
    f32 r;
    asm("max.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}
/* matching device: single min.s instruction. */
static inline f32 Min(f32 a, f32 b)
{
    f32 r;
    asm("min.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}
struct State;
struct Body;
extern "C" State *func_0033E804(Body *, s32, f32, f32);
extern "C" f32 func_0057F658(f32);
struct Body {
    u8 pad[0x20];
    u128 position;
    u8 pad30[0x5C - 0x30];
    f32 height;
    u8 pad60[0xB0 - 0x60];
    f32 low, high;
    Ease ease;
    f32 time, value, rate;
    u8 padC8[0x240 - 0xC8];
    f32 spin, turn;
    u8 pad248[4];
    f32 speed, previous, target;
    u8 pad258[0x3D0 - 0x258];
    Body *sound;
    u8 pad3D4[0x48C - 0x3D4];
    s32 flags;

    State *launch(f32 power, f32 rate_, f32 limit)
    {
        f32 zero = 0.0f;
        /* matching device: keep the first of the two stores to the lower limit. */
        *(volatile f32 *)&low = zero;
        time = zero;
        value = zero;
        rate = rate_;
        high = limit;
        low = Min(zero, limit);
        ease = func_0057F658;
        return func_0033E804(this, 2, power, 140.0f);
    }
    bool rising() const { return speed >= 0.0f; }
    bool falling() const { return !rising(); }
};
struct State;
struct Self {
    u8 pad[0x20];
    Body *body;
    u8 pad24[0x14];
    Owner *owner;
    s32 wait;
};
struct Params { f32 start, end, rate; };
struct Clip { s128 text[2]; Params params; };
struct Track { u8 pad[0x40]; s32 mode; };
struct Player { u8 pad[0x140]; Track *track; };
struct Effect { void (**methods)(Effect *, s32); };

extern "C" {
void *_Znwj(u32);
void func_0031ADC4(void *, f32, f32);
Player *func_0031AF8C(Player *, const Clip *, s32, f32);
void func_0031AE0C(void *, f32, f32, f32);
Effect *func_0032161C();
void func_0032593C(State *, s128, s32);
s32 func_00325F08(Owner *);
State *func_00325F78(Owner *, const char *, s32, const char *, f32);
State *func_00329F94(Owner *);
State *func_0032A00C(Owner *);
s32 func_0032C454(Target *, f32);
s32 func_00343800(Body *);
s32 func_00344C58(Body *);
s32 func_00344CAC(Body *);
s32 func_00344CF4(Body *);
Player *func_00344DA0(Body *);
void func_00344FF8(Body *, s32);
f32 func_0034522C(Body *);
void func_00349B50(Body **, const char *);
s32 func_00350F54(Clip *, const char *, void *);
u128 func_0047DACC(u128, f32);
extern f32 D_00635484;
extern Weapon *D_00697168;
extern Target *D_00697174;
extern Manager *D_00697CF4;
extern const char D_006B2700[], D_006B2728[];
extern const char D_0070C5C0[], D_0070C620[], D_0070C8B0[];
extern const char D_0070CB40[], D_0070CB48[], D_0070CB50[], D_0070CB60[];
extern const s128 D_0070CB20, D_0070CB30;
}

struct State {
    const char *vtable;
    u8 pad04[0xB8 - 4];
    bool chained;
    u8 padB9[0x124 - 0xB9];
    f32 reach;
    f32 elapsed;
    u8 pad12C[0x144 - 0x12C];
    f32 low, high, power;
    u8 *tip;
    s32 voiceLine;
    const char *soundName;
    s32 level;
    u8 pad160[8];
    Owner *owner;
    s32 step;
};
struct Swing : State {
    void init(Owner *source)
    {
        func_0032593C(this, D_0070CB20, source->id);
        elapsed = 0;
        owner = source;
        reach = 2.0f;
        step = 0;
        power = D_00697CF4->settings->swing;
        vtable = D_006B2728;
        low = 13.0f;
        tip = D_00697168->tip;
        voiceLine = 3;
        level = 3;
        high = 17.0f;
        soundName = D_0070C620;
        chained = true;
    }
};
struct Thrust : State {
    void init(Owner *source)
    {
        func_0032593C(this, D_0070CB30, source->id);
        owner = source;
        step = 0;
        vtable = D_006B2700;
        power = D_00697CF4->settings->thrust;
        low = 13.0f;
        high = 25.0f;
        voiceLine = 3;
        soundName = D_0070C620;
        tip = D_00697168->tip;
        level = 2;
    }
};

static inline f32 Low(u128 v)
{
    f32 f;
    /* matching device: copy the low word into a scalar before the square root. */
    asm("sll %0,%1,0" : "=r"(f) : "r"(v));
    return f;
}
static inline f32 Within(f32 lo, f32 v, f32 hi) { return Min(Max(v, lo), hi); }
static inline u128 SetY(u128 v, f32 y)
{
    Pair xy;
    /* matching device: insert a scalar in the second word without disturbing z and w. */
    asm("pextlw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(v));
    Pair zw = __builtin_mips5900_pcpyud((Pair)v, (Pair)v);
    return (u128)__builtin_mips5900_pcpyld(zw, xy);
}
static inline u128 Pack(f32 x, f32 y, f32 z, f32 w)
{
    u128 xy, zw;
    /* matching device: pack each pair of scalar words before combining the halves. */
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (u128)__builtin_mips5900_ppacw((Words)zw, (Words)xy);
}
static inline u128 Add(u128 a, u128 b) { return (u128)__builtin_mips5900_vadd(15, (Vec)a, (Vec)b, (Vec)a); }
static inline u128 Sub(u128 a, u128 b) { return (u128)__builtin_mips5900_vsub(15, (Vec)a, (Vec)b, (Vec)a); }
static inline f32 Length(u128 a)
{
    Vec v = (Vec)a;
    Vec sum = __builtin_mips5900_vmul(15, v, v, v);
    sum = __builtin_mips5900_vaddbc(11, sum, sum, 2, sum);
    sum = __builtin_mips5900_vaddbc(15, sum, sum, 4, sum);
    return __builtin_sqrtf(Low((u128)sum));
}
static inline u128 Eye(Target *target)
{
    f32 height = target->height;
    return func_0047DACC(target->position, height);
}
static inline s32 Near(Body *body)
{
    u128 aim = Add(Eye(D_00697174), Pack(0.0f, 12.0f, 0.0f, 0.0f));
    return Length(Sub(aim, SetY(body->position, body->height))) < 10.0f;
}

static inline State *makeSwing(Self *self)
{
    Swing *made = (Swing *)_Znwj(sizeof(Swing));
    made->init(self->owner);
    return made;
}

static inline State *makeThrust(Self *self)
{
    Thrust *made = (Thrust *)_Znwj(sizeof(Thrust));
    made->init(self->owner);
    return made;
}
/* Picks the next attack while the body is in the air. */
extern "C" State *func_00592430(Self *self)
{
    Body *body = self->body;
    if (!(body->flags & 0x1000)) {
        State *next = 0;
        if (self->owner->skilled() && func_0034522C(body) > 0.0f && D_00697174 && D_00697174->open() &&
            !func_00343800(body)) {
            next = func_00329F94(self->owner);
        } else if (func_00325F08(self->owner)) {
            func_00349B50(&body->sound, D_0070C5C0);
            next = func_00325F78(self->owner, func_00343800(body) ? D_0070CB50 : D_0070CB60, 0, D_0070C8B0, 0.1f);
        }
        if (func_00344CF4(body))
            next = makeSwing(self);
        else if (func_00344CAC(body))
            next = makeThrust(self);
        else if (func_00344C58(body))
            next = func_0032A00C(self->owner);
        if (next)
            return next;
    }

    --self->wait;
    if (!D_00697174 || !func_00343800(body))
        return 0;
    if (!Near(body))
        return 0;
    if (self->wait <= 0 && body->falling()) {
        f32 scale = Within(2.5f, body->speed * -1.75f, 3.75f);
        if (func_0032C454(D_00697174, scale)) {
            self->wait = (s32)(D_00635484 * 15.499998f * 0.016666666f);
            Effect *effect = func_0032161C();
            effect->methods[7](effect, 1);
            return body->launch(scale * 0.5f, scale * -1.25f, scale * 0.08f);
        }
    }
    if (func_0032C454(D_00697174, 1.0f) && body->falling()) {
        func_00344FF8(body, 2);
        f32 speed = body->speed + 1.2f;
        body->spin = body->turn = 0.0f;
        body->previous = body->target = body->speed = speed;
        Clip first;
        Params params;
        func_0031AE0C(&params, 1.0f, 1.0f, 5.0f);
        func_00350F54(&first, D_0070CB40, &params);
        func_0031ADC4(&params, 1.0f, 10.0f);
        Clip second;
        func_00350F54(&second, D_0070CB48, &params);
        Player *player = func_0031AF8C(func_00344DA0(body), &first, 4, 1.0f);
        player->track->mode = 1;
        func_0031AF8C(player, &second, 6, 0.6f);
    }
    return 0;
}

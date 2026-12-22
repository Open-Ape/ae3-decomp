#include "common.h"
#include "m2c_ee_packed.h"

/* matching device: -mvu0-use-vf1-vf31 enables the vector addition. */
typedef float Vec __attribute__((vector_size(16)));

typedef f32 (*Curve)(f32);

enum TweenState { TWEEN_IDLE, TWEEN_ACTIVE };

/* Progress along a curve, shared by the two kinds of tween. */
struct Timer {
    f32 time, duration;
    Curve curve;
};
/* A value that runs from "from" to "to" along a curve. */
struct Tween : Timer {
    f32 value, from, to;
};
struct ActorTween : Timer {
    TweenState active;
    f32 value, from, to;
};
struct Params { f32 start, end, rate; };
struct Clip { s128 key[2]; Params params; };
struct State { void *handler, *adjustment; };
struct Name { s128 lo, hi; };
struct Part { u8 pad[0x40]; s32 enabled; };
struct Node { u8 pad[0x140]; Part *part; };
struct Link { u8 pad[4]; void *item; };
struct Actor {
    void *vtable;
    void *input;
    u8 pad8[0x18];
    s128 position;
    u8 pad30[0x2C];
    f32 height;
    u8 pad60[0xE4];
    ActorTween turn;
    u8 pad160[0xB0];
    s128 velocity;
    u8 pad220[0x20];
    f32 dx, dy;
    u8 pad248[4];
    f32 speedY, targetY, startY;
    u8 pad258[0x8C];
    Link *link;
    u8 timer[0xE8];
    u8 sound[0xBC];
    s32 flags;
    u8 pad490[0x3B0];
    s32 animation;
    u8 pad844[0x74];
    s32 lookMode;
};
struct Action {
    u8 pad[0x20];
    Actor *actor;
    u8 pad24[8];
    State next;
    s32 step;
    u8 pad38[8];
    s128 velocity;
    Tween rise;
    s32 frames;
    u8 pad6C[7];
#ifdef VERSION_SCPS_15096
    bool special;
#else
    bool special, second;
#endif
};

static inline s128 setY(s128 v, f32 y)
{
    s128 lo;
    /* matching device: insert the word before restoring the two high words. */
    __asm__("pextlw %0,%1,%2" : "=r"(lo) : "r"(y), "r"(v));
    return m2c_ee_pcpyld(m2c_ee_pcpyud(v, v), lo);
}

/* matching device: preserve operand order in the scalar minimum. */
static inline f32 least(f32 a, f32 b)
{
    f32 r;
    asm("min.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}

extern "C" {
void func_0031AE0C(Params *, f32, f32, f32);
/* matching device: the matched definition declares the two addresses as s32. */
s32 func_00350F54(Clip *, const char *, Params *);
void *func_00344DA0(Actor *);
Node *func_0031AF8C(void *, Clip *, s32, f32);
s32 func_00351218(Action *);
void func_00344798(Actor *);
/* matching device: the matched definitions take no argument and return s32. The caller passes the input
   object and stores the results as single bytes. */
bool func_00323FD4(void *);
bool func_00323F70(void *);
s32 func_00343800(Actor *);
void func_0035AB88(Name *, const char *);
/* matching device: the matched definition returns its two-halfword result through the first argument. */
void *func_00165578(u16 *, Name *, Vec);
u8 *func_001652F0(u16 *);
void func_0033A980(void *, s32);
void func_0020C0F8(f32, f32, f32, f32);
void func_00168AD8(f32, f32);
void func_00332428(void *, s32);
void func_003497A8(void *, s32);
void func_00349B50(void *, const char *);
void func_00345520(Actor *, f32);
f32 func_0057F658(f32);
f32 func_003317FC(f32);
extern const char D_00709D50[], D_00709DD0[], D_00709DE0[];
extern const State D_00709DC8;
extern f32 D_00635484;
}

extern "C" void func_005811EC(Action *self)
{
    u16 handle[2];
    Name key;
    Clip clip;
    Params params;
    Actor *actor = self->actor;
    actor->flags = 0xB2B0;
    actor->lookMode = 0;
    actor->animation = 43;
    func_00344798(actor);
    self->step = 0;
    self->velocity = setY(setY(actor->velocity, actor->speedY), 0.0f);
    actor->targetY = actor->startY = actor->speedY = 0.0f;
    actor->dx = actor->dy = 0.0f;
#ifdef VERSION_SCPS_15096
    void *input = actor->input;
    self->special = func_00323FD4(input);
#else
    bool special = func_00323FD4(actor->input);
    void *input = actor->input;
    self->special = special;
    self->second = func_00323F70(input);
#endif
    f32 angle, duration, height;
    s32 delay;
    if (self->special) {
        if (func_00323F70(actor->input)) {
            angle = 0.0f;
            delay = 0;
            duration = 0.5f;
        } else {
            duration = 0.7f;
            delay = 8;
            angle = 6.28318453f;
            func_00168AD8(0.3f, 0.4f);
        }
        height = 4.0f;
        if (!func_00343800(actor))
            height = 14.0f;
        func_0035AB88(&key, D_00709D50);
        Vec pos = (Vec)setY(actor->position, actor->height);
        Vec offset = (Vec)m2c_ee_vec4_bits(0.0f, 9.0f, 0.0f, 0.0f);
        func_00165578(handle, &key, __builtin_mips5900_vadd(15, pos, offset, pos));
        func_001652F0(handle)[1] = 1;
        func_0033A980(actor->link->item, 11);
        func_0020C0F8(0.3f, 3.0f, 0.6f, 0.0f);
    } else {
        angle = 0.0f;
        height = 10.0f;
        delay = 0;
        duration = 0.35f;
    }
    f32 rest = 0.0f;
    self->rise.time = rest;
    self->rise.duration = duration;
    self->rise.value = rest;
    self->rise.from = rest;
    self->rise.to = height;
    self->rise.time = least(rest, duration);
    self->rise.curve = func_0057F658;
    self->frames = (s32)((delay + 0.499998987f) * D_00635484 * 0.016666666f);
    actor->turn.time = rest;
    actor->turn.duration = 0.6f;
    actor->turn.from = actor->turn.value;
    actor->turn.time = least(rest, 0.6f);
    actor->turn.curve = func_003317FC;
    actor->turn.to = angle;
    actor->turn.active = TWEEN_ACTIVE;
    func_0031AE0C(&params, 2.8f, 0.0f, 27.0f);
    func_00350F54(&clip, D_00709DD0, &params);
    Node *node = func_0031AF8C(func_00344DA0(actor), &clip, 0, 1.0f);
    node->part->enabled = 1;
    func_00332428(actor->timer, 8);
#ifdef VERSION_SCPS_15096
    func_003497A8(actor->sound, 37);
#else
    func_003497A8(actor->sound, 38);
#endif
    func_00349B50(actor->sound, D_00709DE0);
    func_00345520(actor, -156.0f);
    void *handler = D_00709DC8.handler;
    void *adjustment = D_00709DC8.adjustment;
    self->next.handler = handler;
    self->next.adjustment = adjustment;
    func_00351218(self);
}

#include "common.h"

/* matching device: -mvu0-use-vf1-vf31 makes the VU constant available. */
typedef float Vec __attribute__((vector_size(16)));
register Vec unit asm("vf0");

struct Action;
typedef struct { s32 first, second; } Handler;
struct Name { s128 lo, hi; };
/* matching device: the name passed to effects_playAt has its own type, so it keeps its own stack slot. */
struct Text { s64 w[4]; } __attribute__((aligned(16)));
struct Effect { s32 words[4]; };
struct Model { u8 pad0[0x40]; s128 position; };
struct Actor { u8 pad0[0x14]; Model *model; };
struct Action {
    void *vtable;
    Actor *actor;
    Handler handler;
    s32 kind;
    u8 pad14[0x2C];
    s128 direction;
    u8 pad50[4];
    f32 elapsed, duration;
    u8 pad5C[0x18];
    bool started;
};

extern "C" {
extern const Name D_00704A40, D_00704A60;
extern const Handler D_00704A80;
extern f32 game_pictureTime;
void Puppet_turnTo(Model *, s128);
void Puppet_setDirection(Model *, s128);
s32 monkeyBody_canThrowGadget(Actor *);
void monkeyBody_throwGadgetTo(Actor *, Vec);
void effects_playAt(Effect *, const Text *, s128);
s32 sound_playAt(const Name *, s128, s32, s32, s32, s32, s32, f32);
void monkey_playJumpSound(s128, s32);
s32 monkeyProcess_update(Action *, s32);
}

static inline Vec normalized(Vec v)
{
    Vec d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, d, 1));
    d = __builtin_mips5900_vmulf(15, v, inv, d);
    return d;
}

static inline Vec negated(Vec v)
{
    Vec zero = __builtin_mips5900_vsub(15, unit, unit, v);
    zero = __builtin_mips5900_vsub(15, zero, v, zero);
    return zero;
}

static inline void spawn(const Name &source, const s128 &position)
{
    Effect effect;
    Text copy;
    Name name;
    copy = *(const Text *)&source;
    name = source;
    effects_playAt(&effect, &copy, position);
}

static inline void playSound(const Name &source, s128 position)
{
    Name name = source;
    sound_playAt(&name, position, 64, 64, 0, 0, 0, 1.0f);
}

static inline void setState(Action *self, const Handler &source)
{
    /* The stack copies are kept by the EE compiler. */
    Handler copy, next;
    s32 a = source.first, b = source.second;
    copy.first = a;
    copy.second = b;
    self->handler.first = a;
    next.first = a;
    self->handler.second = b;
    self->started = true;
    next.second = b;
}

/* First step of a jump: turns to the target until the feet leave the ground; before a jump into water the monkey
 * throws away its gadget. */
extern "C" s32 monkey_JumpProcess_takeOff(Action *self, s32 arg)
{
    Actor *actor = self->actor;
    Model *model = actor->model;
    self->elapsed += game_pictureTime;
    if (self->elapsed < self->duration) {
        Puppet_turnTo(model, self->direction);
        return 0;
    }
    Puppet_setDirection(model, self->direction);
    if (self->kind == 2 && monkeyBody_canThrowGadget(actor))
        monkeyBody_throwGadgetTo(actor, normalized(negated((Vec)self->direction)));
    if (self->kind == 1) {
        spawn(D_00704A40, model->position);
        playSound(D_00704A60, model->position);
    } else {
        monkey_playJumpSound(model->position, 0);
    }
    setState(self, D_00704A80);
    return monkeyProcess_update(self, arg);
}

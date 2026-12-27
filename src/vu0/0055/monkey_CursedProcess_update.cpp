#include "common.h"

/* matching device: -mvu0-use-vf1-vf31 enables the vector arithmetic. */
typedef float Vec __attribute__((vector_size(16)));
/* matching device: vf0 supplies the constant W lane. */
register Vec unit asm("vf0");

/* Layouts inferred from the uses below. */
/* matching device: a name held as two float vectors, whose loads stay behind the pointer loads. */
struct Name { Vec lo, hi; };
struct Model { u8 pad[0x40]; s128 position; };
struct Actor { u8 pad[0x14]; Model *model; };
struct Turn {
    void *vt;
    Actor *actor;
    u8 pad8[0x58];
    Vec position;
    Vec direction;
    s32 delay;
    f32 angle;
    f32 speed;
    bool silent;
};

extern "C" {
extern const Name D_007052E0;
s32 Puppet_setMotion(Model *, const Name *, s32, s32, f32);
void Puppet_applyMotions(Model *);
f32 Puppet_getMotionLength(Model *, s32, s32);
/* matching device: the position is a float vector here; the definition takes an integer quadword pointer. */
void Puppet_setPosition(Model *, const Vec *);
s32 TriggerWatch_isOn(s32 *);
void monkey_playHurtSounds(s128);
void Puppet_setAngle(Model *, f32);
void monkeyBody_setMood(Actor *, s32);
/* matching device: the vector is passed as floats here; the definition takes an integer quadword. */
void Puppet_setDirection(Model *, Vec);
f32 Puppet_getAngle(Model *);
}

static inline Vec axisY()
{
    Vec v;
    v = __builtin_mips5900_vsub(13, unit, unit, v);
    return __builtin_mips5900_vaddbc(2, unit, unit, 8, v);
}

static inline Vec cross(Vec a, Vec b)
{
    return __builtin_mips5900_vopmsub(__builtin_mips5900_vopmula(a, b), b, a);
}

static inline Vec scale(Vec v, f32 k) { return __builtin_mips5900_vmulf(15, v, k, v); }
static inline Vec sub(Vec a, Vec b) { return __builtin_mips5900_vsub(15, a, b, a); }

static inline void play(Model *model, const Name &source)
{
    Name name = source;
    if (Puppet_setMotion(model, &name, 0, 0, 0.0f))
        Puppet_applyMotions(model);
}

static inline void moveTo(Model *model, const Vec &position) { Puppet_setPosition(model, &position); }

/* Keeps the cursed monkey 6.5 units below its mark each frame and spins it while its trigger is on; a hit makes it
 * spin faster for a while. */
extern "C" s32 monkey_CursedProcess_update(Turn *self)
{
    Actor *actor = self->actor;
    Model *model = actor->model;
    play(model, D_007052E0);
    Puppet_getMotionLength(model, 0, 0);
    moveTo(model, sub(self->position, scale(axisY(), 6.5f)));
    if ((u8)TriggerWatch_isOn(&self->delay)) {
        if (self->silent) {
            self->silent = false;
            self->speed = 0.8f;
            monkey_playHurtSounds(model->position);
        }
        if (self->speed < 0.168f)
            self->speed = self->speed + 0.002f;
        else if (self->speed > 0.17999999f)
            self->speed = self->speed - 0.01f;
        else
            self->speed = 0.17f;
        self->angle += self->speed;
        Puppet_setAngle(model, self->angle);
        if (self->speed > 0.17f)
            monkeyBody_setMood(actor, 2);
        else
            monkeyBody_setMood(actor, 0);
    } else {
        Puppet_setDirection(model, cross(axisY(), self->direction));
        self->angle = Puppet_getAngle(model);
    }
    return 0;
}

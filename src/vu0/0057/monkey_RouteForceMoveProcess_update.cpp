#include "common.h"

/* Moves an actor's model from its start position to a target over time. Names are guesses from the field uses. */
typedef float Vec __attribute__((vector_size(16)));

struct Name {
    u128 lo, hi;
};

struct Model {
    u8 pad[0x40];
    Vec pos;
};

struct Data {
    u8 pad[0x3B4];
    f32 speed;
};

struct Source {
    u8 pad[0x220];
    Name name;
};

struct Actor {
    u8 pad[8];
    Data *data;
    s32 pad0C;
    Source *source;
    Model *model;
};

struct Entry {
    u8 pad[0x20];
    Name name;
};

struct Target {
    u8 pad[0x20];
    Vec pos;
    u8 pad30[0x10];
    Entry *entries;
    s32 count;
};

struct Action {
    void *vt;
    Actor *actor;
    Target *target;
    s32 pad0C;
    Vec start, end;
    union {
        f32 elapsed;
        s32 elapsedBits;
    };
    f32 duration;
};

extern "C" {
extern f32 game_pictureTime;
/* matching device: the third argument is passed as a word; the definition takes a byte. */
s32 Puppet_setMotion(Model *, const Name *, s32, s32, f32);
void Puppet_applyMotions(Model *);
f32 Puppet_getMotionLength(Model *, s32, s32);
f32 Vector_dot(Vec, Vec);
void Puppet_setPosition(Model *, const Vec *);
/* matching device: the vector is passed as floats here; the definition takes a 16-byte structure. */
void Puppet_turnTo(Model *, Vec);
/* matching device: the null second argument is passed as a word and the result is ignored. */
void monkeyBody_findTriangle(Actor *, s32);

static inline void play(Model *model, const Name *name)
{
    if (Puppet_setMotion(model, name, 0, 0, 0.0f))
        Puppet_applyMotions(model);
}

/* Moves the monkey in a straight line to the point, without regard to obstacles, with the motion named there or its
 * usual one. */
s32 monkey_RouteForceMoveProcess_update(Action *self)
{
    Actor *actor = self->actor;
    Model *model = actor->model;

    if (self->elapsed < 0.0f) {
        Target *target = self->target;
        Source *source = actor->source;
        if (target->count < 2)
            play(model, &source->name);
        else
            play(model, &target->entries->name);
        Puppet_getMotionLength(model, 0, 0);

        self->start = model->pos;
        self->end = self->target->pos;
        Vec path = __builtin_mips5900_vsub(15, self->end, self->start, self->start);
        self->duration = __builtin_sqrtf(Vector_dot(path, path)) / actor->data->speed;
        /* matching device: clear the timer with an integer store. */
        self->elapsedBits = 0;
        return 0;
    }

    self->elapsed += game_pictureTime;
    if (self->elapsed < self->duration) {
        f32 t = self->elapsed / self->duration;
        Vec from = __builtin_mips5900_vmulf(15, self->start, 1.0f - t, self->start);
        Vec to = __builtin_mips5900_vmulf(15, self->end, t, self->end);
        Vec pos = __builtin_mips5900_vadd(15, from, to, from);
        Puppet_setPosition(model, &pos);
        Puppet_turnTo(model, __builtin_mips5900_vsub(15, self->end, self->start, self->end));
        return 0;
    }

    Puppet_setPosition(model, &self->end);
    monkeyBody_findTriangle(actor, 0);
    return 2;
}
}

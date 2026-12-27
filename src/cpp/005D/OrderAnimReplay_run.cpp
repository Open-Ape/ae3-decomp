// Steps a timed motion on the owner model: plays it from its own clock, or follows a value of a named source actor.
// Returns 1 when the motion is held at a fixed time or has ended.
#include "common.h"
#include "game/entity/parts.h"

/* Layouts and field names are inferred from the accesses and calls. */
struct Name { s128 q[2]; };
struct Motion;
struct Model { u8 pad[0xFC]; Motion *motion; };
struct Owner { u8 pad[0x20]; Model *model; };
struct Value { u8 pad[0x10]; f32 number; };
struct Actor { struct Table { void *field0, *field4; Value *(*find)(Actor *, s128); } *vt; };
struct Action {
    u8 pad[0x50];
    Name motion;
    char source[32];
    s32 count;
    f32 speed, length, time;
};

extern "C" {
extern f32 game_pictureTime;
extern s128 D_007176B0; /* "Trigger" */
Entity *entities_findByName(const char *);
/* matching device: both arguments are pointers; the definition takes the same words as integers. */
void Animator_setMotionByName(Motion *, const Name *);
void Animator_setFirstTime(Motion *, f32);
/* matching device: the first argument is a pointer; the definition takes the same word as an integer. */
f32 Animator_getLength(Motion *, s32);
s32 Model_setTime(Model *, f32);
s32 OrderAnimReplay_run(Action *, Owner *);
}

static inline s32 Length(const char *text)
{
    s32 n = 0;
    s32 c = *text++;
    while (c) {
        /* matching device: read the characters after the first one as unsigned bytes. */
        c = *(const u8 *)text++;
        n++;
    }
    return n;
}

/* matching device: truncate in place with the FPU-only conversion pair. */
static inline void Truncate(f32 &x)
{
    __asm__("cvt.w.s %0,%0\n\tcvt.s.w %0,%0" : "+f"(x));
}

s32 OrderAnimReplay_run(Action *self, Owner *owner)
{
    if (Length(self->source) == 0) {
        Model *model = owner->model;
        Motion *motion = model->motion;
        if (self->speed == 0.0f) {
            Animator_setMotionByName(motion, &self->motion);
            Animator_setFirstTime(motion, self->time);
            Model_setTime(model, self->time);
            return 1;
        }
        if (self->time < 0.0f) {
            Animator_setMotionByName(motion, &self->motion);
            self->length = Animator_getLength(motion, 0);
            self->time = 0.0f;
        } else {
            self->time += self->speed * game_pictureTime;
        }
        if (self->length * self->count <= self->time && self->speed > 0.0f) {
            Animator_setFirstTime(motion, self->length);
            Model_setTime(model, self->length);
            return 1;
        }
        f32 t = 0.0f;
        if (self->time < t) {
            Animator_setFirstTime(motion, t);
            Model_setTime(model, t);
            return 1;
        }
        t = self->time / self->length;
        Truncate(t);
        t *= self->length;
        t = self->time - t;
        Animator_setFirstTime(motion, t);
        Model_setTime(model, t);
    } else {
        Entity *source = entities_findByName(self->source);
        f32 rate = ((TriggerPart *)source->query(D_007176B0))->value;
        Model *model = owner->model;
        Motion *motion = model->motion;
        if (motion) {
            Animator_setMotionByName(motion, &self->motion);
            f32 t = Animator_getLength(motion, 0) * rate;
            Animator_setFirstTime(motion, t);
            Model_setTime(model, t);
        }
    }
    return 0;
}

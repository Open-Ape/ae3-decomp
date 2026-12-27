#include "common.h"
typedef struct { void *obj; s32 data[9]; } Timer;
typedef struct { s128 a, b; } Name;
typedef struct { u8 pad[0x14]; void *model; } Actor;
typedef struct {
    void *vt;
    Actor *actor;
    u8 pad[0x14];
    Timer timer;
    u8 pad44;
    u8 played;
    s32 index;
} Action;
typedef struct { const char *name; f32 time; const char *sound; } Step;
extern const Step D_006B0C58[];
s32 MonkeyMotion_isOver(void **);
f32 MonkeyMotion_getTime(void *);
Name Octaword_fromText(const char *);
Timer MonkeyMotion_construct(void *, Name *, f32);
s32 sound_play(const Name *);

/* Last step of a net attack that caught the player: plays a list of motions with sounds, in which the monkey stands,
 * looks and scratches itself. */
s32 monkey_NetProcess_playCaughtScene(Action *self)
{
    Timer tmp;
    Name name;
    Timer *timer = &self->timer;
    if (timer->obj && MonkeyMotion_isOver(&timer->obj)) {
        ++self->index;
        if (!D_006B0C58[self->index].name)
            return 2;
        timer->obj = 0;
    }
    const Step *step = &D_006B0C58[self->index];
    if (!self->timer.obj) {
        void *model = self->actor->model;
        name = Octaword_fromText(step->name);
        tmp = MonkeyMotion_construct(model, &name, step->time);
        *timer = tmp;
        self->played = 0;
    } else if (step->sound && !self->played && MonkeyMotion_getTime(timer) > 0.2f) {
        name = Octaword_fromText(step->sound);
        sound_play(&name);
        self->played = 1;
    }
    return 0;
}

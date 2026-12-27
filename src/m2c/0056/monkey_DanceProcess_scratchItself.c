#include "common.h"

typedef struct { s128 a, b; } Name;
/* The owner supplies a model at 0x14. The action compares two time fields. */
typedef struct { u8 pad[0x14]; void *model; } Actor;
typedef struct {
    void *vt;
    Actor *owner;
    u8 pad[8];
    f32 step;
    u8 gap[8];
    f32 duration, time;
} Action;
extern const Name D_007069D0;
void Puppet_applyMotions(void *);
s32 Puppet_setMotion(void *, const Name *, s32, s32, f32);
void Puppet_setRate(void *, u32, f32);
f32 Puppet_getMotionLength(void *, s32, s32);

/* Last step of the dance: the monkey scratches itself for a moment, then the action is over. */
s32 monkey_DanceProcess_scratchItself(Action *p)
{
    f32 time = p->time;
    void *model = p->owner->model;
    if (time < 0.0f) {
        p->time = 0.0f;
        Name name = D_007069D0;
        if (Puppet_setMotion(model, &name, 0, 0, 0.0f))
            Puppet_applyMotions(model);

        p->duration = Puppet_getMotionLength(model, 0, 0) * 0.5f;
        Puppet_setRate(model, 0, 2.0f);
    } else {
        p->time = time + p->step;
    }
    f32 now = p->time;
    f32 duration = p->duration;
    return duration <= now ? 2 : 0;
}

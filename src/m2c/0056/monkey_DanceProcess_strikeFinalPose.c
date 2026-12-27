#include "common.h"

typedef struct { int first, second; } State;
typedef struct { s128 v[2]; } Name;
typedef struct { u8 pad[0x11D]; _Bool near; } Body;
typedef struct { u8 pad[0x14]; Body *body; } Actor;
typedef struct {
    void *vt;
    Actor *actor;
    State state;
    f32 step;
    u8 pad14[8];
    f32 end;
    f32 timer;
} Action;
const State monkey_DanceProcess_Step_ScratchItself;
extern Name D_00706980;
extern Name D_007069A0;
int D_006499C0;
int Puppet_setMotion(Body *, Name, int, int, f32);
void Puppet_applyMotions(Body *);
f32 Puppet_getMotionLength(Body *, int, int);
int monkeyProcess_update(void *, int);

/* The monkey strikes its last pose after the dance and holds it for 2 seconds. */
int monkey_DanceProcess_strikeFinalPose(Action *p, int arg)
{
    f32 zero = 0.0f;
    Body *body = p->actor->body;
    if (p->timer < zero) {
        int g, c, lim, r;
        f32 *end;
        u8 cc;
        p->timer = zero;
        g = D_006499C0;
        end = &p->end;
        c = 0;
        lim = 1;
        if (g == 0 || g == lim)
            c = 1;
        cc = c;
        r = Puppet_setMotion(body, cc ? D_00706980 : D_007069A0, 0, 0, 0.0f);
        if (r)
            Puppet_applyMotions(body);
        *end = Puppet_getMotionLength(body, 0, 0);
    } else {
        p->timer += p->step;
    }
    if (p->end + 2.0f <= p->timer) {
        State copy, next;
        next = monkey_DanceProcess_Step_ScratchItself;
        p->state.first = next.first;
        copy.first = next.first;
        p->state.second = next.second;
        copy.second = next.second;
        p->timer = -1.0f;
        return monkeyProcess_update(p, arg);
    }
    body->near = p->end - p->step <= p->timer;
    return 0;
}

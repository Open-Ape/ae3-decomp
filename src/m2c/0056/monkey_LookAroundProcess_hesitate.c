#include "common.h"

typedef struct { int first, second; } State;
typedef struct { s128 a, b; } Name;
typedef struct Body { u8 pad[0x40]; u128 pos; } Body;
typedef struct Param { u8 pad[0x340]; f32 wait; } Param;
typedef struct Actor { u8 pad[8]; Param *param; u8 padC[8]; Body *body; } Actor;
typedef struct Action {
    void *vt;
    Actor *actor;
    State state;
    u8 pad10[4];
    f32 timer;
} Action;
const State monkey_LookAroundProcess_Step_Look;
extern const Name D_00705570;
f32 game_pictureTime;
int Puppet_setMotion(Body *, Name, int, int, f32);
void Puppet_applyMotions(Body *);
f32 Puppet_getMotionLength(Body *, int, int);
int monkeyProcess_update(void *, int);

/* Lets the suspicious monkey stand still for the time set in its profile before it looks around. */
int monkey_LookAroundProcess_hesitate(Action *p, int arg)
{
    Actor *actor = p->actor;
    Body *body = actor->body;
    f32 zero;
    Name nm;
    State copy, next;
    if ((arg & 1) == 1)
        return 1;
    zero = 0.0f;
    if (p->timer < zero) {
        nm = D_00705570;
        if (Puppet_setMotion(body, nm, 0, 0, zero))
            Puppet_applyMotions(body);
        Puppet_getMotionLength(body, 0, 0);
        p->timer = zero;
    } else {
        p->timer += game_pictureTime;
    }
    if (p->timer < actor->param->wait)
        return 0;
    next = monkey_LookAroundProcess_Step_Look;
    p->state.first = next.first;
    copy.first = next.first;
    p->state.second = next.second;
    copy.second = next.second;
    p->timer = -1.0f;
    return monkeyProcess_update(p, arg);
}

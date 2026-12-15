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
const State D_00705560;
extern const Name D_00705570;
f32 D_00635488;
int func_00276B68(Body *, Name, int, int, f32);
void func_002767F4(Body *);
f32 func_002773D4(Body *, int, int);
int func_00316174(void *, int);

int func_00560DF0(Action *p, int arg)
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
        if (func_00276B68(body, nm, 0, 0, zero))
            func_002767F4(body);
        func_002773D4(body, 0, 0);
        p->timer = zero;
    } else {
        p->timer += D_00635488;
    }
    if (p->timer < actor->param->wait)
        return 0;
    next = D_00705560;
    p->state.first = next.first;
    copy.first = next.first;
    p->state.second = next.second;
    copy.second = next.second;
    p->timer = -1.0f;
    return func_00316174(p, arg);
}

#include "common.h"

typedef struct { int first, second; } State;
typedef struct { s128 v[2]; } Name;
typedef struct { s128 m[9]; } Pose;
typedef struct { u8 pad[0x50]; u128 dir; } Body;
typedef struct { u8 pad[0x14]; Body *body; } Actor;
typedef struct {
    void *vt;
    Actor *actor;
    State state;
    u8 pad10[8];
    char *param;
    u8 pad1C[4];
    u128 v20;
    f32 end;
    f32 timer;
} Action;
extern Name D_00708EF0;
extern Name D_00708F10;
extern f32 D_00635488;
int func_00276B68(Body *, void *, int, int, f32);
void func_002767F4(Body *);
f32 func_002773D4(Body *, int, int);
Pose func_00314640(Body *, u128, u128, f32);
void func_0030FDCC(Actor *, Name, void *);

int func_0057E474(Action *p)
{
    f32 zero = 0.0f;
    Actor *actor = p->actor;
    Body *body = actor->body;
    if (p->timer < zero) {
        if (func_00276B68(body, p->param + 0x40, 0, 0, zero))
            func_002767F4(body);
        p->end = func_002773D4(body, 0, 0);
        p->timer = zero;
    }
    p->timer += D_00635488;
    if (p->end <= p->timer)
        return 2;
    {
        Pose pose = func_00314640(body, p->v20, body->dir, 1.0f - p->timer / p->end);
        Name n;
        n = D_00708EF0;
        func_0030FDCC(actor, n, &pose);
        n = D_00708F10;
        func_0030FDCC(actor, n, &pose.m[4]);
    }
    return 0;
}

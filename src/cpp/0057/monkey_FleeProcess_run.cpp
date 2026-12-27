#include "common.h"

/* Path and request slots inferred from their replacement and release calls. */
struct Obj { virtual ~Obj(); };
struct State { int first, second; };
struct Path { u8 data[0x14]; };
struct Body { u8 pad[0x40]; u128 pos; };
struct Owner {
    u8 pad[0x14];
    Body *body;
    u8 pad18[8];
    void **position;
    u8 pad24[8];
    int arg2C;
    int target;
    u8 pad34[12];
    int flag;
};
struct Action {
    void *vt;
    Owner *owner;
    State state;
    Obj *task;
    int pad14;
    Path *path;
    int pending;
};

extern "C" {
extern const State D_007081E0;
void *_Znwj(unsigned int);
void _ZdlPv(void *);
s128 senses_getTarget(void **);
void AreaPath_construct(void *, int, u128, int, u128, int, float);
void AreaPath_destruct(Path *);
Obj *monkeyProcess_createWalk(Owner *, Path *, int);
int monkeyBody_getEvent(Owner *);
int monkeyTask_update(Obj **, int, int, int);
int monkeyProcess_update(Action *, int);

int monkey_FleeProcess_run(Action *p, int arg)
{
    Owner *owner = p->owner;
    void **position = owner->position;
    int r;
    if (!p->task) {
        u128 pos = owner->body->pos;
        u128 goal = senses_getTarget(position);
        Path *n = (Path *)_Znwj(sizeof(Path));
        int value = owner->arg2C;
        AreaPath_construct(n, owner->target, pos, value, goal, 0, 100.0f);
        Path *old = p->path;
        if (n != old) {
            if (old) {
                AreaPath_destruct(old);
                _ZdlPv(old);
            }
            p->path = n;
        }
        Obj *task = monkeyProcess_createWalk(owner, p->path, 1);
        delete p->task;
        p->task = task;
    }
    if (!owner->flag)
        p->pending = monkeyBody_getEvent(owner);
    if (monkeyTask_update(&p->task, arg, p->pending != 0, 0)) {
        Path *old = p->path;
        if (old) {
            AreaPath_destruct(old);
            _ZdlPv(old);
            p->path = 0;
        }
        if (owner->flag)
            p->pending = 0;
        if (p->pending) {
            State copy, next;
            next = D_007081E0;
            p->state.first = next.first;
            copy.first = next.first;
            p->state.second = next.second;
            copy.second = next.second;
        }
        r = monkeyProcess_update(p, arg);
    } else {
        r = 0;
    }
    return r;
}
}

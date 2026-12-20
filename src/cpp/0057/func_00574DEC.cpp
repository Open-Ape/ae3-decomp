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
s128 func_003167D4(void **);
void func_002207D4(void *, int, u128, int, u128, int, float);
void func_00220A78(Path *);
Obj *func_00317538(Owner *, Path *, int);
int func_0030FF80(Owner *);
int func_003161B8(Obj **, int, int, int);
int func_00316174(Action *, int);

int func_00574DEC(Action *p, int arg)
{
    Owner *owner = p->owner;
    void **position = owner->position;
    int r;
    if (!p->task) {
        u128 pos = owner->body->pos;
        u128 goal = func_003167D4(position);
        Path *n = (Path *)_Znwj(sizeof(Path));
        int value = owner->arg2C;
        func_002207D4(n, owner->target, pos, value, goal, 0, 100.0f);
        Path *old = p->path;
        if (n != old) {
            if (old) {
                func_00220A78(old);
                _ZdlPv(old);
            }
            p->path = n;
        }
        Obj *task = func_00317538(owner, p->path, 1);
        delete p->task;
        p->task = task;
    }
    if (!owner->flag)
        p->pending = func_0030FF80(owner);
    if (func_003161B8(&p->task, arg, p->pending != 0, 0)) {
        Path *old = p->path;
        if (old) {
            func_00220A78(old);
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
        r = func_00316174(p, arg);
    } else {
        r = 0;
    }
    return r;
}
}

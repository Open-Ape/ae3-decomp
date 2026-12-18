#include "common.h"

/* Layout inferred from the 0x40-byte task and the two-word state changes. */
struct State { int first, second; };
struct Task;
typedef void (*TaskMethod)(Task *);
struct Actor { u8 pad[0x20]; int h; };
struct Action {
    void *vt;
    Actor *actor;
    u8 sub[0x10];
    int mode;
    u8 pad1C[4];
    u128 pos;
    State state;
    Task *task;
    u8 pad3C[4];
    bool flag;
};

extern "C" const State D_00707D10, D_00707CD0, D_00707D18, D_00707D20;
extern "C" int func_002EB150();
extern "C" u8 func_00316814(int);
extern "C" void *_Znwj(u32);
extern TaskMethod D_006B1460[];

struct Task {
    TaskMethod *vt;
    /* matching device: order the initial clear and the actor store around the position load. */
    Actor *volatile actor;
    volatile int value;
    int field;
    void *data;
    bool flag;
    u8 pad15[11];
    u128 pos;
    f32 duration;
};

extern "C" int func_003167B0(int);
extern "C" int func_003161B8(void *, int, u8, u8);
extern "C" int func_00316174(void **, int);

/* matching device: the two paths use opposite stack slots for the initial copy. */
static inline void setState(Action *p, const State &source, State &first, State &second)
{
    first = source;
    p->state.first = first.first;
    second.first = first.first;
    p->state.second = first.second;
    second.second = first.second;
}

extern "C" int func_0056FA68(Action *p, int arg)
{
    Actor *actor = p->actor;
    int h = actor->h;
    int r;

    if (!p->task) {
        bool flag = p->mode == 1;
        Task *n = (Task *)_Znwj(sizeof(Task));
        n->vt = D_006B1460;
        n->value = 0;
        u128 pos = p->pos;
        n->actor = actor;
        n->data = p->sub;
        n->flag = flag;
        n->field = 0;
        n->pos = pos;
        n->duration = 10.0f;
        Task *old = p->task;
        if (old)
            old->vt[1](old);
        p->task = n;
    }

    int modeMatch = func_002EB150() == 2;
    modeMatch |= func_002EB150() == 3;
    bool isFirst = func_003167B0(h) == 1;
    int alternate = func_00316814(h);
    if (func_003161B8(&p->task, arg, 0, p->flag || modeMatch || isFirst || alternate)) {
        State next, copy;
        if (p->flag) {
            setState(p, D_00707D10, next, copy);
        } else if (modeMatch) {
            setState(p, D_00707CD0, copy, next);
        } else if (isFirst) {
            setState(p, D_00707D18, copy, next);
        } else if (alternate) {
            setState(p, D_00707D20, copy, next);
        } else {
            /* matching device: share the final return with the callback path. */
            r = 2;
            goto done;
        }
        r = func_00316174(&p->vt, arg);
    } else {
        r = 0;
    }
done:
    return r;
}

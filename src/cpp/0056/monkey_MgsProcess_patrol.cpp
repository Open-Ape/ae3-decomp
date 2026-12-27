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

extern "C" const State monkey_MgsProcess_Step_Hurt, D_00707CD0, D_00707D18, D_00707D20;
extern "C" int mgsStage_getAlertState();
extern "C" u8 senses_isSuspicious(int);
extern "C" void *_Znwj(u32);
extern TaskMethod monkey_MgsPatrolProcess_vtable[];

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

extern "C" int senses_getAlarm(int);
extern "C" int monkeyTask_update(void *, int, u8, u8);
extern "C" int monkeyProcess_update(void **, int);

/* matching device: the two paths use opposite stack slots for the initial copy. */
static inline void setState(Action *p, const State &source, State &first, State &second)
{
    first = source;
    p->state.first = first.first;
    second.first = first.first;
    p->state.second = first.second;
    second.second = first.second;
}

/* Lets the guard patrol until it is hit, there is an alarm, it notices the player or becomes suspicious. */
extern "C" int monkey_MgsProcess_patrol(Action *p, int arg)
{
    Actor *actor = p->actor;
    int h = actor->h;
    int r;

    if (!p->task) {
        bool flag = p->mode == 1;
        Task *n = (Task *)_Znwj(sizeof(Task));
        n->vt = monkey_MgsPatrolProcess_vtable;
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

    int modeMatch = mgsStage_getAlertState() == 2;
    modeMatch |= mgsStage_getAlertState() == 3;
    bool isFirst = senses_getAlarm(h) == 1;
    int alternate = senses_isSuspicious(h);
    if (monkeyTask_update(&p->task, arg, 0, p->flag || modeMatch || isFirst || alternate)) {
        State next, copy;
        if (p->flag) {
            setState(p, monkey_MgsProcess_Step_Hurt, next, copy);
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
        r = monkeyProcess_update(&p->vt, arg);
    } else {
        r = 0;
    }
done:
    return r;
}

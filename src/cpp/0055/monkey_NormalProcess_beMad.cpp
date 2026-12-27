#include "common.h"

/* Field roles inferred from the task dispatch and state stores. */
struct State { int first, second; };
struct Obj { virtual ~Obj(); };
struct Actor { u8 pad[0x20]; int h; u8 pad24[0x28]; f32 value; u8 pad50; bool flag; };
struct Action {
    void *vt;
    Actor *actor;
    int current;
    int initial;
    bool initialized;
    u8 pad11[3];
    u8 sub[0xC];
    State state;
    Obj *task;
    u8 pad2C[4];
    bool b30;
    u8 b31;
    bool flag;
    u8 pad33[0x5D];
    s32 mode;
};
extern "C" const State D_00704E08;
extern "C" const State D_00704E18;
extern "C" const State D_00704DF8;
extern "C" const State D_00704E20;
extern "C" const State D_00704E30;
extern "C" const State D_00704E00;
extern "C" const State D_00704DF0;
extern "C" void *monkeyProcess_createMad(Actor *);
extern "C" int monkeyBody_seesDance(Actor *);
extern "C" int senses_getAlarm(int);
extern "C" int monkeyBody_canPickUpGadget(Actor *);
extern "C" int monkeyTask_update(Obj **, int, u8, u8);
extern "C" int monkeyProcess_update(void *, int);

/* matching device: copy through next first on the mode path. */
#define SET_NEXT(D) \
    next = D; p->state.first = next.first; copy.first = next.first; \
    p->state.second = next.second; copy.second = next.second
/* matching device: copy through the other stack slot on the remaining paths. */
#define SET_COPY(D) \
    copy = D; p->state.first = copy.first; next.first = copy.first; \
    p->state.second = copy.second; next.second = copy.second

/* Step of a monkey without patience: lets it rage and attack as long as its madness lasts, unless it parries, is hurt
 * or sees a dance. */
extern "C" int monkey_NormalProcess_beMad(Action *p, int arg)
{
    Actor *actor = p->actor;
    int r;
    if (!p->task) {
        Obj *n = (Obj *)monkeyProcess_createMad(actor);
        delete p->task;
        p->task = n;
    }
    int a = monkeyBody_seesDance(actor);
    if (monkeyTask_update(&p->task, arg, 0, p->flag || p->mode || a)) {
        State next, copy;
        if (p->mode) {
            SET_NEXT(D_00704E30);
        } else if (p->flag) {
            SET_COPY(D_00704E08);
        } else if (a) {
            SET_COPY(D_00704E18);
        } else if (actor->value > 0.0f) {
            SET_COPY(D_00704DF0);
        } else if (actor->flag && monkeyBody_canPickUpGadget(actor)) {
            int low = D_00704E20.first, high = D_00704E20.second;
            copy.first = low;
            /* matching device: keep the first copy in its stack slot. */
            asm("sw %1,%0" : "=m"(copy.second) : "r"(high));
            p->state.first = low;
            next.first = low;
            p->state.second = high;
            /* matching device: finish the second copy before setting the byte. */
            *(volatile int *)&next.second = high;
            *(volatile u8 *)&p->b31 = 1;
        } else if (senses_getAlarm(actor->h) == 1) {
            SET_COPY(D_00704DF8);
        } else {
            SET_COPY(D_00704E00);
        }
        r = monkeyProcess_update(p, arg);
    } else {
        r = 0;
    }
    return r;
}

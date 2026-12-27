#include "common.h"

typedef struct { int first, second; } State;
typedef struct {
    void *vt;
    char *actor;
    State state;
    void *task;
    int pad;
    int arg;
    char pad2[0x14];
    f32 value;
    u8 flag;
} Action;

extern const State D_00708820;
extern const State D_00708828;
void senses_reset(void *, int);
void *monkeyProcess_createLookAround(void *, int);
int monkeyTask_update(void **, int, int, int);
int monkeyProcess_update(void *, int);

/* Step of a shoveling monkey after it was hit but did not get mad: it looks around and goes on shoveling, or is
 * stunned again by a new hit. */
int monkey_ShovelProcess_lookAround(Action *p, int arg)
{
    char *actor = p->actor;
    int r;
    senses_reset(*(void **)(actor + 0x20), 0);
    if (!p->task) {
        void *task = monkeyProcess_createLookAround(actor, 0);
        {
            void *old = p->task;
            if (old)
                (*(void (***)(void *))old)[1](old);
        }
        p->task = task;
    }
    if (monkeyTask_update(&p->task, arg, 0, p->flag)) {
        State next, copy;
        if (p->flag) {
            next = D_00708828;
            p->state.first = next.first;
            copy.first = next.first;
            p->state.second = next.second;
            copy.second = next.second;
        } else {
            copy = D_00708820;
            p->state.first = copy.first;
            next.first = copy.first;
            p->state.second = copy.second;
            next.second = copy.second;
        }
        r = monkeyProcess_update(p, arg);
    } else {
        r = 0;
    }
    return r;
}

#include "common.h"

typedef struct { int first, second; } State;
typedef struct {
    void *vt;
    char *actor;
    State state;
    u8 flag;
} Action;

extern const State monkey_LookAroundProcess_Step_Look;
extern const State D_00705568;
extern u8 D_00696D04;
void monkeyBody_setMood(void *, int);
void monkeyBody_showQuestion(void *);
int monkeyProcess_update(void *, int);

/* First step: shows a question mark over the monkey and lets it hesitate; skipped by request and in the hard mode of
 * the Snake game. */
int monkey_LookAroundProcess_showQuestion(Action *p, int arg)
{
    char *actor = p->actor;
    State next, copy;
    monkeyBody_setMood(actor, 1);
    if (p->flag || D_00696D04) {
        next = monkey_LookAroundProcess_Step_Look;
        p->state.first = next.first;
        copy.first = next.first;
        p->state.second = next.second;
        copy.second = next.second;
    } else {
        monkeyBody_showQuestion(actor);
        copy = D_00705568;
        p->state.first = copy.first;
        next.first = copy.first;
        p->state.second = copy.second;
        next.second = copy.second;
    }
    return monkeyProcess_update(p, arg);
}

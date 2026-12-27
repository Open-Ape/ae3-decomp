#include "common.h"

typedef struct { int first, second; } State;
typedef struct {
    void *vt;
    char *actor;
    State state;
} Action;

extern const State D_007067F8;
void monkeyBody_resetMentality(void *);
void monkeyBody_endMadness(void *);
void monkeyBody_setMood(void *, int);
void senses_reset(void *, int);
void senses_switchOff(void *);
int monkeyProcess_update(void *, int);

/* First step of the dance: the monkey forgets its anger and its enemy and no longer watches its surroundings. */
int monkey_DanceProcess_calmDown(Action *p, int arg)
{
    char *actor = p->actor;
    void *sub = *(void **)(actor + 0x20);
    State copy, next;
    monkeyBody_resetMentality(actor);
    monkeyBody_endMadness(actor);
    monkeyBody_setMood(actor, 0);
    senses_reset(sub, 0);
    senses_switchOff(sub);
    next = D_007067F8;
    p->state.first = next.first;
    copy.first = next.first;
    p->state.second = next.second;
    copy.second = next.second;
    return monkeyProcess_update(p, arg);
}

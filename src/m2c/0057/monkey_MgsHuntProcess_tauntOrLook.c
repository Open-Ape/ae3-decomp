#include "common.h"

typedef struct { int first, second; } State;
typedef struct { s128 a, b; } Name;
typedef struct {
    void *vt;
    char *actor;
    State state;
    void *task;
} Action;

extern const State monkey_MgsHuntProcess_Step_WalkToSpot;
extern char D_00707E08[];
extern char D_00707E18[];
int senses_seesEnemy(void *);
void Octaword_fromText(Name *, const char *);
void *monkeyProcess_createMotion(void *, Name *, f32, f32);
int monkeyTask_update(void **, int, int, int);
int monkeyProcess_update(void *, int);

/* Lets the guard at its spot make a gesture at the player, probably a taunt, or look ahead if it does not see him;
 * then it walks on. */
int monkey_MgsHuntProcess_tauntOrLook(Action *p, int arg)
{
    char *actor = p->actor;
    if (!p->task) {
        Name name;
        void *task;
        Octaword_fromText(&name, senses_seesEnemy(*(void **)(actor + 0x20)) ? D_00707E08 : D_00707E18);
        task = monkeyProcess_createMotion(actor, &name, 2.0f, 0.0f);
        {
            void *old = p->task;
            if (old)
                (*(void (***)(void *))old)[1](old);
        }
        p->task = task;
    }
    if (monkeyTask_update(&p->task, arg, 0, 0)) {
        State copy, next;
        next = monkey_MgsHuntProcess_Step_WalkToSpot;
        p->state.first = next.first;
        copy.first = next.first;
        p->state.second = next.second;
        copy.second = next.second;
        return monkeyProcess_update(p, arg);
    }
    return 0;
}

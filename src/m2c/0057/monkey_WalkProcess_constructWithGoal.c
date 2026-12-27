#include "common.h"

typedef struct { int first, second; } State;
typedef struct { int f0; int count; } Target;
typedef struct {
    void *vt;
    int actor;
    State state;
    void *task;
    int f14;
    Target *target;
    _Bool many;
    unsigned char mode;
    char pad1E[2];
    u128 pos;
    _Bool done;
} Action;
extern char monkey_WalkProcess_vtable[];
void monkey_WalkProcess_chooseStep(Action *);

void monkey_WalkProcess_constructWithGoal(Action *p, int actor, Target *target, u128 pos, int mode)
{
    State init = {0, 0};
    p->pos = pos;
    /* matching device: retain owner until the initial state is available */
    __asm__("" : "+r"(actor) : "r"(init.first));
    p->actor = actor;
    p->state.first = init.first;
    p->mode = mode;
    int second = init.second;
    /* matching device: fetch the second state word before clearing the task. */
    __asm__ volatile("" : : "r"(second) : "memory");
    p->task = 0;
    /* matching device: keep this state word live across the task store. */
    __asm__("" : "+r"(second) : "m"(p->task));
    p->f14 = 0;
    p->state.second = second;
    /* matching device: finish header stores before checking the target */
    __asm__("" : "+r"(target) : : "memory");
    p->done = 1;
    p->many = target->count >= 2;
    p->vt = monkey_WalkProcess_vtable;
    p->target = target;
    monkey_WalkProcess_chooseStep(p);
}

/* matching device: --param max-pending-list-length=7 orders the two state copies. */
#include "common.h"

/* Layout inferred from the 0x24-byte allocation and the slot 1 release call. */
typedef struct { s32 first, second; } State;
typedef struct Task Task;
typedef void (*TaskMethod)(Task *);

struct Task {
    TaskMethod *vt;
    s32 actorWord;
    State state;
    f32 first;
    s32 second;
    void *value;
    u8 flag;
    u8 pad1D[7];
};
typedef struct {
    void *vt;
    s32 actorWord;
    State state;
    Task *task;
    s32 result;
    u8 flag;
    u8 pad19[7];
    void *value;
} Action;

extern const State monkey_RouteProcess_Step_ChooseNextPoint, D_007085F0;
extern TaskMethod monkey_RouteAlertProcess_vtable[];
void *_Znwj(u32);
int monkeyTask_update(void *, int, u8, u8);
int monkeyProcess_update(void **, int);

/* Step of a route for the action !alert: the monkey watches its target and may attack it, then goes on to the next
 * point. */
int monkey_RouteProcess_beAlert(Action *p, int arg)
{
    s32 actor = p->actorWord;
    State init;
    if (!p->task) {
        Task *task = _Znwj(sizeof(Task));
        init = D_007085F0;
        task->first = 0;
        void *value = p->value;
        u8 flag = p->flag;
        TaskMethod *table = monkey_RouteAlertProcess_vtable;
        /* matching device: keep the flag live across the initial state copy. */
        asm("" : "+r"(flag) : "m"(init));
        task->state.first = init.first;
        task->actorWord = actor;
        task->state.second = init.second;
        task->flag = flag;
        task->vt = table;
        task->value = value;
        task->second = 0;
        Task *old = p->task;
        if (old)
            old->vt[1](old);
        p->task = task;
    }
    if (monkeyTask_update(&p->task, arg, 0, 0)) {
        /* matching device: keep the two stack copies of the transition state. */
        State copy, next;
        next = monkey_RouteProcess_Step_ChooseNextPoint;
        p->state.first = next.first;
        copy.first = next.first;
        p->state.second = next.second;
        copy.second = next.second;
        return monkeyProcess_update(&p->vt, arg);
    }
    return 0;
}

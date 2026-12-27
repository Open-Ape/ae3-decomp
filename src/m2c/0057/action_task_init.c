/* Provisional task layout. The two state copies occupy separate EE stack slots. */
typedef struct { int first, second; } State;
typedef struct { void *vt; int actor; State state; void *task; int pad[3]; int value; } Action;
typedef struct { void *vt; int actor; void *first; unsigned second; int value; } Task;
extern const State monkey_RouteProcess_Step_ChooseNextPoint;
extern char monkey_RouteFreezeProcess_vtable[];
void *_Znwj(unsigned);
int monkeyTask_update(void **, int, int, int);
int monkeyProcess_update(void *, int);

int monkey_RouteProcess_freeze(Action *p, int arg)
{
    int actor = p->actor;
    if (!p->task) {
        Task *task = _Znwj(sizeof(Task));
        int value = p->value;
        task->vt = monkey_RouteFreezeProcess_vtable;
        task->actor = actor;
        task->first = 0;
        task->second = 0;
        task->value = value;
        void *old = p->task;
        if (old)
            (*(void (***)(void *))old)[1](old);
        p->task = task;
    }
    if (monkeyTask_update(&p->task, arg, 0, 0)) {
        State copy, next;
        next = monkey_RouteProcess_Step_ChooseNextPoint;
        p->state.first = next.first;
        copy.first = next.first;
        p->state.second = next.second;
        copy.second = next.second;
        return monkeyProcess_update(p, arg);
    }
    return 0;
}

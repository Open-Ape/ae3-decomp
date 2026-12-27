/* Provisional field types. Keep the separate initial and next state copies. */
typedef struct { int first, second; } State;
typedef struct { void *vt; int actor; State state; void *task; int pad; unsigned char flag; char gap[7]; void *value; } Action;
typedef struct { void *vt; int actor; State state; int first; void *second; void *value; } Task;
extern const State monkey_RouteProcess_Step_ChooseNextPoint, D_00708600;
extern char monkey_RouteAmbushProcess_vtable[];
void *_Znwj(unsigned);
int monkeyTask_update(void **, int, int, int);
int monkeyProcess_update(void *, int);

int monkey_RouteProcess_ambush(Action *p, int arg)
{
    int actor = p->actor;
    State init;
    if (!p->task) {
        Task *task = _Znwj(sizeof(Task));
        task->actor = actor;
        void *value = p->value;
        task->second = 0;
        task->first = 0;
        task->value = value;
        task->vt = monkey_RouteAmbushProcess_vtable;
        init = D_00708600;
        task->state.first = init.first;
        task->state.second = init.second;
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

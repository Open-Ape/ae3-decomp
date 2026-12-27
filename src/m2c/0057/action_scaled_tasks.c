/* Provisional task layout. Keep the allocated pointer live across disposal of the old task. */
typedef struct { int first, second; } State;
typedef struct { void *vt; int actor; State state; void *task; int pad[3]; void *value; } Action;
typedef struct { void *vt; int actor; void *value; int pad[9]; float scale; int tail[3]; } Task;
extern const float D_007085F8[], D_007085FC[];
extern const State monkey_RouteProcess_Step_ChooseNextPoint;
extern char monkey_RouteCrawlProcess_vtable[], monkey_RouteForceMoveProcess_vtable[];
void *_Znwj(unsigned);
int monkeyTask_update(void **, int, int, int);
int monkeyProcess_update(void *, int);

/* Step of a route for the action !crawl: the monkey crawls through a hole to the point, then goes on to the next one. */
int monkey_RouteProcess_crawl(Action *p, int arg)
{
    int actor = p->actor;
    if (!p->task) {
        Task *task = _Znwj(sizeof(Task));
        void *value = p->value;
        task->actor = actor;
        task->value = value;
        task->vt = monkey_RouteCrawlProcess_vtable;
        register Task *owned asm("s0") = task;
        __asm__("" : "+r"(owned));
        register const float *scale asm("t7") = D_007085F8;
        __asm__("" : "+r"(scale) : : "memory");
        task->scale = *scale;
        void *old = p->task;
        if (old)
            (*(void (***)(void *))old)[1](old);
        p->task = owned;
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

/* Step of a route for the action !force_move: the monkey is moved straight to the point, then goes on to the next one. */
int monkey_RouteProcess_forceMove(Action *p, int arg)
{
    int actor = p->actor;
    if (!p->task) {
        Task *task = _Znwj(sizeof(Task));
        void *value = p->value;
        task->actor = actor;
        task->value = value;
        task->vt = monkey_RouteForceMoveProcess_vtable;
        register Task *owned asm("s0") = task;
        __asm__("" : "+r"(owned));
        register const float *scale asm("t7") = D_007085FC;
        __asm__("" : "+r"(scale) : : "memory");
        task->scale = *scale;
        void *old = p->task;
        if (old)
            (*(void (***)(void *))old)[1](old);
        p->task = owned;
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

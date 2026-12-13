/* Provisional task layout. Keep the allocated pointer live across disposal of the old task. */
typedef struct { int first, second; } State;
typedef struct { void *vt; int actor; State state; void *task; int pad[3]; void *value; } Action;
typedef struct { void *vt; int actor; void *value; int pad[9]; float scale; int tail[3]; } Task;
extern const float D_007085F8[], D_007085FC[];
extern const State D_007085C8;
extern char D_006B16E0[], D_006B16C0[];
void *_Znwj(unsigned);
int func_003161B8(void **, int, int, int);
int func_00316174(void *, int);

int func_00577DB8(Action *p, int arg)
{
    int actor = p->actor;
    if (!p->task) {
        Task *task = _Znwj(sizeof(Task));
        void *value = p->value;
        task->actor = actor;
        task->value = value;
        task->vt = D_006B16E0;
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
    if (func_003161B8(&p->task, arg, 0, 0)) {
        State copy, next;
        next = D_007085C8;
        p->state.first = next.first;
        copy.first = next.first;
        p->state.second = next.second;
        copy.second = next.second;
        return func_00316174(p, arg);
    }
    return 0;
}

int func_00577EAC(Action *p, int arg)
{
    int actor = p->actor;
    if (!p->task) {
        Task *task = _Znwj(sizeof(Task));
        void *value = p->value;
        task->actor = actor;
        task->value = value;
        task->vt = D_006B16C0;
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
    if (func_003161B8(&p->task, arg, 0, 0)) {
        State copy, next;
        next = D_007085C8;
        p->state.first = next.first;
        copy.first = next.first;
        p->state.second = next.second;
        copy.second = next.second;
        return func_00316174(p, arg);
    }
    return 0;
}

/* Provisional task layout. The two state copies occupy separate EE stack slots. */
typedef struct { int first, second; } State;
typedef struct { void *vt; int actor; State state; void *task; int pad[3]; int value; } Action;
typedef struct { void *vt; int actor; void *first; unsigned second; int value; } Task;
extern const State D_007085C8;
extern char D_006B1720[];
void *_Znwj(unsigned);
int func_003161B8(void **, int, int, int);
int func_00316174(void *, int);

int func_00577BB4(Action *p, int arg)
{
    int actor = p->actor;
    if (!p->task) {
        Task *task = _Znwj(sizeof(Task));
        int value = p->value;
        task->vt = D_006B1720;
        task->actor = actor;
        task->first = 0;
        task->second = 0;
        task->value = value;
        void *old = p->task;
        if (old)
            (*(void (***)(void *))old)[1](old);
        p->task = task;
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

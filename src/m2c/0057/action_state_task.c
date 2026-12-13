/* Provisional field types. Keep the separate initial and next state copies. */
typedef struct { int first, second; } State;
typedef struct { void *vt; int actor; State state; void *task; int pad; unsigned char flag; char gap[7]; void *value; } Action;
typedef struct { void *vt; int actor; State state; int first; void *second; void *value; } Task;
extern const State D_007085C8, D_00708600;
extern char D_006B16A0[];
void *_Znwj(unsigned);
int func_003161B8(void **, int, int, int);
int func_00316174(void *, int);

int func_00577FA0(Action *p, int arg)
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
        task->vt = D_006B16A0;
        init = D_00708600;
        task->state.first = init.first;
        task->state.second = init.second;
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

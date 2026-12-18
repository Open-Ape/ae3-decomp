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

extern const State D_007085C8, D_007085F0;
extern TaskMethod D_006B1700[];
void *_Znwj(u32);
int func_003161B8(void *, int, u8, u8);
int func_00316174(void **, int);

int func_00577CA0(Action *p, int arg)
{
    s32 actor = p->actorWord;
    State init;
    if (!p->task) {
        Task *task = _Znwj(sizeof(Task));
        init = D_007085F0;
        task->first = 0;
        void *value = p->value;
        u8 flag = p->flag;
        TaskMethod *table = D_006B1700;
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
    if (func_003161B8(&p->task, arg, 0, 0)) {
        /* matching device: keep the two stack copies of the transition state. */
        State copy, next;
        next = D_007085C8;
        p->state.first = next.first;
        copy.first = next.first;
        p->state.second = next.second;
        copy.second = next.second;
        return func_00316174(&p->vt, arg);
    }
    return 0;
}

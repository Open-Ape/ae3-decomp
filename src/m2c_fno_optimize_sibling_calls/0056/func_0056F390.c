#include "common.h"

/* The 16-byte allocation holds the dispatch table, actor and initial timer. */
typedef struct Task Task;
struct Task {
    void (**table)(Task *);
    void *actor;
    f32 timer;
    s32 pad;
};

typedef struct {
    void *table;
    void *actor;
    u8 pad08[8];
    Task *task;
    u8 pad14[8];
    s32 count;
} Action;

extern void (*D_006B1380[])(Task *);
void *_Znwj(unsigned);
int func_00370660(f32);
int func_0031773C(void *);
int func_00316174(void **, int);

/* matching device: -fno-optimize-sibling-calls keeps the return through the epilogue. */
int func_0056F390(Action *self, int flags)
{
    void *actor = self->actor;
    if (!self->task) {
        Task *task = _Znwj(sizeof(Task));
        Task *old = self->task;
        task->actor = actor;
        task->table = D_006B1380;
        task->timer = -1.0f;
        if (old)
            old->table[1](old);
        self->task = task;
        self->count = 0;
    }
    int count = ++self->count;
    if (func_00370660(1.0f) < count && func_0031773C(actor))
        flags |= 2;
    return func_00316174((void **)self->task, flags);
}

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

extern void (*monkey_ScratchProcess_vtable[])(Task *);
void *_Znwj(unsigned);
int secondsToFrames(f32);
int monkeyBody_seesFriend(void *);
int monkeyProcess_update(void **, int);

/* Last step when the madness has passed: the monkey scratches itself; after the first second this ends at once if it
 * sees a friend. */
/* matching device: -fno-optimize-sibling-calls keeps the return through the epilogue. */
int monkey_MadProcess_scratch(Action *self, int flags)
{
    void *actor = self->actor;
    if (!self->task) {
        Task *task = _Znwj(sizeof(Task));
        Task *old = self->task;
        task->actor = actor;
        task->table = monkey_ScratchProcess_vtable;
        task->timer = -1.0f;
        if (old)
            old->table[1](old);
        self->task = task;
        self->count = 0;
    }
    int count = ++self->count;
    if (secondsToFrames(1.0f) < count && monkeyBody_seesFriend(actor))
        flags |= 2;
    return monkeyProcess_update((void **)self->task, flags);
}

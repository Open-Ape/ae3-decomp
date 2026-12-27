#include "common.h"
#include "game/types.h"

typedef struct {
    u8 pad[0x284];
    MethodPointer p;
    void *owner;
} EntryView;

typedef struct {
    u8 pad0[0x40];
    s32 idx;
    s32 sub[8];
    s32 a[8][8];
    s32 b[8][8];
    s32 state[8];
} Obj;

void *operator_new(s32);
void Task_construct(void *);
void Task_setName(void *, s32);
void TaskList_add(void *, void *, s32);

static inline Obj *create(void *a0, s32 a1, MethodPointer a2, s32 a3) {
    Obj *p = operator_new(0x330);
    Task_construct(p);
    if (p != 0) {
        MethodPointer tmp = a2;
        s32 i = p->idx;
        EntryView *e = (EntryView *)((u8 *)p + i * 16);
        p->state[i] = 2;
        e->owner = a0;
        p->a[i][p->sub[i]] = 0;
        p->b[i][p->sub[i]] = 0;
        *(s32 *)&e->p.function = *(s32 *)&tmp.function;
        *(s32 *)&e->p.adjustment = *(s32 *)&tmp.adjustment;
        Task_setName(p, a1);
        TaskList_add(a0, p, a3);
    }
    return p;
}

extern MethodPointer ApeFistPlayer_ControlCallback;
extern char D_00702898[];
void ApeFistChar_setup(void *, s32, s32, s32, s32);
void ApeFistChar_forceState(void *, s32);

/* Called once before each round with side, model, character and arena: starts the task that reads the controller, sets
 * up the common fighter and puts it into state 1. */
void ApeFistPlayer_setup(u8 *self, s32 a, s32 b, s32 c, s32 d)
{
    create(self, (s32)D_00702898, ApeFistPlayer_ControlCallback, 16);
    ApeFistChar_setup(self, a, b, c, d);
    ApeFistChar_forceState(self, 1);
}

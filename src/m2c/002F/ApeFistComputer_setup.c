#include "common.h"
#include "game/minigames/ApeFistComputer.h"

typedef struct {
    s32 a;
    s32 b;
} Pair;

typedef struct {
    u8 pad[0x284];
    Pair p;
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

static inline Obj *create(void *a0, s32 a1, Pair a2, s32 a3) {
    Obj *p = operator_new(0x330);
    Task_construct(p);
    if (p != 0) {
        Pair tmp = a2;
        s32 i = p->idx;
        EntryView *e = (EntryView *)((u8 *)p + i * 16);
        p->state[i] = 2;
        e->owner = a0;
        p->a[i][p->sub[i]] = 0;
        p->b[i][p->sub[i]] = 0;
        e->p.a = tmp.a;
        e->p.b = tmp.b;
        Task_setName(p, a1);
        TaskList_add(a0, p, a3);
    }
    return p;
}

extern const Pair ApeFistComputer_ThinkCallback;
extern char D_00701F38[];
void ApeFistChar_setup(void *, s32, s32, s32, s32);
void ApeFistChar_requestState(void *, s32, s32);

/* Called once before each round: starts the task that decides for the computer fighter, sets up the common fighter and
 * lets it stand. */
void ApeFistComputer_setup(ApeFistComputer *self, s32 a, s32 b, s32 c, s32 d)
{
    self->unknown_2D54 = 0;
    self->unknown_2D6C = 0;
    create(self, (s32)D_00701F38, ApeFistComputer_ThinkCallback, 16);
    ApeFistChar_setup(self, a, b, c, d);
    ApeFistChar_requestState(self, 1, -1);
}

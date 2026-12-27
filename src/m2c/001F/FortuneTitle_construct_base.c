#include "common.h"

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

extern Pair FortuneTitle_StepCallback;
extern char D_006DD648[], FortuneTitle_vtable[];
void TaskList_construct_base(void *);
void GameLayoutSet_construct(void *);
void FortuneDate_construct(void *);
void CursorGrid_construct(void *);
void YesNoMenu_construct(void *);

/* Copy of the constructor for derived classes: prepares the title menu of the fortune telling and starts its task. */
void FortuneTitle_construct_base(u8 *self)
{
    TaskList_construct_base(self);
    *(void **)self = FortuneTitle_vtable;
    GameLayoutSet_construct(self + 0x23C);
    FortuneDate_construct(self + 0x744);
    YesNoMenu_construct(self + 0x770);
    CursorGrid_construct(self + 0x814);
    *(void **)(self + 0x858) = 0;
    create(self, (s32)D_006DD648, FortuneTitle_StepCallback, 16);
}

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

extern const MethodPointer Fortune12Signs_StepCallback;
extern char D_006DCAC8[], Fortune12Signs_vtable[];
void TaskList_construct_base(void *);
void GameLayoutSet_construct(void *);
void FortuneDate_construct(void *);
void CursorGrid_construct(void *);
void YesNoMenu_construct(void *);

/* Copy of the constructor for derived classes: prepares the menu of the fortune by star sign and starts its task. */
void Fortune12Signs_construct_base(u8 *self)
{
    /* matching device: keep the member loop index across calls */
    register s32 i asm("s2");
    u8 *p;
    TaskList_construct_base(self);
    *(void **)self = Fortune12Signs_vtable;
    *(s32 *)(self + 0x238) = 0;
    GameLayoutSet_construct(self + 0x23C);
    CursorGrid_construct(self + 0x758);
    FortuneDate_construct(self + 0x7D8);
    CursorGrid_construct(self + 0x7F4);
    p = self + 0x810;
    i = 1;
    asm("" : "+r"(i));
    do {
        CursorGrid_construct(p);
        p += 0x1C;
    } while (--i != -1);
    *(s32 *)(self + 0x8A0) = 0;
    *(s32 *)(self + 0x8A4) = 0;
    *(s32 *)(self + 0x8A8) = 0;
    create(self, (s32)D_006DCAC8, Fortune12Signs_StepCallback, 16);
}

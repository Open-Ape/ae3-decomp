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

void *_Znwj(s32);
void Task_construct(void *);
void Task_setName(void *, s32);
void TaskList_add(void *, void *, s32);

static inline Obj *create(void *a0, s32 a1, MethodPointer a2, s32 a3) {
    Obj *p = _Znwj(0x330);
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

extern const MethodPointer ApeThrowWinner_StepCallback;
extern char D_00704750[], ApeThrowWinner_vtable[];
void TaskList_construct_base(void *);
void GameLayoutSet_construct(void *);

/* Copy for derived classes: prepares the winner screen of Ape Throw and starts its main task. */
void ApeThrowWinner_construct_base(u8 *self)
{
    TaskList_construct_base(self);
    *(void **)self = ApeThrowWinner_vtable;
    GameLayoutSet_construct(self + 0x238);
    *(s32 *)(self + 0x790) = 0;
    s32 *p = (s32 *)(self + 0x794);
    s32 count = 1;
    do {
        *p++ = 0;
    } while (--count != -1);
    s32 i, j;
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 2; j++) {
            *(s32 *)(self + (i * 2 + j) * 4 + 0x740) = 0;
        }
    }
    create(self, (s32)D_00704750, ApeThrowWinner_StepCallback, 16);
}

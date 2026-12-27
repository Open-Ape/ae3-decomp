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

extern const MethodPointer ApeThrowVs_StepCallback;
extern char D_007045F8[], ApeThrowVs_vtable[];
void TaskList_construct_base(void *);
void GameLayoutSet_construct(void *);

/* Copy for derived classes: prepares the versus screen of Ape Throw and starts its main task. */
void ApeThrowVs_construct_base(u8 *self)
{
    TaskList_construct_base(self);
    *(void **)self = ApeThrowVs_vtable;
    GameLayoutSet_construct(self + 0x238);
    s16 *first = (s16 *)(self + 0x770);
    s32 count = 1;
    do {
        s16 *q = first;
        s32 j = 1;
        do {
            q[0] = -1;
            q[1] = -1;
            q += 2;
        } while (--j != -1);
        first += 4;
    } while (--count != -1);
    *(s32 *)(self + 0x7A0) = 0;
    s32 *row = (s32 *)(self + 0x7A4);
    s32 outer = 1;
    do {
        s32 *ptr = row;
        s32 inner = 1;
        do {
            *ptr++ = 0;
        } while (--inner != -1);
        row += 2;
    } while (--outer != -1);
    s32 i, j;
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 2; j++) {
            *(s32 *)(self + (i * 2 + j) * 4 + 0x740) = 0;
        }
    }
    create(self, (s32)D_007045F8, ApeThrowVs_StepCallback, 16);
}

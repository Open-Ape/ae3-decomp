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

extern const MethodPointer ApeThrowSelect_StepCallback;
extern char D_00703FA0[], ApeThrowSelect_vtable[];
void TaskList_construct_base(void *);
void GameLayoutSet_construct(void *);
void CursorGrid_construct(void *);

/* Copy for derived classes: prepares the selection of the monkeys with its layouts and two cursors and starts its main
 * task. */
void ApeThrowSelect_construct_base(u8 *self)
{
    TaskList_construct_base(self);
    *(void **)self = ApeThrowSelect_vtable;
    GameLayoutSet_construct(self + 0x23C);
    u8 *p = self + 0x744;
    /* matching device: keep the loop counter in the shared saved register. */
    register s32 i asm("s1") = 1;
    __asm__("" : "+r"(i));
    do {
        GameLayoutSet_construct(p);
        p += 0x508;
    } while (--i != -1);
    p = self + 0x1154;
    i = 1;
    do {
        GameLayoutSet_construct(p);
        p += 0x508;
    } while (--i != -1);
    p = self + 0x1B90;
    i = 1;
    do {
        CursorGrid_construct(p);
        p += 0x1C;
    } while (--i != -1);
    s32 *row = (s32 *)(self + 0x1C08);
    s32 outer = 1;
    do {
        s32 *ptr = row;
        s32 inner = 1;
        do {
            *ptr++ = 0;
        } while (--inner != -1);
        row += 2;
    } while (--outer != -1);
    create(self, (s32)D_00703FA0, ApeThrowSelect_StepCallback, 16);
}

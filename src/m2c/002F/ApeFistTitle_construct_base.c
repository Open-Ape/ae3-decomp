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

extern MethodPointer ApeFistTitle_StepCallback;
extern char D_007028E8[], ApeFistTitle_vtable[];
void TaskList_construct_base(void *);
void GameLayoutSet_construct(void *);
void TextMenu_construct(void *);
void YesNoMenu_construct(void *);

/* Creates the title screen of Ape Fist with its layouts, menus and question box and starts its main task. Copy for
 * derived classes. */
void ApeFistTitle_construct_base(u8 *self)
{
    TaskList_construct_base(self);
    *(void **)self = ApeFistTitle_vtable;
    GameLayoutSet_construct(self + 0x238);
    TextMenu_construct(self + 0x770);
    YesNoMenu_construct(self + 0x840);
    TextMenu_construct(self + 0x8E0);
    create(self, (s32)D_007028E8, ApeFistTitle_StepCallback, 16);
}

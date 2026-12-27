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

extern const MethodPointer FortuneSynastry_StepCallback;
extern char D_006DD098[], FortuneSynastry_vtable[];
void TaskList_construct_base(void *);
void GameLayoutSet_construct(void *);
void YesNoMenu_construct(void *);
void CursorGrid_construct(void *);
void FortuneDate_construct(void *);

/* Copy of the constructor for derived classes: prepares the menu that compares two persons and starts its task. */
void FortuneSynastry_construct_base(u8 *self)
{
    TaskList_construct_base(self);
    *(void **)self = FortuneSynastry_vtable;
    *(s32 *)(self + 0x238) = 0;
    GameLayoutSet_construct(self + 0x23C);
    *(s32 *)(self + 0x750) = 0;
    FortuneDate_construct(self + 0x75C);
    u8 *p = self + 0x77C;
    s32 i = 1;
    do {
        CursorGrid_construct(p);
        p += 0x1C;
    } while (--i != -1);
    u8 *row = self + 0x7B4;
    s32 outer = 1;
    do {
        u8 *ptr = row;
        s32 inner = 4;
        do {
            CursorGrid_construct(ptr);
            ptr += 0x1C;
        } while (--inner != -1);
        row += 0x8C;
    } while (--outer != -1);
    YesNoMenu_construct(self + 0x990);
    create(self, (s32)D_006DD098, FortuneSynastry_StepCallback, 16);
}

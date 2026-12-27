#include "common.h"

typedef struct { s32 a, b; } Pair;
typedef struct Obj Obj;
extern Pair FortuneTitle_StepCallback;
extern char D_006DD648[], FortuneTitle_vtable[];
void TaskList_construct_base(void *);
void GameLayoutSet_construct(void *);
void FortuneDate_construct(void *);
void CursorGrid_construct(void *);
void YesNoMenu_construct(void *);
Obj *FortuneTitle_addTask(void *, s32, Pair, s32);

/* Prepares the title menu of the fortune telling and starts its task; called at the start and after each fortune. */
void FortuneTitle_construct(u8 *self)
{
    TaskList_construct_base(self);
    *(void **)self = FortuneTitle_vtable;
    GameLayoutSet_construct(self + 0x23C);
    FortuneDate_construct(self + 0x744);
    YesNoMenu_construct(self + 0x770);
    CursorGrid_construct(self + 0x814);
    *(void **)(self + 0x858) = 0;
    FortuneTitle_addTask(self, (s32)D_006DD648, FortuneTitle_StepCallback, 16);
}

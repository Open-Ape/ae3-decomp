#include "common.h"
#include "game/types.h"

typedef struct Obj Obj;
extern MethodPointer ApeThrowTitle_StepCallback;
extern char D_00704418[], ApeThrowTitle_vtable[];
void TaskList_construct_base(void *);
void GameLayoutSet_construct(void *);
void TextMenu_construct(void *);
void YesNoMenu_construct(void *);
Obj *ApeThrowTitle_addTask(void *, s32, MethodPointer, s32);

/* Prepares the title of Ape Throw with its layouts, its menu and the question about leaving, and starts its main task. */
void ApeThrowTitle_construct(u8 *self)
{
    TaskList_construct_base(self);
    *(void **)self = ApeThrowTitle_vtable;
    GameLayoutSet_construct(self + 0x238);
    TextMenu_construct(self + 0x770);
    YesNoMenu_construct(self + 0x840);
    TextMenu_construct(self + 0x8E0);
    ApeThrowTitle_addTask(self, (s32)D_00704418, ApeThrowTitle_StepCallback, 16);
}

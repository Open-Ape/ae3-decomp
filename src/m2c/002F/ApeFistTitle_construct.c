#include "common.h"
#include "game/types.h"

typedef struct Obj Obj;
extern MethodPointer ApeFistTitle_StepCallback;
extern char D_007028E8[], ApeFistTitle_vtable[];
void TaskList_construct_base(void *);
void GameLayoutSet_construct(void *);
void TextMenu_construct(void *);
void YesNoMenu_construct(void *);
Obj *ApeFistTitle_addTask(void *, s32, MethodPointer, s32);

/* Creates the title screen of Ape Fist with its layouts, menus and question box and starts its main task. */
void ApeFistTitle_construct(u8 *self)
{
    TaskList_construct_base(self);
    *(void **)self = ApeFistTitle_vtable;
    GameLayoutSet_construct(self + 0x238);
    TextMenu_construct(self + 0x770);
    YesNoMenu_construct(self + 0x840);
    TextMenu_construct(self + 0x8E0);
    ApeFistTitle_addTask(self, (s32)D_007028E8, ApeFistTitle_StepCallback, 16);
}

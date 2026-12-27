#include "common.h"

typedef struct { s32 a, b; } Pair;
typedef struct Obj Obj;
extern Pair ApeFistInst_StepCallback;
extern char D_00702AE0[], ApeFistInst_vtable[];
void TaskList_construct_base(void *);
void GameLayoutSet_construct(void *);
Obj *ApeFistInst_addTask(void *, s32, Pair, s32);

/* Creates the instruction screen of Ape Fist and starts its main task. */
void ApeFistInst_construct(u8 *self)
{
    TaskList_construct_base(self);
    *(void **)self = ApeFistInst_vtable;
    GameLayoutSet_construct(self + 0x238);
    *(void **)(self + 0x760) = 0;
    ApeFistInst_addTask(self, (s32)D_00702AE0, ApeFistInst_StepCallback, 16);
}

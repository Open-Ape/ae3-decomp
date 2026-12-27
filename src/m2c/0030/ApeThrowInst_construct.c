#include "common.h"

typedef struct { s32 a, b; } Pair;
typedef struct Obj Obj;
extern Pair ApeThrowInst_StepCallback;
extern char D_00704750[], ApeThrowInst_vtable[];
void TaskList_construct_base(void *);
void GameLayoutSet_construct(void *);
Obj *ApeThrowInst_addTask(void *, s32, Pair, s32);

/* Prepares the instructions of Ape Throw and starts their main task, which carries the name ApeThrowWinner, probably
 * by mistake. */
void ApeThrowInst_construct(u8 *self)
{
    TaskList_construct_base(self);
    *(void **)self = ApeThrowInst_vtable;
    GameLayoutSet_construct(self + 0x238);
    *(void **)(self + 0x760) = 0;
    *(void **)(self + 0x764) = 0;
    ApeThrowInst_addTask(self, (s32)D_00704750, ApeThrowInst_StepCallback, 16);
}

#include "common.h"
#include "game/types.h"

extern const MethodPointer ApeThrowSelect_StepCallback;
extern char D_00703FA0[], ApeThrowSelect_vtable[];
void *ApeThrowSelect_addTask(void *, s32, MethodPointer, s32);
void TaskList_construct_base(void *);
void GameLayoutSet_construct(void *);
void CursorGrid_construct(void *);

/* Prepares the selection of the monkeys with five layout sets and a cursor for each player, and starts its main task. */
void ApeThrowSelect_construct(u8 *self)
{
    TaskList_construct_base(self);
    *(void **)self = ApeThrowSelect_vtable;
    GameLayoutSet_construct(self + 0x23C);
    {
        u8 *p = self + 0x744;
        s32 i = 1;
        do {
            GameLayoutSet_construct(p);
            p += 0x508;
        } while (--i != -1);
    }
    {
        u8 *p = self + 0x1154;
        s32 i = 1;
        do {
            GameLayoutSet_construct(p);
            p += 0x508;
        } while (--i != -1);
    }
    {
        u8 *p = self + 0x1B90;
        s32 i = 1;
        do {
            CursorGrid_construct(p);
            p += 0x1C;
        } while (--i != -1);
    }
    s32 *row = (s32 *)(self + 0x1C08);
    s32 i = 1;
    do {
        s32 *p = row;
        s32 j = 1;
        do {
            *p++ = 0;
        } while (--j != -1);
        row += 2;
    } while (--i != -1);
    ApeThrowSelect_addTask(self, (s32)D_00703FA0, ApeThrowSelect_StepCallback, 16);
}

#include "common.h"

void *_Znwj(u32);
void monkey_TurnProcess_construct(void *, s32, s128, u8);
void monkey_JumpProcess_construct(void *, s32, s128, s32, s32);
void monkey_HopProcess_construct(void *, s32, s128, s32, u8, s32);
void monkey_RopeProcess_construct(void *, s32, u8, s32, s32, s32);

void *monkeyProcess_createTurn(s32 arg0, s128 arg1, u8 arg2)
{
    void *entry = _Znwj(0x70);
    monkey_TurnProcess_construct(entry, arg0, arg1, arg2);
    return entry;
}

void *monkeyProcess_createJump(s32 arg0, s128 arg1, s32 arg2)
{
    void *entry = _Znwj(0x80);
    monkey_JumpProcess_construct(entry, arg0, arg1, arg2, 0);
    return entry;
}

/* Makes a process that turns to a point and jumps there with the given jump settings; 0 lets the process choose them
 * itself. */
void *monkeyProcess_createHopWithJump(s32 arg0, s128 arg1, u8 arg2, s32 arg3)
{
    void *entry = _Znwj(0x40);
    monkey_HopProcess_construct(entry, arg0, arg1, arg3, arg2, 0);
    return entry;
}

void *monkeyProcess_createRope(s32 arg0, u8 arg1, s32 arg2, s32 arg3, s32 arg4)
{
    void *entry = _Znwj(0x70);
    monkey_RopeProcess_construct(entry, arg0, arg1, arg2, arg3, arg4);
    return entry;
}

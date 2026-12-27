#include "common.h"
#include "m2c_macros.h"

typedef struct { s32 a, b; } Pair;
typedef struct Obj Obj;
void TaskList_construct_base(void *);
void GameLayoutSet_construct(void *);
Obj *ApeThrowWinner_addTask(void *, s32, Pair, s32);
extern u8 ApeThrowWinner_vtable[];
extern u8 D_00704750[];
/* matching device: request the unaligned pair load used for the third argument. */
extern struct { Pair value; } __attribute__((packed)) ApeThrowWinner_StepCallback;

/* Prepares the winner screen with empty places for the monkeys and their names, and starts its main task. */
void ApeThrowWinner_construct(void *self)
{
    u32 row;
    s32 *p;
    /* matching device: keep the next row in t6 across the loop branch. */
    register s32 next asm("t6");
    s32 offset;
    s32 i;
    s32 remaining;
    s32 column;

    TaskList_construct_base(self);
    *(void **)self = ApeThrowWinner_vtable;
    GameLayoutSet_construct(self + 0x238);
    M2C_FIELD(self, s32 *, 0x790) = 0;
    p = self + 0x794;
    remaining = 1;
    do {
        *p = 0;
        remaining--;
        p++;
    } while (remaining != -1);

    next = 0;
    i = next;
    do {
        row = i;
        column = 0;
        do {
            int twice = row * 2;
            offset = (twice + column) * 4;
            column++;
            M2C_FIELD(offset + (s32)self, s32 *, 0x740) = 0;
        } while (column < 2);
        next = row + 1;
        /* matching device: preserve the row copy at the loop boundary. */
        __asm__("" : "+r"(next));
        i = next;
    } while (next < 2);
    ApeThrowWinner_addTask(self, (s32)D_00704750, ApeThrowWinner_StepCallback.value, 0x10);
}

#include "common.h"

/* The first word of the referenced object changes from state 1 to state 2. */
typedef struct { s32 state; } Task;
typedef struct { Task *task; } Owner;

void **func_00252E1C(void);
s32 func_00252DE4(void **);
void func_0050C374(Task *);

s32 func_00255434(Owner *owner)
{
    /* matching device: reuse t7 for the default result after reading the state. */
    register Task *task asm("t7") = owner->task;
    s32 state = task->state;
    register s32 result asm("t7") = 1;
    if (state == result) {
        if (func_00252DE4(func_00252E1C())) {
            owner->task->state = 2;
            func_0050C374(owner->task);
            result = 1;
        } else {
            result = 0;
        }
    }
    return result;
}

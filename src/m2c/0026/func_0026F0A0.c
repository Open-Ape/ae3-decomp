#include "common.h"

typedef struct { u128 slots[15]; } State;
extern State D_00649730[];
extern void func_0026F298(State *, s32);

void func_0026F0A0(void)
{
    s32 i;
    for (i = 0; i < 2; i++) {
        State tmp;
        State *dst = &D_00649730[i];
        func_0026F298(&tmp, i);
        *dst = tmp;
    }
}

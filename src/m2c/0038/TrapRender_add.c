#include "common.h"

typedef struct {
    s32 count;
    s32 items[1];
} Stack_384CB4;

typedef struct {
    s32 unk0;
    Stack_384CB4 *stack;
} S_384CB4;

/* Enters an object to be drawn in this frame; there is room for 16 and no check. */
void TrapRender_add(S_384CB4 *self, s32 value)
{
    Stack_384CB4 *stack = self->stack;

    s32 n = stack->count;
    s32 *slot = (s32 *)stack + n++;

    stack->count = n;
    slot[1] = value;
}

#include "common.h"
#include "mmi.h"

/* Partial layouts inferred from the key and actor field offsets. */
typedef struct { u8 pad[0x10]; s128 key; } Node;
typedef struct {
    u8 pad0[0x48C]; u32 f48C;
    u8 pad490[0x830 - 0x490]; s32 f830;
} Actor;
typedef struct { u8 pad[0x20]; Actor *actor; Node *node; } Self;

extern s128 D_00709C50;
s32 func_0033F318(u8 *, s32, u8);
void *func_0033E038(Actor *, s32, s32);
s32 func_0035127C(void *, s32);

s32 func_00325370(Self *self, u8 flag, s32 x, s32 y)
{
    s32 value;

    if (flag == EQ128(self->node->key, D_00709C50)) goto fail;
    /* matching device: save x in t5 before reusing the third argument register. */
    register s32 mode asm("t5") = x;
    asm("" : "+r"(mode));
    if (flag) {
        if (self->actor->f48C & 0x100) goto fail;
        /* matching device: set up y in a2 in the branch delay slot. */
        register s32 arg asm("a2") = y;

        if (self->actor->f830 > 0) goto fail;
        value = (s32)func_0033E038(self->actor, mode, arg);
    } else {
        value = func_0033F318((u8 *)self->actor, 6, 0);
    }
    /* matching device: set up the action before reloading self. */
    register s32 current asm("a1") = value;
    func_0035127C(self, current);
    return 1;
fail:
    return 0;
}

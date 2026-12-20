#include "common.h"
#include "mmi.h"

/* Partial layouts inferred from the key and actor field offsets. */
typedef struct { u8 pad[0x10]; s128 key; } Node;
typedef struct {
    u8 pad0[0x24C]; f32 f24C;
    u8 pad250[0x47D - 0x250]; u8 f47D;
    u8 pad47E[0x834 - 0x47E]; f32 f834;
    u8 pad838[0x84C - 0x838]; s32 f84C;
} Actor;
typedef struct { u8 pad[0x20]; Actor *actor; Node *node; } Self;

extern s128 D_00709C60;
s32 func_0033F318(u8 *, s32, u8);
void *func_003545D8(s32, s32);
s32 func_0035127C(void *, s32);

/* matching device: materialize the zero comparison as a byte. */
static inline u8 isZero(f32 x) { return x == 0.0f; }
/* matching device: retain the byte result before inverting the sign test. */
static inline u8 isNonNeg(f32 x) { return x >= 0.0f; }

s32 func_00325414(Self *self, u8 flag, s32 arg)
{
    s32 value;
    Actor *a = self->actor;

    if (flag == EQ128(self->node->key, D_00709C60)) goto fail;
    if (flag) {
        s32 special = 0;
        if (a->f84C == 2) goto set;
        if (a->f84C == 3) goto set;
        if (a->f84C == 11) {
set:
            special = 1;
        }
        if (!isZero(a->f834)) goto fail;
        if (!special) goto fail;
        {
            u8 nn = isNonNeg(a->f24C);
            if ((nn ^ 1) == 0) goto fail;
        }
        if (a->f47D) goto fail;
        value = (s32)func_003545D8((s32)a, arg);
    } else {
        u8 kind = 0;
        /* matching device: set up kind before the mode in the call delay slot. */
        asm("" : : "r"(kind));
        value = func_0033F318((u8 *)a, 6, kind);
    }
    /* matching device: set up the action before reloading self. */
    register s32 current asm("a1") = value;
    func_0035127C(self, current);
    return 1;
fail:
    return 0;
}

/* matching device: disable cross-block scheduling and limit the pending list to six for the argument loads. */
#include "common.h"
#include "m2c_macros.h"

typedef struct { s128 pos, low, high; } Params;
extern void AimList_clear(void *);
extern s32 AimList_findTargets(void *, const Params *, s32, s32);

/* Rebuilds the catch list from a search at the player's chest and reports whether it found any monkeys. */
s32 PlayerBody_findCatchTargets(void *self, const void *data, s32 index, s32 mode)
{
    /* matching device: carry self in s2 across calls. */
    register void *saved_self asm("s2") = self;
    /* matching device: carry data in s3 across calls. */
    register const void *saved_data asm("s3") = data;
    Params args;
    void *list = M2C_FIELD(saved_self, void **, 0x40C);
    AimList_clear(list);
    M2C_FIELD(list, s32 *, 0x1C) = 0;
    /* matching device: reload the list and vectors after clearing the previous state. */
    asm("" : "+r"(saved_self), "+r"(saved_data) : : "memory");
    s128 low = M2C_FIELD(saved_data, s128 *, 0x10);
    /* matching device: retain the list in t4 and position in t6 through the vector loads. */
    register void *dest asm("t4") = M2C_FIELD(saved_self, void **, 0x40C);
    register s128 pos asm("t6") = M2C_FIELD(saved_self, s128 *, 0x580);
    s128 high = M2C_FIELD(saved_data, s128 *, 0x20);
    /* matching device: order the two bounds relative to the position. */
    asm("" : "+r"(high) : "r"(pos));
    /* matching device: keep the lower bound live through the upper bound load. */
    asm("" : "+r"(low) : "r"(high));
    args.low = low;
    M2C_FIELD(dest, s32 *, 0x18) = mode;
    /* matching device: move the list to a0 after storing its mode. */
    register void *receiver asm("a0");
    asm("move %0,%1" : "=r"(receiver) : "r"(dest), "m"(M2C_FIELD(dest, s32 *, 0x18)));
    args.high = high;
    args.pos = pos;
    AimList_findTargets(receiver, &args, index, 1);
    return M2C_FIELD(M2C_FIELD(saved_self, void **, 0x40C), s32 *, 8) > 0;
}

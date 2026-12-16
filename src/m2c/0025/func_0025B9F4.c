#include "common.h"
#include "m2c_macros.h"

/* The index scales by 16 and the link is read at displacement 0x14. */
typedef struct { u8 gap[4]; void *value; u8 end[8]; } Slot;
extern M2C_UNK *func_0025AC4C(void);
extern void func_0025B514(void *, void *, s32);
extern void func_0025B4E8(void *, void *, s32);

void func_0025B9F4(Slot *self, void *out, int i)
{
    /* matching device: use s0 for the slot displacement across the call. */
    register s32 offset asm("s0") = i;
    asm("" : "+r"(offset));
    i = offset * sizeof(Slot);
    Slot *list = (Slot *)func_0025AC4C();
    Slot *other = (Slot *)(i + (s32)list);
    func_0025B514(out, other[1].value, (s32)list);
    Slot *slot = (Slot *)(i + (s32)self);
    if (list == self)
        func_0025B4E8(out, 0, (s32)self);
    else
        func_0025B4E8(out, slot[1].value, (s32)self);
}

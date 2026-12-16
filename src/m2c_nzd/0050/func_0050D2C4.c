#include "common.h"
#include "m2c_macros.h"

void func_0050D2AC(void *, s32 *);

void *func_0050D2C4(void *iter, s32 delta)
{
    s32 first;
    s32 index;
    s32 block;
    s32 offset;
    s32 current;
    register s32 next asm("t7"); /* matching device: share the final store register. */
    u32 inverted;

    current = M2C_FIELD(iter, s32 *, 0);
    first = M2C_FIELD(iter, s32 *, 4);
    index = delta + (((current - first) >> 4) * 0xB6DB6DB7);
    inverted = (u32)~index >> 2;
    if (index >= 0) {
        if (index < 4) {
            next = current + delta * 0x70;
        } else {
            block = ~inverted;
            if (index > 0) {
                /* matching device: keep the divisor in t7 through the division. */
                register s32 divisor asm("t7") = 4;
                block = index / divisor;
                __asm__ volatile ("" : : "r"(divisor));
            }
            goto change_block;
        }
    } else {
        block = ~inverted;
    change_block:
        offset = block * 4;
        func_0050D2AC(iter, M2C_FIELD(iter, s32 **, 0xC) + block);
        next = M2C_FIELD(iter, s32 *, 4) + (index - offset) * 0x70;
    }
    M2C_FIELD(iter, s32 *, 0) = next;
    return iter;
}

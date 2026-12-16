/* matching device: -fno-sched-spec preserves the instruction order. */
#include "common.h"
#include "m2c_macros.h"

void func_0025B2E0(void *);
void func_0025B36C(void *);

void func_0025B424(void *self)
{
    s32 count;
    /* matching device: keep remaining in t6 across its uses. */
    register s32 remaining asm("t6");
    s32 state;
    s32 index;
    s32 current;
    void *slot;
    u32 offset;

    index = M2C_FIELD(self, s32 *, 0x40);
    offset = (((index * 8) + M2C_FIELD(((index * 4) + self), s32 *, 0x44)) * 4);
    slot = (void *)(offset + (u32)self);
    count = M2C_FIELD(slot, s32 *, 0x164);
    if (count != 0) {
        remaining = count - 1;
        __asm__("" : "+r"(remaining));
        M2C_FIELD(slot, s32 *, 0x164) = remaining;
        if (remaining == 0) {
            func_0025B2E0(self);
        }
    }

    current = M2C_FIELD(self, s32 *, 0x40);
    state = M2C_FIELD(((((current * 8) + M2C_FIELD(((current * 4) + self), s32 *, 0x44)) * 4) + self),
                      s32 *, 0x64);
    if (state != 0x80000001) {
        if (state == 0x80000002) {
            if (self != NULL) {
                M2C_FIELD(M2C_FIELD(self, void **, 0), void (**)(void *), 4)(self);
            }
        } else {
            func_0025B36C(self);
        }
    }
}

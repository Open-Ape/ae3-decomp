#include "common.h"
#include "m2c_macros.h"

void *attrVolumes_find(u128 key);

/* The state and reset fields are inferred from the tests and grouped stores. */
void PlayerBody_updateControlled(void *self)
{
    f32 value;
    s128 zero;
#ifdef VERSION_SCPS_15096
    s32 reset = 0;
    s32 different = M2C_FIELD(self, s32 *, 0x840) ^ 15;
    if (different) {
        if (32.0f <= M2C_FIELD(self, f32 *, 0x330))
            reset = 1;
    }
    if (!reset)
        reset = attrVolumes_find(M2C_FIELD(self, u128 *, 0x300)) != NULL;
#else
    /* matching device: -fno-schedule-insns keeps the receiver save in the branch delay slot.
       Keep the original state in t7 and the comparison result in t6. */
    register s32 different asm("t6");
    s32 reset = 0;
    register s32 state asm("t7") = M2C_FIELD(self, s32 *, 0x840);

    different = state ^ 15;
    if (different) {
        /* matching device: release the original state before loading the threshold. */
        asm("" : : "r"(state));
        if (32.0f <= M2C_FIELD(self, f32 *, 0x330))
            reset = 1;
    }
    /* matching device: retain the comparison for the fallback lookup. */
    asm("" : "+r"(different));
    if (!reset && different)
        reset = attrVolumes_find(M2C_FIELD(self, u128 *, 0x300)) != NULL;
#endif
    if (reset) {
        M2C_FIELD(self, f32 *, 0x204) = 0.0f;
        zero = 0;
        /* matching device: materialize the quadword zero before the float reload. */
        asm volatile("" : "+r"(zero));
        M2C_FIELD(self, s128 *, 0x210) = zero;
        /* matching device: keep the reload of the cleared field. */
        value = M2C_FIELD(self, volatile f32 *, 0x204);
        M2C_FIELD(self, s32 *, 0x200) = 0;
        M2C_FIELD(self, s128 *, 0x230) = zero;
        M2C_FIELD(self, s32 *, 0x8B8) = 0;
        M2C_FIELD(self, s128 *, 0x220) = zero;
        /* matching device: finish the first three clears before the last vector. */
        asm volatile("" : : "m"(M2C_FIELD(self, s128 *, 0x220)) : "memory");
        M2C_FIELD(self, s128 *, 0x790) = zero;
        M2C_FIELD(self, f32 *, 0x240) = value;
        M2C_FIELD(self, f32 *, 0x24C) = value;
        M2C_FIELD(self, f32 *, 0x254) = value;
        M2C_FIELD(self, f32 *, 0x250) = value;
        M2C_FIELD(self, f32 *, 0x244) = value;
    }
    M2C_FIELD(self, f32 *, 0x914) = 1.0f;
}

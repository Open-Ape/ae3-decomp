#include "common.h"
#include "m2c_macros.h"

/* Moves a place in the list of uncounted hits to the entry before, into the previous block if needed. */
void *deque_decrementIterator_DamageRecord(void *arg0) {
    s32 temp_t6;
    s32 temp_t7_2;
    void *temp_t7;

    if (M2C_FIELD(arg0, s32 *, 0) == M2C_FIELD(arg0, s32 *, 4)) {
        temp_t7 = M2C_FIELD(arg0, void **, 0xC);
        temp_t7_2 = M2C_FIELD(temp_t7, s32 *, -4);
        M2C_FIELD(arg0, void **, 0xC) = (void *) (temp_t7 - 4);
        M2C_FIELD(arg0, s32 *, 4) = temp_t7_2;
        temp_t6 = temp_t7_2 + 0x200;
        M2C_FIELD(arg0, s32 *, 8) = temp_t6;
        M2C_FIELD(arg0, s32 *, 0) = temp_t6;
    }
    M2C_FIELD(arg0, s32 *, 0) = (s32) (M2C_FIELD(arg0, s32 *, 0) - 4);
    return arg0;
}

#include "common.h"
#include "m2c_macros.h"

void free(s32);

/* Drops the oldest remembered state name when it is the last one of its memory block, and frees the block. */
void deque_popFrontAux_StateName(void *arg0) {
    s32 temp_t6;
    void *temp_t7;

    free(M2C_FIELD(arg0, s32 *, 0xC));
    temp_t7 = M2C_FIELD(arg0, void **, 0x14);
    temp_t6 = M2C_FIELD(temp_t7, s32 *, 4);
    M2C_FIELD(arg0, s32 *, 8) = temp_t6;
    M2C_FIELD(arg0, void **, 0x14) = (void *) (temp_t7 + 4);
    M2C_FIELD(arg0, s32 *, 0xC) = temp_t6;
    M2C_FIELD(arg0, s32 *, 0x10) = (s32) (temp_t6 + 0x200);
    return;
}

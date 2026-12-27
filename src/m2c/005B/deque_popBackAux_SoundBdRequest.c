#include "common.h"
#include "m2c_macros.h"

M2C_UNK free(s32);

/* Removes the oldest request when the last block of the queue is already empty: frees that block and drops the last
 * entry of the block before. */
void deque_popBackAux_SoundBdRequest(void *arg0) {
    s32 temp_t6;
    void *temp_t7;

    free(M2C_FIELD(arg0, s32 *, 0x1C));
    temp_t7 = M2C_FIELD(arg0, void **, 0x24);
    temp_t6 = M2C_FIELD(temp_t7, s32 *, -4);
    M2C_FIELD(arg0, s32 *, 0x1C) = temp_t6;
    M2C_FIELD(arg0, void **, 0x24) = (void *) (temp_t7 - 4);
    M2C_FIELD(arg0, s32 *, 0x20) = (s32) (temp_t6 + 0x200);
    M2C_FIELD(arg0, s32 *, 0x18) = (s32) (temp_t6 + 0x1FC);
}

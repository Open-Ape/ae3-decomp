#include "common.h"
#include "m2c_macros.h"

M2C_UNK free(s32);

/* Frees the empty last block of the list of last matrices and steps back to the block before it. */
void deque_popBackAux_PlatformMatrix(void *arg0) {
    s32 temp_t6;
    void *temp_t7;

    free(M2C_FIELD(arg0, s32 *, 0x1C));
    temp_t7 = M2C_FIELD(arg0, void **, 0x24);
    temp_t6 = M2C_FIELD(temp_t7, s32 *, -4);
    M2C_FIELD(arg0, s32 *, 0x1C) = temp_t6;
    M2C_FIELD(arg0, void **, 0x24) = (void *) (temp_t7 - 4);
    M2C_FIELD(arg0, s32 *, 0x20) = (s32) (temp_t6 + 0x200);
    M2C_FIELD(arg0, s32 *, 0x18) = (s32) (temp_t6 + 0x1C0);
}

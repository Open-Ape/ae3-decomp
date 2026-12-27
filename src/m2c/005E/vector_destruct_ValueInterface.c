#include "common.h"
#include "m2c_macros.h"

void free(s32);

/* Frees the memory of the vector of named values. */
void vector_destruct_ValueInterface(void *arg0) {
    s32 temp_a0;

    temp_a0 = M2C_FIELD(arg0, s32 *, 0);
    if (((s32) (M2C_FIELD(arg0, s32 *, 8) - temp_a0) >> 2) == 0) {
        goto block_3;
    }
    free(temp_a0);
    return;
block_3:
    return;
}

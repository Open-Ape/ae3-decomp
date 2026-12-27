#include "common.h"
#include "m2c_macros.h"

M2C_UNK free();

/* Frees the memory of a list of waiting flags. */
void vector_destruct_EventFlag(M2C_UNK **arg0) {
    s32 temp_a0;

    temp_a0 = M2C_FIELD(arg0, s32 *, 0);
    if (((s32) (M2C_FIELD(arg0, s32 *, 8) - temp_a0) >> 2) != 0) {
        free(temp_a0);
    }
}

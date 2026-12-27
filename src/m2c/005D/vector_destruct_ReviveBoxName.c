#include "common.h"
#include "m2c_macros.h"

M2C_UNK free(s32);

/* Frees the memory of the list of box names of a start place. */
void vector_destruct_ReviveBoxName(void *arg0) {
    s32 temp_a0;

    temp_a0 = M2C_FIELD(arg0, s32 *, 0);
    if (((s32) (M2C_FIELD(arg0, s32 *, 8) - temp_a0) >> 5) != 0) {
        free(temp_a0);
    }
}

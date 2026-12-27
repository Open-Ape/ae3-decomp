#include "common.h"
#include "m2c_macros.h"

M2C_UNK free(s32);

/* Releases the integer storage for a draw list's texture IDs when the group or a temporary copy is destroyed. */
void vector_destruct_base_DrawListTexture(void *arg0) {
    s32 temp_a0;

    temp_a0 = M2C_FIELD(arg0, s32 *, 0);
    if (((s32) (M2C_FIELD(arg0, s32 *, 8) - temp_a0) >> 2) != 0) {
        free(temp_a0);
    }
}

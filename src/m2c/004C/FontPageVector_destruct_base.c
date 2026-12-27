#include "common.h"
#include "m2c_macros.h"

void free(s32);

/* Gives back the memory of the vector with the pages of a font when the font is deleted. */
void FontPageVector_destruct_base(void *arg0) {
    s32 temp_a0;

    temp_a0 = M2C_FIELD(arg0, s32 *, 0);
    if (((s32) (M2C_FIELD(arg0, s32 *, 8) - temp_a0) >> 3) == 0) {
        goto block_3;
    }
    free(temp_a0);
    return;
block_3:
    return;
}

#include "common.h"
#include "m2c_macros.h"

M2C_UNK free(s32);

/* Frees the header node of a map of sound sets. */
void tree_freeHeader_SoundResourceSlot(s32 *arg0) {
    free(*arg0);
}

#include "common.h"
#include "m2c_macros.h"

M2C_UNK free();

/* Frees the memory of one node of the map of sound sets. */
void tree_freeNode_SoundResourceSlot(s32 arg0, void *arg1) {
    if (arg1 != NULL) {
        free(arg0);
    }
}

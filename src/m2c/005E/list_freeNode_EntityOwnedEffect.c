#include "common.h"
#include "m2c_macros.h"

M2C_UNK free();

/* Frees the node of an effect that was taken out of the list. */
void list_freeNode_EntityOwnedEffect(s32 arg0, s32 arg1) {
    if (arg1 != 0) {
        free(arg0);
    }
}

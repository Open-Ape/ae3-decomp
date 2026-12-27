#include "common.h"
#include "m2c_macros.h"

M2C_UNK free();

/* Gives the memory of one place of the list back. */
void list_freeNode_HitTest(s32 arg0, M2C_UNK *arg1) {
    if (arg1 != NULL) {
        free(arg0);
    }
}

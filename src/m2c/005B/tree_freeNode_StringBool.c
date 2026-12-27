#include "common.h"
#include "m2c_macros.h"

M2C_UNK free();

/* Frees the memory of one node of the map from names to yes or no values. */
void tree_freeNode_StringBool(s32 arg0, void *arg1) {
    if (arg1 != NULL) {
        free(arg0);
    }
}

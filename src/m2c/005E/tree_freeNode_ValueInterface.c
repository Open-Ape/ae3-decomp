#include "common.h"
#include "m2c_macros.h"

M2C_UNK free();

/* Frees one node of the map of named values. */
void tree_freeNode_ValueInterface(s32 arg0, void *arg1) {
    if (arg1 != NULL) {
        free(arg0);
    }
}

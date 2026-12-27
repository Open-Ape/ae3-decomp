#include "common.h"
#include "m2c_macros.h"

M2C_UNK free();

/* Frees the memory of a node of the map of event names. */
void tree_freeNode_EventFlagList(s32 arg0, void *arg1) {
    if (arg1 != NULL) {
        free(arg0);
    }
}

#include "common.h"
#include "m2c_macros.h"

M2C_UNK free();

/* Gives back the head node of the list of touched segments; called when the object is removed. */
void list_freeNode_ForceTouch(s32 arg0, s32 arg1) {
    if (arg1 != 0) {
        free(arg0);
    }
}

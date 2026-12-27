#include "common.h"
#include "m2c_macros.h"

M2C_UNK free();

/* Gives back the memory of one node of the map of letter corrections. */
void LetterOffsetMap_freeNode(s32 arg0, void *arg1) {
    if (arg1 != NULL) {
        free(arg0);
    }
}

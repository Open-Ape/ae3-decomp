#include "common.h"
#include "m2c_macros.h"

M2C_UNK free();

/* Gives back the memory of the head node of one list of letters. */
void LetterSpriteList_freeNode(s32 arg0, s32 arg1) {
    if (arg1 != 0) {
        free(arg0);
    }
}

#include "common.h"
#include "m2c_macros.h"

M2C_UNK free();

/* Gives back the memory of the vector that holds the lists of letters of a font. */
void LetterSpriteLists_free(s32 arg0, s32 arg1) {
    if (arg1 != 0) {
        free(arg0);
    }
}

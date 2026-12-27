#include "common.h"
#include "m2c_macros.h"

M2C_UNK free();

/* Gives back the memory of a vector that the drawing of the letters creates but never fills. */
void LetterSpriteVector_free(s32 arg0, s32 arg1) {
    if (arg1 != 0) {
        free(arg0);
    }
}

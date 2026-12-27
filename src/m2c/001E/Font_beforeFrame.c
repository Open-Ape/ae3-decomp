#include "common.h"
#include "m2c_macros.h"

M2C_UNK LetterSpriteLists_beforeFrame(s32);

/* Empties the lists of letters of a font before a new frame. */
void Font_beforeFrame(s32 *arg0) {
    LetterSpriteLists_beforeFrame(*arg0);
}

#include "common.h"
#include "m2c_macros.h"

M2C_UNK LetterSpriteLists_afterFrame(s32);

/* Draws the letters of a font that were collected in this frame. */
void Font_afterFrame(s32 *arg0) {
    LetterSpriteLists_afterFrame(*arg0);
}

#include "common.h"
#include "m2c_macros.h"

M2C_UNK LetterFlags_destruct(M2C_UNK *);
extern M2C_UNK D_0072D4E8;

/* Frees the list of letters that can stand in the options of a jump; runs at the end of the program. */
void monkeyJump_destroyOptionLetters(void) {
    LetterFlags_destruct(&D_0072D4E8);
}

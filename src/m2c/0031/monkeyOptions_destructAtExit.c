#include "common.h"
#include "m2c_macros.h"

struct Name;
struct Matrix_00277E6C Puppet_markMatrixByName(void *, const struct Name *);
M2C_UNK LetterFlags_destruct(M2C_UNK *);
extern M2C_UNK D_00741840;

/* Destroys the list of option letters for monkeys when the program ends. */
void monkeyOptions_destructAtExit(void) {
    LetterFlags_destruct(&D_00741840);
}

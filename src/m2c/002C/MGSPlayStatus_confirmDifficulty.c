#include "common.h"
#include "m2c_macros.h"

struct Name;
struct Matrix_00277E6C Puppet_markMatrixByName(void *, const struct Name *);
M2C_UNK mgsPlayStatus_setDifficulty(s32);
M2C_UNK mgsPlayStatus_setPlayFlags(s32);

/* Notes that a difficulty was chosen and writes it and the play flags to the game values. */
void MGSPlayStatus_confirmDifficulty(void *arg0) {
    M2C_FIELD(arg0, s8 *, 0) = 1;
    mgsPlayStatus_setDifficulty(M2C_FIELD(arg0, s32 *, 0x2C));
    mgsPlayStatus_setPlayFlags(M2C_FIELD(arg0, s32 *, 0x24));
}
